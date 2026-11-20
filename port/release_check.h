#pragma once
#include "update_check.h"

/* The project's own releases, separate from the Ascension-R base check. */
#define RELEASE_PAGE_PREFIX "https://github.com/cMc292/GOWA_cMc_OmniPort/releases/"

void release_check_begin(void* hwnd, unsigned msg, UpdateState* st);
void release_check_done(UpdateState* st, unsigned long long wparam);
void release_check_dismiss(UpdateState* st);
void release_check_end(void);
