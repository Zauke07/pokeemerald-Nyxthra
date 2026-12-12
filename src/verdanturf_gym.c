// Nyxthra: Arena Wiesenflur (Arena 12, Leiter Boris Windhalm)
// Gewaechshaus-Raetsel: Dachluken-Hebel lenken Sonnenlicht auf eine Knospe, deren
// Ranke als Bruecke ueber den Wassergraben waechst (bleibt dauerhaft stehen).
// Drei Bewaesserungs-Ventile heben und senken Hecken-Schleusen. Alle Zustaende
// liegen in VAR_VERDANTGYM_STATE, die Karte wird bei jedem Laden/Aendern komplett
// daraus neu gezeichnet. Ventile lassen sich jederzeit zurueckdrehen, eine Hecke
// hebt sich nie unter dem Spieler (per BFS-Simulator geprueft: kein Softlock).
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "constants/vars.h"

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

// Bits in VAR_VERDANTGYM_STATE
#define BIT_SUN1    (1 << 0)  // Kammer 1: Dachluke offen, Rankenbruecke gewachsen
#define BIT_VALVE1  (1 << 1)  // Kammer 2: Ventil West
#define BIT_VALVE2  (1 << 2)  // Kammer 2: Ventil Ost
#define BIT_VALVE3  (1 << 3)  // Kammer 3: Ventil
#define BIT_SUN2    (1 << 4)  // Kammer 3: Dachluke offen, Rankenbruecke zu Boris

struct SunInfo { u8 leverX, leverY, budX, budY, bridgeX, bridgeTopY; u16 bit; };
static const struct SunInfo sSun[] = {
    {  4, 29, 11, 28, 10, 26, BIT_SUN1 },
    { 16,  9, 11,  9, 10,  7, BIT_SUN2 },
};

struct ValveInfo { u8 x, y; u16 bit; };
static const struct ValveInfo sValves[] = {
    {  4, 20, BIT_VALVE1 },
    { 14, 17, BIT_VALVE2 },
    {  5, 11, BIT_VALVE3 },
};

enum { GATE_A, GATE_B, GATE_C, GATE_D, GATE_COUNT };
struct GateInfo { u8 x, y; };
static const struct GateInfo sGates[GATE_COUNT] = {
    [GATE_A] = {  8, 18 },  // Kammer 2 Mitte: offen bei Ventil West an und Ventil Ost aus
    [GATE_B] = { 10, 16 },  // Kammer 2 Ausgang: offen bei Ventil Ost an
    [GATE_C] = { 13, 10 },  // Kammer 3 Hebelnische: offen bei Ventil an
    [GATE_D] = { 10, 10 },  // Kammer 3 Brueckenweg: offen bei Ventil aus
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
    case GATE_A: return (st & BIT_VALVE1) && !(st & BIT_VALVE2);
    case GATE_B: return (st & BIT_VALVE2) != 0;
    case GATE_C: return (st & BIT_VALVE3) != 0;
    case GATE_D: return !(st & BIT_VALVE3);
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
        // Die Ranke waechst vom Ufer (unten) zum gegenueberliegenden Ufer (oben)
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
    sGrowing = 0;
    sGrowStage = 0;
    VerdantGym_Redraw();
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
