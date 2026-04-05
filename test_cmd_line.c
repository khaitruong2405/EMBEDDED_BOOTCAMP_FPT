/**
 * Bai 1 - Unit test cho cmd_line.c
 * Kiem tra parser theo pattern bang lenh
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "cmd_line.h"

static int32_t cmd_hello(uint8_t *argv) {
    printf("[CMD] Hello executed! argv = %s\n", (argv != NULL) ? (char *)argv : "NULL");
    return 0;
}

static int32_t cmd_led(uint8_t *argv) {
    printf("[CMD] LED command executed! argv = %s\n", (argv != NULL) ? (char *)argv : "NULL");
    return 0;
}

static int32_t cmd_help(uint8_t *argv) {
    (void)argv;
    printf("[CMD] Help command executed!\n");
    return 0;
}

/* Bang lenh dung de test bai 1 */
static cmd_line_t test_cmd_table[] = {
    {"hello", cmd_hello, "Say hello to everyone"},
    {"led",   cmd_led,   "Control LED (on/off)"},
    {"help",  cmd_help,  "Show this help"},
    {NULL, NULL, NULL}
};

int main(void) {
    uint8_t cmd1[] = "hello world 123";
    uint8_t cmd2[] = "abc";
    uint8_t cmd3[] = "";
    uint8_t cmd4[] = "   ";
    uint8_t cmd_long[] = "this_is_a_very_long_command_that_should_be_too_long";

    printf("=== UNIT TEST CMD_LINE (Pattern Table) ===\n\n");

    /* Test lenh hop le */
    assert(cmd_line_parser(test_cmd_table, cmd1) == CMD_SUCCESS);
    printf("Test 1 passed: valid command\n");

    /* Test lenh khong ton tai */
    assert(cmd_line_parser(test_cmd_table, cmd2) == CMD_NOT_FOUND);
    printf("Test 2 passed: unknown command\n");

    /* Test chuoi rong */
    assert(cmd_line_parser(test_cmd_table, cmd3) == CMD_NOT_FOUND);
    printf("Test 3 passed: empty command\n");

    /* Test chuoi chi co khoang trang */
    assert(cmd_line_parser(test_cmd_table, cmd4) == CMD_NOT_FOUND);
    printf("Test 4 passed: spaces only\n");

    /* Test bang lenh NULL */
    assert(cmd_line_parser(NULL, (uint8_t *)"help") == CMD_TBL_NOT_FOUND);
    printf("Test 5 passed: NULL table\n");

    /* Test lenh qua dai */
    assert(cmd_line_parser(test_cmd_table, cmd_long) == CMD_TOO_LONG);
    printf("Test 6 passed: long command\n");

    printf("\n=== ALL TESTS PASSED ===\n");
    return 0;
}
