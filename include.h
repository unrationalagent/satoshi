#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float    f32;
typedef double   f64;

#define loop    for
#define forever ;;
#define len(arr) (sizeof(arr)/sizeof((arr)[0]))

typedef struct {
    int len;
    int size;
    char **items;
} string_array;

#define append_string_array(array, new_str) do {                              \
    string_array *_a = (array);                                               \
    if (_a->len >= _a->size) {                                                \
        int _new_size = (_a->size == 0) ? 256 : _a->size + (_a->size / 2);    \
        char **_tmp = realloc(_a->items,                                      \
                              (size_t)_new_size * sizeof(*_a->items));        \
        if (_tmp == NULL) break;                                              \
        _a->items = _tmp;                                                     \
        _a->size = _new_size;                                                 \
    }                                                                         \
    _a->items[_a->len++] = strdup(new_str);                                   \
} while (0)

#define free_array_string(array) do {              \
    string_array *_a = (array);                    \
    if (_a != NULL) {                              \
        loop (int _i = 0; _i < _a->len; _i++)      \
            free(_a->items[_i]);                   \
        free(_a->items);                           \
        _a->items = NULL;                          \
        _a->len = 0;                               \
        _a->size = 0;                              \
    }                                              \
} while (0)
