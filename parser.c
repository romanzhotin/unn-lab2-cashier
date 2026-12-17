#include "parser.h"
#include "str_utils.h"
#include <stdio.h>
#include <string.h>

Status parser_parse_line(const char *line, const Warehouse *wh, OrderItem *out) {
    if (!line || !wh || !out) return ERR_PARSE;

    /* strtok мутирует строку — копируем во временный буфер. */
    char buf[MAX_LINE_LEN];
    snprintf(buf, sizeof(buf), "%s", line);

    bool have_qty = false;
    bool have_idx = false;
    double qty = 0.0;
    int idx = -1;

    for (char *tok = strtok(buf, " \t\r\n");
         tok != NULL;
         tok = strtok(NULL, " \t\r\n")) {

        if (!have_qty) {
            double v;
            if (str_parse_double(tok, &v)) {
                qty = v;
                have_qty = true;
                continue;
            }
        }
        if (!have_idx) {
            int i = warehouse_find(wh, tok);
            if (i >= 0) {
                idx = i;
                have_idx = true;
            }
        }
    }

    if (!have_qty || qty <= 0.0) return ERR_PARSE;
    if (!have_idx)               return ERR_NOT_FOUND;

    out->product_index = idx;
    out->quantity      = qty;
    return OK;
}