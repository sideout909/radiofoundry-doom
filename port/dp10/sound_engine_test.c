#include "i_sound.h"
#include "sounds.h"
#include "platform.h"
#include <assert.h>
#include <stdbool.h>
const dmc_sfxinfo_t dmc_sfxinfo[DMC_NUMSFX] = {{0}};
static int calls;
int S_PcsStart(int sfx,int channel){++calls;assert(sfx==1);return channel;}
void snd_volume(int value);
int main(void){
    snd_volume(SND_OFF);assert(I_StartSound((sfxinfo_t *)&S_sfx[1],2,127,0)==-1);assert(calls==0);
    snd_volume(SND_LOW);assert(I_StartSound((sfxinfo_t *)&S_sfx[1],2,127,0)==2);assert(calls==1);
    snd_volume(SND_HIGH);assert(I_StartSound((sfxinfo_t *)&S_sfx[1],3,127,0)==3);assert(calls==2);
    return 0;
}
