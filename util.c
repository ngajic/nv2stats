#include <assert.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "util.h"

unsigned str_to_lvl(const char *str)
{
    assert(str);
    unsigned lvl = (unsigned)-1;
	unsigned ep = (unsigned)-1;
    char *p = NULL;

    if (isalpha(*str)) {
        assert(isdigit(str[1]));
		assert(str[2] == '-');
        ep = (unsigned)((*str == 'a' ? 100 : 110) + str[1] - '0');
    }
    else ep = (unsigned)strtoul(str, NULL, 10);

    p = strchr(str, '-');
    if (p)
    {
        assert(isdigit(p[1]) && p[1] < '5');
        lvl = 5 * ep + (unsigned)(p[1] - '0') + 1;
    }
	else
	{
		lvl = ep;
	}

    return lvl;
}

int get_fw_version(int argc, char **argv, struct tm *t)
{
    (void)argc;
    (void)argv;
    (void)t;
	puts("" OXY_NV2STATS_VERSION "");
	return 0;
}
