#pragma once
#include <string>
#include <cwctype>
#include <algorithm>
namespace delight {
inline std::wstring mediaLower(std::wstring text){std::transform(text.begin(),text.end(),text.begin(),[](wchar_t c){return wchar_t(towlower(c));});return text;}
inline bool spotifyName(const std::wstring& text){
    auto name=mediaLower(text);
    return name==L"spotify"||name.ends_with(L"spotify.exe")||name.starts_with(L"spotifyab.")||
        name.starts_with(L"spotifymusic")||name.starts_with(L"spotify.music")||name.starts_with(L"spotify:");
}
inline bool spotifyBrowserTitle(const std::wstring& title,const std::wstring& track){
    if(track.empty())return false;
    auto lower=mediaLower(title);
    auto song=mediaLower(track);
    return lower.find(L"spotify")!=lower.npos&&lower.find(song)!=lower.npos;
}
inline bool appleMusicName(const std::wstring& text){auto name=mediaLower(text);return name.find(L"apple music")!=name.npos||name.find(L"applemusic")!=name.npos;}
inline std::wstring mediaBrowser(const std::wstring& source){auto name=mediaLower(source);for(auto browser:{L"chrome",L"msedge",L"firefox",L"brave",L"opera"})if(name.find(browser)!=name.npos)return browser;return {};}
}
