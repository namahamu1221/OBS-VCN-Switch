#include "../src/optimizer.hpp"
#include <cassert>
#include <iostream>
using namespace vcnswitch;
int main() {
    auto h=keys_for("h264_texture_amf","h264"); auto e=keys_for("hevc_texture_amf","hevc");
    assert(h && e && !keys_for("av1_texture_amf","av1") && !keys_for("obs_x264","h264"));
    assert(track_index("multitrack video video encoder 0")==0);
    assert(track_index("multitrack video video encoder 7")==7);
    assert(!track_index("normal stream") && !track_index("multitrack video video encoder x"));
    auto a=rewrite("X=3 EncoderInstance=1 EnableEncoderSmartAccessVideo=false Y=\"foo bar\"",*h,Mode::Auto);
    assert(a && a->options=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=true");
    auto b=rewrite(a->options,*h,Mode::Vcn1);
    assert(b && b->options=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=false EncoderInstance=1");
    assert(rewrite(b->options,*h,Mode::Vcn1)->options==b->options);
    assert(rewrite("",*e,Mode::Vcn0)->options=="HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=0");
    assert(rewrite("x=1",*e,Mode::Keep)->options=="x=1");
    assert(!rewrite("x=\"broken",*e,Mode::Auto));
    assert(rewrite("x=\"HevcEncoderInstance=0 keep\"",*e,Mode::Auto)->options=="x=\"HevcEncoderInstance=0 keep\" HevcEnableEncoderSmartAccessVideo=true");
    Config c;c.mode=Mode::PerTrack;assert(c.for_track(1)==Mode::Vcn1);assert(c.for_track(42)==Mode::Vcn1);c.preset=Mode::Vcn0;assert(c.for_track(42)==Mode::Vcn0);c.preset=Mode::Auto;assert(c.for_track(1)==Mode::Auto);c.advanced=true;c.tracks[1]=Mode::Vcn1;c.tracks[2]=Mode::Keep;
    assert(c.for_track(1)==Mode::Vcn1 && c.for_track(2)==Mode::Keep && c.for_track(12)==Mode::Auto);
    assert(mode_from_int(-2)==Mode::Auto && mode_from_int(4,false)==Mode::Auto);
    assert(japanese_locale("ja-JP") && japanese_locale("ja") && japanese_locale("ja_JP"));
    assert(!japanese_locale("en-US") && !japanese_locale("javanese"));
    assert(amd_adapter(0x1002,false) && !amd_adapter(0x1002,true) && !amd_adapter(0x10de,false));
    assert(common_instances({2,2})==2);
    assert(common_instances({2,1})==1);
    assert(!common_instances({2,{}}));
    assert(!common_instances({0,2}));
    assert(can_select_vcn1(true,{{2,2}}));
    assert(!can_select_vcn1(true,{{1,1}}));
    assert(!can_select_vcn1(true,{{2,1}}));
    assert(!can_select_vcn1(true,{{2,{}}}));
    assert(!can_select_vcn1(true,{{2,2},{1,1}}));
    assert(can_select_vcn1(true,{{2,2},{2,3}}));
    assert(!can_select_vcn1(false,{{2,2}}));
    assert(!can_select_vcn1(true,{}));
    assert(!mode_allowed(Mode::Vcn1,false));
    assert(mode_allowed(Mode::Vcn1,true));
    assert(mode_allowed(Mode::Vcn0,false));
    assert(mode_allowed(Mode::Auto,false));
    assert(outcome(false,0,0,0,0)==Outcome::Disabled);
    assert(outcome(true,0,0,0,0)==Outcome::NoTargets);
    assert(outcome(true,5,5,0,0)==Outcome::AllUpdated);
    assert(outcome(true,5,4,0,1)==Outcome::Partial);
    assert(outcome(true,5,4,1,0)==Outcome::Partial);
    assert(outcome(true,5,0,5,0)==Outcome::Skipped);
    assert(outcome(true,5,0,4,1)==Outcome::Failed);
    std::cout<<"PASS: C++ codec selection, per-track, safe option rewrite, idempotence, malformed input, skip, VCN capability gating\n";
}
