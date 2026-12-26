#include "game.h"

/* WHAT IT DOES: Copies the settings of a blend mode into a render state.
 * HOW: Copies the opacity, the two factors and the mark for the sorting by depth. The numbers
 *      of the bits of the device are not needed there.
 * Entry: the blend setting, which may be 0, and the render state.
 * Exit: the render state has the settings. */
/* @implements 0x006ACB60 ff7 CopyBlendModeToState */
void CopyBlendModeToState(BlendModeSetting *blendSetting, RenderStateForm *renderState)
{
    if (blendSetting) {
        renderState->blendSpareValue = blendSetting->spareValue;
        renderState->blendAlpha = blendSetting->opacity;
        renderState->sourceBlend = blendSetting->sourceFactor;
        renderState->targetBlend = blendSetting->targetFactor;
        renderState->sortsByDepth = blendSetting->depthSorted;
    }
}

/* WHAT IT DOES: Asks the driver in use for the settings of a blend mode.
 * HOW: Calls the function in the driver table.
 * Entry: number of the blend mode and the graphics record.
 * Exit: returns the blend setting, or 0 when the driver has none. */
/* @implements 0x006ACBA7 ff7 GetDriverBlendMode */
BlendModeSetting *GetDriverBlendMode(void *blendMode, GraphicsState *graphics)
{
    DriverTable *driver;

    driver = GetDriverTable(graphics);
    return (BlendModeSetting *)((int (*)(int, int))driver->getBlendSettings)((int)blendMode, (int)graphics);
}
