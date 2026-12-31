#if defined _motion_client_included
    #endinput
#endif
#define _motion_client_included

#include <a_samp>
#include <Pawn.RakNet>

#define MOTION_PACKET          (220)
#define MOTION_LIGHTS          (122)
#define MOTION_FLASH           (123)
#define MOTION_OFF             (0)
#define MOTION_PARKING         (1)
#define MOTION_LOW             (2)
#define MOTION_HIGH            (3)
#define MOTION_FOG             (1)
#define MOTION_STROBE          (2)

// One recipient per call. The game mode chooses compatible clients.
stock bool:Motion_Target(playerid, vehicleid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid)) return false;
    if (vehicleid < 1 || vehicleid >= 2000 || vehicleid >= MAX_VEHICLES) return false;
    return GetVehicleModel(vehicleid) != 0;
}

// 0x10106dd2 -> 0x102921c0. 9 bytes, including packet ID.
// Passing RGB 0,0,0 clears the custom LED colour.
stock Motion_SetLights(playerid, vehicleid, level, flags = 0, red = 0, green = 0, blue = 0)
{
    if (!Motion_Target(playerid, vehicleid)) return 0;
    if (level < 0 || level > 3 || flags < 0 || flags > 3) return 0;
    if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255) return 0;
    new BitStream:stream = BS_New();
    BS_WriteValue(stream,
        PR_UINT8, MOTION_PACKET,
        PR_UINT8, MOTION_LIGHTS,
        PR_UINT16, vehicleid,
        PR_UINT8, level,
        PR_UINT8, flags,
        PR_UINT8, red,
        PR_UINT8, green,
        PR_UINT8, blue
    );
    new sent = PR_SendPacket(stream, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED, 0);
    BS_Delete(stream);
    return sent;
}

// 0x1010722a -> 0x10292ee0. 5 bytes, including packet ID.
stock Motion_Flash(playerid, vehicleid, bool:active)
{
    if (!Motion_Target(playerid, vehicleid)) return 0;
    new BitStream:stream = BS_New();
    BS_WriteValue(stream,
        PR_UINT8, MOTION_PACKET,
        PR_UINT8, MOTION_FLASH,
        PR_UINT16, vehicleid,
        PR_UINT8, (active ? 1 : 0)
    );
    new sent = PR_SendPacket(stream, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED, 0);
    BS_Delete(stream);
    return sent;
}
