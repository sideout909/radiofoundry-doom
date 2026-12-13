/* Size-only stand-ins. Not a platform implementation; never run this build. */
int dmc_render=1;
int plat_fmt(char *out,int cap,const char *fmt,...){(void)out;(void)cap;(void)fmt;return 0;}
__attribute__((noreturn)) void plat_panic(const char *msg){(void)msg;for(;;){}}
int G_SaveWrite(int slot,int flags){(void)slot;(void)flags;return -1;}
int G_SaveRestore(int slot,int flags){(void)slot;(void)flags;return -1;}
