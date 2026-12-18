#include <stdio.h>
#include <string.h>
#include "common.h"
#include "warehouse.h"
#include "parser.h"
#include "receipt.h"

#define DEFAULT_WAREHOUSE "data/warehouse.txt"
#define DEFAULT_ORDER     "data/order.txt"
#define DEFAULT_RECEIPT   "data/receipt.txt"

int main(int argc, char *argv[]) {
    const char *wh_path  = (argc >= 2) ? argv[1] : DEFAULT_WAREHOUSE;
    const char *ord_path = (argc >= 3) ? argv[2] : DEFAULT_ORDER;
    const char *rc_path  = (argc >= 4) ? argv[3] : DEFAULT_RECEIPT;

    Warehouse wh;
    Status st = warehouse_load(&wh, wh_path);
    if (st != OK) {
        fprintf(stderr, "warehouse load failed: %s (%s)\n",
                status_str(st), wh_path);
        return 1;
    }

    FILE *ord = fopen(ord_path, "r");
    if (!ord) {
        fprintf(stderr, "cannot open order file: %s\n", ord_path);
        return 1;
    }

    Receipt rc;
    receipt_init(&rc);

    char line[MAX_LINE_LEN];
    int line_no = 0;

    while (fgets(line, sizeof(line), ord)) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';

        OrderItem item;
        Status ps = parser_parse_line(line, &wh, &item);
        if (ps != OK) {
            fprintf(stderr, "line %d: %s (%s)\n",
                    line_no, status_str(ps), line);
            continue;
        }

        Status ts = warehouse_take(&wh, item.product_index, item.quantity);
        if (ts != OK) {
            fprintf(stderr, "line %d: %s\n", line_no, status_str(ts));
            continue;
        }

        Status as = receipt_add(&rc, &wh.items[item.product_index],
                                item.quantity);
        if (as != OK) {
            fprintf(stderr, "line %d: %s\n", line_no, status_str(as));
            continue;
        }
    }
    fclose(ord);

    receipt_print(&rc, stdout);

    FILE *out = fopen(rc_path, "w");
    if (!out) {
        fprintf(stderr, "cannot open receipt file: %s\n", rc_path);
        return 1;
    }
    receipt_print(&rc, out);
    fclose(out);

    return 0;
}