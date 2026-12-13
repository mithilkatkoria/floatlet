#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace delight::search {
inline void playOpenCue() {
    static const auto soundData = [] {
        constexpr int rate=22050, count=rate*83/1000;
        std::array<std::uint8_t,44+count*2> wave{};
        auto put16=[&](int offset,std::uint16_t value){wave[offset]=std::uint8_t(value);wave[offset+1]=std::uint8_t(value>>8);};
        auto put32=[&](int offset,std::uint32_t value){for(int i=0;i<4;++i)wave[offset+i]=std::uint8_t(value>>(i*8));};
        for(int i=0;i<4;++i){wave[i]="RIFF"[i];wave[8+i]="WAVE"[i];wave[12+i]="fmt "[i];wave[36+i]="data"[i];}
        put32(4,std::uint32_t(wave.size()-8));put32(16,16);put16(20,1);put16(22,1);put32(24,rate);put32(28,rate*2);put16(32,2);put16(34,16);put32(40,count*2);
        constexpr double pi=std::numbers::pi;
        for(int i=0;i<count;++i){
            double t=double(i)/rate;
            double envelope=std::sin(pi*std::min(1.0,t/.008)/2)*std::exp(-55*t);
            double tail=std::clamp((.083-t)/.014,0.0,1.0);
            double body=.74*std::sin(2*pi*587.33*t)+.23*std::sin(2*pi*880*t)*std::exp(-30*t);
            double air=.06*std::sin(2*pi*1760*t)*std::exp(-110*t);
            auto sample=std::int16_t((body+air)*envelope*tail*2500);
            put16(44+i*2,std::uint16_t(sample));
        }
        return wave;
    }();
    PlaySoundA(reinterpret_cast<const char*>(soundData.data()),nullptr,SND_MEMORY|SND_ASYNC|SND_NOSTOP|SND_NODEFAULT);
}
}
