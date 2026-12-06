# Nyxthra: Flags für neue Trainer

Der alte Trainer-Flag-Block (`TRAINER_FLAGS_START` = 0x500, 3598 Bits) bleibt **unverändert**.
Würde man `MAX_TRAINERS_COUNT` einfach erhöhen, würden sich `SYSTEM_FLAGS`, Orden-Flags usw.
verschieben und alte Spielstände wären kaputt.

## Lösung
* `TRAINER_FLAGS_LEGACY_COUNT` = 3598: IDs darunter nutzen wie bisher den Flag-Block.
* ID 3597 (`TRAINER_NYX_FIRST`) nutzt den letzten, bisher freien Slot im alten Block.
* IDs ab 3598 speichern ihr „besiegt“-Bit in `VAR_NYX_TRAINER_BITS_0..5`
  (ehemals `VAR_UNUSED_0x40FA..0x40FF`, in alten Spielständen immer 0) → Platz für 96 Trainer.
* `HasTrainerBeenFought`, `SetTrainerFlag`, `ClearTrainerFlag` und die Kampf-Skripte
  (`trainerbattle`, `checktrainerflag`, `settrainerflag`, `cleartrainerflag`) gehen alle über
  `Nyx_TrainerFlagGet/Set` in `src/battle_setup.c`.
* `MAX_TRAINERS_COUNT` = 3598 + 96. Davon hängen nur die Partner-IDs (`TRAINER_PARTNER(x)`) ab,
  die nicht im Spielstand liegen.

## Neuen Trainer anlegen
1. In `include/constants/opponents.h` eine neue Konstante `TRAINER_NYX_...` = `TRAINER_NYX_FIRST + n`
   anlegen und `NYX_NEW_TRAINERS_COUNT` erhöhen (max. 97).
2. Team in `src/data/trainers.party` eintragen.
3. Ganz normal mit `trainerbattle_single` usw. verwenden.
