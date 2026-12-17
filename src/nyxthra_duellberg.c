#include "global.h"
#include "save.h"
#include "script.h"
#include "sound.h"
#include "constants/songs.h"

// Nyxthra Duellberg: nach einem geschafften 10er-Bereich wird im Ruheraum
// automatisch gespeichert. In den Bereichen selbst ist Speichern gesperrt
// (FLAG_DUELLBERG_ACTIVE, siehe BuildNormalStartMenu in start_menu.c).
void Duellberg_AutoSave(struct ScriptContext *ctx)
{
    TrySavingData(SAVE_NORMAL);
    PlaySE(SE_SAVE);
}
