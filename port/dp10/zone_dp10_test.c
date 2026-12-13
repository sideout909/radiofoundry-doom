#include "z_zone.h"
#include <assert.h>
#include <stdarg.h>
static int errors;
void I_Error(char *msg,...){(void)msg;++errors;}
int main(void){Z_Init();assert(Z_Malloc(1,PU_STATIC,0));assert(Z_Malloc(44,PU_STATIC,0));assert(!Z_Malloc(1,PU_STATIC,0));assert(errors==1);Z_Init();assert(!Z_Malloc(-1,PU_STATIC,0));assert(!Z_Malloc(1,PU_CACHE,0));assert(errors==3);return 0;}
