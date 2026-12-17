#include "common.h"

const char *status_str(Status s) {
    switch (s) {
        case OK:            return "OK";
        case ERR_FILE_OPEN: return "ERR_FILE_OPEN";
        case ERR_FILE_READ: return "ERR_FILE_READ";
        case ERR_PARSE:     return "ERR_PARSE";
        case ERR_NOT_FOUND: return "ERR_NOT_FOUND";
        case ERR_STOCK:     return "ERR_STOCK";
        case ERR_MEMORY:    return "ERR_MEMORY";
    }
    return "UNKNOWN";
}