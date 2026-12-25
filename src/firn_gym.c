// Nyxthra: Arena Firnstadt (Leiterin Lenka Reif) - Variante C: Schneeflocken-Halle (23x30)
// Waerme-/Licht-Raetsel: Waermeplatten schmelzen Eis, Kristall-Prismen lenken
// Lichtstrahlen ueber die 6 Eisarme auf den Zentralkristall und die Eistore.
// Alle Zustaende liegen in Flags bzw. VAR_FIRNGYM_PRISMS; die Karte wird daraus neu gezeichnet.
#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_effect.h"
#include "field_camera.h"
#include "overworld.h"
#include "random.h"
#include "constants/field_effects.h"
#include "constants/flags.h"
#include "constants/vars.h"

#define MAP_W           23
#define MAP_H           30
#define SAFE_X          11
#define SAFE_Y          28

#define MT_SNOW         0x2AE
#define MT_SNOW_TOP     0x2AF
#define MT_SNOW_MOTIF   0x2B0
#define MT_ARM_ICE      0x2B1
#define MT_ARM_TOP      0x2B2
#define MT_CENTER_ICE   0x2B3
#define MT_BEAM_ARM_H   0x2B8
#define MT_BEAM_ARM_V   0x2B9
#define MT_BEAM_SNOW_H  0x2BA
#define MT_BEAM_SNOW_V  0x2BB
#define MT_BEAM_ARM_X   0x2BC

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
    { 11, 22 },     // 0  Suedarm (Tor 1)
    {  6, 17 },     // 1  SW-Arm unten
    {  6, 15 },     // 2  SW-Arm oben (vereist, Platte 2)
    { 18, 15 },     // 3  SO-Arm oben (Tor 2)
    {  6, 11 },     // 4  NW-Arm oben
    {  6, 13 },     // 5  West-Mitte (Fokus West)
    { 16, 11 },     // 6  NO-Arm oben
    { 16, 13 },     // 7  Ost-Mitte (Fokus Ost)
};
#define NUM_PRISMS ARRAY_COUNT(sPrisms)

struct FirnGate { u8 x, y; u16 flag; };
static const struct FirnGate sGates[] = {
    { 11, 20, FLAG_FIRNGYM_GATE1 },
    { 18,  9, FLAG_FIRNGYM_GATE2 },
    { 11,  6, FLAG_FIRNGYM_GATE3 },
};

#define FOCUS_X     11
#define FOCUS_Y     13
#define BARRIER_Y   24
#define BARRIER_X0  9
#define BARRIER_X1  13
#define ROOM_X0     2
#define ROOM_X1     20
#define BEAM_Y0     7
#define BEAM_Y1     23

#define PLATE1_X    6
#define PLATE1_Y    26
#define PLATE2_X    4
#define PLATE2_Y    8
#define PLATE3_X    18
#define PLATE3_Y    7

static u8 sLitPrisms;       // Bitmaske
static u32 sPrismVisited;   // Bit (Prisma*4 + Richtung): Schleifenschutz
static u8 sFocusIn;         // Bitmaske der Einfallsrichtungen
static u8 sGateHit;         // Bitmaske getroffener Tore

static u32 GetMt(s32 x, s32 y)
{
    return MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);
}

static u16 BaseMt(s32 x, s32 y)
{
    return gMapHeader.mapLayout->map[y * MAP_W + x] & MAPGRID_METATILE_ID_MASK;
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
    return mt == MT_SNOW || mt == MT_SNOW_TOP || mt == MT_SNOW_MOTIF
        || mt == MT_ARM_ICE || mt == MT_ARM_TOP || mt == MT_CENTER_ICE
        || (mt >= MT_BEAM_ARM_H && mt <= MT_BEAM_ARM_X);
}

static bool8 IsArmBase(u16 mt)
{
    return mt == MT_ARM_ICE || mt == MT_ARM_TOP || mt == MT_CENTER_ICE;
}

static void ClearBeams(void)
{
    s32 x, y;
    for (y = BEAM_Y0; y <= BEAM_Y1; y++)
    {
        for (x = ROOM_X0; x <= ROOM_X1; x++)
        {
            u32 mt = GetMt(x, y);
            if (mt >= MT_BEAM_ARM_H && mt <= MT_BEAM_ARM_X)
                SetMt(x, y, BaseMt(x, y), FALSE);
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
        bool8 vert;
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
        if (x < ROOM_X0 || x > ROOM_X1 || y < BEAM_Y0 || y > BEAM_Y1)
            return;
        mt = GetMt(x, y);
        if (!IsBeamFloor(mt))
            return;
        vert = (dir == DIR_N || dir == DIR_S);
        if (IsArmBase(BaseMt(x, y)))
        {
            if ((vert && mt == MT_BEAM_ARM_H) || (!vert && mt == MT_BEAM_ARM_V))
                SetMt(x, y, MT_BEAM_ARM_X, FALSE);
            else if (mt != MT_BEAM_ARM_X)
                SetMt(x, y, vert ? MT_BEAM_ARM_V : MT_BEAM_ARM_H, FALSE);
        }
        else
        {
            if ((vert && mt == MT_BEAM_SNOW_H) || (!vert && mt == MT_BEAM_SNOW_V))
                SetMt(x, y, MT_BEAM_ARM_X, FALSE);
            else if (mt != MT_BEAM_ARM_X)
                SetMt(x, y, vert ? MT_BEAM_SNOW_V : MT_BEAM_SNOW_H, FALSE);
        }
    }
}

// Zeichnet alle Raetsel-Elemente aus den gespeicherten Zustaenden.
static void FirnGym_Redraw(void)
{
    u8 i;
    s32 x;

    // Eisbarriere (Platte 1)
    for (x = BARRIER_X0; x <= BARRIER_X1; x++)
    {
        if (FlagGet(FLAG_FIRNGYM_PLATE1))
            SetMt(x, BARRIER_Y, (x >= 10 && x <= 12) ? MT_ARM_ICE : MT_SNOW, FALSE);
        else
            SetMt(x, BARRIER_Y, MT_BARRIER, TRUE);
    }

    SetMt(PLATE1_X, PLATE1_Y, FlagGet(FLAG_FIRNGYM_PLATE1) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(PLATE2_X, PLATE2_Y, FlagGet(FLAG_FIRNGYM_PLATE2) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(PLATE3_X, PLATE3_Y, FlagGet(FLAG_FIRNGYM_PLATE3) ? MT_PLATE_ON : MT_PLATE, FALSE);
    SetMt(20, 11, FlagGet(FLAG_FIRNGYM_PLATE3) ? MT_LAMP_R : MT_LAMP_R_FROZEN, TRUE);

    // Strahlen berechnen
    ClearBeams();
    sLitPrisms = 0;
    sPrismVisited = 0;
    sFocusIn = 0;
    sGateHit = 0;
    TraceBeam(20, 22, DIR_W);
    TraceBeam( 2, 17, DIR_E);
    TraceBeam( 2, 11, DIR_E);
    if (FlagGet(FLAG_FIRNGYM_PLATE3))
        TraceBeam(20, 11, DIR_W);

    // Zentraler Fokus-Kristall: braucht beide Strahlen (von Westen und Osten kommend)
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
            SetMt(sGates[i].x, sGates[i].y, MT_ARM_ICE, FALSE);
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

// MAP_SCRIPT_ON_LOAD: Karte vor dem ersten Zeichnen aufbauen + Spielstand-Sicherheit.
void FirnGym_OnLoad(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    FirnGym_Redraw();

    // Spielstaende aus der alten 21x33-Arena: liegt die Position ausserhalb oder
    // auf einem blockierten Feld in der neuen 23x30-Schneeflocken-Halle, landet der Spieler am Eingang.
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H
     || MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET))
    {
        gSaveBlock1Ptr->pos.x = SAFE_X;
        gSaveBlock1Ptr->pos.y = SAFE_Y;
    }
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
        for (x = BARRIER_X0; x <= BARRIER_X1; x++)
        {
            SetMt(x, BARRIER_Y, MT_PUDDLE, FALSE);
            if ((x & 1) == 0)
                SpawnSteam(x, BARRIER_Y);
        }
        SpawnSteam(PLATE1_X, PLATE1_Y);
        break;
    case 2:
        SpawnSteam(PLATE2_X, PLATE2_Y);
        SpawnSteam(6, 15);
        SpawnSteam(6, 15);
        SpawnSteam(6, 14);
        break;
    case 3:
        SpawnSteam(PLATE3_X, PLATE3_Y);
        SpawnSteam(20, 11);
        SpawnSteam(19, 11);
        SpawnSteam(20, 10);
        break;
    }
    DrawWholeMapView();
}
