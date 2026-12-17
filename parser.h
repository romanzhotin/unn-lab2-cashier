#ifndef PARSER_H
#define PARSER_H

#include "common.h"
#include "warehouse.h"

typedef struct {
    int product_index;   /* индекс товара в складе */
    double quantity;     /* запрошенное количество */
} OrderItem;

/* Разбирает строку заказа: ищет число и товар в любом порядке.
 * Лишние слова игнорируются.
 * Возвращает OK и заполняет out, либо ERR_PARSE (нет числа / число <= 0),
 * либо ERR_NOT_FOUND (товар не найден на складе). */
Status parser_parse_line(const char *line, const Warehouse *wh, OrderItem *out);

#endif