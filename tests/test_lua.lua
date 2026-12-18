local callback, released, encoders, logs = nil, 0, {}, {}
local function encoder(id, codec, opts, active)
    return {id=id,codec=codec,active=active,settings={ffmpeg_opts=opts or ""}}
end
obslua = {
 LOG_INFO=1, LOG_WARNING=2, OBS_FRONTEND_EVENT_STREAMING_STARTING=10,
 script_log=function(_, s) logs[#logs+1]=s end,
 obs_get_encoder_by_name=function(name) return encoders[name] end,
 obs_encoder_get_id=function(e) return e.id end,
 obs_encoder_get_codec=function(e) return e.codec end,
 obs_encoder_active=function(e) return e.active or false end,
 obs_encoder_get_settings=function(e) return e.settings end,
 obs_encoder_update=function(e, changes) for k,v in pairs(changes) do e.settings[k]=v end end,
 obs_encoder_release=function() released=released+1 end,
 obs_data_create=function() return {} end,
 obs_data_get_string=function(s,k) return s[k] or "" end,
 obs_data_set_string=function(s,k,v) s[k]=v end,
 obs_data_release=function() end,
 obs_data_get_bool=function(s,k) return s[k] or false end,
 obs_frontend_add_event_callback=function(cb) callback=cb end,
 obs_frontend_remove_event_callback=function(cb) assert(cb==callback);callback=nil end
}
dofile("scripts/OBS-VCN-Switch-v0.3.0-alpha.lua")
script_load({})
assert(callback)
local prefix="multitrack video video encoder "
local function opts(i) return encoders[prefix..i].settings.ffmpeg_opts end
encoders[prefix.."0"]=encoder("h264_texture_amf","h264","X=3 EncoderInstance=1 EnableEncoderSmartAccessVideo=false Y=\"foo bar\"")
encoders[prefix.."1"]=encoder("hevc_texture_amf","hevc","")
encoders[prefix.."2"]=encoder("av1_texture_amf","av1","a=1")
encoders[prefix.."3"]=encoder("obs_x264","h264","a=1")
encoders[prefix.."4"]=encoder("h264_texture_amf","h264","a=1",true)
encoders[prefix.."5"]=encoder("hevc_texture_amf","hevc","x=\"broken")
encoders["ordinary"]=encoder("h264_texture_amf","h264","a=1")
script_update({enabled=true,verbose=true,mode="auto",preset="auto"})
callback(99);assert(opts(1)=="")
callback(10)
assert(opts(0)=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=true")
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=true")
for i=2,4 do assert(opts(i)=="a=1") end
assert(opts(5)=="x=\"broken")
assert(encoders.ordinary.settings.ffmpeg_opts=="a=1")
assert(released==6)
assert(logs[#logs]:find("found=6 updated=2 skipped=3 failed=1",1,true))
script_update({enabled=true,mode="per_track",advanced=true,verbose=true,track0="vcn0",track1="vcn1"})
callback(10)
assert(opts(0)=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=false EncoderInstance=0")
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1")
callback(10)
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1")
script_update({enabled=true,mode="per_track",advanced=true,track0="keep",track1="auto",verbose=true})
callback(10)
assert(opts(0):find("EncoderInstance=0",1,true))
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=true")
script_update({enabled=false,mode="vcn0"})
callback(10)
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=true")
-- A previously saved manual choice must not leak into simple mode.
script_update({enabled=true,mode="vcn1",advanced=false,preset="auto"})
callback(10)
assert(opts(0)=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=true")
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=true")
-- Default preset fixes every supported multitrack encoder to VCN 1, even index >7.
encoders[prefix.."10"]=encoder("hevc_texture_amf","hevc","x=1")
script_update({enabled=true,advanced=false})
callback(10)
assert(opts(0)=="X=3 Y=\"foo bar\" EnableEncoderSmartAccessVideo=false EncoderInstance=1")
assert(opts(1)=="HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1")
assert(opts(10)=="x=1 HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1")
assert(opts(2)=="a=1" and encoders.ordinary.settings.ffmpeg_opts=="a=1")
script_unload()
assert(callback==nil)
print("PASS: Lua event, auto, force 0/1, per-track, keep, disabled, malformed options, existing options, idempotence, skips and unload")
