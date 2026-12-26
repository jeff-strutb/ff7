#include "game.h"

/* WHAT IT DOES: Takes the buttons of the coaster: the sight, the beam and the pause.
 * HOW: The arrows move the sight by ten points a step, within 320 by 240. While circle is held
 *      the power of the beam goes down by one a step to no less than 8, and every other step is
 *      a shot, with the next of three pictures of the beam. Else the power comes back by one a
 *      step, up to 128. Start stops the ride and lets it go on, with a sound. In a test mode,
 *      which is never switched on, the buttons change the depths of the darkness, the speed and
 *      three values that nothing reads.
 * Entry: nothing.
 * Exit: nothing; the state of the sight, the beam and the pause is changed. */
/* @implements 0x005EE0C0 ff7 ReadCoasterButtons */
void ReadCoasterButtons(void)
{
    if (!coasterIsPaused) {
        sightDirection = 0;
        coasterSpareButton = 0;
        if (AreButtonsHeld(0x8000)) {
            sightDirection = 4;
        }
        if (AreButtonsHeld(0x2000)) {
            sightDirection = 6;
        }
        if (AreButtonsHeld(0x1000)) {
            sightDirection = 8;
            if (AreButtonsHeld(0x8000)) {
                sightDirection = 7;
            }
            if (AreButtonsHeld(0x2000)) {
                sightDirection = 9;
            }
        }
        if (AreButtonsHeld(0x4000)) {
            sightDirection = 2;
            if (AreButtonsHeld(0x8000)) {
                sightDirection = 1;
            }
            if (AreButtonsHeld(0x2000)) {
                sightDirection = 3;
            }
        }
        if (normalPlay == 1) {
            if (AreButtonsHeld(0x4000)) {
                sightY += 10;
            }
            if (AreButtonsHeld(0x1000)) {
                sightY -= 10;
            }
            if (AreButtonsHeld(0x8000)) {
                sightX -= 10;
            }
            if (AreButtonsHeld(0x2000)) {
                sightX += 10;
            }
            shotFired = 0;
            if (AreButtonsHeld(32)) {
                SetBeamSound(beamPower);
                beamIsHeld = 1;
                if (beamPower > 8) {
                    beamPower--;
                }
                if (!shotDelay) {
                    shotDelay = 1;
                    shotFired = 1;
                    beamPicture++;
                    beamPicture = beamPicture % 3;
                } else {
                    shotDelay--;
                }
            } else {
                if (beamIsHeld) {
                    SetBeamSound(0);
                    beamIsHeld = 0;
                }
                if (beamPower < 128) {
                    beamPower++;
                }
            }
            if (sightX > 320) {
                sightX = 320;
            }
            if (sightX < 0) {
                sightX = 0;
            }
            if (sightY > 240) {
                sightY = 240;
            }
            if (sightY < 0) {
                sightY = 0;
            }
        }
        if (!normalPlay) {
            if (AreButtonsHeld(0x4000)) {
                darknessEnd -= 10;
            }
            if (AreButtonsHeld(0x1000)) {
                darknessEnd += 10;
            }
            if (AreButtonsHeld(0x8000)) {
                darknessStart -= 10;
            }
            if (AreButtonsHeld(0x2000)) {
                darknessStart += 10;
            }
            if (AreButtonsHeld(64)) {
                testValueZ -= 100;
            }
            if (AreButtonsHeld(16)) {
                testValueZ += 100;
            }
            if (AreButtonsHeld(128)) {
                testValueX -= 100;
            }
            if (AreButtonsHeld(32)) {
                testValueX += 100;
            }
            if (AreButtonsHeld(8)) {
                testValueY -= 100;
            }
            if (AreButtonsHeld(2)) {
                testValueY += 100;
            }
            if (AreButtonsHeld(4)) {
                rideSpeed += 0x400;
            }
            if (AreButtonsHeld(1) && rideSpeed > 0x3ff) {
                rideSpeed -= 0x400;
            }
            if (AreButtonsHeld(0x800)) {
                rideSpeed = 0;
            }
        }
    }
    if (AreButtonsHeld(0x800)) {
        startHeldTime++;
    } else {
        startHeldTime = 0;
    }
    if (startHeldTime == 1) {
        if (coasterIsPaused == 1) {
            coasterIsPaused = 0;
        } else {
            coasterIsPaused = 1;
        }
        PlayCoasterSound(59);
    }
}
