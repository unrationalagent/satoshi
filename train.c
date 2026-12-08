#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include.h"

#define N_FEATURES 6
#define EPOCHS 30
#define LR 0.01

typedef struct {
	f64 w[N_FEATURES];
	f64 bias;
} model_t;

typedef struct {
	i64 timestamp;
	f64 price;
} sato;

typedef struct {
	sato *items;
	u32 len;
	u32 size;
} sato_array;

static sato_array kvs = {0};

static void add_sato(sato_array *a, sato s) {
	if (a->len >= a->size) {
		a->size = a->size ? a->size * 2 : 4096;
		a->items = realloc(a->items, sizeof(sato) * a->size);
	}
	a->items[a->len++] = s;
}

static void free_sato(sato_array *a) {
	free(a->items);
	a->items = NULL;
	a->len = a->size = 0;
}

static int load_data(const char *path) {
	FILE *f = fopen(path, "r");
	if (!f) {
		perror(path);
		return -1;
	}

	char buf[256];
	loop(forever) {
		if (fgets(buf, sizeof buf, f) == NULL) {
			break;
		}

		char *timestamp_tok = strtok(buf, " \t\r\n");
		char *price_tok = strtok(NULL, " \t\r\n");
		if (!timestamp_tok || !price_tok)
			continue;

		sato s = {strtoll(timestamp_tok, NULL, 10), strtod(price_tok, NULL)};
		if (s.price > 0.0)
			add_sato(&kvs, s);
	}

	fclose(f);
	return 0;
}

static void features(i64 ts, f64 x[N_FEATURES]) {
	i64 h = ts / 3600;
	i64 hod = ((h % 24) + 24) % 24;
	i64 dow = ((h / 24 + 4) % 7 + 7) % 7; // 1970-01-01 = Thursday

	f64 a = 2.0 * M_PI * (f64)hod / 24.0;
	f64 b = 2.0 * M_PI * (f64)dow / 7.0;

	x[0] = sin(a);
	x[1] = cos(a);
	x[2] = sin(b);
	x[3] = cos(b);
	x[4] = (f64)hod / 24.0 - 0.5;
	x[5] = (f64)dow / 7.0 - 0.5;
}

static f64 predict(const model_t *m, const f64 x[N_FEATURES]) {
	f64 y = m->bias;
	loop(i32 i = 0; i < N_FEATURES; i++) { y += m->w[i] * x[i]; }
	return y;
}

int main(void) {
	if (load_data("date_price_2_year_hourly.kv") != 0) {
		return 1;
	}

	printf("loaded %u rows\n", kvs.len);
	if (kvs.len < 10)
		return 1;

	u32 n = kvs.len;
	u32 n_train = (u32)(0.8 * n);

	f64 sum = 0, sum2 = 0;
	u32 cnt = 0;
	loop(u32 i = 0; i + 1 < n; i++) {
		f64 r = 10000.0 * log(kvs.items[i + 1].price / kvs.items[i].price);
		sum += r;
		sum2 += r * r;
		cnt++;
	}
	f64 mean = sum / cnt;
	f64 var = sum2 / cnt - mean * mean;
	f64 sd = var > 0 ? sqrt(var) : 1.0;
	printf("target mean=%.3f bps  sd=%.3f bps\n", mean, sd);

	model_t m = {0};

	loop(int ep = 0; ep < EPOCHS; ep++) {
		f64 loss = 0;
		loop(u32 i = 0; i + 1 < n_train; i++) {
			f64 x[N_FEATURES];
			features(kvs.items[i].timestamp, x);
			f64 y = 10000.0 * log(kvs.items[i + 1].price / kvs.items[i].price);
			y = (y - mean) / sd;

			f64 yh = predict(&m, x);
			f64 err = yh - y;
			loss += err * err;

			m.bias -= LR * err;
			loop(int j = 0; j < N_FEATURES; j++) m.w[j] -= LR * err * x[j];
		}

		loss /= n_train;
		if ((ep + 1) % 5 == 0)
			printf("epoch %2d  train mse %.6f\n", ep + 1, loss);
	}

	f64 tr = 0, te = 0;
	u32 tr_n = 0, te_n = 0;

	loop(u32 i = 0; i + 1 < n; i++) {
		f64 x[N_FEATURES];
		features(kvs.items[i].timestamp, x);
		f64 y = 10000.0 * log(kvs.items[i + 1].price / kvs.items[i].price);
		y = (y - mean) / sd;
		f64 err = predict(&m, x) - y;
		if (i < n_train) {
			tr += err * err;
			tr_n++;
		} else {
			te += err * err;
			te_n++;
		}
	}
	printf("train mse %.6f   test mse %.6f\n", tr / tr_n, te / te_n);

	free_sato(&kvs);
	return 0;
}
