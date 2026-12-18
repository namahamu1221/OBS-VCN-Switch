local function add(props,name,label)
    local p={visible=true,name=name,label=label}
    props[name]=p
    return p
end
obslua={
    LOG_INFO=1,LOG_WARNING=2,OBS_COMBO_TYPE_LIST=1,OBS_COMBO_FORMAT_STRING=2,
    obs_properties_create=function()return {} end,
    obs_properties_add_bool=add,
    obs_properties_add_list=add,
    obs_properties_add_button=add,
    obs_property_list_add_string=function()end,
    obs_properties_get=function(props,name)return props[name] end,
    obs_property_set_visible=function(p,show)p.visible=show end,
    obs_property_set_modified_callback=function(p,fn)p.callback=fn end,
    obs_data_get_bool=function(s,k)return s[k] or false end,
    obs_data_get_string=function(s,k)return s[k] or "" end
}
dofile("scripts/OBS-VCN-Switch-v0.3.0-alpha.lua")
local props=script_properties()
local function assert_tracks(visible)
    for i=0,7 do assert(props["track"..i].visible==visible) end
end
assert(props.enabled.visible and props.preset.visible and props.advanced.visible and props.report.visible)
assert(not props.mode.visible and not props.verbose.visible);assert_tracks(false)
local function modify(name,settings)
    assert(props[name].callback(props,props[name],settings)==true)
end
modify("advanced",{enabled=true,advanced=true,mode="auto"})
assert(props.mode.visible and props.verbose.visible and not props.preset.visible);assert_tracks(false)
modify("mode",{enabled=true,advanced=true,mode="per_track"})
assert_tracks(true)
modify("mode",{enabled=true,advanced=true,mode="vcn1"})
assert_tracks(false)
modify("advanced",{enabled=true,advanced=false,mode="per_track"})
assert(not props.mode.visible and props.preset.visible);assert_tracks(false)
modify("enabled",{enabled=false,advanced=true,mode="per_track"})
assert(not props.advanced.visible and not props.mode.visible and not props.preset.visible);assert_tracks(false)
print("PASS: simple, advanced, per-track, fixed mode, collapse, disabled property visibility")
