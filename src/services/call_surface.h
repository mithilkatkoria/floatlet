#pragma once
#include <cwctype>
#include <string>
#include <string_view>

namespace delight {
enum class CallProvider { Unknown, Discord, Teams, WhatsApp };

inline std::wstring lowerCallText(std::wstring_view value) {
    std::wstring lower(value);
    for(auto& ch:lower)ch=static_cast<wchar_t>(std::towlower(ch));
    return lower;
}

inline CallProvider callProvider(std::wstring_view executable) {
    auto name=lowerCallText(executable);
    if(name==L"discord.exe"||name==L"discordptb.exe"||name==L"discordcanary.exe")return CallProvider::Discord;
    if(name==L"ms-teams.exe"||name==L"msteams.exe"||name==L"teams.exe")return CallProvider::Teams;
    if(name==L"whatsapp.exe"||name==L"whatsapp.root.exe")return CallProvider::WhatsApp;
    return CallProvider::Unknown;
}

inline const wchar_t* callAppName(CallProvider provider) {
    switch(provider){
    case CallProvider::Discord:return L"Discord";
    case CallProvider::Teams:return L"Teams";
    case CallProvider::WhatsApp:return L"WhatsApp";
    default:return L"Call app";
    }
}

struct RingingTitle {bool incoming=false;std::wstring caller;};

inline RingingTitle ringingTitle(CallProvider provider,std::wstring_view title,bool whatsappCapture) {
    if(provider==CallProvider::Unknown)return {};
    auto lower=lowerCallText(title);
    for(std::wstring_view suffix:{L" - discord",L" - microsoft teams",L" - teams",L" - whatsapp"}){
        if(lower.ends_with(suffix)){title.remove_suffix(suffix.size());lower.resize(title.size());break;}
    }
    if(lower==L"incoming call"||lower==L"incoming voice call"||lower==L"incoming audio call"||lower==L"incoming video call")return {true,{}};
    for(std::wstring_view prefix:{L"incoming call from ",L"incoming voice call from ",L"incoming audio call from ",L"incoming video call from "}){
        if(lower.starts_with(prefix)&&lower.size()>prefix.size())return {true,std::wstring(title.substr(prefix.size(),100))};
    }
    if(provider==CallProvider::WhatsApp&&!whatsappCapture&&(lower==L"voice call"||lower==L"video call"))return {true,{}};
    return {};
}

enum class CallAction { Answer, Decline, Camera };

inline int callControlRank(std::wstring_view label,CallAction action) {
    auto name=lowerCallText(label);
    // Prefer direct audio controls and skip explicit video answers.
    switch(action){
    case CallAction::Answer:
        if(name==L"accept with audio"||name==L"answer with audio"||name==L"accept audio call"||name==L"answer audio call"||name==L"join voice call")return 2;
        return name==L"accept"||name==L"answer"||name==L"accept call"||name==L"answer call"?1:0;
    case CallAction::Decline:
        return name==L"decline"||name==L"reject"||name==L"decline call"||name==L"reject call"||name==L"decline incoming call"?1:0;
    case CallAction::Camera:
        return name==L"turn camera on"||name==L"turn camera off"||name==L"turn on camera"||name==L"turn off camera"||
               name==L"turn on video"||name==L"turn off video"?1:0;
    }
    return 0;
}
}
