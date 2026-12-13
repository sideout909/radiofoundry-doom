/* GPL-2.0-or-later: experimental PC-speaker effects via DP10 PCM speaker. */
#include "sound_synth.h"
#include "volume_dp10.h"
#include "spi_read.h"
#include <stdbool.h>
#include <stdint.h>
#define R(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define B 0x14100000u
#define AUDIO 0x11000080u
#define ADC 0x140d0000u
#define FIFO ((volatile uint8_t *)(uintptr_t)0x16000980u)
#define CODEC ((volatile uint8_t *)(uintptr_t)0x160009c0u)
#define LIMIT 192u
static uint8_t tones[LIMIT];
static dp10_synth synth;
static bool ready,playing;
static bool digital;
static uint32_t pcm_address, pcm_left;
static void serial(const char *s){while(*s){unsigned n=1000000;while(!(R(0x1403007cu)&2u)&&--n){}if(!n)return;R(0x14030000u)=(uint8_t)*s++;}}
static bool rf_off(void){return !(R(0x11000408u)&0x80u) && !(R(0x11000560u)&1u) && !((R(B)&R(B+4))&((1u<<3)|(1u<<23)));}
static bool delay_ticks(uint32_t ticks){uint32_t start=R(0x14000018u),limit=12000000u;while(start-R(0x14000018u)<ticks && --limit){}return limit!=0;}
bool dp10_speaker_init(void){
    if(!rf_off() || (R(AUDIO)&0xf0u)){serial("AUDIO REFUSED: state guard\r\n");return false;}
    volatile uint8_t *c=CODEC;
    const uint8_t offsets[]={0x08,0x0d,0x12,0x13,0x1f};uint8_t saved[5];
    for(unsigned i=0;i<5;++i)saved[i]=c[offsets[i]];
    uint32_t reset=R(0x11000000u),line=R(0x11000088u),dr=R(B),ddr=R(B+4),audio=R(AUDIO);
    c[0x12]|=3u;R(0x11000000u)&=~0x10u;
    if(!delay_ticks(84000u*5u))goto fail;
    c[0x12]&=(uint8_t)~1u;
    if(!delay_ticks(84000u*10u))goto fail;
    c[0x12]&=(uint8_t)~2u;c[0x13]=0x40;c[0x08]=0xc0;c[0x0d]&=(uint8_t)~0x10u;
    unsigned n=2000000;while((R(0x11000088u)&0x80000000u)&&--n){}
    if(!n){serial("AUDIO REFUSED: lineout timeout\r\n");goto fail;}
    c[0x0d]&=(uint8_t)~0x80u;c[0x1f]=0x87u;
    R(0x11000088u)=(R(0x11000088u)&0x7fffffffu)|1u;
    R(B)=(R(B)&~((1u<<13)|(1u<<14)|(1u<<21)))|(1u<<14);
    R(B+4)|=(1u<<13)|(1u<<14)|(1u<<21);
    R(B)|=1u<<13;
    if(!delay_ticks(84000u*10u))goto fail;
    R(B)&=~(1u<<14); /* B21 low: tested DMR speaker route. */
    R(AUDIO)=(R(AUDIO)&0x7fffffffu)|0x80u;
    R(ADC)=0;
    ready=true;serial("AUDIO READY: speaker effects, ADC1 volume\r\n");return true;
fail:
    const uint32_t pins=(1u<<13)|(1u<<14)|(1u<<21);
    R(AUDIO)=audio&0x7fffffffu;R(B)=(R(B)&~pins)|(dr&pins);
    R(B+4)=(R(B+4)&~pins)|(ddr&pins);R(0x11000088u)=line&0x7fffffffu;
    for(unsigned i=0;i<5;++i)c[offsets[i]]=saved[i];
    R(0x11000000u)=(R(0x11000000u)&~0x10u)|(reset&0x10u);
    serial("AUDIO INIT FAILED\r\n");return false;
}
static uint32_t volume(void){
    const uint32_t bit=2u;
    R(ADC+0x24)=bit;R(ADC+8)=0x10000u|bit;R(ADC+0x28)=0xa20u;R(ADC+0x0c)=bit;R(ADC+0x14)=1;
    unsigned n=200000;while(!(R(ADC+0x0c)&bit)&&--n){}
    uint32_t raw=n?((R(ADC+0x30)>>16)&0x3ffu):0;R(ADC+0x0c)=bit;
    return raw>511?511:raw;
}
void snd_volume(int value){(void)value;}
void snd_play(const uint8_t *data,uint32_t n){
    if(!ready || !data || !n){playing=false;return;}
    if(n>LIMIT)n=LIMIT;
    for(uint32_t i=0;i<n;++i)tones[i]=data[i];
    dp10_synth_start(&synth,tones,n);digital=false;playing=true;
}
void dp10_speaker_play_pcm(uint32_t address,uint32_t length){
    pcm_address=address;pcm_left=length;digital=true;playing=ready && length;
}
void snd_stop(void){playing=false;}
bool snd_busy(void){return playing;}
void dp10_speaker_service(void){
    if(!ready || !playing)return;
    if(!rf_off()){playing=false;ready=false;R(AUDIO)&=~0x80u;return;}
    uint32_t vol=volume();
    for(unsigned block=0;block<8 && playing;++block){
        uint32_t start=R(0x14000018u);unsigned timeout=4000000u;
        while((R(AUDIO)&0x80000000u) && start-R(0x14000018u)<84000u*30u && --timeout){}
        if(!timeout || (R(AUDIO)&0x80000000u)){playing=false;ready=false;R(AUDIO)&=~0x80u;serial("AUDIO FIFO TIMEOUT\r\n");return;}
        int16_t pcm[32];bool more;
        if(digital){
            uint8_t bytes[32];unsigned count=pcm_left<32u?pcm_left:32u;
            if(!dp10_spi_read(0,pcm_address,bytes,count)){playing=false;serial("AUDIO SAMPLE READ FAILED\r\n");return;}
            pcm_address+=count;pcm_left-=count;
            for(unsigned i=0;i<32;++i)pcm[i]=i<count?(int16_t)(((int)bytes[i]-128)*16):0;
            more=pcm_left!=0;
        }else more=dp10_synth_fill(&synth,pcm,32);
        for(unsigned i=0;i<32;++i){
            int32_t sample=dp10_volume_scale(pcm[i],vol);
            uint16_t word=(uint16_t)(int16_t)sample;FIFO[2*i]=(uint8_t)word;FIFO[2*i+1]=(uint8_t)(word>>8);
        }
        playing=more;
    }
}
