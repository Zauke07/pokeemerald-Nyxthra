// Nyxthra: Arena 14 Laubwechselfeld (Geist) - Variante B: Geisterspiegel- & Portal-Herrenhaus
// 3 Portraet-Schalter (P1..P3) in VAR_GEISTGYM_PORTRAITS (Bits 0..2).
// 8 bidirektionale Spiegelportale (M0..M7), farbcodiert nach aktivem Paar.

#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "overworld.h"
#include "script.h"

#define GEISTGYM_W 25
#define GEISTGYM_H 28
#define GEISTGYM_ENTRANCE_X 12
#define GEISTGYM_ENTRANCE_Y 26

#define MT_MIR_CYAN   0x20A
#define MT_MIR_VIOLET 0x20B
#define MT_MIR_GOLD   0x20C
#define MT_MIR_EMER   0x20D
#define MT_MIR_SEAL   0x20E
#define MT_PORT_OFF   0x20F
#define MT_PORT_ON    0x210

struct GeistCoord { u8 x; u8 y; };

static const struct GeistCoord sPortraits[3] = {
    { 12, 17 }, // P1: Suedhalle (Bit 0) - dreht SW/SE zwischen Fluegeln und Mittelsaal
    {  4,  8 }, // P2: Nordwest-Fluegel (Bit 1) - oeffnet Nordspiegel (zusammen mit P3)
    { 20,  8 }, // P3: Nordost-Fluegel (Bit 2) - oeffnet Nordspiegel (zusammen mit P2)
};

static const struct GeistCoord sMirrors[8] = {
    {  6, 18 }, // 0: M_SW
    { 18, 18 }, // 1: M_SE
    {  4, 13 }, // 2: M_NW
    { 20, 13 }, // 3: M_NE
    {  9,  9 }, // 4: M_CW
    { 15,  9 }, // 5: M_CE
    { 12,  9 }, // 6: M_CN (Nordspiegel im Schachbrett-Saal)
    { 12,  6 }, // 7: M_SANCTUM (Kilians Sanktum)
};

static void SetMirrorTile(u8 idx, u16 mt)
{
    MapGridSetMetatileIdAt(
        sMirrors[idx].x + MAP_OFFSET,
        sMirrors[idx].y + MAP_OFFSET,
        mt | (0 << MAPGRID_COLLISION_SHIFT));
}

static void SyncGeistGymTiles(void)
{
    u16 st = VarGet(VAR_GEISTGYM_PORTRAITS) & 0x7;
    bool8 p1 = (st & 1) != 0;
    bool8 p2 = (st & 2) != 0;
    bool8 p3 = (st & 4) != 0;
    bool8 sanctumOpen = (p2 && p3);
    u8 i;

    for (i = 0; i < 3; i++)
    {
        bool8 on = (st & (1 << i)) != 0;
        u16 val = (on ? MT_PORT_ON : MT_PORT_OFF) | (1 << MAPGRID_COLLISION_SHIFT);
        MapGridSetMetatileIdAt(sPortraits[i].x + MAP_OFFSET, sPortraits[i].y + MAP_OFFSET, val);
    }

    if (!p1)
    {
        // p1 = 0: SW<->NW (Cyan), SE<->NE (Violet), CW<->CE (Gold)
        SetMirrorTile(0, MT_MIR_CYAN);
        SetMirrorTile(2, MT_MIR_CYAN);
        SetMirrorTile(1, MT_MIR_VIOLET);
        SetMirrorTile(3, MT_MIR_VIOLET);
        SetMirrorTile(4, MT_MIR_GOLD);
        SetMirrorTile(5, MT_MIR_GOLD);
    }
    else
    {
        // p1 = 1: SW<->CW (Cyan), SE<->CE (Violet), NW<->NE (Gold)
        SetMirrorTile(0, MT_MIR_CYAN);
        SetMirrorTile(4, MT_MIR_CYAN);
        SetMirrorTile(1, MT_MIR_VIOLET);
        SetMirrorTile(5, MT_MIR_VIOLET);
        SetMirrorTile(2, MT_MIR_GOLD);
        SetMirrorTile(3, MT_MIR_GOLD);
    }

    // Nordspiegel <-> Sanktum: Smaragd wenn P2 & P3 ausgerichtet, sonst versiegelt
    SetMirrorTile(6, sanctumOpen ? MT_MIR_EMER : MT_MIR_SEAL);
    SetMirrorTile(7, sanctumOpen ? MT_MIR_EMER : MT_MIR_SEAL);
}

void GeistGym_OnLoad(void)
{
    s16 px, py;

    SyncGeistGymTiles();

    // Alt-Spielstand-Fallback: Spieler ausserhalb der Karte oder auf blockiertem Feld -> Eingang
    px = gSaveBlock1Ptr->pos.x;
    py = gSaveBlock1Ptr->pos.y;
    if (px < 0 || py < 0 || px >= GEISTGYM_W || py >= GEISTGYM_H
        || MapGridGetCollisionAt(px + MAP_OFFSET, py + MAP_OFFSET) != 0)
    {
        gSaveBlock1Ptr->pos.x = GEISTGYM_ENTRANCE_X;
        gSaveBlock1Ptr->pos.y = GEISTGYM_ENTRANCE_Y;
    }
}

void GeistGym_TogglePortrait(void)
{
    u16 idx = VarGet(VAR_0x8004);
    u16 st;

    if (idx >= 3)
    {
        gSpecialVar_Result = 0;
        return;
    }

    st = (VarGet(VAR_GEISTGYM_PORTRAITS) & 0x7) ^ (1 << idx);
    VarSet(VAR_GEISTGYM_PORTRAITS, st);
    SyncGeistGymTiles();
    DrawWholeMapView();
    gSpecialVar_Result = (st & (1 << idx)) ? 1 : 0;
}

// VAR_0x8004 = betretenes Spiegelportal (0..7)
// Ergebnis VAR_RESULT = Ziel-Spiegel-ID (0..7), oder 8 wenn Nordspiegel noch versiegelt
void GeistGym_ResolveMirror(void)
{
    u16 mid = VarGet(VAR_0x8004);
    u16 st = VarGet(VAR_GEISTGYM_PORTRAITS) & 0x7;
    bool8 p1 = (st & 1) != 0;
    bool8 p2 = (st & 2) != 0;
    bool8 p3 = (st & 4) != 0;

    switch (mid)
    {
    case 0: gSpecialVar_Result = p1 ? 4 : 2; break; // M_SW -> M_CW / M_NW
    case 1: gSpecialVar_Result = p1 ? 5 : 3; break; // M_SE -> M_CE / M_NE
    case 2: gSpecialVar_Result = p1 ? 3 : 0; break; // M_NW -> M_NE / M_SW
    case 3: gSpecialVar_Result = p1 ? 2 : 1; break; // M_NE -> M_NW / M_SE
    case 4: gSpecialVar_Result = p1 ? 0 : 5; break; // M_CW -> M_SW / M_CE
    case 5: gSpecialVar_Result = p1 ? 1 : 4; break; // M_CE -> M_SE / M_CW
    case 6: gSpecialVar_Result = (p2 && p3) ? 7 : 8; break; // M_CN -> M_SANCTUM oder versiegelt
    case 7: gSpecialVar_Result = 6; break;          // M_SANCTUM -> immer sicher zu M_CN
    default: gSpecialVar_Result = 8; break;
    }
}
