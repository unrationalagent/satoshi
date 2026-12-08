#include <stdio.h>
#include <math.h>
#include <time.h>

#include "include.h"

#define FEATURE_COUNT 10000

typedef struct {
    f32 w[3];
    f32 bias;
} satoshi;

typedef struct {
    i64 timestamp;
    f64 price;
} sato;

typedef struct {
    sato *items;
    u32 len;
    u32 size;
} sato_array;
sato_array kvs = {0};

satoshi model = {
    .w = {0.0,0.0,0.0},
    .bias = 0.0
};

f32 sigmoid(f32 x) {
    return 1/(1+(pow(M_E, -x)));
}

void add_sato(sato_array *array, sato item) {
    if (array->len >= array->size) {
        array->size = (array->size == 0) ? 256 : array->size * 2;
        array->items = realloc(array->items, sizeof(*array->items) * array->size);
    }
    array->items[array->len++] = item;
}

void free_sato(sato_array *array) {
    array->size = 0;
    array->len = 0;
    array->items = NULL;
}

void handle_data(const char *data_path) { 
    FILE *file = fopen(data_path, "r");
    if (!file) {
        perror("no data nigga");
        return;
    }

    char buffer[256];
    loop (forever) {
        if (fgets(buffer, sizeof(buffer), file) == NULL) {
            break;
        }
        
        char *date = strtok(buffer, " ");
        char *value = strtok(NULL, " ");

        if (date != NULL && value != NULL) {
            sato kv = {
                .timestamp = strtoll(date, NULL, 10),
                .price = strtod(value, NULL),
            };

            add_sato(&kvs, kv);
        }
    }

    fclose(file);
}

f32 get_actual_price_from_timestamp(f32 timestamp) {
    loop (u32 i = 0; i < kvs.len; i++) {
        sato s = kvs.items[i];
        if (s.timestamp == timestamp) return s.price;
    }

    return -1.0f;
}

f64 guess(i64 timestamp) {
    i32 min = 10000;
    i32 max = 100000;

    srand((u32)time(NULL));
    f64 random_num = min + rand() % (max - min + 1);

    return random_num;
}


void train(sato tp) {
    f64 g = guess(tp.timestamp);
    f64 actual = tp.price;

    f64 error = actual - g;
}

int main() {
    handle_data("date_price_2_year_hourly.kv");
    loop (u32 i = 0; i < kvs.len; i++) {
        sato s = kvs.items[i];
        train(s);
    }

    free_sato(&kvs);
    return 0;
}
