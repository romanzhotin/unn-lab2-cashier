#include "product.h"
#include <stdio.h>

void product_init(Product *p, const char *barcode, const char *name,
                  double price, double quantity, const char *unit) {
    if (!p) return;
    snprintf(p->barcode, sizeof(p->barcode), "%s", barcode ? barcode : "");
    snprintf(p->name,    sizeof(p->name),    "%s", name    ? name    : "");
    snprintf(p->unit,    sizeof(p->unit),    "%s", unit    ? unit    : "");
    p->price    = price;
    p->quantity = quantity;
}

void product_print(const Product *p) {
    if (!p) return;
    printf("%-12s | %-24s | %8.2f | %8.2f %s\n",
           p->barcode, p->name, p->price, p->quantity, p->unit);
}