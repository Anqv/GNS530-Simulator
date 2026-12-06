
local prp_streaming = user_prop_add_boolean("Streaming", true, "Enable video streaming with X-Plane 12")
local prp_unit      = user_prop_add_integer("Unit", 1, 2, 1, "Is this unit one or two")
local g_unit  = tostring(user_prop_get(prp_unit))
local g_xpl_version = nil
local g_com_vol = 0
local g_nav_vol = 0

-- This function will be called when a message is received from the Arduino.
function new_message(id, payload)
    print(id)
    print(payload)
    
    if id == 100 then
        print("inner: " .. inner)
        if payload == 1 then
            inner = inner + 1;
            xpl_command("sim/GPS/g430n" .. g_unit .. "_coarse_up")
            msfs_event("H:AS530_LeftLargeKnob_Right")
            print("*")
        else
            inner = inner - 1;
            xpl_command("sim/GPS/g430n" .. g_unit .. "_coarse_down")
            msfs_event("H:AS530_LeftLargeKnob_Left")
        end
    end
     
    if id == 110 then
        print("outer: " .. outer)
        if payload == 1 then
            outer = outer + 1;
            xpl_command("sim/GPS/g430n" .. g_unit .. "_fine_up")
            msfs_event("H:AS530_LeftSmallKnob_Right")
        else
            outer = outer - 1;
            xpl_command("sim/GPS/g430n" .. g_unit .. "_fine_down")
            msfs_event("H:AS530_LeftSmallKnob_Left")
        end
    end

    if id == 120 then
        if payload == 1 then
            xpl_command("sim/GPS/g430n" .. g_unit .. "_nav_com_tog")
            xpl_command("RXP/GNS/COM_PUSH_" .. g_unit)
            msfs_event("H:AS530_LeftSmallKnob_Push")
        else
            print("Rleased")
        end
    end
    
-- Kanske att Air Manager/X-plane definierat inner/outer annorlunda mot vad jag gjort. Byter plats på 200 och 210 
    if id == 210 then
        if payload == 1 then
            print("Page up")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_page_up")
            xpl_command("RXP/GNS/GPS_INNR_CW_" .. g_unit)
            msfs_event("H:AS530_RightSmallKnob_Right")
        else
            print("Page down")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_page_dn")
            xpl_command("RXP/GNS/GPS_INNR_CCW_" .. g_unit)
            msfs_event("H:AS530_RightSmallKnob_Left")
        end
    end
     
    if id == 200 then
        if payload == 1 then
            print("Chapter up")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_chapter_up")
            xpl_command("RXP/GNS/GPS_OUTR_CW_" .. g_unit)
            msfs_event("H:AS530_RightLargeKnob_Right")
        else
            print("Chapter down")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_chapter_dn")
            xpl_command("RXP/GNS/GPS_OUTR_CCW_" .. g_unit)
            msfs_event("H:AS530_RightLargeKnob_Left")

        end
    end

    if id == 220 then
        if payload == 1 then
            print("Cursor")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_cursor")
            xpl_command("RXP/GNS/GPS_PUSH_" .. g_unit)
            msfs_event("H:AS530_RightSmallKnob_Push")
        else
            print("Rleased")
        end
    end
 
    if id == 300 then 
        if payload == 1 then
            print("COM Flip")
            xpl_command("sim/radios/com" .. g_unit .. "_standy_flip")
            xpl_command("RXP/GNS/CFLP_" .. g_unit)
--            fs2020_event("H:AS530_COMSWAP_Push")
            msfs_event("H:AS530_COMSWAP_Push")
        else
            print("Rleased")
        end
    end
                                  

    if id == 310 then 
        if payload == 1 then
            print("NAV Flip")
            xpl_command("sim/radios/nav" .. g_unit .. "_standy_flip")
            xpl_command("RXP/GNS/VFLP_" .. g_unit)
            msfs_event("H:AS530_NAVSWAP_Push")
        else
            print("Rleased")
        end
    end
                                  

       
    if id == 400 then 
        if payload == 1 then
            print("CDI")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_cdi")
            xpl_command("RXP/GNS/CDI_" .. g_unit)
            msfs_event("H:AS530_CDI_Push")
        else
            print("Rleased")
        end
    end

    if id == 410 then 
        if payload == 1 then
            print("OBS")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_obs")
            xpl_command("RXP/GNS/OBS_" .. g_unit)
            msfs_event("H:AS530_OBS_Push")
        else
            print("Rleased")
        end
    end

    if id == 420 then 
        if payload == 1 then
            print("MSG")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_msg")
            xpl_command("RXP/GNS/MSG_" .. g_unit)
            msfs_event("H:AS530_MSG_Push")
        else
            print("Rleased")
        end
    end

    if id == 430 then 
        if payload == 1 then
            print("FPL")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_fpl")
            xpl_command("RXP/GNS/FPL_" .. g_unit)
            msfs_event("H:AS530_FPL_Push")
        else
            print("Rleased")
        end
    end

    if id == 440 then 
        if payload == 1 then
            print("VNAV")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_vnav")
            xpl_command("RXP/GNS/VNAV_" .. g_unit)
            msfs_event("H:AS530_VNAV_Push")
        else
            print("Rleased")
        end
    end

    if id == 450 then 
        if payload == 1 then
            print("PROC")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_proc")
            xpl_command("RXP/GNS/PROC_" .. g_unit)
            msfs_event("H:AS530_PROC_Push")
        else
            print("Rleased")
        end
    end
                
                        
    if id == 500 then 
        if payload == 1 then
            print("Zoom in")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_zoom_in")
            xpl_command("RXP/GNS/RUP_" .. g_unit)
            msfs_event("H:AS530_RNG_Dezoom")
        else
            print("Rleased")
        end
    end
    
    if id == 510 then 
        if payload == 1 then
            print("Zoom out")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_zoom_out")
            xpl_command("RXP/GNS/RDN_" .. g_unit)
            msfs_event("H:AS530_RNG_Zoom")
        else
            print("Rleased")
        end
    end
    
    if id == 520 then 
        if payload == 1 then
            print("Direct to")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_direct")
            xpl_command("RXP/GNS/DTO_" .. g_unit)
            msfs_event("H:AS530_DirectTo_Push")
        else
            print("Rleased")
        end
    end
    
    if id == 530 then 
        if payload == 1 then
            print("Menu")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_menu")
            xpl_command("RXP/GNS/MNU_" .. g_unit)
            msfs_event("H:AS530_MENU_Push")
        else
            print("Rleased")
       end
   end
    
    if id == 540 then 
        if payload == 1 then
           print("Clr")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_clr", "BEGIN")
            xpl_command("RXP/GNS/CLR_" .. g_unit, "BEGIN")
           timer_clr = timer_start(2000, function() fs2020_event("H:AS530_CLR_Push_Long") end)
        else
           print("Clr released")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_clr", "END")
            xpl_command("RXP/GNS/CLR_" .. g_unit, "END")
           if timer_running(timer_clr) then
               timer_stop(timer_clr)
               msfs_event("H:AS530_CLR_Push")
           end
        end
    end

    if id == 550 then 
        if payload == 1 then
            print("Ent")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_ent")
            xpl_command("RXP/GNS/ENT_" .. g_unit)
            msfs_event("H:AS530_ENT_Push")
        else
            print("Rleased")
        end
    end
                                  
    if id == 600 then
        if payload == 1 then
            print("Vol COM up")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_cvol_up")
--            fs2020_event("K:NAV1_VOLUME_INC")
        else
            print("Vol COM down")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_cvol_dn")
--            fs2020_event("K:NAV1_VOLUME_DEC")
        end
    end
                                  
    if id == 610 then
        if payload == 1 then
            print("Vol VNAV up")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_vvol_up")
            msfs_event("K:NAV1_VOLUME_INC")
        else
            print("Vol VNAV down")
            xpl_command("sim/GPS/g430n" .. g_unit .. "_vvol_dn")
            msfs_event("K:NAV1_VOLUME_DEC")
        end
    end
                                  
    if id == 620 then 
        if payload == 1 then
            print("Vol COM")
        else
            print("Rleased")
        end
    end
                                  
    if id == 630 then 
        if payload == 1 then
            print("Vol VNAV")
        else
            print("Rleased")
        end
    end
                                  
end


id = hw_message_port_add("ARDUINO_MEGA2560_A", new_message)

g_unit = 1
inner = 0
outer = 0

-- Send a message to the Arduino with id 777 and 3 bytes as payload (0x01, 0x02, 0x03)
hw_message_port_send(id, 777, "BYTE[3]", { 1, 2, 3 })
print("Start")