#ifndef SHVI_PACKAGE_OPS_H
#define SHVI_PACKAGE_OPS_H

#include <stdint.h>

/* Takes zero arguments. On SHVI_OK the uint64_t result is the script.rpf size in bytes. */
#define SHVI_OP_SCRIPT_ARCHIVE_SIZE UINT64_C(1)

/* Current VIctory present token, zero arguments. SHVI_NOT_FOUND outside a present event. */
#define SHVI_OP_PRESENT_TOKEN UINT64_C(2)

#endif
