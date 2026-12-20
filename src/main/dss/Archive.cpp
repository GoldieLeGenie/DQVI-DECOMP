#include "main/dss/Archive.hpp"

THUMB int getArchiveFileCount(void* archive)
{
    return ((int*)archive)[4];
}

THUMB int getArchiveFileSize(void* archive, int index)
{
    return ((int*)archive)[index * 2 + 9];
}

THUMB void* getArchiveFile(void* archive, int index)
{
    return (unsigned char*)archive + (((unsigned int*)archive)[index * 2 + 8] & ~3) + (((unsigned int*)archive)[5] & ~3);
}
