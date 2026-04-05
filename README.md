# CMD_LINE_TABLE_PATTERN

Bài tập thực hành pattern `Table` trong Embedded C.

## Cấu trúc thư mục
```
CMD_LINE_TABLE_PATTERN/
|- include/
| |- cmd_line.h
| |- cmd_line_mine.h
| `- xprintf.h
|- src/
|  |- cmd_line.c
|  `- cmd_line_mine.c
|- test_cmd_line.c
|- main_test.c
`- README.md
```
## Bai 1 - Unit test cho `cmd_line.c`

File sử dụng:

- test_cmd_line.c
- src/cmd_line.c

Cách build và chạy:

```powershell
gcc -I include test_cmd_line.c src\cmd_line.c -o test_cmd_line.exe
.\test_cmd_line.exe
```

Nội dung kiểm tra:

- lệnh hợp lệ
- lệnh không tồn tại
- chuỗi rỗng
- chuỗi chỉ có khoảng trắng
- bảng lệnh NULL
- lệnh quá dài

Kết quả:
```text
=== UNIT TEST CMD_LINE (Pattern Table) ===

[CMD] Hello executed! argv = hello world 123
Test 1 passed: valid command
Test 2 passed: unknown command
Test 3 passed: empty command
Test 4 passed: spaces only
Test 5 passed: NULL table
Test 6 passed: long command

=== ALL TESTS PASSED ==
```
## Bai 2 - Tự viết command parser

File sử dụng:

- include/cmd_line_mine.h
- src/cmd_line_mine.c
- main_test.c

Cách build và chạy:

```powershell
gcc -I include main_test.c src\cmd_line_mine.c -o main_test.exe
.\main_test.exe
```

Chức năng chính:

- tách lệnh đầu tiên từ chuỗi input
- so sanh lệnh với bảng đăng ký
- gởi đúng hàm xử lý
- trả về mã trạng thái phù hợp

Kết quả:
```text
=== TEST MY COMMAND TABLE ===

[HELLO] input: hello bootcamp
Test 1 passed: hello command
[LED] input: led on
Test 2 passed: led command
[HELP] supported commands: hello, led, help
Test 3 passed: help command
[MINE] command not found: unknown
Test 4 passed: unknown command
Test 5 passed: long command

=== ALL TESTS PASSED ===
```
