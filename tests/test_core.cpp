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
    std::cout<<"PASS: C++ codec selection, per-track, safe option rewrite, idempotence, malformed input, skip\n";
}
