/* GPL-2.0-or-later: deliberately silent, no-save DP10 runtime for first game. */
#include "doomtype.h"
#include "i_sound.h"
#include "dmc_fw.h"
#include "fe.h"
#include "pad.h"
#include "platform.h"
#include <stdint.h>
int dmc_render=1;
dmc_set_t dmc_set={.sound=SND_OFF};
volatile pad_t dmc_pad;
int II_PadAxis(int value,int maximum){(void)value;(void)maximum;return 0;}
void I_Tactile(int on,int off,int total){(void)on;(void)off;(void)total;}
int settings_save(const void *data,uint32_t size,uint16_t version){(void)data;(void)size;(void)version;return -1;}
#ifdef DP10_ENABLE_SAVE
/* Change when save state layout or RAM addresses change. */
const volatile uint8_t dmc_build_id[20]="DPE1SV01";
#else
int G_SaveUsable(void){return SAVE_ENOFILE;}
int G_SaveHeader(int slot,dmc_save_hdr_t *header){(void)slot;(void)header;return SAVE_ENOFILE;}
int G_SaveCheck(int slot,dmc_save_hdr_t *header){(void)slot;(void)header;return SAVE_ENOFILE;}
int G_SaveWrite(int slot,int flags){(void)slot;(void)flags;return SAVE_ENOFILE;}
int G_SaveRestore(int slot,int flags){(void)slot;(void)flags;return SAVE_ENOFILE;}
#endif
int dmc_demo_open(const char *name,uint32_t *size){(void)name;(void)size;return -1;}
void dmc_demo_read(uint32_t offset,void *dst,uint32_t size){(void)offset;(void)dst;(void)size;}
