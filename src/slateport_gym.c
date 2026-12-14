// Nyxthra: Arena Graphitport (Arena 11, Leiter Hagen Nietfeld)
// Grundriss "Schmelzofen-Kreuz": Mittelhalle mit Giessgrube und Foerderbaendern,
// West- und Ostkammer hinter Container-Schleusen, Nordarm ueber den Schmelzgraben
// in den Giesssaal. Weichenhebel lenken die Baender, Magnetschalter ziehen
// Stahlcontainer auf Schienen in Parkbuchten, ein Magnetkran faehrt die
// Stahlbruecke ueber den Schmelzgraben. Alle Zustaende liegen in
// VAR_SLATEGYM_STATE, die Karte wird bei jedem Laden/Aendern komplett daraus
// neu gezeichnet. Jeder Schalter laesst sich jederzeit wieder umlegen.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "field_camera.h"
#include "constants/vars.h"

#define MT_MOLTEN_TOP       0x284
#define MT_MOLTEN_BOTTOM    0x285
#define MT_BRIDGE_TOP       0x286
#define MT_BRIDGE_BOTTOM    0x287
#define MT_RAIL_H_TOP       0x289
#define MT_RAIL_V           0x28A
#define MT_BAY_H_TOP        0x28C
#define MT_BAY_V            0x28D
#define MT_CONTAINER_H_TOP  0x28F
#define MT_CONTAINER_V      0x290
#define MT_JUNCTION_N       0x292
#define MT_JUNCTION_W       0x293
#define MT_LEVER_A          0x294
#define MT_LEVER_B          0x295
#define MT_MAGNET_OFF       0x296
#define MT_MAGNET_ON        0x297
#define MT_JUNCTION_E       0x29D

// Bits in VAR_SLATEGYM_STATE
#define BIT_JUNCTION1   (1 << 0)  // Weiche 1 (Grube, unten): 0 = West, 1 = Nord
#define BIT_CONTAINER1  (1 << 1)  // Westschleuse offen (Container in der Bucht)
#define BIT_JUNCTION2   (1 << 2)  // Weiche 2 (Grube, oben): 0 = Ost, 1 = Nord
#define BIT_CONTAINER2  (1 << 3)  // Ostschleuse offen (Container in der Bucht)
#define BIT_CONTAINER3  (1 << 4)  // Nordtor offen (Container in der Bucht)
#define BIT_CRANE_EAST  (1 << 5)  // Kranweiche zeigt nach Osten
#define BRIDGE_SHIFT    8         // Brueckenposition (x - BRIDGE_X0), 4 Bit

#define BRIDGE_X0   9
#define BRIDGE_MID  14
#define BRIDGE_X1   19
#define BRIDGE_STEP 5
#define MOLTEN_Y    6
#define MOLTEN_X0   8
#define MOLTEN_X1   20

#define JUNCTION1_X 14
#define JUNCTION1_Y 17
#define JUNCTION2_X 14
#define JUNCTION2_Y 14

// Sicherer Platz fuer alte Spielstaende (Eingang)
#define SAFE_X 14
#define SAFE_Y 26

enum { SG_MOVE_NONE, SG_MOVE_C1, SG_MOVE_C2, SG_MOVE_C3, SG_MOVE_BRIDGE };

static u8 sMoving;      // was gerade faehrt
static s8 sMovePos;     // aktuelle Position (x bzw. y)
static s8 sMoveTarget;  // Zielposition

struct LeverInfo { u8 x, y; u16 bit; };
static const struct LeverInfo sLevers[] = {
    { 12, 21, BIT_JUNCTION1 },
    { 25, 16, BIT_JUNCTION2 },
    {  3, 15, BIT_CRANE_EAST },
};

// Container auf Schienen: vertical = Schiene senkrecht (fest x), sonst waagerecht (fest y)
struct ContainerInfo { u8 fixed, block, bay; bool8 vertical; u16 bit; u8 move; };
static const struct ContainerInfo sContainers[] = {
    {  8, 20, 22, TRUE,  BIT_CONTAINER1, SG_MOVE_C1 },  // Westschleuse
    { 20, 20, 22, TRUE,  BIT_CONTAINER2, SG_MOVE_C2 },  // Ostschleuse
    { 10, 14, 17, FALSE, BIT_CONTAINER3, SG_MOVE_C3 },  // Nordtor
};

struct MagnetInfo { u8 x, y; };
static const struct MagnetInfo sMagnets[] = {
    {  3, 19 },
    { 25, 19 },
    { 10, 12 },
    { 20,  8 },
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

static s32 ContainerPos(u8 i)
{
    const struct ContainerInfo *c = &sContainers[i];
    if (sMoving == c->move)
        return sMovePos;
    return (GetState() & c->bit) ? c->bay : c->block;
}

static void SlateGym_Redraw(void)
{
    u16 st = GetState();
    s32 p, pos, bx;
    u8 i;

    // Foerderband-Weichen in der Giessgrube
    SetMt(JUNCTION1_X, JUNCTION1_Y, (st & BIT_JUNCTION1) ? MT_JUNCTION_N : MT_JUNCTION_W, FALSE);
    SetMt(JUNCTION2_X, JUNCTION2_Y, (st & BIT_JUNCTION2) ? MT_JUNCTION_N : MT_JUNCTION_E, FALSE);

    // Container-Schleusen
    for (i = 0; i < ARRAY_COUNT(sContainers); i++)
    {
        const struct ContainerInfo *c = &sContainers[i];
        pos = ContainerPos(i);
        for (p = c->block; p <= c->bay; p++)
        {
            if (c->vertical)
            {
                if (p == pos)
                    SetMt(c->fixed, p, MT_CONTAINER_V, TRUE);
                else
                    SetMt(c->fixed, p, (p == c->bay) ? MT_BAY_V : MT_RAIL_V, FALSE);
            }
            else
            {
                if (p == pos)
                    SetMt(p, c->fixed, MT_CONTAINER_H_TOP, TRUE);
                else
                    SetMt(p, c->fixed, (p == c->bay) ? MT_BAY_H_TOP : MT_RAIL_H_TOP, FALSE);
            }
        }
    }

    // Schmelzgraben + Bruecke
    bx = (sMoving == SG_MOVE_BRIDGE) ? sMovePos : GetBridgeX();
    for (p = MOLTEN_X0; p <= MOLTEN_X1; p++)
    {
        if (p == bx)
        {
            SetMt(p, MOLTEN_Y, MT_BRIDGE_TOP, sMoving == SG_MOVE_BRIDGE);
            SetMt(p, MOLTEN_Y + 1, MT_BRIDGE_BOTTOM, sMoving == SG_MOVE_BRIDGE);
        }
        else
        {
            SetMt(p, MOLTEN_Y, MT_MOLTEN_TOP, TRUE);
            SetMt(p, MOLTEN_Y + 1, MT_MOLTEN_BOTTOM, TRUE);
        }
    }

    // Hebel und Magnetschalter
    for (i = 0; i < ARRAY_COUNT(sLevers); i++)
        SetMt(sLevers[i].x, sLevers[i].y, (st & sLevers[i].bit) ? MT_LEVER_B : MT_LEVER_A, TRUE);
    for (i = 0; i < ARRAY_COUNT(sContainers); i++)
        SetMt(sMagnets[i].x, sMagnets[i].y, (st & sContainers[i].bit) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
    SetMt(sMagnets[3].x, sMagnets[3].y, (GetBridgeX() != BRIDGE_X0) ? MT_MAGNET_ON : MT_MAGNET_OFF, TRUE);
}

// MAP_SCRIPT_ON_LOAD
void SlateGym_OnLoad(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    sMoving = SG_MOVE_NONE;
    SlateGym_Redraw();

    // Spielstaende aus der alten Arena: steht der Spieler auf einem Feld, das es
    // im neuen Grundriss nicht mehr gibt (Wand, Schmelze, Band), geht es zum Eingang.
    if (MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET)
     || MetatileBehavior_IsForcedMovementTile(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET)))
    {
        gSaveBlock1Ptr->pos.x = SAFE_X;
        gSaveBlock1Ptr->pos.y = SAFE_Y;
    }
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
    u8 i = gSpecialVar_0x8004;
    gSpecialVar_Result = 0;
    sMoving = SG_MOVE_NONE;
    if (i < ARRAY_COUNT(sContainers))
    {
        const struct ContainerInfo *c = &sContainers[i];
        sMovePos = (st & c->bit) ? c->bay : c->block;
        sMoveTarget = (st & c->bit) ? c->block : c->bay;
        if (c->vertical ? PlayerAt(c->fixed, sMoveTarget) : PlayerAt(sMoveTarget, c->fixed))
            return;
        VarSet(VAR_SLATEGYM_STATE, st ^ c->bit);
        sMoving = c->move;
    }
    else if (i == 3)
    {
        s32 bx = GetBridgeX();
        s32 target = bx + ((st & BIT_CRANE_EAST) ? BRIDGE_STEP : -BRIDGE_STEP);
        if (target < BRIDGE_X0 || target > BRIDGE_X1)
            return;
        sMovePos = bx;
        sMoveTarget = target;
        SetBridgeX(target);
        sMoving = SG_MOVE_BRIDGE;
    }
    else
    {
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
