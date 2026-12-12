/* Replacement for the platform file dispatcher in a single-IWAD build. */
#include "wad_flash.h"
wad_file_t *W_OpenFile(const char *path)
{
    return dp10_wad_file_class.OpenFile(path);
}
void W_CloseFile(wad_file_t *wad)
{
    wad->file_class->CloseFile(wad);
}
size_t W_Read(wad_file_t *wad, unsigned int offset, void *buffer, size_t count)
{
    return wad->file_class->Read(wad, offset, buffer, count);
}
