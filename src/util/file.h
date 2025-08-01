#pragma once

#include <stdlib.h>

char *file_read_text(const char *path);
unsigned char *file_read_binary(const char *path, size_t out_size);
