#ifndef RECEIPT_H
#define RECEIPT_H

#include <stddef.h>
#include <stdio.h>
#include "common.h"
#include "product.h"

typedef struct {
    Product items[RECEIPT_MAX];
    size_t count;
} Receipt;

void   receipt_init(Receipt *r);
Status receipt_add(Receipt *r, const Product *p, double qty);
double receipt_total(const Receipt *r);
void   receipt_print(const Receipt *r, FILE *out);

#endif