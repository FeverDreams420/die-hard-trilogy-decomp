#include "common.h"
#include "psyq/libspu.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"

void restoreVolumes(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.cd.volume.left = lerp12(0, 0x3FFF, gSaveData->musicVolume);
    attr.cd.volume.right = lerp12(0, 0x3FFF, gSaveData->musicVolume);
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void muteSound(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0;
    attr.mvol.right = 0;
    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void muteCdAudio(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void restoreMasterVolume(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.mask = 0x3;
    SpuSetCommonAttr(&attr);
}
