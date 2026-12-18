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

/* Длина строки в символах UTF-8 (байты-продолжения 10xxxxxx пропускаем). */
static size_t utf8_len(const char *s) {
    size_t n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if ((*p & 0xC0) != 0x80) n++;
    }
    return n;
}

/* Левое выравнивание: строка + пробелы справа до width символов. */
static void print_left(FILE *out, const char *s, size_t width) {
    fputs(s, out);
    size_t len = utf8_len(s);
    for (size_t i = len; i < width; i++) fputc(' ', out);
}

/* Правое выравнивание: пробелы слева + строка до width символов. */
static void print_right(FILE *out, const char *s, size_t width) {
    size_t len = utf8_len(s);
    for (size_t i = len; i < width; i++) fputc(' ', out);
    fputs(s, out);
}

void receipt_print(const Receipt *r, FILE *out) {
    if (!r || !out) return;

    /* Товар(20) + ' ' + Кол-во(8) + ' ' + Ед.(8) + ' ' + Цена(8) + ' ' + Сумма(8) = 56 */
    const char *sep =
        "--------------------------------------------------------\n";

    fputs(sep, out);
    print_left(out, "Товар", 20);     fputc(' ', out);
    print_right(out, "Кол-во", 8);    fputc(' ', out);
    print_left(out, "Ед.", 8);        fputc(' ', out);
    print_right(out, "Цена", 8);      fputc(' ', out);
    print_right(out, "Сумма", 8);     fputc('\n', out);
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

        print_left(out, name, 20);    fputc(' ', out);
        print_right(out, qty_s, 8);   fputc(' ', out);
        print_left(out, p->unit, 8);  fputc(' ', out);
        print_right(out, price_s, 8); fputc(' ', out);
        print_right(out, total_s, 8); fputc('\n', out);
    }

    fputs(sep, out);

    char total_s[32];
    format_number(total_s, sizeof(total_s), receipt_total(r));
    print_left(out, "Итого:", 48);
    print_right(out, total_s, 8);
    fputc('\n', out);
}