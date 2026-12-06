local prp_streaming = user_prop_add_boolean("Streaming", true, "Enable video streaming with X-Plane 12 and MSFS 2024")
local prp_unit      = user_prop_add_integer("Unit", 1, 2, 1, "Is this unit one or two")
local g_unit  = tostring(user_prop_get(prp_unit))
local g_xpl_version = nil
local g_com_vol = 0
local g_nav_vol = 0

-- Persistence
local prs_angle_left  = persist_add("angle_left", 0)
local prs_angle_right = persist_add("angle_right", 0)

local cnv_streaming_background = canvas_add(0, 0, 640, 480)

local canvas_width  = 640
local canvas_height = 480
local canv_message = canvas_add(0, 0, canvas_width, canvas_height)
-- Message for Raspberry Pi and tablet
if instrument_prop("PLATFORM") == "RASPBERRY_PI" or instrument_prop("PLATFORM") == "ANDROID" or instrument_prop("PLATFORM") == "IPAD" then
    canvas_draw(canv_message, function()
        _rect(0,0,canvas_width,canvas_height)
        _fill("red")
        _txt("STREAMING ONLY AVAILABLE IN X-PLANE 12", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) - 60 * 2)
        _txt("POP OUTS WORK ON THE DESKTOP ONLY", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) - 60 * 1)
        _txt("BUTTONS AND DIALS STILL WORK", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) + 60 * 1)
        _txt("CLICK HERE TO HIDE THIS MESSAGE", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) + 60 * 2)
    end)
end

-- Message for desktop
local pers_msg_read = persist_add("msg_read", false)
if (instrument_prop("PLATFORM") == "WINDOWS" or instrument_prop("PLATFORM") == "MAC" or instrument_prop("PLATFORM") == "LINUX") and not persist_get(pers_msg_read) then
    canvas_draw(canv_message, function()
        _rect(0,0,canvas_width,canvas_height)
        _fill("blue")
        _txt("STREAMING ONLY AVAILABLE IN X-PLANE 12", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) - 60 * 2)
        _txt("EVERYTHING ELSE REQUIRES THE FLIGHTSIM POP OUT", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) - 60 * 1)
        _txt("SEE OUR WIKI FOR MORE INFORMATION", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) + 60 * 1)
        _txt("CLICK HERE TO HIDE THIS MESSAGE", "font:roboto_bold.ttf; size:50; color: white; halign:center;", canvas_width / 2, (canvas_height / 2) + 60 * 2)
    end)
end

if user_prop_get(prp_streaming) and has_feature("VIDEO_STREAM") then
    -- Only draw black background when streaming is enabled and X-Plane 12 is loaded
    timer_check_streaming = timer_start(nil, 2500, function()
        if g_xpl_version ~= nil and g_xpl_version >= 120000 then
            timer_stop(timer_check_streaming)
            visible(canv_message, false)
            canvas_draw(cnv_streaming_background, function()
                _rect(0, 0, 1080, 800)
                _fill(0, 0, 0)
            end)
        end
    end)

    if user_prop_get(prp_unit) == 1 then
        vst_gns530 = video_stream_add("xpl/GNS530_1", 0, 0, 640, 480)
    elseif user_prop_get(prp_unit) == 2 then
        vst_gns530 = video_stream_add("xpl/GNS530_2", 0, 0, 640, 480)
    end
    vst_gns_530_msfs = video_stream_add("fs2024/WT530", 0, 0, 640, 480, "forward_input_events: false;")

end

