// Nyxthra: Arena Firnstadt (Leiterin Lenka Reif)
// Waerme-/Licht-Raetsel: Waermeplatten schmelzen Eis, Kristall-Prismen lenken
// Lichtstrahlen auf Eistore. Alle Zustaende liegen in Flags bzw. VAR_FIRNGYM_PRISMS,
// die Karte wird bei jedem Laden/Aendern komplett daraus neu gezeichnet.
#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_effect.h"
#include "field_camera.h"
#include "random.h"
#include "constants/field_effects.h"
#include "constants/flags.h"
#include "constants/vars.h"

#define MT_FLOOR        0x23E
#define MT_FLOOR_TOP    0x247
#define MT_FLOOR_L      0x23F
#define MT_FLOOR_L_TOP  0x246
#define MT_CORRIDOR     0x282
#define MT_ICE_FLOOR    0x280
#define MT_BEAM_H       0x283
#define MT_BEAM_V       0x284
#define MT_BEAM_H_TOP   0x285
#define MT_BEAM_V_TOP   0x286
#define MT_PRISM        0x287   // + Zustand (0 '/', 1 '\', 2 klar), +3 = leuchtend
#define MT_PRISM_FROZEN 0x28D
#define MT_LAMP_L       0x28E
#define MT_LAMP_R       0x28F
#define MT_LAMP_R_FROZEN 0x290
#define MT_FOCUS        0x291
#define MT_FOCUS_LIT    0x292
#define MT_GATE         0x293
#define MT_BARRIER      0x294
#define MT_PUDDLE       0x295
#define MT_PLATE        0x296
#define MT_PLATE_ON     0x297
#define MT_PUDDLE_CORR  0x29D

enum { STATE_CLEAR, STATE_SLASH, STATE_BACKSLASH };
enum { DIR_N, DIR_E, DIR_S, DIR_W };
static const s8 sDx[4] = { 0, 1, 0, -1 };
static const s8 sDy[4] = { -1, 0, 1, 0 };

struct FirnPrism { u8 x, y; };
static const struct FirnPrism sPrisms[] = {
    { 10, 23 },     // 0  Kammer 1
    { 12, 18 },     // 1  Kammer 2 unten
    { 12, 16 },     // 2  Kammer 2 vereist (Platte 2)
    { 10, 16 },     // 3  Kammer 2 links
    {  6,  9 },     // 4  Kammer 3 links unten
    {  6,  7 },     // 5  Kammer 3 links oben
    { 14,  9 },     // 6  Kammer 3 rechts unten
    { 14,  7 },     // 7  Kammer 3 rechts oben
};
#define NUM_PRISMS ARRAY_COUNT(sPrisms)

struct FirnGate { u8 x, y; u16 flag; };
static const struct FirnGate sGates[] = {
    { 10, 21, FLAG_FIRNGYM_GATE1 },
    { 10, 14, FLAG_FIRNGYM_GATE2 },
    { 10,  5, FLAG_FIRNGYM_GATE3 },
};

#define FOCUS_X 10
#define FOCUS_Y 7
#define BARRIER_Y 25
#define ROOM_X0 3
#define ROOM_X1 17

static const u8 sRoomRows[][2] = { { 6, 12 }, { 15, 19 }, { 22, 26 } };

static u8 sLitPrisms;   // Bitmaske
static u32 sPrismVisited; // Bit (Prisma*4 + Richtung): Schleifenschutz
static u8 sFocusIn;     // Bitmaske der Einfallsrichtungen
static u8 sGateHit;     // Bitmaske getroffener Tore

static u32 GetMt(s32 x, s32 y)
{
    return MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);
}

static void SetMt(s32 x, s32 y, u16 mt, bool8 impassable)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, mt | (impassable ? MAPGRID_IMPASSABLE : 0));
}

static u8 GetPrismState(u8 i)
{
    return (VarGet(VAR_FIRNGYM_PRISMS) >> (i * 2)) & 3;
}

static void SetPrismState(u8 i, u8 state)
{
    u16 v = VarGet(VAR_FIRNGYM_PRISMS);
    v &= ~(3 << (i * 2));
    v |= (state & 3) << (i * 2);
    VarSet(VAR_FIRNGYM_PRISMS, v);
}

static bool8 PrismFrozen(u8 i)
{
    return i == 2 && !FlagGet(FLAG_FIRNGYM_PLATE2);
}

static s8 PrismAt(s32 x, s32 y)
{
    u8 i;
    for (i = 0; i < NUM_PRISMS; i++)
        if (sPrisms[i].x == x && sPrisms[i].y == y)
            return i;
    return -1;
}

static s8 GateAt(s32 x, s32 y)
{
    u8 i;
    for (i = 0; i < ARRAY_COUNT(sGates); i++)
        if (sGates[i].x == x && sGates[i].y == y)
            return i;
    return -1;
}

static bool8 IsBeamFloor(u32 mt)
{
    return mt == MT_FLOOR || mt == MT_FLOOR_TOP || mt == MT_FLOOR_L || mt == MT_FLOOR_L_TOP
        || (mt >= MT_BEAM_H && mt <= MT_BEAM_V_TOP);
}

static bool8 IsTopFloor(u32 mt)
{
    return mt == MT_FLOOR_TOP || mt == MT_FLOOR_L_TOP || mt == MT_BEAM_H_TOP || mt == MT_BEAM_V_TOP;
}

static void ClearBeams(void)
{
    u8 r;
    s32 x, y;
    for (r = 0; r < ARRAY_COUNT(sRoomRows); r++)
    {
        for (y = sRoomRows[r][0]; y <= sRoomRows[r][1]; y++)
        {
            for (x = ROOM_X0; x <= ROOM_X1; x++)
            {
                u32 mt = GetMt(x, y);
                if (mt == MT_BEAM_H || mt == MT_BEAM_V)
                    SetMt(x, y, (x == ROOM_X0) ? MT_FLOOR_L : MT_FLOOR, FALSE);
                else if (mt == MT_BEAM_H_TOP || mt == MT_BEAM_V_TOP)
                    SetMt(x, y, (x == ROOM_X0) ? MT_FLOOR_L_TOP : MT_FLOOR_TOP, FALSE);
            }
        }
    }
}

static void TraceBeam(s32 x, s32 y, u8 dir)
{
    u8 steps;
    for (steps = 0; steps < 64; steps++)
    {
        s8 p, g;
        u32 mt;
        x += sDx[dir];
        y += sDy[dir];
        if ((g = GateAt(x, y)) >= 0)
        {
            sGateHit |= 1 << g;
            return;
        }
        if (x == FOCUS_X && y == FOCUS_Y)
        {
            sFocusIn |= 1 << dir;
            return;
        }
        if ((p = PrismAt(x, y)) >= 0)
        {
            u8 st;
            if (PrismFrozen(p))
                return;
            if (sPrismVisited & (1u << (p * 4 + dir)))
                return; // Schleifenschutz
            sPrismVisited |= 1u << (p * 4 + dir);
            sLitPrisms |= 1 << p;
            st = GetPrismState(p);
            if (st == STATE_SLASH)        // '/': O->N, N->O, W->S, S->W
                dir = (dir == DIR_E) ? DIR_N : (dir == DIR_N) ? DIR_E : (dir == DIR_W) ? DIR_S : DIR_W;
            else if (st == STATE_BACKSLASH) // '\': O->S, S->O, W->N, N->W
                dir = (dir == DIR_E) ? DIR_S : (dir == DIR_S) ? DIR_E : (dir == DIR_W) ? DIR_N : DIR_W;
            continue;
        }
        if (x < ROOM_X0 || x > ROOM_X1)
            return;
        mt = GetMt(x, y);
        if (!IsBeamFloor(mt))
            return;
        if (IsTopFloor(mt))
            SetMt(x, y, (dir == DIR_N || dir == DIR_S) ? MT_BEAM_V_TOP : MT_BEAM_H_TOP, FALSE);
        else
            SetMt(x, y, (dir == DIR_N || dir == DIR_S) ? MT_BEAM_V : MT_BEAM_H, FALSE);
    }
}

// Zeichnet alle Raetsel-Elemente aus den gespeicherten Zustaenden.
static void FirnGym_Redraw(void)
{
    u8 i;
    s32 x;

    // Kammer 1: Eisbarriere / Waermeplatte
    for (x = ROOM_X0; x <= ROOM_X1; x++)
    {
        if (FlagGet(FLAG_FIRNGYM_PLATE1))
        {
            u32 mt = GetMt(x, BARRIER_Y);
            if (mt == MT_BARRIER || mt == MT_PUDDLE)
                SetMt(x, BARRIER_Y, (x == ROOM_X0) ? MT_FLOOR_L : MT_FLOOR, FALSE);
        }
        else
        {
            SetMt(x, BARRIER_Y, MT_BARRIER, TRUE);
        }
    }
    SetMt(6, 26, FlagGet(FLAG_FIRNGYM_PLATE1) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(15, 15, FlagGet(FLAG_FIRNGYM_PLATE2) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(17, 6, FlagGet(FLAG_FIRNGYM_PLATE3) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(18, 9, FlagGet(FLAG_FIRNGYM_PLATE3) ? MT_LAMP_R : MT_LAMP_R_FROZEN, TRUE);

    // Strahlen berechnen
    ClearBeams();
    sLitPrisms = 0;
    sPrismVisited = 0;
    sFocusIn = 0;
    sGateHit = 0;
    TraceBeam(18, 23, DIR_W);
    TraceBeam(2, 18, DIR_E);
    TraceBeam(2, 9, DIR_E);
    if (FlagGet(FLAG_FIRNGYM_PLATE3))
        TraceBeam(18, 9, DIR_W);
    // Fokus-Kristall: braucht beide Strahlen (von Westen und Osten kommend)
    if ((sFocusIn & ((1 << DIR_E) | (1 << DIR_W))) == ((1 << DIR_E) | (1 << DIR_W)))
    {
        SetMt(FOCUS_X, FOCUS_Y, MT_FOCUS_LIT, TRUE);
        TraceBeam(FOCUS_X, FOCUS_Y, DIR_N);
    }
    else
    {
        SetMt(FOCUS_X, FOCUS_Y, MT_FOCUS, TRUE);
    }

    for (i = 0; i < NUM_PRISMS; i++)
    {
        if (PrismFrozen(i))
            SetMt(sPrisms[i].x, sPrisms[i].y, MT_PRISM_FROZEN, TRUE);
        else
        {
            static const u8 sStateToTile[] = { 2, 0, 1 }; // klar, '/', '\'
            u16 mt = MT_PRISM + sStateToTile[GetPrismState(i)];
            if (sLitPrisms & (1 << i))
                mt += 3;
            SetMt(sPrisms[i].x, sPrisms[i].y, mt, TRUE);
        }
    }

    for (i = 0; i < ARRAY_COUNT(sGates); i++)
    {
        if (FlagGet(sGates[i].flag))
            SetMt(sGates[i].x, sGates[i].y, MT_CORRIDOR, FALSE);
        else
            SetMt(sGates[i].x, sGates[i].y, MT_GATE, TRUE);
    }
}

static void SpawnSteam(s16 x, s16 y)
{
    gFieldEffectArguments[0] = x;
    gFieldEffectArguments[1] = y;
    gFieldEffectArguments[2] = (s8)((Random() % 7) - 3);
    gFieldEffectArguments[3] = (s8)((Random() % 5) - 2);
    gFieldEffectArguments[4] = Random();
    FieldEffectStart(FLDEFF_STEAM);
}

// MAP_SCRIPT_ON_LOAD: Karte vor dem ersten Zeichnen aufbauen.
void FirnGym_OnLoad(void)
{
    FirnGym_Redraw();
}

// Neu zeichnen + neu getroffene Tore schmelzen.
// gSpecialVar_Result: Bitmaske neu geschmolzener Tore (0 = keins).
void FirnGym_Update(void)
{
    u8 i, melted = 0;
    FirnGym_Redraw();
    for (i = 0; i < ARRAY_COUNT(sGates); i++)
    {
        if ((sGateHit & (1 << i)) && !FlagGet(sGates[i].flag))
        {
            FlagSet(sGates[i].flag);
            melted |= 1 << i;
            SetMt(sGates[i].x, sGates[i].y, MT_PUDDLE_CORR, FALSE);
            SpawnSteam(sGates[i].x, sGates[i].y);
            SpawnSteam(sGates[i].x, sGates[i].y);
            SpawnSteam(sGates[i].x, sGates[i].y - 1);
        }
    }
    gSpecialVar_Result = melted;
    DrawWholeMapView();
}

// gSpecialVar_0x8004 = Prisma-Index. Ergebnis: 0 = vereist, 1 = gedreht.
void FirnGym_RotatePrism(void)
{
    u8 i = gSpecialVar_0x8004;
    u8 st;
    if (i >= NUM_PRISMS || PrismFrozen(i))
    {
        gSpecialVar_Result = 0;
        return;
    }
    st = GetPrismState(i);
    st = (st == STATE_CLEAR) ? STATE_SLASH : (st == STATE_SLASH) ? STATE_BACKSLASH : STATE_CLEAR;
    SetPrismState(i, st);
    gSpecialVar_Result = 1;
}

// gSpecialVar_0x8004: 1 = Barriere (Platte 1), 2 = Prisma (Platte 2), 3 = Lichtquelle (Platte 3)
// Setzt Pfuetzen/Dampf als Zwischenbild; danach FirnGym_Update aufrufen.
void FirnGym_MeltEffect(void)
{
    s32 x;
    switch (gSpecialVar_0x8004)
    {
    case 1:
        for (x = ROOM_X0; x <= ROOM_X1; x++)
        {
            SetMt(x, BARRIER_Y, MT_PUDDLE, FALSE);
            if ((x & 1) == 0)
                SpawnSteam(x, BARRIER_Y);
        }
        SpawnSteam(6, 26);
        break;
    case 2:
        SpawnSteam(15, 15);
        SpawnSteam(12, 16);
        SpawnSteam(12, 16);
        SpawnSteam(12, 15);
        break;
    case 3:
        SpawnSteam(17, 6);
        SpawnSteam(18, 9);
        SpawnSteam(17, 9);
        SpawnSteam(18, 8);
        break;
    }
    DrawWholeMapView();
}
