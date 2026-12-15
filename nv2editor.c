#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <time.h>

#include "opt.h"
#include "nv2editor_opts.def"

#define X(opt, opt_str, opt_cb, opt_args_cnt) opt_callback_func opt_cb;
	OPTIONS
#undef X

#define MAX_BANDS (6U)
#define TILE_DATA_BYTE_COUNT (1426U)

static char maps_buffer[MAX_BANDS][TILE_DATA_BYTE_COUNT];

int edit_red_gold(int argc, char **argv, struct tm *t)
{
		(void) t;

	(void) t;
	FILE* fr;
	if (argc < 1) {
		fr = stdin;
	}
	else if (fr = fopen(argv[0], "r"), fr == NULL) {
		fprintf(stderr, "Error reading file %s", argv[0]);
		return 2;
	}

	// Reading map name header
	int ch;
	do {
		ch = fgetc(fr);
		putchar(ch);
	} while (ch != '#');

	// reading 8 bytes of rubish + tiles data + ninja data
	for (size_t i = 0; i < 8U + TILE_DATA_BYTE_COUNT + 8U; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	unsigned pwr[] = { 256, 4096, 1, 16 };
	unsigned cnt_gold = 0;
	unsigned cnt_mine = 0;

	// Read mine object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt_mine += pwr[i] * ch_value;
	}

	for (size_t i = 0; i < cnt_mine * 4; i++)
		maps_buffer[0][i] = (char)fgetc(fr);

	// Read gold object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt_gold += pwr[i] * ch_value;
	}

	// Update to new mine count
	cnt_mine += cnt_gold;
	char buf[5];
	snprintf(buf, sizeof buf, "%04x", cnt_mine);
	putchar(buf[1]);
	putchar(buf[0]);
	putchar(buf[3]);
	putchar(buf[2]);

	// Add mine pos data
	for (size_t i = 0; i < cnt_mine * 4; i++)
		putchar(maps_buffer[0][i]);
	
	// Add gold data as mine data
	for (size_t i = 0; i < cnt_gold * 4; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}
	
	// No Gold
	putchar('0');
	putchar('0');
	putchar('0');
	putchar('0');

	// Read all other object data
	while ((ch = fgetc(fr)) != EOF) {
		putchar(ch);
	}

	fclose(fr);

	return 0;
}


int edit_switch_gold_mine(int argc, char **argv, struct tm *t)
{
	(void) t;

	(void) t;
	FILE* fr;
	if (argc < 1) {
		fr = stdin;
	}
	else if (fr = fopen(argv[0], "r"), fr == NULL) {
		fprintf(stderr, "Error reading file %s", argv[0]);
		return 2;
	}

	// Reading map name header
	int ch;
	do {
		ch = fgetc(fr);
		putchar(ch);
	} while (ch != '#');

	// reading 8 bytes of rubish + tiles data + ninja data
	for (size_t i = 0; i < 8U + TILE_DATA_BYTE_COUNT + 8U; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	unsigned pwr[] = { 256, 4096, 1, 16 };
	unsigned cnt_gold = 0;
	unsigned cnt_mine = 0;

	// Read mine object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt_mine += pwr[i] * ch_value;
	}

	// Collect gold position data
	for (size_t i = 0; i < cnt_mine * 4; i++)
		maps_buffer[0][i] = (char)fgetc(fr);

	// Read gold object count and place it to output as mine data
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);
		putchar(ch);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt_gold += pwr[i] * ch_value;
	}

	for (size_t i = 0; i < cnt_gold * 4; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	char buf[5];
	snprintf(buf, sizeof buf, "%04x", cnt_mine);
	putchar(buf[1]);
	putchar(buf[0]);
	putchar(buf[3]);
	putchar(buf[2]);

	// Add mine pos data that is now for gold
	for (size_t i = 0; i < cnt_gold; i++)
		putchar(maps_buffer[0][i]);

	// Read all other object data
	while ((ch = fgetc(fr)) != EOF) {
		putchar(ch);
	}

	fclose(fr);

	return 0;
}

static int diag(int r, int c, int cols, int mirror) {
    return mirror ? r + (cols - 1 - c) : r + c;
}

int edit_bands(int argc, char **argv, struct tm *t) {
	(void) t;
    const int rows = 23, cols = 31;
	bool mirror = false;
    int w[MAX_BANDS] = {0};
	size_t nb = 0;

	nb = strtoul(argv[0], NULL, 10);
	if (nb == 5U)
	{
		w[0] = w[4] = 10;
		w[1] = w[2] = w[3] = 11;
	}
	else if (nb == 6U)
	{
		w[0] = w[1] = w[2] = w[3] = w[4] = 9;
		w[5] = 8;		
	}
	else
	{
		// No support for different number of bands
		return -1;
	}

	if ((size_t)argc < nb + 1)
	{
		// Not enough input maps to meld for given number of bands
		return -2;
	}

	if ((size_t)argc == nb + 2)
	{
		// We have one more input argument, possibly optional "mirror" arg
		if (strcmp("mirror", argv[nb + 1]) == 0)
		{
			mirror = true;
		}
	}

	for (size_t i = 1; i <= nb; i++)
	{
		FILE *fr;
		size_t map_idx = i - 1;
		int ch;

		if (fr = fopen(argv[i], "r"), fr == NULL) {
			return -3;
		}

		do {
			ch = fgetc(fr);
		} while (ch != '#');

		for (size_t j = 0; j < 8U; j++)
			(void)fgetc(fr);

		for (size_t j = 0; j < TILE_DATA_BYTE_COUNT; j++)
			maps_buffer[map_idx][j] = (char)fgetc(fr);

		fclose(fr);
	}

    int lo[MAX_BANDS], hi[MAX_BANDS];
    int bandOf[53];
    for (int k = 0, s = 0; (size_t)k < nb; k++) {
        lo[k] = s; hi[k] = s + w[k] - 1;
        for (int d = lo[k]; d <= hi[k]; d++) bandOf[d] = k;
        s += w[k];
    }
	
	printf("$NAME#00000000");
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			for (int k = 0; (size_t)k < nb; k++)
				if (bandOf[diag(r, c, cols, mirror)] == k)
				{
					putchar(maps_buffer[k][2*(r * cols + c)]);
					putchar(maps_buffer[k][2*(r * cols + c]) + 1);
					// printf("%d %d %d %d\n", k, r, c, r * cols + c);
				}

	// ToDo: Write rest of the object data as empty data

    return 0;
}

int edit_single_ninja(int argc, char **argv, struct tm *t)
{
	(void) t;
	FILE* fr;
	if (argc < 1) {
		fr = stdin;
	}
	else if (fr = fopen(argv[0], "r"), fr == NULL) {
		fprintf(stderr, "Error reading file %s", argv[0]);
		return 2;
	}

	// Reading map name header
	int ch;
	do {
		ch = fgetc(fr);
		putchar(ch);
	} while (ch != '#');

	// reading 8 bytes of rubish + tiles data
	for (size_t i = 0; i < 8U + TILE_DATA_BYTE_COUNT; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	// Ninja object data: "0010" number of ninjas equals one
	putchar('0');
	putchar('0');
	putchar('1');
	putchar('0');

	unsigned ninja_pwr[] = { 256, 4096, 1, 16 };
	unsigned ninjas = 0;

	// Read ninja object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		ninjas += ninja_pwr[i] * ch_value;
	}

	// Accept first ninja object placement data
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	ninjas -= 1;
	ninjas *= 4;

	// Disregard all other ninjas placement data
	while (ninjas--) {
		(void)fgetc(fr);
	}

	// Read all other object data
	while ((ch = fgetc(fr)) != EOF) {
		putchar(ch);
	}

	fclose(fr);

	return 0;
}

int edit_speedrun(int argc, char **argv, struct tm *t)
{
	(void) t;
	FILE* fr;
	if (argc < 1) {
		fr = stdin;
	}
	else if (fr = fopen(argv[0], "r"), fr == NULL) {
		fprintf(stderr, "Error reading file %s", argv[0]);
		return 2;
	}

	// Reading map name header
	int ch;
	do {
		ch = fgetc(fr);
		putchar(ch);
	} while (ch != '#');

	// reading 8 bytes of rubish + tiles data + ninja data
	for (size_t i = 0; i < 8U + TILE_DATA_BYTE_COUNT + 8U; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	unsigned pwr[] = { 256, 4096, 1, 16 };
	unsigned cnt = 0;

	// Read mine object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt += pwr[i] * ch_value;
	}

	// Accept mines
	for (size_t i = 0; i < cnt * 4; i++) {
		ch = fgetc(fr);
		putchar(ch);
	}

	cnt = 0;
	// Read gold object count
	for (size_t i = 0; i < 4U; i++) {
		ch = fgetc(fr);

		unsigned ch_value;
		if (isdigit(ch))
			ch_value = (unsigned)(ch - '0');
		else if (isxdigit(ch))
			ch_value = (unsigned)(10 + tolower(ch) - 'a');
		else
			assert(false);
			 
		cnt += pwr[i] * ch_value;
	}
	
	// Gold count is zero
	putchar('0');
	putchar('0');
	putchar('0');
	putchar('0');

	// Disregard gold data
	cnt *= 4;
	while (cnt--) {
		(void)fgetc(fr);
	}

	// Read all other object data
	while ((ch = fgetc(fr)) != EOF) {
		putchar(ch);
	}

	fclose(fr);

	return 0;
}
