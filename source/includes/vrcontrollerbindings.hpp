#pragma once
#include <string_view>
#include <cmath>

namespace VRControllerBindings {
enum class Profile {Vive,Touch,Index,Motion,Frame};
inline const char* FileName(Profile profile) {
    switch(profile) {
    case Profile::Touch:return "touch.ini";
    case Profile::Index:return "index.ini";
    case Profile::Motion:return "motion.ini";
    case Profile::Frame:return "frame.ini";
    default:return "vive.ini";
    }
}
inline unsigned Hand(Profile profile,std::string_view name,unsigned original) {
    if(profile==Profile::Touch && (name=="next_weapon" || name=="previous_weapon"))return 0;
    if(profile==Profile::Frame) {
        if(name=="next_weapon" || name=="previous_weapon" || name=="open_phone" ||
            name=="context_interact" || name=="set_waypoint" || name=="horn" ||
            name.starts_with("navigate_") || name=="phone_up" || name=="phone_down" ||
            name=="phone_left" || name=="phone_right")return 0;
        if(name=="pause" || name=="handbrake")return 1;
    }
    return original;
}
// A bound click retains click-to-navigate semantics. Without one, the axis
// navigates directly; never synthesize a centre click that could confirm.
inline bool NavigationClick(bool pressed,bool active,float x,float y) {
    return pressed || (!active && std::hypot(x,y)>=.5f);
}
inline constexpr char FrameExtension[]="XR_VALVE_frame_controller_interaction";
inline constexpr char FramePath[]="/interaction_profiles/valve/frame_controller_valve";
inline const char* Path(Profile profile) {
    switch(profile) {
    case Profile::Touch:return "/interaction_profiles/oculus/touch_controller";
    case Profile::Index:return "/interaction_profiles/valve/index_controller";
    case Profile::Motion:return "/interaction_profiles/microsoft/motion_controller";
    case Profile::Frame:return FramePath;
    default:return "/interaction_profiles/htc/vive_controller";
    }
}
inline std::string_view Component(Profile profile,std::string_view name,unsigned hand,
    std::string_view original,std::string_view group) {
    if(profile==Profile::Frame) {
        if(name=="turn_enable" || name=="move_enable" || name=="steer_enable" ||
            name=="cycle_weapon" || name=="weapon_direction" || name=="brake_with_weapon" ||
            name=="navigate_direction" || name=="navigate_click" || name=="phone_direction" || name=="phone_click")return {};
        if(name=="next_weapon" || name=="navigate_right" || name=="phone_right")return "/input/dpad_right/click";
        if(name=="previous_weapon" || name=="navigate_left" || name=="phone_left")return "/input/dpad_left/click";
        if(name=="open_phone" || name=="navigate_up" || name=="phone_up")return "/input/dpad_up/click";
        if(name=="context_interact" || name=="navigate_down" || name=="phone_down")return "/input/dpad_down/click";
        if(name=="confirm" || name=="phone_accept")return "/input/a/click";
        if(name=="jump" || name=="radio_previous")return "/input/x/click";
        if(name=="interact" || name=="exit_vehicle")return "/input/y/click";
        if(name=="back" || name=="interaction_back" || name=="phone_back" || name=="radio_next")return "/input/b/click";
        if(name=="handbrake" || name=="fire_left_weapon")return "/input/bumper/click";
        if(name=="set_waypoint")return "/input/view/click";
        if(name=="horn" || name=="sprint")return "/input/thumbstick/click";
        if(original=="/input/trackpad/touch")return "/input/thumbstick/touch";
        if(original=="/input/trackpad")return "/input/thumbstick";
        return original;
    }
    if(profile==Profile::Vive)return original;
    if(profile==Profile::Motion)return original=="/input/trigger/click" ? "/input/trigger/value":original;
    if(profile==Profile::Index) {
        if(original=="/input/trackpad")return "/input/thumbstick";
        if(original=="/input/trackpad/touch")return "/input/thumbstick/touch";
        if(original=="/input/trackpad/click")return "/input/thumbstick/click";
    }
    if(profile==Profile::Touch) {
        if(name=="cycle_weapon" || name=="weapon_direction" || name=="phone_click" || name=="navigate_click")return {};
        if(name=="previous_weapon")return group=="driving" ? std::string_view{}:"/input/x/click";
        if(name=="next_weapon")return group=="driving" ? "/input/x/click":"/input/y/click";
        if(name=="horn")return "/input/thumbstick/click";
        if(name=="move_enable" || name=="steer_enable" || name=="turn_enable")return {}; // Stick deflection works without touch sensing.
        if(name=="confirm" || name=="phone_accept")return "/input/a/click";
        if(name=="jump" || name=="handbrake")return "/input/a/click";
        if(name=="context_interact" && group=="driving")return "/input/y/click";
        if(original=="/input/trackpad")return "/input/thumbstick";
        if(original=="/input/trackpad/touch")return "/input/thumbstick/touch";
        if(original=="/input/trackpad/click")return "/input/thumbstick/click";
        if(original=="/input/trigger/click")return "/input/trigger/value";
    }
    if(original=="/input/squeeze/click")return "/input/squeeze/value";
    if(original=="/input/menu/click") {
        if(profile==Profile::Touch && !hand)return original;
        return "/input/b/click";
    }
    return original;
}
}
