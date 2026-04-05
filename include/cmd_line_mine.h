#ifndef CMD_LINE_MINE_H
#define CMD_LINE_MINE_H

#include <stdint.h>

/* Do dai toi da cua ten lenh */
#define MINE_CMD_LIMIT 16U

/* Cac ma trang thai tra ve */
typedef enum {
    MINE_CMD_OK = 0,
    MINE_CMD_UNKNOWN,
    MINE_CMD_OVERFLOW,
    MINE_CMD_TABLE_EMPTY,
    MINE_CMD_INPUT_NULL
} mine_cmd_status_t;

/* Kieu con tro ham xu ly lenh */
typedef int32_t (*mine_cmd_handler_t)(uint8_t *raw_input);

/* Cau truc cua mot muc trong bang lenh */
typedef struct {
    const char *keyword;
    mine_cmd_handler_t handler;
    const char *description;
} mine_cmd_entry_t;

/* Ham phan tich lenh va goi ham xu ly tuong ung */
uint8_t mine_cmd_dispatch(const mine_cmd_entry_t *registry, uint8_t *raw_input);

#endif
