// Nyxthra: Arena Graphitport (Arena 11, Leiter Hagen Nietfeld)
// Werft-Raetsel: Foerderbaender mit Weichen, Magnetschalter ziehen Stahlcontainer
// auf Schienen in Parkbuchten, ein Magnetkran faehrt die Stahlbruecke ueber die
// Schmelzrinne. Alle Zustaende liegen in VAR_SLATEGYM_STATE, die Karte wird bei
// jedem Laden/Aendern komplett daraus neu gezeichnet. Jeder Schalter laesst sich
// jederzeit wieder umlegen, es gibt keine Sackgassen.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "constants/vars.h"

#define MT_BELT_W           0x281
#define MT_MOLTEN_TOP       0x284
#define MT_MOLTEN_BOTTOM    0x285
#define MT_BRIDGE_TOP       0x286
#define MT_BRIDGE_BOTTOM    0x287
#define MT_RAIL_H_TOP       0x289
#define MT_BAY_H_TOP        0x28C
#define MT_BAY_V            0x28D
#define MT_CONTAINER_H_TOP  0x28F
#define MT_CONTAINER_V      0x290
#define MT_CONTAINER_BELT_W 0x291
#define MT_JUNCTION_N       0x292
#define MT_JUNCTION_W       0x293
#define MT_LEVER_A          0x294
#define MT_LEVER_B          0x295
#define MT_MAGNET_OFF       0x296
#define MT_MAGNET_ON        0x297

// Bits in VAR_SLATEGYM_STATE
#define BIT_JUNCTION1   (1 << 0)  // Halle 1: Weiche nach Norden
#define BIT_CONTAINER1  (1 << 1)  // Halle 1: Container in der Parkbucht
#define BIT_JUNCTION2   (1 << 2)  // Halle 2: Weiche nach Norden
#define BIT_CONTAINER2  (1 << 3)  // Halle 2: Container steht auf dem Band
#define BIT_CONTAINER3  (1 << 4)  // Halle 2: Container in der Parkbucht
#define BIT_CRANE_EAST  (1 << 5)  // Halle 3: Kranweiche zeigt nach Osten
#define BRIDGE_SHIFT    8         // Halle 3: Brueckenposition (x - 4), 4 Bit

#define BRIDGE_X0   4
#define BRIDGE_MID  10
#define BRIDGE_X1   16
#define BRIDGE_STEP 6
#define MOLTEN_Y    8
#define MOLTEN_X0   3
#define MOLTEN_X1   17

enum { SG_MOVE_NONE, SG_MOVE_C1, SG_MOVE_C2, SG_MOVE_C3, SG_MOVE_BRIDGE };

static u8 sMoving;      // was gerade faehrt
static s8 sMovePos;     // aktuelle Position (x bzw. y)
static s8 sMoveTarget;  // Zielposition

struct LeverInfo { u8 x, y; u16 bit; };
static const struct LeverInfo sLevers[] = {
    { 17, 29, BIT_JUNCTION1 },
    {  3, 20, BIT_JUNCTION2 },
    {  3, 11, BIT_CRANE_EAST },
};

static u16 GetState(void)
{
    return VarGet(VAR_SLATEGYM_STATE);
}

static void SetMt(s32 x, s32 y, u16 mt, bool8 impassable)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, mt | (impassable ? MAPGRID_IMPASSABLE : 0));
}

static s32 GetBridgeX(void)
{
    s32 x = BRIDGE_X0 + ((GetState() >> BRIDGE_SHIFT) & 0xF);
    if (x != BRIDGE_X0 && x != BRIDGE_MID && x != BRIDGE_X1)
        x = BRIDGE_X0;
    return x;
}

static void SetBridgeX(s32 x)
{
    u16 v = GetState();
    v &= ~(0xF << BRIDGE_SHIFT);
    v |= ((x - BRIDGE_X0) & 0xF) << BRIDGE_SHIFT;
    VarSet(VAR_SLATEGYM_STATE, v);
}

static bool8 PlayerAt(s32 x, s32 y)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    return player->currentCoords.x - MAP_OFFSET == x && player->currentCoords.y - MAP_OFFSET == y;
}

static void SlateGym_Redraw(void)
{
    u16 st = GetState();
    s32 x, c1, c3, bx;
    u8 i;

    // Halle 1: Weiche + Container auf Schiene (Reihe 24, x10..14)
    SetMt(13, 27, (st & BIT_JUNCTION1) ? MT_JUNCTION_N : MT_JUNCTION_W, FALSE);
    SetMt(13, 28, (st & BIT_JUNCTION1) ? MT_JUNCTION_N : MT_JUNCTION_W, FALSE);
    c1 = (sMoving == SG_MOVE_C1) ? sMovePos : ((st & BIT_CONTAINER1) ? 14 : 10);
    for (x = 10; x <= 14; x++)
    {
        if (x == c1)
            SetMt(x, 24, MT_CONTAINER_H_TOP, TRUE);
        else
            SetMt(x, 24, (x == 14) ? MT_BAY_H_TOP : MT_RAIL_H_TOP, FALSE);
    }

    // Halle 2: Weiche, Stopper-Container (x8, y16/17), Ausgangs-Container (Reihe 15, x7..10)
    SetMt(12, 17, (st & BIT_JUNCTION2) ? MT_JUNCTION_N : MT_JUNCTION_W, FALSE);
    {
        s32 c2 = (sMoving == SG_MOVE_C2) ? sMovePos : ((st & BIT_CONTAINER2) ? 17 : 16);
        SetMt(8, 16, (c2 == 16) ? MT_CONTAINER_V : MT_BAY_V, c2 == 16);
        SetMt(8, 17, (c2 == 17) ? MT_CONTAINER_BELT_W : MT_BELT_W, c2 == 17);
    }
    c3 = (sMoving == SG_MOVE_C3) ? sMovePos : ((st & BIT_CONTAINER3) ? 7 : 10);
    for (x = 7; x <= 10; x++)
    {
        if (x == c3)
            SetMt(x, 15, MT_CONTAINER_H_TOP, TRUE);
        else
            SetMt(x, 15, (x == 7) ? MT_BAY_H_TOP : MT_RAIL_H_TOP, FALSE);
    }

    // Halle 3: Schmelzrinne + Bruecke
    bx = (sMoving == SG_MOVE_BRIDGE) ? sMovePos : GetBridgeX();
    for (x = MOLTEN_X0; x <= MOLTEN_X1; x++)
    {
        if (x == bx)
        {
            SetMt(x, MOLTEN_Y, MT_BRIDGE_TOP, sMoving == SG_MOVE_BRIDGE);
            SetMt(x, MOLTEN_Y + 1, MT_BRIDGE_BOTTOM, sMoving == SG_MOVE_BRIDGE);
        }
        else
        {
            SetMt(x, MOLTEN_Y, MT_MOLTEN_TOP, TRUE);
            SetMt(x, MOLTEN_Y + 1, MT_MOLTEN_BOTTOM, TRUE);
        }
    }

    // Hebel und Magnetschalter
    for (i = 0; i < ARRAY_COUNT(sLevers); i++)
        SetMt(sLevers[i].x, sLevers[i].y, (st & sLevers[i].bit) ? MT_LEVER_B : MT_LEVER_A, TRUE);
    SetMt(17, 25, (st & BIT_CONTAINER1) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
    SetMt(17, 15, (st & BIT_CONTAINER2) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
    SetMt(3, 16, (st & BIT_CONTAINER3) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
    SetMt(17, 11, (GetBridgeX() != BRIDGE_X0) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
}

// MAP_SCRIPT_ON_LOAD
void SlateGym_OnLoad(void)
{
    sMoving = SG_MOVE_NONE;
    SlateGym_Redraw();
}

// gSpecialVar_0x8004 = Hebel 0..2. Legt die Weiche um.
void SlateGym_ToggleLever(void)
{
    u8 i = gSpecialVar_0x8004;
    if (i < ARRAY_COUNT(sLevers))
    {
        VarSet(VAR_SLATEGYM_STATE, GetState() ^ sLevers[i].bit);
        SlateGym_Redraw();
        DrawWholeMapView();
    }
}

// gSpecialVar_0x8004 = Magnet 0..3 (0-2 Container, 3 Brueckenkran).
// Ergebnis: 0 = nichts zu tun (Kran am Anschlag / blockiert), 1 = Fahrt beginnt.
void SlateGym_StartMagnet(void)
{
    u16 st = GetState();
    gSpecialVar_Result = 0;
    sMoving = SG_MOVE_NONE;
    switch (gSpecialVar_0x8004)
    {
    case 0:
        sMovePos = (st & BIT_CONTAINER1) ? 14 : 10;
        sMoveTarget = (st & BIT_CONTAINER1) ? 10 : 14;
        if (PlayerAt(sMoveTarget, 24))
            return;
        VarSet(VAR_SLATEGYM_STATE, st ^ BIT_CONTAINER1);
        sMoving = SG_MOVE_C1;
        break;
    case 1:
        sMovePos = (st & BIT_CONTAINER2) ? 17 : 16;
        sMoveTarget = (st & BIT_CONTAINER2) ? 16 : 17;
        if (PlayerAt(8, sMoveTarget))
            return;
        VarSet(VAR_SLATEGYM_STATE, st ^ BIT_CONTAINER2);
        sMoving = SG_MOVE_C2;
        break;
    case 2:
        sMovePos = (st & BIT_CONTAINER3) ? 7 : 10;
        sMoveTarget = (st & BIT_CONTAINER3) ? 10 : 7;
        if (PlayerAt(sMoveTarget, 15))
            return;
        VarSet(VAR_SLATEGYM_STATE, st ^ BIT_CONTAINER3);
        sMoving = SG_MOVE_C3;
        break;
    case 3:
    {
        s32 bx = GetBridgeX();
        s32 target = bx + ((st & BIT_CRANE_EAST) ? BRIDGE_STEP : -BRIDGE_STEP);
        if (target < BRIDGE_X0 || target > BRIDGE_X1)
            return;
        sMovePos = bx;
        sMoveTarget = target;
        SetBridgeX(target);
        sMoving = SG_MOVE_BRIDGE;
        break;
    }
    default:
        return;
    }
    gSpecialVar_Result = 1;
    SlateGym_Redraw();
    DrawWholeMapView();
}

// Faehrt das aktuelle Teil ein Feld weiter. Ergebnis: 1 = faehrt noch, 0 = angekommen.
void SlateGym_StepMagnet(void)
{
    if (sMoving == SG_MOVE_NONE)
    {
        gSpecialVar_Result = 0;
        return;
    }
    if (sMovePos < sMoveTarget)
        sMovePos++;
    else if (sMovePos > sMoveTarget)
        sMovePos--;
    if (sMovePos == sMoveTarget)
    {
        sMoving = SG_MOVE_NONE;
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }
    SlateGym_Redraw();
    DrawWholeMapView();
}

// Ergebnis: 1 wenn die Bruecke in der Mitte liegt (Weg zu Hagen frei).
void SlateGym_IsBridgeOpen(void)
{
    gSpecialVar_Result = (GetBridgeX() == BRIDGE_MID);
}
