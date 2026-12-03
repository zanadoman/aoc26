#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "aoc.h"

static const char INPUT[] =
	"yyyyrooroogoyorgvgggvryrrrgoggrrgrrgvrgryrgyryvgyoyyvv"
	"ooggoryyvvgggvyyyyyrgvroyorrrggrrryrggrygrrorgrggrgrvg"
	"rvyvogyrrvvoyrorgyrryrooroogyvrvogvrvryvyvroroorggoyoy"
	"oygrvyvrvgyggoggrgyoggyooyryvvygyovorrryvyygyvggrggrrg"
	"yggvvrrrgrgyyrogyvovgrrrrggrggoyyrgryrrgrrryyygvrgvvov"
	"ovyyovrgyoyrrvrgrvrrrrrrorgyrvvrggryrryvgvrgyrvgrvoyov"
	"yvgrorrygrrvrovgyrvorovvggyrgovyryvryyyyrrgovrygovvgor"
	"vgoryrrygooygvgyrgyvgryyovrryyrvooogrrgygogyrvyvrrgrvr"
	"gvrrgrgryyyyroyrvvvorggovyyyrorrvgygggrvryyyoyrggrrrvr"
	"gvroyggrrgvororyryooroygyroovyyrvyvyyrrgvvggoyrooyogoy"
	"yoyrryrorrrgrgvgvgyogvgorvrvyrgooyyoyyrgyyygrvryrrvgvr"
	"rggyvrrvrvgoyyyvgoyvoyryyovrryyyovvvygoggvoygyoovoyoyy"
	"ovrgrrvrgggrygggvyvvygvgrgvgroygyoyyrrorrroroyoygvvgrr"
	"goyyryvvgyvrovgrogyvryrovovvyorgygvyrvvgryygyygoygryro"
	"ryyrgovyvvvgroggrygyryyyyygygyyvyorgryyrvggrorgyvoggyr"
	"grrrggyovgvvgyyyyogyroygygvryyrygyrovrryooovygvgryrgrr"
	"oyyrggvggrgrgvgryroyvgoyvrgyroyygyggrryygrorygrgyorvgo"
	"ogyyvgggrvrrrrrvvygvryyrryggryogyyrygygyvoyvvvvoggoggr"
	"yryyrvyrygrorrryyrrrogggyyogyrgvyyryyvryryrryyvgrgvvov"
	"orrrgyrgygrvygryyrorvgoryrovyrgryrooorrygvgyggr";

static const char WAYPOINTS[] = "roygbv";
static const size_t MAP[] = {
	['r'] = 0,
	['o'] = 1,
	['y'] = 2,
	['g'] = 3,
	['b'] = 4,
	['v'] = 5
};

static size_t part1(const char *const begin, const char *const end)
{
	size_t pos = MAP[(size_t)WAYPOINTS[0]];
	size_t dist = 0;

	for (const char *c = begin; c != end - 1; ++c) {
		size_t dest = MAP[(size_t)*c];

		if (pos < dest) {
			dist += dest - pos;
		}
		else if (dest < pos) {
			dist += AOC_countof(WAYPOINTS) - 1 - pos + dest;
		}
		else {
			dist += AOC_countof(WAYPOINTS) - 1;
		}

		pos = dest;
	}

	return dist;
}

static void part2(const char *const begin, const char *const end, char *output)
{
	size_t counts[AOC_countof(MAP)] = { 0 };

	for (const char *c = begin; c != end - 1; ++c) {
		++counts[(size_t)*c];
	}

	while (counts[(size_t)WAYPOINTS[0]]--) {
		*output++ = WAYPOINTS[0];
	}

	for (size_t i = AOC_countof(WAYPOINTS) - 2; i; --i) {
		while (counts[(size_t)WAYPOINTS[i]]--) {
			*output++ = WAYPOINTS[i];
		}
	}
}

int main(void)
{
	printf("part1: %zu\n", part1(INPUT, INPUT + AOC_countof(INPUT)));
	char optimized[AOC_countof(INPUT)] = { 0 };
	part2(INPUT, INPUT + AOC_countof(INPUT), optimized);
	printf("part2: %zu\n", part1(optimized, optimized + AOC_countof(optimized)));
	return EXIT_SUCCESS;
}
