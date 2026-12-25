// Nyxthra: Arena 13 Wolkengrat (Drache) - Schwebende Inselkette (Variante A)
// 3 Windfahnen (V1->Gruppe A, V2->Gruppe B, V3->Gruppe C) in VAR_WOLKENGYM_WIND (Bits 0..2).

#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "overworld.h"
#include "script.h"

#define WOLKENGYM_W 23
#define WOLKENGYM_H 30
#define WOLKENGYM_ENTRANCE_X 11
#define WOLKENGYM_ENTRANCE_Y 27

#define MT_BRIDGE_OFF 0x20A
#define MT_BRIDGE_ON  0x20B
#define MT_VANE_OFF   0x20C
#define MT_VANE_ON    0x20D

struct WolkenCoord { u8 x; u8 y; };

static const struct WolkenCoord sVanes[3] = {
    { 10, 22 }, // V1 -> Gruppe A (Bit 0)
    {  3, 22 }, // V2 -> Gruppe B (Bit 1)
    {  3, 13 }, // V3 -> Gruppe C (Bit 2)
};

static const struct WolkenCoord sBridgeA[4] = {
    {  7, 20 }, {  8, 20 }, { 14, 20 }, { 15, 20 },
};
static const struct WolkenCoord sBridgeB[2] = {
    {  3, 17 }, { 19, 17 },
};
static const struct WolkenCoord sBridgeC[4] = {
    {  5,  9 }, {  6,  9 }, { 16,  9 }, { 17,  9 },
};

static void SetBridgeGroup(const struct WolkenCoord *cells, u8 count, bool8 active)
{
    u8 i;
    u16 val = active
        ? (MT_BRIDGE_ON  | (0 << MAPGRID_COLLISION_SHIFT))
        : (MT_BRIDGE_OFF | (1 << MAPGRID_COLLISION_SHIFT));
    for (i = 0; i < count; i++)
        MapGridSetMetatileIdAt(cells[i].x + MAP_OFFSET, cells[i].y + MAP_OFFSET, val);
}

static void SyncWolkenGymTiles(void)
{
    u16 wind = VarGet(VAR_WOLKENGYM_WIND) & 0x7;
    u8 i;

    for (i = 0; i < 3; i++)
    {
        bool8 on = (wind & (1 << i)) != 0;
        u16 vval = (on ? MT_VANE_ON : MT_VANE_OFF) | (1 << MAPGRID_COLLISION_SHIFT);
        MapGridSetMetatileIdAt(sVanes[i].x + MAP_OFFSET, sVanes[i].y + MAP_OFFSET, vval);
    }

    SetBridgeGroup(sBridgeA, ARRAY_COUNT(sBridgeA), (wind & 1) != 0);
    SetBridgeGroup(sBridgeB, ARRAY_COUNT(sBridgeB), (wind & 2) != 0);
    SetBridgeGroup(sBridgeC, ARRAY_COUNT(sBridgeC), (wind & 4) != 0);
}

void WolkenGym_OnLoad(void)
{
    s16 px, py;

    SyncWolkenGymTiles();

    // Alt-Spielstand-Fallback: Spieler außerhalb der Karte oder auf blockiertem Feld -> sicher zum Eingang
    px = gSaveBlock1Ptr->pos.x;
    py = gSaveBlock1Ptr->pos.y;
    if (px < 0 || py < 0 || px >= WOLKENGYM_W || py >= WOLKENGYM_H
        || MapGridGetCollisionAt(px + MAP_OFFSET, py + MAP_OFFSET) != 0)
    {
        gSaveBlock1Ptr->pos.x = WOLKENGYM_ENTRANCE_X;
        gSaveBlock1Ptr->pos.y = WOLKENGYM_ENTRANCE_Y;
    }
}

void WolkenGym_ToggleVane(void)
{
    u16 idx = VarGet(VAR_0x8004);
    u16 wind;

    if (idx >= 3)
    {
        gSpecialVar_Result = 0;
        return;
    }

    wind = (VarGet(VAR_WOLKENGYM_WIND) & 0x7) ^ (1 << idx);
    VarSet(VAR_WOLKENGYM_WIND, wind);
    SyncWolkenGymTiles();
    DrawWholeMapView();
    gSpecialVar_Result = (wind & (1 << idx)) ? 1 : 0;
}
