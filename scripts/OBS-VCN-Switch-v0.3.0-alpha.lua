-- SPDX-License-Identifier: GPL-2.0-or-later
-- OBS VCN Switch v0.3.0-alpha
local obs = obslua
local VERSION = "0.3.0-alpha"
local TAG = "[VCN Switch " .. VERSION .. "] "
local PREFIX = "multitrack video video encoder "
local MAX_ENCODERS, CUSTOM_TRACKS = 64, 8
local enabled, advanced, mode, verbose = true, false, "vcn1", true
local preset = "vcn1"
local tracks = {}
local registered = false
local last_report = "まだ配信開始テストが実行されていません。"
local last_lines = {}
local valid_modes = {auto=true, vcn0=true, vcn1=true, keep=true, per_track=true}

local function log(level, msg)
    obs.script_log(level, TAG .. msg)
end
local function note(level, msg)
    last_lines[#last_lines+1] = msg
    if verbose or level == obs.LOG_WARNING then log(level, msg) end
end
local function keys_for(id, codec)
    if not id or not id:lower():find("amf",1,true) then return nil end
    codec = (codec or ""):lower()
    if codec == "h264" or codec == "avc" then
        return "EnableEncoderSmartAccessVideo", "EncoderInstance"
    elseif codec == "hevc" or codec == "h265" then
        return "HevcEnableEncoderSmartAccessVideo", "HevcEncoderInstance"
    end
    return nil -- AV1 is deliberately excluded in this RX 7900 XTX-focused alpha.
end

-- Split at unquoted whitespace; preserve each unrelated token verbatim, including quotes.
local function tokens(s)
    local result, buf, quote, escaped = {}, {}, nil, false
    local function finish()
        if #buf > 0 then result[#result+1] = table.concat(buf); buf = {} end
    end
    for i=1,#s do
        local c=s:sub(i,i)
        if escaped then buf[#buf+1]=c; escaped=false
        elseif c=="\\" then buf[#buf+1]=c; escaped=true
        elseif quote then buf[#buf+1]=c; if c==quote then quote=nil end
        elseif c=='"' or c=="'" then buf[#buf+1]=c; quote=c
        elseif c:match("%s") then finish()
        else buf[#buf+1]=c end
    end
    finish()
    return result, not quote and not escaped
end

local function rewrite_options(old, smart, instance, choice)
    if choice=="keep" then return old, "unchanged" end
    local ts, valid = tokens(old or "")
    if not valid then return nil, "malformed existing options (unclosed quote or escape)" end
    local result = {}
    for _,t in ipairs(ts) do
        local key = t:match("^([^=]+)=")
        if key ~= smart and key ~= instance then result[#result+1]=t end
    end
    if choice=="vcn0" or choice=="vcn1" then
        result[#result+1]=smart.."=false"
        result[#result+1]=instance.."="..(choice=="vcn1" and "1" or "0")
    elseif choice=="auto" then
        result[#result+1]=smart.."=true"
    else return nil, "invalid mode" end
    return table.concat(result," "), choice=="auto" and (smart.."=true") or (smart.."=false "..instance.."="..(choice=="vcn1" and "1" or "0"))
end

local function choice_for(index)
    if not advanced then return preset end
    if mode ~= "per_track" then return mode end
    return tracks[index] or "auto"
end

local function configure_encoder(encoder,name,index)
    local id=obs.obs_encoder_get_id(encoder) or ""
    local codec=obs.obs_encoder_get_codec(encoder) or ""
    local smart,instance=keys_for(id,codec)
    local choice=choice_for(index)
    local identity=name.." (id="..id..", codec="..codec..", mode="..choice..")"
    if not smart or choice=="keep" or obs.obs_encoder_active(encoder) then
        note(obs.LOG_INFO,"Skipped: "..identity)
        return "skipped"
    end
    local settings=obs.obs_encoder_get_settings(encoder)
    if not settings then note(obs.LOG_WARNING,"No settings: "..identity); return "failed" end
    local original=obs.obs_data_get_string(settings,"ffmpeg_opts") or ""
    obs.obs_data_release(settings)
    local desired,detail=rewrite_options(original,smart,instance,choice)
    if not desired then note(obs.LOG_WARNING,"Skipped unsafe edit: "..identity.." "..detail); return "failed" end
    local changes=obs.obs_data_create()
    if not changes then note(obs.LOG_WARNING,"Could not allocate settings: "..identity); return "failed" end
    obs.obs_data_set_string(changes,"ffmpeg_opts",desired)
    obs.obs_encoder_update(encoder,changes)
    obs.obs_data_release(changes)
    local after=obs.obs_encoder_get_settings(encoder)
    local confirmed=after and obs.obs_data_get_string(after,"ffmpeg_opts")==desired
    if after then obs.obs_data_release(after) end
    if confirmed then note(obs.LOG_INFO,"Setting saved: "..identity.." "..detail); return "updated" end
    note(obs.LOG_WARNING,"Readback failed: "..identity)
    return "failed"
end
local function on_event(event)
    if event~=obs.OBS_FRONTEND_EVENT_STREAMING_STARTING then return end
    last_lines={}
    if not enabled then
        last_report="VCN Switch disabled; no changes."
        log(obs.LOG_INFO,last_report)
        return
    end
    local found,updated,skipped,failed=0,0,0,0
    for i=0,MAX_ENCODERS-1 do
        local name=PREFIX..i
        local encoder=obs.obs_get_encoder_by_name(name)
        if encoder then
            found=found+1
            local ok,status=pcall(configure_encoder,encoder,name,i)
            obs.obs_encoder_release(encoder)
            if not ok then failed=failed+1; note(obs.LOG_WARNING,"Update error: "..name..": "..tostring(status))
            elseif status=="updated" then updated=updated+1
            elseif status=="skipped" then skipped=skipped+1
            else failed=failed+1 end
        end
    end
    local summary=string.format("found=%d updated=%d skipped=%d failed=%d; VCN routing not verified",found,updated,skipped,failed)
    if found==0 then note(obs.LOG_WARNING,"No multitrack encoders found. Normal stream or unsupported OBS event timing.") end
    log(obs.LOG_INFO,summary)
    last_report=os.date("%Y-%m-%d %H:%M:%S").."\n"..summary.."\n"..table.concat(last_lines,"\n")
end

local function add_mode(props,name,label,all)
    local p=obs.obs_properties_add_list(props,name,label,obs.OBS_COMBO_TYPE_LIST,obs.OBS_COMBO_FORMAT_STRING)
    obs.obs_property_list_add_string(p,"SmartAccess Video（自動分散）","auto")
    obs.obs_property_list_add_string(p,"VCN 0 を指定（実験的）","vcn0")
    obs.obs_property_list_add_string(p,"VCN 1 を指定（実験的）","vcn1")
    obs.obs_property_list_add_string(p,"変更しない","keep")
    if all then obs.obs_property_list_add_string(p,"エンコーダーごとに指定","per_track") end
    return p
end
function script_description()
    return "OBS VCN Switch v"..VERSION.."\nAMD H.264 / HEVC 専用。Enhanced Broadcasting の生成済みエンコーダーへ配信開始直前に設定を適用します。\n通常は全H.264/HEVC配信エンコーダーをVCN 1に指定。自動分散に切替可能。設定は次回配信開始時に反映。"
end
function script_defaults(settings)
    obs.obs_data_set_default_bool(settings,"enabled",true)
    obs.obs_data_set_default_bool(settings,"verbose",true)
    obs.obs_data_set_default_bool(settings,"advanced",false)
    obs.obs_data_set_default_string(settings,"preset","vcn1")
    obs.obs_data_set_default_string(settings,"mode","vcn1")
    for i=0,CUSTOM_TRACKS-1 do obs.obs_data_set_default_string(settings,"track"..i,"auto") end
end
local function refresh_visibility(props, is_enabled, show_advanced, selected_mode)
    local show = is_enabled and show_advanced
    local function visible(name, state)
        local p=obs.obs_properties_get(props,name)
        if p then obs.obs_property_set_visible(p,state) end
    end
    visible("advanced",is_enabled)
    visible("preset",is_enabled and not show_advanced)
    visible("mode",show)
    visible("verbose",show)
    for i=0,CUSTOM_TRACKS-1 do visible("track"..i,show and selected_mode=="per_track") end
end

local function on_property_changed(props, property, settings)
    refresh_visibility(props,obs.obs_data_get_bool(settings,"enabled"),
        obs.obs_data_get_bool(settings,"advanced"),obs.obs_data_get_string(settings,"mode"))
    return true
end

function script_properties()
    local props=obs.obs_properties_create()
    local enabled_prop=obs.obs_properties_add_bool(props,"enabled","VCN Switch を有効にする")
    local preset_prop=obs.obs_properties_add_list(props,"preset","配信エンコーダー",obs.OBS_COMBO_TYPE_LIST,obs.OBS_COMBO_FORMAT_STRING)
    obs.obs_property_list_add_string(preset_prop,"すべてVCN 1に指定（実験的）","vcn1")
    obs.obs_property_list_add_string(preset_prop,"SmartAccess Video（自動分散）","auto")
    local advanced_prop=obs.obs_properties_add_bool(props,"advanced","詳細設定を使う")
    local mode_prop=add_mode(props,"mode","割り当て方式",true)
    for i=0,CUSTOM_TRACKS-1 do add_mode(props,"track"..i,"エンコーダー "..i,false) end
    obs.obs_properties_add_bool(props,"verbose","エンコーダーごとの詳細ログ")
    obs.obs_properties_add_button(props,"report","診断結果をログに表示",function()
        log(obs.LOG_INFO,last_report)
        return false
    end)
    -- The modified callback is the OBS-supported way to refresh property visibility.
    obs.obs_property_set_modified_callback(enabled_prop,on_property_changed)
    obs.obs_property_set_modified_callback(advanced_prop,on_property_changed)
    obs.obs_property_set_modified_callback(mode_prop,on_property_changed)
    refresh_visibility(props,enabled,advanced,mode)
    return props
end
function script_update(settings)
    enabled=obs.obs_data_get_bool(settings,"enabled")
    advanced=obs.obs_data_get_bool(settings,"advanced")
    verbose=obs.obs_data_get_bool(settings,"verbose")
    local next_preset=obs.obs_data_get_string(settings,"preset")
    preset=next_preset=="auto" and "auto" or "vcn1"
    local next_mode=obs.obs_data_get_string(settings,"mode")
    mode=valid_modes[next_mode] and next_mode or "vcn1"
    for i=0,CUSTOM_TRACKS-1 do
        local value=obs.obs_data_get_string(settings,"track"..i)
        tracks[i]=(valid_modes[value] and value~="per_track") and value or "auto"
    end
end
function script_load(settings)
    if registered then return end
    for _,name in ipairs({"obs_get_encoder_by_name","obs_encoder_get_id","obs_encoder_get_codec","obs_encoder_active","obs_encoder_get_settings","obs_encoder_update","obs_encoder_release","obs_data_create","obs_data_get_string","obs_data_set_string","obs_data_release","obs_frontend_add_event_callback","obs_frontend_remove_event_callback"}) do
        if type(obs[name])~="function" then log(obs.LOG_WARNING,"Missing OBS Lua API: "..name.."; not installed"); return end
    end
    obs.obs_frontend_add_event_callback(on_event)
    registered=true
    log(obs.LOG_INFO,"Loaded; waiting for STREAMING_STARTING.")
end
function script_unload()
    if registered then obs.obs_frontend_remove_event_callback(on_event); registered=false end
end
