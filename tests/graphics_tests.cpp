#include "ui/renderer.h"
#include <iostream>
int main(){OleInitialize(nullptr);int result=0;try{WNDCLASSW c{};c.hInstance=GetModuleHandleW(nullptr);c.lpszClassName=L"Delight.GraphicsTest";c.lpfnWndProc=DefWindowProcW;RegisterClassW(&c);HWND w=CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP,c.lpszClassName,L"Graphics test",WS_POPUP,0,0,448,72,nullptr,nullptr,c.hInstance,nullptr);{delight::Renderer r;r.initialize(w);r.canvas(448,72);r.roundShell(224,36,2);for(int i=0;i<32;++i)r.draw(224,36,192,{{L"Floatlet",18,8,14,false}},false,false,{{delight::Glyph::Timer,190,6,24,true,false,24,i/32.f}});r.draw(224,36,192,{},false,false,{{delight::Glyph::Spotify,12,6,23,true},{delight::Glyph::Wavebar,185,12,1.5f,true,false,12}});
    std::array<float,9> wave{};
    for(int step=0;step<=16;++step){wave.fill(step/16.f);r.updateWaveform(wave);}
    r.draw(224,36,192,{},false,false);
    }DestroyWindow(w);std::cout<<"Composition initialization and DirectWrite surface drawing passed\n";}catch(const winrt::hresult_error& e){std::wcerr<<L"Graphics error 0x"<<std::hex<<static_cast<unsigned>(e.code())<<L": "<<e.message().c_str()<<L'\n';result=1;}OleUninitialize();return result;}
