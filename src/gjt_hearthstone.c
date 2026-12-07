#include "global.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "overworld.h"
#include "constants/maps.h"
#include "constants/vars.h"

// GJT: Hearthstone. Mode result: 0 = can't use (already home, nothing stored),
// 1 = teleport home (stores current spot), 2 = return to stored spot.
#define HEARTH_HOME_X 5
#define HEARTH_HOME_Y 9

static bool8 IsAtHome(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LITTLEROOT_TOWN)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN);
}

void GjtHearthstoneMode(void)
{
    if (IsAtHome())
        gSpecialVar_Result = (VarGet(VAR_GJT_HEARTH_MAP) != 0) ? 2 : 0;
    else
        gSpecialVar_Result = 1;
}

void GjtHearthstoneWarp(void)
{
    if (IsAtHome())
    {
        u16 map = VarGet(VAR_GJT_HEARTH_MAP);
        SetWarpDestination(map >> 8, map & 0xFF, WARP_ID_NONE, VarGet(VAR_GJT_HEARTH_X), VarGet(VAR_GJT_HEARTH_Y));
        VarSet(VAR_GJT_HEARTH_MAP, 0);
    }
    else
    {
        s16 x, y;
        PlayerGetDestCoords(&x, &y);
        x -= MAP_OFFSET;
        y -= MAP_OFFSET;
        VarSet(VAR_GJT_HEARTH_MAP, (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum);
        VarSet(VAR_GJT_HEARTH_X, x);
        VarSet(VAR_GJT_HEARTH_Y, y);
        SetWarpDestination(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN), WARP_ID_NONE, HEARTH_HOME_X, HEARTH_HOME_Y);
    }
    DoWhiteFadeWarp();
}
