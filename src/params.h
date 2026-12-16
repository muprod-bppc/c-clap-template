#ifndef PARAMS_H
#define PARAMS_H

#include <clap/clap.h>

enum {
	/* list params */
	PARAM_COUNT,
};

enum {
	/* list ids for params */
	DUMMY_ID = 100,
};

extern const clap_plugin_params_t g_params;

#endif  // PARAMS_H
