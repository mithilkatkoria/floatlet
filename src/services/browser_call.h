#pragma once
#include <windows.h>
#include <atomic>
#include <algorithm>
#include <mutex>
#include <string>
#include <thread>
#include <cwctype>
#include <utility>
#include "services/call_latch.h"
#include "services/call_surface.h"
#include "services/microphone.h"

namespace delight {
struct BrowserCallSnapshot { bool incoming=false; std::wstring caller; std::wstring app; HWND window=nullptr; CallProvider provider=CallProvider::Unknown; DWORD pid=0; };

// Incoming window titles give us a local signal without polling accessibility trees.
class BrowserCallMonitor {
    inline static std::atomic<BrowserCallMonitor*> activeMonitor=nullptr;
    HWND notify;
    MicrophoneMonitor* microphone;
    std::atomic_bool stopping=false, enabled=true;
    HANDLE wake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    HWINEVENTHOOK nameHook=nullptr,showHook=nullptr;
    std::thread worker;
    std::mutex mutex;
    BrowserCallSnapshot snapshot;
    std::atomic<ULONGLONG> lastWake=0;
    std::atomic<HWND> actedOn=nullptr;

    static bool potentialTitle(std::wstring_view title) {
        // The generic WhatsApp title rules also cover the explicit incoming
        // prefixes from other apps. Check the executable only for these titles.
        return ringingTitle(CallProvider::WhatsApp,title,false).incoming;
    }

    static void CALLBACK windowChanged(HWINEVENTHOOK,DWORD,HWND window,LONG object,LONG child,DWORD,DWORD) {
        if(!window||object!=OBJID_WINDOW||child!=CHILDID_SELF)return;
        if(auto monitor=activeMonitor.load();monitor&&monitor->enabled){
            auto now=GetTickCount64(),previous=monitor->lastWake.load();
            if(now-previous<150)return;
            wchar_t title[256]{};
            const auto length=GetWindowTextW(window,title,256);
            if(length&&potentialTitle({title,static_cast<size_t>(length)})&&
                monitor->lastWake.compare_exchange_strong(previous,now))SetEvent(monitor->wake);
        }
    }

    static BrowserCallSnapshot incomingWindow(bool whatsAppCapture) {
        BrowserCallSnapshot found;
        struct Search {BrowserCallSnapshot& found;bool whatsAppCapture;};
        Search search{found,whatsAppCapture};
        EnumWindows([](HWND window,LPARAM context)->BOOL {
            auto& search=*reinterpret_cast<Search*>(context);
            wchar_t title[256]{};
            const auto length=GetWindowTextW(window,title,256);
            std::wstring_view text(title,static_cast<size_t>(length));
            if(!length||!potentialTitle(text))return TRUE;
            DWORD pid=0;
            GetWindowThreadProcessId(window,&pid);
            HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
            if(!process)return TRUE;
            wchar_t image[1024]{};
            DWORD imageLength=static_cast<DWORD>(std::size(image));
            const bool read=QueryFullProcessImageNameW(process,0,image,&imageLength)!=FALSE;
            CloseHandle(process);
            if(!read)return TRUE;
            std::wstring_view executable(image,imageLength);
            if(auto separator=executable.find_last_of(L"\\/");separator!=executable.npos)executable.remove_prefix(separator+1);
            auto provider=callProvider(executable);
            if(provider==CallProvider::Unknown||(provider!=CallProvider::Discord&&!IsWindowVisible(window)))return TRUE;
            auto signal=ringingTitle(provider,text,search.whatsAppCapture);
            if(!signal.incoming)return TRUE;
            search.found={true,std::move(signal.caller),callAppName(provider),window,provider,pid};
            return FALSE;
        },reinterpret_cast<LPARAM>(&search));
        return found;
    }
    void run() {
        CallLatch latch;
        while(!stopping) {
            auto mic=microphone?microphone->get():MicrophoneSnapshot{};
            BrowserCallSnapshot next=enabled?incomingWindow(mic.active&&mic.app==L"WhatsApp"):BrowserCallSnapshot{};
            auto now=GetTickCount64();
            bool changed=false,ringing=false;
            { std::scoped_lock lock(mutex);
              bool active=!next.incoming&&mic.active&&mic.app==snapshot.app;
              const auto invoked=actedOn.load();
              if(invoked&&(!next.incoming||next.window!=invoked)){
                  actedOn=nullptr;
                  if(snapshot.window==invoked)latch=CallLatch{};
              }
              bool shown=latch.update(next.incoming,active,next.incoming||IsWindow(snapshot.window),enabled,now);
              if(!shown)next={};
              else if(!next.incoming)next=snapshot;
              changed=next.incoming!=snapshot.incoming||next.window!=snapshot.window||next.app!=snapshot.app||next.caller!=snapshot.caller||next.pid!=snapshot.pid;
              ringing=next.incoming;
              snapshot=std::move(next);
            }
            if(changed)PostMessageW(notify,WM_APP+15,0,0);
            WaitForSingleObject(wake,enabled?(ringing?400:1200):INFINITE);
        }
    }
public:
    explicit BrowserCallMonitor(HWND window,MicrophoneMonitor* mic,bool on):notify(window),microphone(mic),enabled(on){
        activeMonitor=this;
        nameHook=SetWinEventHook(EVENT_OBJECT_NAMECHANGE,EVENT_OBJECT_NAMECHANGE,nullptr,windowChanged,0,0,WINEVENT_OUTOFCONTEXT|WINEVENT_SKIPOWNPROCESS);
        showHook=SetWinEventHook(EVENT_OBJECT_SHOW,EVENT_OBJECT_SHOW,nullptr,windowChanged,0,0,WINEVENT_OUTOFCONTEXT|WINEVENT_SKIPOWNPROCESS);
        worker=std::thread([this]{run();});
    }
    ~BrowserCallMonitor(){activeMonitor=nullptr;if(nameHook)UnhookWinEvent(nameHook);if(showHook)UnhookWinEvent(showHook);stopping=true;SetEvent(wake);worker.join();CloseHandle(wake);}
    void actionSent(HWND window){actedOn=window;SetEvent(wake);}
    void enable(bool on){enabled=on;SetEvent(wake);}
    BrowserCallSnapshot get(){std::scoped_lock lock(mutex);return snapshot;}
};
}
