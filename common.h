#ifndef COMMON_H
#define COMMON_H

#define MAX_NAME_LEN    64
#define MAX_BARCODE_LEN 32
#define MAX_UNIT_LEN    32
#define MAX_LINE_LEN    256

#define WAREHOUSE_MAX   256
#define RECEIPT_MAX     128

typedef enum {
    OK = 0,
    ERR_FILE_OPEN,
    ERR_FILE_READ,
    ERR_PARSE,
    ERR_NOT_FOUND,
    ERR_STOCK,
    ERR_MEMORY
} Status;

const char *status_str(Status s);

#endif