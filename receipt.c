#include "receipt.h"
#include <ctype.h>
#include <stdio.h>

void receipt_init(Receipt *r) {
    if (r) r->count = 0;
}

Status receipt_add(Receipt *r, const Product *p, double qty) {
    if (!r || !p) return ERR_PARSE;
    if (r->count >= RECEIPT_MAX) return ERR_STOCK;

    Product copy = *p;
    copy.quantity = qty;
    r->items[r->count++] = copy;
    return OK;
}

double receipt_total(const Receipt *r) {
    if (!r) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < r->count; i++) {
        sum += r->items[i].price * r->items[i].quantity;
    }
    return sum;
}

/* Форматирует число с запятой: 105.0 → "105,0". */
static void format_number(char *buf, size_t n, double v) {
    snprintf(buf, n, "%.1f", v);
    for (char *p = buf; *p; p++) {
        if (*p == '.') *p = ',';
    }
}

void receipt_print(const Receipt *r, FILE *out) {
    if (!r || !out) return;

    /* 47 = 20 + 1 + 8 + 1 + 8 + 1 + 8 — ширина таблицы. */
    const char *sep =
        "-----------------------------------------------\n";

    fputs(sep, out);
    fprintf(out, "%-20s %8s %8s %8s\n", "Товар", "Кол-во", "Цена", "Сумма");
    fputs(sep, out);

    for (size_t i = 0; i < r->count; i++) {
        const Product *p = &r->items[i];

        char name[MAX_NAME_LEN];
        snprintf(name, sizeof(name), "%s", p->name);
        if (name[0]) name[0] = (char)toupper((unsigned char)name[0]);

        char qty_s[32], price_s[32], total_s[32];
        format_number(qty_s, sizeof(qty_s), p->quantity);
        format_number(price_s, sizeof(price_s), p->price);
        format_number(total_s, sizeof(total_s), p->price * p->quantity);

        fprintf(out, "%-20s %8s %8s %8s\n", name, qty_s, price_s, total_s);
    }

    fputs(sep, out);

    char total_s[32];
    format_number(total_s, sizeof(total_s), receipt_total(r));
    fprintf(out, "Итого:%41s\n", total_s);
}