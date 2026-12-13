#pragma once
#include <windows.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.System.h>
#include <string>
#include <vector>
#include <map>
#include <array>
#include "services/artwork.h"
namespace delight {
struct Line { std::wstring text; float x,y,size; bool secondary=false; float width=0; bool centered=false; bool glow=false; bool mono=false; int tone=0; };
enum class Glyph { Music, Play, Pause, Previous, Next, Folder, Pin, Plus, More, Disc, Chip, Spotify, Rule, Card, Slider, Close, Speaker, Sun, AirPods, Logo, Gear, Timer, TimerAlert, TimerRuler, StopwatchDial, Toggle, Microphone, Wavebar, RoundButton, AlarmBell, Camera, CalendarIcon, Headphones, AppleMusic, Discord, WhatsApp, CallAnswer, CallDecline, TimerRing, DurationField, TimeAction, CallHalo, VideoCamera, Teams, EdgeTab, ClockHalo, ClockSelection };
struct Mark { Glyph glyph; float x,y,size; bool active=false; bool disabled=false; float height=28,value=0; };
class Renderer {
    winrt::Windows::System::DispatcherQueueController queue{nullptr};
    winrt::Windows::UI::Composition::Compositor compositor{nullptr};
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{nullptr};
    winrt::Windows::UI::Composition::ContainerVisual root{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual content{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual background{nullptr};
    winrt::Windows::UI::Composition::CompositionGraphicsDevice graphics{nullptr};
    winrt::com_ptr<ID2D1Device> device;
    winrt::com_ptr<IDWriteFactory> write;
    winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry shell{nullptr};
    winrt::Windows::UI::Composition::ShapeVisual waveform{nullptr};
    std::array<winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry,9> bars{nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};
    std::array<float,9> barHeights{};
    float waveformScale=1.f;
    COLORREF backgroundColor=0xffffffff;
    float canvasW=0,canvasH=0,paintedW=0,surfaceW=0,surfaceH=0;
    winrt::Windows::UI::Composition::CompositionDrawingSurface surface{nullptr};
    std::shared_ptr<const Artwork> cachedArtworkSource;
    winrt::com_ptr<ID2D1Bitmap> cachedArtwork;
    std::map<float,winrt::com_ptr<IDWriteTextFormat>> formats;
public:
    void initialize(HWND hwnd);
    void canvas(float w,float h);
    void roundShell(float width,float height,float scale,bool rightAligned=false);
    void updateWaveform(const std::array<float,9>& levels);
    void draw(float w,float h,float dpi,const std::vector<Line>& lines,bool animate,bool highContrast,const std::vector<Mark>& marks={},std::shared_ptr<const Artwork> artwork={},bool editorTheme=false);
};
}
