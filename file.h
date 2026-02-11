#ifndef FILE_H
#define FILE_H

#include "alloc.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

struct ZIO {
    char *file;                 /* name of file */
    char *buffer;               /* data of file */
    int size;                   /* size of file */
};

struct ZIO* ZIONew();
struct ZIO* ZIOFindFile(char* file);
struct ZIO* ZIOCreateFile(char* file);

void ZIOFree(struct ZIO* zio);
int ZIOWriteFile(struct ZIO* zio);
int ZIOWriteData(struct ZIO* zio, char* data, int size);

#endif // FILE_H