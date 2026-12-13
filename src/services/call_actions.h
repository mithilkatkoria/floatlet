#pragma once
#include <windows.h>
#include <ole2.h>
#include <UIAutomation.h>
#include <tlhelp32.h>
#include <winrt/base.h>
#include <algorithm>
#include <vector>
#include "services/call_surface.h"

namespace delight {
inline DWORD callWindowPid(HWND window) {
    DWORD pid=0;
    GetWindowThreadProcessId(window,&pid);
    return pid;
}

inline std::vector<HWND> callAppWindows(CallProvider provider,HWND preferred,DWORD preferredPid) {
    std::vector<HWND> windows;
    if(preferred&&preferredPid&&callWindowPid(preferred)==preferredPid)windows.push_back(preferred);
    if(provider==CallProvider::Unknown)return windows;
    std::vector<DWORD> pids;
    HANDLE processes=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(processes==INVALID_HANDLE_VALUE)return windows;
    PROCESSENTRY32W entry{sizeof(entry)};
    if(Process32FirstW(processes,&entry))do {
        if(callProvider(entry.szExeFile)==provider)pids.push_back(entry.th32ProcessID);
    }while(Process32NextW(processes,&entry));
    CloseHandle(processes);
    struct Search {const std::vector<DWORD>& pids;std::vector<HWND>& windows;};
    Search search{pids,windows};
    EnumWindows([](HWND window,LPARAM parameter)->BOOL{
        auto& data=*reinterpret_cast<Search*>(parameter);
        if(!IsWindowVisible(window))return TRUE;
        auto pid=callWindowPid(window);
        if(std::find(data.pids.begin(),data.pids.end(),pid)==data.pids.end())return TRUE;
        if(std::find(data.windows.begin(),data.windows.end(),window)==data.windows.end())data.windows.push_back(window);
        return data.windows.size()<8;
    },reinterpret_cast<LPARAM>(&search));
    return windows;
}

inline bool invokeCallControl(CallProvider provider,HWND preferred,DWORD pid,CallAction action) {
    if(preferred&&callWindowPid(preferred)!=pid)return false;
    winrt::com_ptr<IUIAutomation> automation;
    if(FAILED(CoCreateInstance(CLSID_CUIAutomation,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(automation.put()))))return false;
    if(auto settings=automation.try_as<IUIAutomation2>()){
        settings->put_ConnectionTimeout(500);
        settings->put_TransactionTimeout(700);
    }
    VARIANT type{};type.vt=VT_I4;type.lVal=UIA_ButtonControlTypeId;
    winrt::com_ptr<IUIAutomationCondition> condition;
    if(FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId,type,condition.put())))return false;
    winrt::com_ptr<IUIAutomationCacheRequest> cache;
    if(FAILED(automation->CreateCacheRequest(cache.put())))return false;
    cache->AddProperty(UIA_NamePropertyId);
    cache->AddProperty(UIA_IsEnabledPropertyId);
    cache->AddProperty(UIA_IsOffscreenPropertyId);
    cache->AddPattern(UIA_InvokePatternId);
    const auto deadline=GetTickCount64()+2200;
    do {
        if(preferred&&callWindowPid(preferred)!=pid)return false;
        for(HWND window:callAppWindows(provider,preferred,pid)){
            if(GetTickCount64()>=deadline)break;
            // A second running instance of the same app may have a different call.
            if(preferred&&callWindowPid(window)!=pid)continue;
            if(action==CallAction::Camera&&callWindowPid(window)!=pid)continue;
            winrt::com_ptr<IUIAutomationElement> root;
            if(FAILED(automation->ElementFromHandle(window,root.put()))||!root)continue;
            winrt::com_ptr<IUIAutomationElementArray> buttons;
            if(FAILED(root->FindAllBuildCache(TreeScope_Descendants,condition.get(),cache.get(),buttons.put()))||!buttons)continue;
            int length=0,bestRank=0;
            buttons->get_Length(&length);
            winrt::com_ptr<IUIAutomationInvokePattern> best;
            bool hasOtherCallControl=false;
            for(int i=0;i<std::min(length,300)&&GetTickCount64()<deadline;++i){
                winrt::com_ptr<IUIAutomationElement> element;
                if(FAILED(buttons->GetElement(i,element.put()))||!element)continue;
                BOOL enabled=FALSE,offscreen=TRUE;
                element->get_CachedIsEnabled(&enabled);
                element->get_CachedIsOffscreen(&offscreen);
                if(!enabled||offscreen)continue;
                BSTR raw=nullptr;
                if(FAILED(element->get_CachedName(&raw))||!raw)continue;
                std::wstring label(raw,SysStringLen(raw));
                SysFreeString(raw);
                auto other=action==CallAction::Answer?CallAction::Decline:CallAction::Answer;
                hasOtherCallControl=hasOtherCallControl||callControlRank(label,other)>0;
                int rank=callControlRank(label,action);
                if(rank<=0||rank<=bestRank)continue;
                winrt::com_ptr<IUIAutomationInvokePattern> invoke;
                if(SUCCEEDED(element->GetCachedPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(invoke.put())))&&invoke){
                    best=std::move(invoke);
                    bestRank=rank;
                }
            }
            // On another surface of the same process, look for both ringing controls.
            if(best&&(action==CallAction::Camera||window==preferred||hasOtherCallControl)){
                if(preferred&&callWindowPid(preferred)!=pid)return false;
                return SUCCEEDED(best->Invoke());
            }
        }
        // A popup can publish its title before its controls are ready.
        if(GetTickCount64()<deadline)Sleep(120);
    }while(GetTickCount64()<deadline);
    return false;
}
}
