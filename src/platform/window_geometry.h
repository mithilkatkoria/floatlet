#pragma once
#include <windows.h>
#include <shellscalingapi.h>
#include <chrono>
#include "ui/model.h"
#include "ui/spring.h"
namespace delight {
// Animate the visible centre and rounded input region together.
// The canvas envelope stays stable until the transition settles.
struct WindowGeometry {
    HWND hwnd=nullptr;HMONITOR monitor=nullptr;
    Rect bounds{};Size target{};float dpi=96;
    Spring width,height,left,top;bool applying=false,animating=false,initialized=false,sideReveal=false;
    int alignment=1;
    int regionX=-1,regionWidth=0,regionHeight=0,regionRadius=0;
    static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
    void mask(){
        int w=std::max(1,int(std::lround(width.position*dpi/96))),h=std::max(1,int(std::lround(height.position*dpi/96)));
        w=std::min(w,bounds.w);h=std::min(h,bounds.h);
        int x=sideReveal?bounds.w-w:(bounds.w-w)/2;
        int r=std::min(h/2,int(std::lround(24*dpi/96)));
        if(x==regionX&&w==regionWidth&&h==regionHeight&&r==regionRadius)return;
        auto region=CreateRoundRectRgn(x,0,x+w+1,h+1,2*r,2*r);
        if(!region)return;
        if(!SetWindowRgn(hwnd,region,TRUE)){DeleteObject(region);return;}
        regionX=x;regionWidth=w;regionHeight=h;regionRadius=r;
    }
    void position(Rect r){
        UINT flags=SWP_NOACTIVATE|SWP_NOZORDER;
        if(initialized){
            if(r.w==bounds.w&&r.h==bounds.h)flags|=SWP_NOSIZE;
            if(r.x==bounds.x&&r.y==bounds.y)flags|=SWP_NOMOVE;
            if((flags&SWP_NOSIZE)&&(flags&SWP_NOMOVE))return;
        }
        applying=true;bounds=r;
        SetWindowPos(hwnd,nullptr,r.x,r.y,r.w,r.h,flags);
        applying=false;
    }
    void configure(HMONITOR destination,Size requested,int align,bool motion){
        double time=now();width.sample(time);height.sample(time);left.sample(time);top.sample(time);
        MONITORINFO info{sizeof(info)};
        if(!GetMonitorInfoW(destination,&info)){destination=MonitorFromWindow(hwnd,MONITOR_DEFAULTTOPRIMARY);GetMonitorInfoW(destination,&info);}
        UINT dx=96,dy=96;GetDpiForMonitor(destination,MDT_EFFECTIVE_DPI,&dx,&dy);
        bool changedDisplay=!initialized||destination!=monitor||dpi!=float(dx);
        monitor=destination;dpi=float(dx);alignment=align;
        Rect work{info.rcWork.left,info.rcWork.top,info.rcWork.right-info.rcWork.left,info.rcWork.bottom-info.rcWork.top};
        auto endpoint=place(work,requested,dpi/96,align);
        target={endpoint.w*96.f/dpi,endpoint.h*96.f/dpi};
        if(changedDisplay||!motion){
            sideReveal=changedDisplay&&initialized&&motion&&align==3;
            width.snap(sideReveal?target.w*.62:target.w,time);
            if(sideReveal)width.retarget(target.w,time);
            height.snap(target.h,time);
            animating=sideReveal;
            left.snap(endpoint.x+endpoint.w/2.0,time);
            top.snap(endpoint.y,time);
            position(endpoint);
        }
        else {
            sideReveal=sideReveal&&align==3;
            left.retarget(endpoint.x+endpoint.w/2.0,time);top.retarget(endpoint.y,time);width.retarget(target.w,time);height.retarget(target.h,time);
            animating=!width.settled()||!height.settled()||!left.settled()||!top.settled();
            if(animating){
                Size envelope{std::max({target.w,float(width.position),bounds.w*96.f/dpi}),std::max({target.h,float(height.position),bounds.h*96.f/dpi})};
                auto frame=place(work,envelope,dpi/96,align);frame.x=int(std::lround(left.position-frame.w/2.0));frame.y=int(top.position);position(frame);
            }else position(endpoint);
        }
        initialized=true;mask();
    }
    bool tick(){
        if(!animating)return false;
        double time=now();width.sample(time);height.sample(time);left.sample(time);top.sample(time);auto frame=bounds;frame.x=int(std::lround(left.position-frame.w/2.0));frame.y=int(std::lround(top.position));if(frame.x!=bounds.x||frame.y!=bounds.y)position(frame);mask();
        if(width.settled()&&height.settled()&&left.settled()&&top.settled()){
            width.snap(target.w,time);height.snap(target.h,time);animating=false;sideReveal=false;
            MONITORINFO info{sizeof(info)};if(GetMonitorInfoW(monitor,&info))position(place({info.rcWork.left,info.rcWork.top,info.rcWork.right-info.rcWork.left,info.rcWork.bottom-info.rcWork.top},target,dpi/96,alignment));
            mask();
        }
        return animating;
    }
};
}
