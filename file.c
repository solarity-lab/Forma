#include "file.h"

struct ZIO* ZIONew() {
    struct ZIO* zio = smalloc(sizeof(struct ZIO));
    zio->file = NULL;
    zio->buffer = NULL;
    zio->size = 0;
    return zio;
}

void ZIOFree(struct ZIO* zio) {
    if (!zio) return;

    free(zio->file);
    free(zio->buffer);
    free(zio);
}

struct ZIO* ZIOFindFile(char* file) {
    FILE* fp = fopen(file, "rb");
    if (!fp) {
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (filesize <= 0) {
        fclose(fp);
        return NULL;
    }

    struct ZIO* zio = ZIONew();
    zio->file = strdup(file);
    zio->size = filesize;
    zio->buffer = smalloc(filesize + 1);

    if (!zio->file) {
        ZIOFree(zio);
        fclose(fp);
        return NULL;
    }

    if (!zio->buffer) {
        ZIOFree(zio);
        fclose(fp);
        return NULL;
    }

    size_t read = fread(zio->buffer, 1, filesize, fp);
    if (read != (size_t)filesize) {
        ZIOFree(zio);
        fclose(fp);
        return NULL;
    }

    zio->buffer[filesize] = '\0';

    fclose(fp);
    return zio;
}

struct ZIO* ZIOCreateFile(char* file) {
    FILE* fp = fopen(file, "wb");
    if (!fp)
        return NULL;

    fclose(fp);

    struct ZIO* zio = ZIONew();
    zio->file = strdup(file);
    zio->buffer = NULL;
    zio->size = 0;

    return zio;
}

int ZIOWriteFile(struct ZIO* zio) {
    if (!zio || !zio->file || !zio->buffer)
        return 0;

    FILE* fp = fopen(zio->file, "wb");
    if (!fp)
        return 0;

    fwrite(zio->buffer, 1, zio->size, fp);
    fclose(fp);

    return 1;
}

int ZIOWriteData(struct ZIO* zio, char* data, int size) {
    if (!zio)
        return 0;

    zio->buffer = realloc(zio->buffer, size);
    memcpy(zio->buffer, data, size);
    zio->size = size;

    return ZIOWriteFile(zio);
}
