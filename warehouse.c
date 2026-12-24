#include "warehouse.h"
#include "str_utils.h"
#include <stdio.h>
#include <string.h>

static Status parse_line(char *line, Product *out) {
    char *fields[5];
    int n = 0;

    for (char *tok = strtok(line, ";\r\n"); tok && n < 5;
         tok = strtok(NULL, ";\r\n")) {
        fields[n++] = tok;
    }
    if (n != 5) return ERR_PARSE;

    double price, qty;
    if (!str_parse_double(fields[2], &price)) return ERR_PARSE;
    if (!str_parse_double(fields[3], &qty))   return ERR_PARSE;

    product_init(out, fields[0], fields[1], price, qty, fields[4]);
    return OK;
}

Status warehouse_load(Warehouse *wh, const char *path) {
    if (!wh) return ERR_PARSE;
    wh->count = 0;

    FILE *f = fopen(path, "r");
    if (!f) return ERR_FILE_OPEN;

    char line[MAX_LINE_LEN];
    Status st = OK;

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n' ||
            line[0] == '\r' || line[0] == '\0')
            continue;

        if (wh->count >= WAREHOUSE_MAX) {
            st = ERR_STOCK;
            break;
        }
        Status r = parse_line(line, &wh->items[wh->count]);
        if (r != OK) {
            st = r;
            break;
        }
        wh->count++;
    }

    fclose(f);
    return st;
}

int warehouse_find(const Warehouse *wh, const char *name_or_barcode) {
    if (!wh || !name_or_barcode) return -1;
    for (size_t i = 0; i < wh->count; i++) {
        if (str_ieq(wh->items[i].name,    name_or_barcode) ||
            str_ieq(wh->items[i].barcode, name_or_barcode)) {
            return (int)i;
        }
    }
    return -1;
}

Status warehouse_take(Warehouse *wh, int index, double quantity) {
    if (!wh || index < 0 || (size_t)index >= wh->count) return ERR_NOT_FOUND;

    Product *p = &wh->items[index];
    if (p->quantity < quantity) return ERR_STOCK;

    p->quantity -= quantity;
    return OK;
}