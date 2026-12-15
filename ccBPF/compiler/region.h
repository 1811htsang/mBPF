#ifndef REGION_H
#define REGION_H

#include "mg_alloc.h"

extern mg_region_handle frontend_region;
extern mg_region_handle longterm_region;
extern mg_region_handle ir_region;
extern mg_region_handle backend_region;
extern mg_region_handle string_region;
extern mg_region_handle pack_region;

#define STRING_POOL_SIZE  128
extern char *string_pool[STRING_POOL_SIZE];
extern int   string_pool_count;

#endif