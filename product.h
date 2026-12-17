#ifndef PRODUCT_H
#define PRODUCT_H

#include "common.h"

typedef struct {
    char barcode[MAX_BARCODE_LEN];
    char name[MAX_NAME_LEN];
    double price;
    double quantity;
    char unit[MAX_UNIT_LEN];
} Product;

void product_init(Product *p, const char *barcode, const char *name,
                  double price, double quantity, const char *unit);
void product_print(const Product *p);

#endif