// Nyxthra: Arena Wiesenflur (Arena 12, Leiter Boris Windhalm)
// Botanisches Kreuz-Atrium (Variante C) mit Zentral-Brunnen:
// Dachluken-Hebel lenken Sonnenlicht auf eine Knospe im West- bzw. Ostarm,
// deren Ranke als Bruecke ueber den Teich waechst (bleibt dauerhaft stehen).
// Drei Bewaesserungs-Ventile heben und senken vier Hecken-Schleusen. Alle
// Zustaende liegen in VAR_VERDANTGYM_STATE, die Karte wird bei jedem Laden
// oder Aendern komplett daraus neu gezeichnet. Ventile lassen sich jederzeit
// zurueckdrehen, eine Hecke hebt sich nie unter dem Spieler (per BFS geprueft:
// 0 Softlocks, alle 2 Sonnenhebel und alle 3 Ventile noetig).
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "constants/vars.h"

#define MAP_W               21
#define MAP_H               27
#define SAFE_X              10
#define SAFE_Y              25

#define MT_WATER_TOP        0x280
#define MT_WATER_BOTTOM     0x281
#define MT_BRIDGE_TOP       0x282
#define MT_BRIDGE_BOTTOM    0x283
#define MT_BUD_CLOSED       0x284
#define MT_BUD_OPEN         0x285
#define MT_SUN_LEVER_OFF    0x286
#define MT_SUN_LEVER_ON     0x287
#define MT_VALVE_CLOSED     0x288
#define MT_VALVE_OPEN       0x289
#define MT_GATE_UP          0x28B
#define MT_GATE_DOWN        0x28C

// Bits in VAR_VERDANTGYM_STATE (save-safe unveraendert)
#define BIT_SUN1    (1 << 0)  // Westarm: Dachluke offen, West-Rankenbruecke gewachsen
#define BIT_VALVE1  (1 << 1)  // Eingangshalle: Sued-Ventil (oeffnet Sued-Schleuse ins Atrium)
#define BIT_VALVE2  (1 << 2)  // Westarm Nord: West-Ventil (oeffnet Ostarm, blockiert Nord-Schleuse)
#define BIT_VALVE3  (1 << 3)  // Ostarm Nord: Ost-Ventil (oeffnet Ost-Rueckweg + Nord-Schleuse)
#define BIT_SUN2    (1 << 4)  // Ostarm: Dachluke offen, Ost-Rankenbruecke gewachsen

struct SunInfo { u8 leverX, leverY, budX, budY, bridgeX, bridgeTopY; u16 bit; };
static const struct SunInfo sSun[] = {
    {  2, 16,  4, 14,  3, 12, BIT_SUN1 },
    { 18, 16, 16, 14, 17, 12, BIT_SUN2 },
};

struct ValveInfo { u8 x, y; u16 bit; };
static const struct ValveInfo sValves[] = {
    { 13, 20, BIT_VALVE1 },
    {  2, 10, BIT_VALVE2 },
    { 18, 10, BIT_VALVE3 },
};

enum { GATE_A, GATE_B, GATE_C, GATE_D, GATE_COUNT };
struct GateInfo { u8 x, y; };
static const struct GateInfo sGates[GATE_COUNT] = {
    [GATE_A] = { 10, 18 },  // Sued-Schleuse zum Zentral-Brunnen: offen bei Sued-Ventil an
    [GATE_B] = { 14, 15 },  // Ostarm-Eingang: offen bei West-Ventil an
    [GATE_C] = { 14, 11 },  // Ostarm-Rueckweg zum Brunnen: offen bei Ost-Ventil an
    [GATE_D] = { 10,  8 },  // Nord-Schleuse zum Leiterpodest: offen bei Ost-Ventil an und West-Ventil aus
};

static u8 sGrowing;     // 0 = nichts, 1/2 = Sonnenhebel 1/2 waechst gerade
static u8 sGrowStage;   // 0 Knospe zu, 1 Knospe offen, 2 Ranke unten, 3 fertig

static u16 GetState(void)
{
    return VarGet(VAR_VERDANTGYM_STATE);
}

static bool8 GateOpen(u16 st, u8 gate)
{
    switch (gate)
    {
    case GATE_A: return (st & BIT_VALVE1) != 0;
    case GATE_B: return (st & BIT_VALVE2) != 0;
    case GATE_C: return (st & BIT_VALVE3) != 0;
    case GATE_D: return (st & BIT_VALVE3) && !(st & BIT_VALVE2);
    }
    return FALSE;
}

static void SetMt(s32 x, s32 y, u16 mt, bool8 impassable)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, mt | (impassable ? MAPGRID_IMPASSABLE : 0));
}

static bool8 PlayerAt(s32 x, s32 y)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    return player->currentCoords.x - MAP_OFFSET == x && player->currentCoords.y - MAP_OFFSET == y;
}

static void VerdantGym_Redraw(void)
{
    u16 st = GetState();
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sSun); i++)
    {
        const struct SunInfo *s = &sSun[i];
        u8 stage = (st & s->bit) ? 3 : 0;
        if (sGrowing == i + 1)
            stage = sGrowStage;
        SetMt(s->leverX, s->leverY, (st & s->bit) ? MT_SUN_LEVER_ON : MT_SUN_LEVER_OFF, TRUE);
        SetMt(s->budX, s->budY, stage >= 1 ? MT_BUD_OPEN : MT_BUD_CLOSED, TRUE);
        // Die Ranke waechst vom Suedufer (unten) zum Nordufer (oben)
        SetMt(s->bridgeX, s->bridgeTopY + 1, stage >= 2 ? MT_BRIDGE_BOTTOM : MT_WATER_BOTTOM, stage < 3);
        SetMt(s->bridgeX, s->bridgeTopY, stage >= 3 ? MT_BRIDGE_TOP : MT_WATER_TOP, stage < 3);
    }
    for (i = 0; i < ARRAY_COUNT(sValves); i++)
        SetMt(sValves[i].x, sValves[i].y, (st & sValves[i].bit) ? MT_VALVE_OPEN : MT_VALVE_CLOSED, TRUE);
    for (i = 0; i < GATE_COUNT; i++)
    {
        bool8 open = GateOpen(st, i);
        SetMt(sGates[i].x, sGates[i].y, open ? MT_GATE_DOWN : MT_GATE_UP, !open);
    }
}

// MAP_SCRIPT_ON_LOAD
void VerdantGym_OnLoad(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    sGrowing = 0;
    sGrowStage = 0;
    VerdantGym_Redraw();

    // Spielstaende aus der alten 21x37-Arena: liegt die Position ausserhalb oder
    // auf einem blockierten Feld im neuen Kreuz-Atrium, landet der Spieler am Eingang.
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H
     || MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET))
    {
        gSaveBlock1Ptr->pos.x = SAFE_X;
        gSaveBlock1Ptr->pos.y = SAFE_Y;
    }
}

// gSpecialVar_0x8004 = Sonnenhebel 0..1. Ergebnis: 1 = Dachluke oeffnet sich, 0 = schon offen.
void VerdantGym_StartSun(void)
{
    u8 i = gSpecialVar_0x8004;
    u16 st = GetState();
    gSpecialVar_Result = 0;
    if (i >= ARRAY_COUNT(sSun) || (st & sSun[i].bit))
        return;
    VarSet(VAR_VERDANTGYM_STATE, st | sSun[i].bit);
    sGrowing = i + 1;
    sGrowStage = 0;
    gSpecialVar_Result = 1;
    VerdantGym_Redraw();
    DrawWholeMapView();
}

// Laesst die Ranke eine Stufe weiterwachsen. Ergebnis: 1 = waechst noch, 0 = fertig.
void VerdantGym_StepGrow(void)
{
    if (sGrowing == 0)
    {
        gSpecialVar_Result = 0;
        return;
    }
    sGrowStage++;
    if (sGrowStage >= 3)
    {
        sGrowing = 0;
        sGrowStage = 0;
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }
    VerdantGym_Redraw();
    DrawWholeMapView();
}

// gSpecialVar_0x8004 = Ventil 0..2. Ergebnis: 1 = umgelegt, 0 = blockiert
// (eine Hecke wuerde sich unter dem Spieler heben).
void VerdantGym_ToggleValve(void)
{
    u8 i = gSpecialVar_0x8004, g;
    u16 st = GetState(), next;
    gSpecialVar_Result = 0;
    if (i >= ARRAY_COUNT(sValves))
        return;
    next = st ^ sValves[i].bit;
    for (g = 0; g < GATE_COUNT; g++)
    {
        if (GateOpen(st, g) && !GateOpen(next, g) && PlayerAt(sGates[g].x, sGates[g].y))
            return;
    }
    VarSet(VAR_VERDANTGYM_STATE, next);
    gSpecialVar_Result = 1;
    VerdantGym_Redraw();
    DrawWholeMapView();
}

// Ergebnis: 1 wenn das Ventil gerade geoeffnet ist (fuer die Textausgabe).
void VerdantGym_IsValveOpen(void)
{
    u8 i = gSpecialVar_0x8004;
    gSpecialVar_Result = (i < ARRAY_COUNT(sValves)) && (GetState() & sValves[i].bit);
}
