#pragma once

#include <stdlib.h>
#include <stdio.h>

#define LOG_ERROR(fmt, ...)    fprintf(stderr, "[ERROR] (%s:%d %s) " fmt "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)     fprintf(stderr, "[WARN ] (%s:%d %s) " fmt "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)     fprintf(stdout, "[INFO ] " fmt "\n", ##__VA_ARGS__)

#define ERROR_EXIT(fmt, ...)   do { LOG_ERROR(fmt, ##__VA_ARGS__); exit(1); } while (0)
#define ERROR_RETURN(R, fmt, ...) do { LOG_ERROR(fmt, ##__VA_ARGS__); return (R); } while (0)
