#include "game.h"

/* WHAT IT DOES: Finds the first blend setting of a list that the device can do.
 * HOW: The device has to know both factors. A setting that leaves out pixels needs a device
 *      that can do that, any other one that blends flat faces.
 * Entry: number of settings, the settings, and the graphics record with the abilities of the
 *        device.
 * Exit: returns the setting, or 0 when the device can do none. */
/* @implements 0x006AD8B0 ff7 FindBlendSettingForDevice */
BlendModeSetting *FindBlendSettingForDevice(int settingCount, BlendModeSetting *settings, BlendAbilities *graphics)
{
    int index;
    int theFound;
    BlendModeSetting *blendSetting;

    theFound = 0;
    blendSetting = settings;
    for (index = 0; index < settingCount; index++) {
        if (blendSetting->sourceFactorBit & graphics->sourceFactorBits && blendSetting->targetFactorBit & graphics->targetFactorBits) {
            if (blendSetting->stippled) {
                if (graphics->shadeBlendBits & 4) {
                    theFound = 1;
                    break;
                }
            } else if (graphics->shadeBlendBits & 1) {
                theFound = 1;
                break;
            }
        }
        *(int *)&blendSetting += 36;
    }
    if (!theFound) {
        blendSetting = 0;
    }
    return blendSetting;
}

/* WHAT IT DOES: Finds the first setting of a blend mode that the device can do.
 * HOW: A table gives the list of settings for the mode and their number, in the order they are
 *      tried. Mode 4, no blending, has no list.
 * Entry: number of the blend mode and the graphics record.
 * Exit: returns the setting, or 0 when the mode has none or the device can do none. */
/* @implements 0x006AD95F ff7 FindSupportedBlendMode */
BlendModeSetting *FindSupportedBlendMode(int blendMode, BlendAbilities *graphics)
{
    BlendModeSetting *settingList;
    int settingCount;
    BlendModeSetting *blendSetting;

    blendSetting = 0;
    settingCount = blendSettingCounts[blendMode];
    settingList = (BlendModeSetting *)blendSettingLists[blendMode];
    if (settingList) {
        blendSetting = FindBlendSettingForDevice(settingCount, settingList, graphics);
    }
    return blendSetting;
}
