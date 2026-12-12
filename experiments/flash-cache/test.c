#include "flash_cache.h"
#include <assert.h>
#include <string.h>
struct source { unsigned calls; int fail; uint8_t data[301]; };
static bool read_source(void *v, uint32_t offset, uint8_t *out, size_t n) {
    struct source *s = v; s->calls++;
    if (s->fail) return false;
    assert(offset + n <= sizeof(s->data)); memcpy(out, s->data + offset, n); return true;
}
int main(void) {
    struct source s = {0}; flash_cache_t c; uint8_t out[150];
    for (unsigned i=0; i<sizeof(s.data); ++i) s.data[i] = (uint8_t)(i * 17u);
    flash_cache_init(&c, read_source, &s, sizeof(s.data));
    assert(flash_cache_read(&c, 60, out, 150)); assert(!memcmp(out, s.data+60, 150));
    unsigned calls = s.calls; assert(flash_cache_read(&c, 65, out, 5)); assert(s.calls == calls);
    assert(flash_cache_read(&c, 295, out, 6)); assert(!memcmp(out, s.data+295, 6));
    assert(!flash_cache_read(&c, 300, out, 2)); assert(!flash_cache_read(&c, UINT32_MAX, out, 1));
    assert(flash_cache_read(&c, 301, 0, 0)); assert(!flash_cache_read(&c, 0, 0, 1));
    s.fail = 1; assert(!flash_cache_read(&c, 0, out, 1));
    s.fail = 0; assert(flash_cache_read(&c, 0, out, 1)); assert(out[0] == s.data[0]);
    return 0;
}
