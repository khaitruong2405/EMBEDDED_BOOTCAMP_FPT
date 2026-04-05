/**
 * MAIN TEST CHO BAI 2
 */
#include <assert.h>
#include <stdio.h>
#include "cmd_line_mine.h"

static int32_t hello_handler(uint8_t *raw_input) {
    printf("[HELLO] input: %s\n", raw_input);
    return 0;
}

static int32_t led_handler(uint8_t *raw_input) {
    printf("[LED] input: %s\n", raw_input);
    return 0;
}

static int32_t help_handler(uint8_t *raw_input) {
    (void)raw_input;
    printf("[HELP] supported commands: hello, led, help\n");
    return 0;
}

int main(void) {
    uint8_t cmd1[] = "hello bootcamp";
    uint8_t cmd2[] = "led on";
    uint8_t cmd3[] = "help";
    uint8_t cmd4[] = "unknown";
    uint8_t cmd5[] = "this_command_is_way_too_long";
    uint8_t ret;

    /* Bang lenh cho bai 2 */
    mine_cmd_entry_t my_registry[] = {
        {"hello", hello_handler, "print hello message"},
        {"led",   led_handler,   "simulate led command"},
        {"help",  help_handler,  "show command list"},
        {NULL, NULL, NULL}
    };

    printf("=== TEST MY COMMAND TABLE ===\n\n");

    /* Test lenh hello */
    ret = mine_cmd_dispatch(my_registry, cmd1);
    assert(ret == MINE_CMD_OK);
    printf("Test 1 passed: hello command\n");

    /* Test lenh led */
    ret = mine_cmd_dispatch(my_registry, cmd2);
    assert(ret == MINE_CMD_OK);
    printf("Test 2 passed: led command\n");

    /* Test lenh help */
    ret = mine_cmd_dispatch(my_registry, cmd3);
    assert(ret == MINE_CMD_OK);
    printf("Test 3 passed: help command\n");

    /* Test lenh khong ton tai */
    ret = mine_cmd_dispatch(my_registry, cmd4);
    assert(ret == MINE_CMD_UNKNOWN);
    printf("Test 4 passed: unknown command\n");

    /* Test lenh qua dai */
    ret = mine_cmd_dispatch(my_registry, cmd5);
    assert(ret == MINE_CMD_OVERFLOW);
    printf("Test 5 passed: long command\n");

    printf("\n=== ALL TESTS PASSED ===\n");
    return 0;
}
