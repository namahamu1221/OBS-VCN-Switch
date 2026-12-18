// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <cctype>
#include <array>

namespace vcnswitch {
inline constexpr auto version = "0.4.1-beta";
inline constexpr std::string_view prefix = "multitrack video video encoder ";
inline bool japanese_locale(std::string_view locale) {
    return locale == "ja" || locale.starts_with("ja-") || locale.starts_with("ja_");
}
enum class Outcome { Disabled, NoTargets, AllUpdated, Partial, Skipped, Failed };
inline Outcome outcome(bool enabled,unsigned found,unsigned updated,unsigned skipped,unsigned failed) {
    if(!enabled)return Outcome::Disabled;
    if(!found)return Outcome::NoTargets;
    if(failed && !updated)return Outcome::Failed;
    if(updated && (failed || skipped || updated!=found))return Outcome::Partial;
    if(!updated)return Outcome::Skipped;
    return Outcome::AllUpdated;
}
inline bool amd_adapter(unsigned vendor,bool software) { return vendor==0x1002u && !software; }
enum class Mode { Auto, Vcn0, Vcn1, Keep, PerTrack };
// AMF reports encoder instances per codec, not a verified physical routing.
struct EncoderCaps {
    std::optional<unsigned> avc, hevc;
};
inline std::optional<unsigned> common_instances(const EncoderCaps &caps) {
    if (!caps.avc || !caps.hevc || !*caps.avc || !*caps.hevc) return {};
    return *caps.avc < *caps.hevc ? caps.avc : caps.hevc;
}
inline bool can_select_vcn1(bool complete, const std::vector<EncoderCaps> &adapters) {
    if (!complete || adapters.empty()) return false;
    for (const auto &caps : adapters) {
        auto n=common_instances(caps);
        if (!n || *n<2) return false;
    }
    return true;
}
inline bool mode_allowed(Mode mode, bool vcn1_available) {
    return mode != Mode::Vcn1 || vcn1_available;
}
inline constexpr int track_count = 8;
struct Config {
    bool enabled = true, advanced = false, verbose = true;
    Mode mode = Mode::Vcn1;
    Mode preset = Mode::Vcn1;
    std::array<Mode, track_count> tracks{};
    Mode for_track(unsigned i) const {
        if (!advanced) return preset == Mode::Vcn0 || preset == Mode::Auto ? preset : Mode::Vcn1;
        return mode == Mode::PerTrack ? (i < tracks.size() && tracks[i] != Mode::PerTrack ? tracks[i] : Mode::Auto) : mode;
    }
};
inline const char *mode_name(Mode mode) {
    switch (mode) {
        case Mode::Auto: return "auto"; case Mode::Vcn0: return "vcn0";
        case Mode::Vcn1: return "vcn1"; case Mode::Keep: return "keep";
        case Mode::PerTrack: return "per_track";
    }
    return "auto";
}
inline Mode mode_from_int(int v, bool allow_per_track=true) {
    return v >= 0 && v <= (allow_per_track ? 4 : 3) ? static_cast<Mode>(v) : Mode::Auto;
}
struct Keys { std::string smart, instance; };
inline std::optional<Keys> keys_for(std::string_view id, std::string_view codec) {
    if (id.find("amf") == std::string_view::npos) return {};
    if (codec=="h264" || codec=="avc") return Keys{"EnableEncoderSmartAccessVideo","EncoderInstance"};
    if (codec=="hevc" || codec=="h265") return Keys{"HevcEnableEncoderSmartAccessVideo","HevcEncoderInstance"};
    return {};
}
inline std::optional<unsigned> track_index(std::string_view name) {
    if (!name.starts_with(prefix)) return {};
    name.remove_prefix(prefix.size());
    if (name.empty() || name.size()>3) return {};
    unsigned n=0;
    for (char c:name) { if (c<'0'||c>'9') return {}; n=n*10+(c-'0'); }
    if (n>=64) return {};
    return n;
}
inline std::optional<std::vector<std::string>> tokenize(std::string_view s) {
    std::vector<std::string> ts; std::string buf;
    char quote=0; bool escaped=false;
    auto finish=[&]{if(!buf.empty()){ts.push_back(buf);buf.clear();}};
    for(char c:s){
        if(escaped){buf+=c;escaped=false;}
        else if(c=='\\'){buf+=c;escaped=true;}
        else if(quote){buf+=c;if(c==quote)quote=0;}
        else if(c=='"'||c=='\''){buf+=c;quote=c;}
        else if(std::isspace(static_cast<unsigned char>(c)))finish();
        else buf+=c;
    }
    if(quote||escaped)return {};
    finish(); return ts;
}
struct Rewrite { std::string options, detail; };
inline std::optional<Rewrite> rewrite(std::string_view old,const Keys &keys,Mode mode){
    if(mode==Mode::Keep)return Rewrite{std::string(old),"unchanged"};
    auto ts=tokenize(old); if(!ts||mode==Mode::PerTrack)return {};
    std::string result;
    auto add=[&](std::string_view t){if(!result.empty())result+=' ';result+=t;};
    for(auto &t:*ts){
        auto pos=t.find('='); auto key=t.substr(0,pos);
        if(pos!=std::string::npos && (key==keys.smart||key==keys.instance))continue;
        add(t);
    }
    std::string detail;
    if(mode==Mode::Auto)detail=keys.smart+"=true";
    else detail=keys.smart+"=false "+keys.instance+"="+(mode==Mode::Vcn1?"1":"0");
    add(detail);
    return Rewrite{result,detail};
}
}
