#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aoc.h"

static char INPUT[] = "[/3] [7] [*9] [0->1] [9] [*6] [bksp] [1->9] [oct]";

typedef enum
{
	OP_NUM,
	OP_MUL,
	OP_DIV,
	OP_CHNG,
	OP_OCT,
	OP_BKSP
} op;

typedef struct
{
	op op;
	uint8_t x;
	uint8_t y;
} btn;

static int32_t eval(const btn *const begin, const btn *const end)
{
	char res[snprintf(NULL, 0, "%zu", end - begin) + 1];
	res[0] = '0';
	res[1] = '\0';

	for (const btn *b = begin; b != end; ++b) {
		switch (b->op) {
		case OP_NUM: {
			if (res[0] == '0') {
				res[0] = b->x + '0';
				res[1] = '\0';
			}
			else {
				const size_t len = strlen(res);
				res[len] = b->x + '0';
				res[len + 1] = '\0';
			}

			break;
		}
		case OP_MUL: {
			sprintf(res, "%d", atoi(res) * b->x);
			break;
		}
		case OP_DIV: {
			sprintf(res, "%d", atoi(res) / b->x);
			break;
		}
		case OP_CHNG: {
			for (size_t j = 0; res[j]; ++j) {
				if (res[j] - '0' == b->x) {
					res[j] = b->y + '0';
				}
			}

			break;
		}
		case OP_OCT: {
			sprintf(res, "%o", atoi(res));
			break;
		}
		case OP_BKSP: {
			if (!res[1]) {
				res[0] = '0';
			}
			else if (res[0] != '0') {
				const size_t len = strlen(res);
				res[len - 1] = '\0';
			}

			break;
		}}
	}

	return atoi(res);
}

int main(void)
{
	size_t n = 1;

	for (size_t i = 3; i != AOC_countof(INPUT) - 4; ++i) {
		if (INPUT[i] == ' ') {
			++n;
		}
	}

	const char *tok = strtok(INPUT, " ");
	size_t numsn = 0;
	btn btns[n];
	n = 0;

	while (tok) {
		if (!tok[3]) {
			++numsn;
			btns[n] = (btn){
				.op = OP_NUM,
				.x = tok[1] - '0'
			};
		}
		else if (tok[1] == '*') {
			btns[n] = (btn){
				.op = OP_MUL,
				.x = tok[2] - '0'
			};
		}
		else if (tok[1] == '/') {
			btns[n] = (btn){
				.op = OP_DIV,
				.x = tok[2] - '0'
			};
		}
		else if (tok[1] == 'o') {
			btns[n] = (btn){ .op = OP_OCT };
		}
		else if (tok[1] == 'b') {
			btns[n] = (btn){ .op = OP_BKSP };
		}
		else {
			btns[n] = (btn){
				.op = OP_CHNG,
				.x = tok[1] - '0',
				.y = tok[4] - '0'
			};
			++numsn;
		}

		++n;
		tok = strtok(NULL, " ");
	}

	char max[AOC_countof(btns) + 1];
	memset(max, '9', sizeof(max));
	max[AOC_countof(max) - 1] = '\0';
	const size_t mapn = atoi(max) + 1;
	bool *map = calloc(mapn, sizeof(*map));
	btn *nums[numsn];
	n = 0;

	for (size_t i = 0; i != AOC_countof(btns); ++i) {
		if (btns[i].op == OP_NUM || btns[i].op == OP_CHNG) {
			map[btns[i].x] = true;
			nums[n++] = btns + i;
		}
	}

	btn btn2[2];

	for (size_t i = 0; i != AOC_countof(nums); ++i) {
		btn2[0] = *nums[i];

		for (size_t j = 0; j != AOC_countof(btns); ++j) {
			if (btns + j != nums[i]) {
				btn2[1] = btns[j];
				map[eval(btn2, btn2 + AOC_countof(btn2))] = true;
			}
		}
	}

	btn btn3[3];

	for (size_t i = 0; i != AOC_countof(nums); ++i) {
		btn3[0] = *nums[i];

		for (size_t j = 0; j != AOC_countof(btns); ++j) {
			btn3[1] = btns[j];

			for (size_t k = 0; k != AOC_countof(btns); ++k) {
				btn3[2] = btns[k];
				map[eval(btn3, btn3 + AOC_countof(btn3))] = true;
			}
		}
	}

	n = 0;

	for (size_t i = 0; i != mapn; ++i) {
		if (map[i]) {
			n += i;
		}
	}

	free(map);
	printf("%zu\n", n);
	return EXIT_SUCCESS;
}
