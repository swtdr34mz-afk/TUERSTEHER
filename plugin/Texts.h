/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "THRESHOLD", u8"Who is not loud enough does not get in, step or no step. OFF: everybody." },
    { "ATTACK", u8"How fast the door opens." },
    { "HOLD", u8"How long it stays open within a step." },
    { "RELEASE", u8"How fast it closes." },
    { "FLOOR", u8"What is still heard through the closed door." },
    { "SWING", u8"The first of two steps longer, the second shorter." },
    { "RATE", u8"How long a step is: 1/16 is one bar for all sixteen." },
    { "MIX", u8"Dry to wet." },
    { "STEP", u8"Lit: the door opens. Click to switch, drag to paint." },
    { "DISPLAY", u8"The door. Below it the steps running by." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A gate with a guest list: sixteen steps in time with the song open and close it.", u8"" },
    { 'H', u8"In the club in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a pad or a held chord (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Press play and click the steps." },
    { 'R', u8"STEP 3", u8"RELEASE longer for softer, shorter for harder chops." },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"It follows the song position, so the pattern always starts with the bar. Stopped, you can still play through it live: the pattern begins with your first sound and rests after a bar of silence.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
