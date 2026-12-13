#include "platform.h"
#include <assert.h>
#include <stdbool.h>
bool dp10_speaker_enabled(void);
bool snd_busy(void);
void snd_volume(int value);
int main(void){
    assert(!dp10_speaker_enabled());
    snd_volume(SND_OFF); assert(!dp10_speaker_enabled()); assert(!snd_busy());
    snd_volume(SND_LOW); assert(dp10_speaker_enabled());
    snd_volume(SND_HIGH); assert(dp10_speaker_enabled());
    snd_volume(-1); assert(!dp10_speaker_enabled());
    return 0;
}
