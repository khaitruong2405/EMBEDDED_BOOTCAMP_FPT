/**
 * CMD_LINE_MINE.C - Tu implement Pattern Table
 * BT 2 - CMD_LINE_TABLE_PATTERN
 */
#include <stdio.h>
#include <string.h>
#include "../include/cmd_line_mine.h"

/* Tach ten lenh dau tien tu chuoi input */
static mine_cmd_status_t lay_ten_lenh(const uint8_t *raw_input, char *keyword_buf, uint8_t buf_size) {
    uint8_t i = 0;

    if (raw_input == NULL) {
        return MINE_CMD_INPUT_NULL;
    }

    if (keyword_buf == NULL || buf_size == 0U) {
        return MINE_CMD_UNKNOWN;
    }

    while (*raw_input == ' ') {
        raw_input++;
    }

    if (*raw_input == '\0') {
        return MINE_CMD_UNKNOWN;
    }

    while (*raw_input != '\0' && *raw_input != ' ' && *raw_input != '\r' && *raw_input != '\n') {
        if (i >= (buf_size - 1U)) {
            return MINE_CMD_OVERFLOW;
        }

        keyword_buf[i++] = (char)*raw_input;
        raw_input++;
    }

    keyword_buf[i] = '\0';
    return MINE_CMD_OK;
}

uint8_t mine_cmd_dispatch(const mine_cmd_entry_t *registry, uint8_t *raw_input) {
    char keyword[MINE_CMD_LIMIT];
    uint8_t index = 0;
    mine_cmd_status_t status;

    /* Kiem tra bang lenh */
    if (registry == NULL) {
        return MINE_CMD_TABLE_EMPTY;
    }

    /* Lay ten lenh truoc khi so sanh voi bang lenh */
    status = lay_ten_lenh(raw_input, keyword, MINE_CMD_LIMIT);

    if (status != MINE_CMD_OK) {
        return status;
    }

    /* Duyet tung muc trong bang lenh */
    while (registry[index].keyword != NULL) {
        if (strcmp(registry[index].keyword, keyword) == 0) {
            if (registry[index].handler != NULL) {
                registry[index].handler(raw_input);
            }
            return MINE_CMD_OK;
        }
        index++;
    }

    printf("[MINE] command not found: %s\n", keyword);
    return MINE_CMD_UNKNOWN;
}
