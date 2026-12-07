#ifndef __ARRAY_H__
#define __ARRAY_H__ 1

#include <stddef.h>
#include <stdlib.h>
#include <assert.h>

#ifndef DA_MIN_CAP
#define DA_MIN_CAP (4096)
#endif // DA_MIN_CAP

#if !defined(__STRING_H__) && DA_MIN_CAP % 4096 != 0
#error "`DA_MIN_CAP` has to be multiple of 4096 for page alignment"
#endif

#define DA_EMPTY        { .capacity=0, .length=0, .buffer=NULL, }
#define DA_FIRST(da)    (da).buffer[assert((da).length > 0), 0]
#define DA_LAST(da)     (da).buffer[assert((da).length > 0), (da).length - 1]
#define DA_GET(da, idx) (da).buffer[assert((da).length > (idx)), (idx)]
#define DA_POP(da)      (da).buffer[assert((da).length > 0), --(da).length]

#define DA_ALLOCATE(da, len) do {                   \
    if ((da).capacity < (len)) {                    \
        if ((da).capacity == 0)                     \
            (da).capacity = DA_MIN_CAP;             \
        while ((da).capacity < (len))               \
            (da).capacity *= 2;                     \
        (da).buffer = realloc(                      \
            (da).buffer,                            \
            sizeof(*(da).buffer) * (da).capacity    \
        );                                          \
    }                                               \
} while (0)

#define DA_PUSH(da, it) do {                        \
    DA_ALLOCATE(da, (da).length + 1);               \
    (da).buffer[(da).length++] = (it);              \
} while (0)

#define DA_APPEND(da, its, len) do {                \
    DA_ALLOCATE(da, (da).length + (len));           \
    for (size_t i = 0; i < (len); i++)              \
        (da).buffer[(da).length++] = (its)[i];      \
} while (0)

#define DA_FREE(da) do {                            \
    free((da).buffer);                              \
    (da) = (typeof(da))DA_EMPTY;                    \
} while (0)

#endif // __ARRAY_H__
