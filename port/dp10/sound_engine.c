/* GPL-2.0-or-later: Doom effects through the DP10 speaker. */
#include "i_sound.h"
#include "sounds.h"
#include "s_pcspk.h"
#include "img.h"
#include "dmcdat.h"
#include "spi_read.h"
#include <stdbool.h>
#include <stdint.h>
#define PACK_BASE 0xc00000u
#define PACK_SIZE 0x80000u
#define HEADER_SIZE (16u + DMC_NUMSFX * 8u)
bool dp10_speaker_init(void);
void dp10_speaker_service(void);
void dp10_speaker_play_pcm(uint32_t address,uint32_t length);
void snd_stop(void);
bool snd_busy(void);
static bool have_pack, digital;
static int digital_channel;
static uint32_t u32(const uint8_t *b){return (uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;}
void I_InitSound(boolean prefix){
    (void)prefix;
    S_PcsInit(img_read,img.sect[DMC_SECT_SOUNDS].off,img.sect[DMC_SECT_SOUNDS].size);
    uint8_t h[16]; const char magic[]="DP10SFX1";
    have_pack=dp10_spi_read(0,PACK_BASE,h,sizeof(h));
    for(unsigned i=0;i<8 && have_pack;++i)if(h[i]!=(uint8_t)magic[i])have_pack=false;
    if(have_pack && (u32(h+8)!=DMC_NUMSFX || u32(h+12)!=PACK_SIZE))have_pack=false;
    dp10_speaker_init();
}
void I_UpdateSound(void){if(!digital)S_PcsUpdate();dp10_speaker_service();}
int I_GetSfxLumpNum(sfxinfo_t *s){return (int)(s-S_sfx);}
int I_StartSound(sfxinfo_t *s,int channel,int volume,int separation){
    (void)volume;(void)separation;
    int id=(int)(s-S_sfx);
    if(have_pack && id>=0 && id<DMC_NUMSFX){
        uint8_t entry[8];
        if(dp10_spi_read(0,PACK_BASE+16u+(unsigned)id*8u,entry,sizeof(entry))){
            uint32_t offset=u32(entry),length=u32(entry+4);
            if(offset>=HEADER_SIZE && offset<PACK_SIZE && length && length<=PACK_SIZE-offset){
                S_PcsStop(channel);digital=true;digital_channel=channel;
                dp10_speaker_play_pcm(PACK_BASE+offset,length);return channel;
            }
        }
    }
    digital=false;return S_PcsStart(id,channel);
}
void I_StopSound(int handle){if(digital){if(handle==digital_channel)snd_stop();}else S_PcsStop(handle);}
boolean I_SoundIsPlaying(int handle){return digital?(handle==digital_channel && snd_busy()):S_PcsPlaying(handle);}
void I_UpdateSoundParams(int handle,int volume,int separation){(void)handle;(void)volume;(void)separation;}
