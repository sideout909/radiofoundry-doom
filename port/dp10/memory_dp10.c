/* GPL-2.0-or-later: small freestanding memory primitives. */
#include <stddef.h>
#include <stdint.h>
void *memcpy(void *dst,const void *src,size_t n){
    uint8_t *d=dst;const uint8_t *s=src;while(n--)*d++=*s++;return dst;
}
void *memset(void *dst,int value,size_t n){
    uint8_t *d=dst;while(n--)*d++=(uint8_t)value;return dst;
}
int memcmp(const void *a,const void *b,size_t n){
    const uint8_t *x=a,*y=b;while(n--){if(*x!=*y)return (int)*x-(int)*y;++x;++y;}return 0;
}
