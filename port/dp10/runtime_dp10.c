/* GPL-2.0-or-later: deliberately silent, no-save DP10 runtime for first game. */
#include "doomtype.h"
#include "i_sound.h"
#include "dmc_fw.h"
#include "fe.h"
#include "pad.h"
#include <stdint.h>
int dmc_render=1;
dmc_set_t dmc_set;
volatile pad_t dmc_pad;
int II_PadAxis(int value,int maximum){(void)value;(void)maximum;return 0;}
void I_Tactile(int on,int off,int total){(void)on;(void)off;(void)total;}
void I_InitSound(boolean prefix){(void)prefix;}
void I_UpdateSound(void){}
int I_GetSfxLumpNum(sfxinfo_t *s){(void)s;return 0;}
int I_StartSound(sfxinfo_t *s,int channel,int volume,int separation){(void)s;(void)volume;(void)separation;return channel;}
void I_StopSound(int handle){(void)handle;}
boolean I_SoundIsPlaying(int handle){(void)handle;return false;}
void I_UpdateSoundParams(int handle,int volume,int separation){(void)handle;(void)volume;(void)separation;}
void snd_volume(int volume){(void)volume;}
int settings_save(const void *data,uint32_t size,uint16_t version){(void)data;(void)size;(void)version;return -1;}
int G_SaveUsable(void){return SAVE_ENOFILE;}
int G_SaveHeader(int slot,dmc_save_hdr_t *header){(void)slot;(void)header;return SAVE_ENOFILE;}
int G_SaveCheck(int slot,dmc_save_hdr_t *header){(void)slot;(void)header;return SAVE_ENOFILE;}
int G_SaveWrite(int slot,int flags){(void)slot;(void)flags;return SAVE_ENOFILE;}
int G_SaveRestore(int slot,int flags){(void)slot;(void)flags;return SAVE_ENOFILE;}
int dmc_demo_open(const char *name,uint32_t *size){(void)name;(void)size;return -1;}
void dmc_demo_read(uint32_t offset,void *dst,uint32_t size){(void)offset;(void)dst;(void)size;}
