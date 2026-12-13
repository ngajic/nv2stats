#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "opt.h"
#include "util.h"
#include "usage.h"

#ifndef OPT_LIST_FILE
#	error "OPT_LIST_FILE macro definition is missing"
#else
#	include OPT_LIST_FILE
#endif
struct options {
	const char *opt_string;
	opt_callback_func* opt_callback;
    int args_cnt;
    void (*opt_callback_usage)(void);
};

#define X(opt, opt_str, opt_cb, opt_args_cnt) opt_callback_func opt_cb; void CONCAT(opt_cb, _usage)(void);
	OPTIONS
#undef X

enum nv2stats_options {
#define X(opt, b, c, d) opt ,
	OPTIONS
#undef X
	OPTIONS_LEN
};

static const struct options options[OPTIONS_LEN] = {
#define X(opt, opt_str, opt_cb, opt_args_cnt) [opt] = {.opt_string = opt_str, .opt_callback = opt_cb, .args_cnt = opt_args_cnt, .opt_callback_usage = CONCAT(opt_cb, _usage)},
	OPTIONS
#undef X
};

static int cmp_opt(const void *k, const void *o)
{
	const char *key = k;
	const struct options *opt = o;
	return strcmp(key, opt->opt_string);
}

void optget(int *argc, char ***argv, opt_callback_func **cb)
{
	*cb = 0;

	if (*argc < 2) {
		usage();
		return;
	}

	struct options *rc = bsearch((*argv)[1], options, OPTIONS_LEN, sizeof *options, cmp_opt);
	if (rc == NULL) {
		usage();
		return;
	}

	*argc -= 2;
	*argv += 2;

    if (*argc < rc->args_cnt) {
        rc->opt_callback_usage();
        return;
    }

	*cb = rc->opt_callback;
}

// Another implementatition of option parsing
#if 0
void optget(int *argc, char ***argv, int (**cb)(int, char **))
{
	if (*argc < 2)
		goto out;

	int idx;
	char *opt_arg = (*argv)[1];
	if (*opt_arg++ == '-') {
		if (*opt_arg++ == '-') {
			//TODO: check long arguments, standard way, with strcmp
		}
		else {
			switch (*--opt_arg) {
				case 'c': idx = OPTION_CREATE_DB; break;
				case 'd': idx = OPTION_DOWNLOAD_HS; break;
				case 'i': idx = OPTION_INSERT; break;
				case 't': idx = OPTION_ADD_TIE; break;
				case 'm': idx = OPTION_GET_MAP_DATA; break;
				case 'l': idx = OPTION_L; break;
				case 'p': idx = OPTION_P; break;
				case 'f': idx = OPTION_F; break;
				case 'w': idx = OPTION_WORK; break;
				case '0': idx = OPTION_ZEROTHS; break;
				default: goto out;
			}
		}
	}
	else goto out;

	*argc -= 2;
	*argv += 2;
	*cb = options[idx].opt_callback;
	return;

out:	*cb = usage;
	return;
}
#endif

