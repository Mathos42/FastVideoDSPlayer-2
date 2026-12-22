#pragma once

#include "../../common/fastVideo.h"
#include "../../common/ipc.h"
#include "fat/ff.h"
#include "fpsAdjust.h"

#define FV_AUDIO_QUEUE_FRAMES 64
#define FV_AUDIO_RING_FRAMES 24
#define MAX_SHUFFLE_FILES 1024 // ~2 Ko en RAM ARM7, suffisant pour la plupart des dossiers

typedef struct
{
    bool audioStarted;
    FIL file;
    fpsa_t fpsa;
    u32 nrKeyFrames;

    int queueReadPtr;
    int queueWritePtr;
    int queueFrameCount;
    int audioFramesNeeded;
    int audioFramesProvided;
    int ringPos;

    // Kept in fast ARM7 IWRAM for adpcm_decompress and hardware sound DMA.
    // Cold buffers (ADPCM input queue, shuffle bag, path strings, FatFs dir
    // scratch) live in .ewram_bss (ARM7 Main RAM) to leave ample stack
    // headroom inside the 80KB IWRAM limit on DS, DSi and 3DS.
    s16 audioRingL[FV_AUDIO_RING_FRAMES][FV_AUDIO_FRAME_SAMPLES] ALIGN(4);
    s16 audioRingR[FV_AUDIO_RING_FRAMES][FV_AUDIO_FRAME_SAMPLES] ALIGN(4);

    u16 shuffleCount;
    u16 shuffleRemaining;
} fv_player7_t;

void fv_init(void);
void fv_main(void);
