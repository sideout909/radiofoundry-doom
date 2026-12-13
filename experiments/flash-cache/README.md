# Bounded flash read cache

> Historical diagnostic: the details and hardware results below describe this experiment, not the current game build. See the [project status](../../README.md) and [episode candidate](../e1-experiment/).

A standalone four-line, 64-byte direct-mapped cache over a caller-provided bounded read function. It copies requested bytes to the caller; it does not expose stable pointers into the cache. The caller supplies the size and a reader translating logical offsets to physical flash addresses. Failed line fills are invalidated. This is an exploratory building block, not a Doom integration or a radio-ready SPI driver. It is read-only and allocates no heap.

Host test: `cc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined flash_cache.c test.c -o /tmp/flash-cache-test && /tmp/flash-cache-test`. Also compiled with the CK803S cross compiler. Tests cover cross-line reads, hits, end of data, bounds, failed fills and retry. They do not establish SPI performance or Doom asset correctness.

The RP2040 WHX engine directly dereferences long-lived pointers to compressed data; this copy-based cache cannot simply replace them. Integration requires revising those accesses and establishing pointer lifetimes, or using another compatible WAD reader. The 16 MB external flash is not yet proven memory-mapped. Cache misses are blocking and this implementation is not thread-safe. No radio has been touched by this test.
