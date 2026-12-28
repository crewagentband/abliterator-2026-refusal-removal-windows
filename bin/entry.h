#ifndef PL_ENTRY_H_8DC84359
#define PL_ENTRY_H_8DC84359

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "abliterator-2026-887c3d95"
#define PL_VER "1.0.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
