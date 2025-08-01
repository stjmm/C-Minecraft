#include <stdio.h>

#include "file.h"
#include "log.h"

char *file_read_text(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (!file)
        ERROR_RETURN(NULL, "Failed to open file for reading: %s", path);

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    if (length < 0) {
        fclose(file);
        ERROR_RETURN(NULL, "Failed to get size of file: %s", path);
    }
    rewind(file);

    char *buffer = (char *)malloc(length + 1);
    if (!buffer) {
        fclose(file);
        ERROR_RETURN(NULL, "Out of memory reading file: %s", path);
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);
    return buffer;
}
