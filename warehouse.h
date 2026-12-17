#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <stddef.h>
#include "common.h"
#include "product.h"

typedef struct {
    Product items[WAREHOUSE_MAX];
    size_t count;
} Warehouse;

Status warehouse_load(Warehouse *wh, const char *path);
int    warehouse_find(const Warehouse *wh, const char *name);
Status warehouse_take(Warehouse *wh, int index, double quantity);

#endif