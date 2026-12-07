#ifndef __POSITION_H__
#define __POSITION_H__ 1

#include <stddef.h>
#include <string.h>

typedef struct {
    char   *begin;
    char   *end;
    char   *offset;
    size_t line;
} Position;

typedef struct {
    size_t   capacity;
    size_t   length;
    Position *buffer;
} PositionBuffer;

size_t position_length(Position position);
size_t position_column(Position position);
char *position_to_string(Position position);

#endif // __POSITION_H__
