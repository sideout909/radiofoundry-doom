/* GPL-2.0-or-later: compact-engine sound effects through the DP10 speaker. */
#include "i_sound.h"
#include "sounds.h"
#include "s_pcspk.h"
#include "img.h"
#include "dmcdat.h"
#include <stdbool.h>
bool dp10_speaker_init(void);
void dp10_speaker_service(void);
bool dp10_speaker_enabled(void);
void I_InitSound(boolean prefix){(void)prefix;S_PcsInit(img_read,img.sect[DMC_SECT_SOUNDS].off,img.sect[DMC_SECT_SOUNDS].size);dp10_speaker_init();}
void I_UpdateSound(void){S_PcsUpdate();dp10_speaker_service();}
int I_GetSfxLumpNum(sfxinfo_t *s){return (int)(s-S_sfx);}
int I_StartSound(sfxinfo_t *s,int channel,int volume,int separation){(void)volume;(void)separation;return dp10_speaker_enabled()?S_PcsStart((int)(s-S_sfx),channel):-1;}
void I_StopSound(int handle){S_PcsStop(handle);}
boolean I_SoundIsPlaying(int handle){return S_PcsPlaying(handle);}
void I_UpdateSoundParams(int handle,int volume,int separation){(void)handle;(void)volume;(void)separation;}
