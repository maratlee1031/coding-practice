// Week 2 project: hexdump. Print every byte of a file in hex, 16 per line.
// It uses all three C lessons of this week:
//   Day 9  function pointers (count_bytes takes a test function)
//   Day 11 malloc / free (read_all loads the whole file into the heap)
//   Day 13 packed struct + little endian (the sample file you will read)
//
// Build:
//   gcc -std=c17 -Wall -Wextra hexdump.c -o hexdump
// Run the tests (no file name):
//   ./hexdump
// Dump a file:
//   ./hexdump sample.bin
//   ./hexdump hexdump.c | Select-Object -First 5
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Can this byte be shown as a normal character? Printable ASCII is 0x20 (' ') to 0x7E ('~').
int is_printable(uint8_t c) {
    // TODO
    return c >= 0x20 && c <= 0x7E;
}    

int is_zero(uint8_t c) {
    return c == 0;
}

// 2. How many of the n bytes make pred return true? (pred is a function pointer, Day 9)
size_t count_bytes(const uint8_t *buf, size_t n, int (*pred)(uint8_t)) {
    // TODO
    size_t count = 0;
    for (size_t i = 0; i < n; i++) {
        if (pred(buf[i])) {
            count++;
        }
    }
    return count;
}

// 3. Format ONE line (n = 1..16 bytes that start at `offset`) into out, like Linux `hexdump -C`:
//      00000000  48 65 6c 6c 6f 2c 20 77  6f 72 6c 64 21 0a 00 ff  |Hello, world!...|
//    - offset: 8 hex digits, then 2 spaces                       "%08zx  "
//    - 16 slots: a byte is "%02x " ; a missing byte is 3 spaces  "   "
//    - one extra space after the 8th slot
//    - then " |", the characters (not printable -> '.'), then "|"
//    out has room for LINE_MAX_LEN chars. Returns the length of the line.
#define LINE_MAX_LEN 80

int format_line(char *out, size_t offset, const uint8_t *buf, size_t n) {
    // TODO: build it step by step with len += snprintf(out + len, LINE_MAX_LEN - len, ...)
    size_t len = 0;
    len += snprintf(out + len, LINE_MAX_LEN - len, "%08zx  ", offset);
    for (size_t i = 0; i < 16; i++) {
        if (i < n) {
            len += snprintf(out + len, LINE_MAX_LEN - len, "%02x ", buf[i]);
        } else {
            len += snprintf(out + len, LINE_MAX_LEN - len, "   ");
        }
        if (i == 7) {
            len += snprintf(out + len, LINE_MAX_LEN - len, " ");
        }
    }
    len += snprintf(out + len, LINE_MAX_LEN - len, " |");
    for (size_t i = 0; i < n; i++) {
        if (is_printable(buf[i])) {
            len += snprintf(out + len, LINE_MAX_LEN - len, "%c", buf[i]);
        } else {
            len += snprintf(out + len, LINE_MAX_LEN - len, ".");
        }
    }
    len += snprintf(out + len, LINE_MAX_LEN - len, "|");
    return len;
}

// 4. Read a whole file into a new heap block (Day 11). Set *n to its size.
//    Return NULL if the file cannot be opened or malloc fails. The caller frees the block.
//    Open with "rb": in text mode Windows changes "\r\n" and you would not see the real bytes.
//    Size of a file: fseek(f, 0, SEEK_END); long size = ftell(f); fseek(f, 0, SEEK_SET);
uint8_t *read_all(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0) {
        fclose(f);
        return NULL;
    }

    uint8_t *buf = malloc((size_t)size);
    if (buf == NULL && size > 0) {
        fclose(f);
        return NULL;
    }

    size_t got = fread(buf, 1, (size_t)size, f);
    fclose(f);
    if (got != (size_t)size) {
        free(buf);
        return NULL;
    }

    *n = (size_t)size;
    return buf;
}

// 5. Print every line of buf with format_line, then a summary line:
//      <n> bytes, <p> printable, <z> zero
void dump(const uint8_t *buf, size_t n) {
    char line[LINE_MAX_LEN];
    for (size_t offset = 0; offset < n; offset += 16) {
        size_t chunk = (n - offset > 16) ? 16 : (n - offset);
        format_line(line, offset, buf + offset, chunk);
        printf("%s\n", line);
    }
    size_t p = count_bytes(buf, n, is_printable);
    size_t z = count_bytes(buf, n, is_zero);
    printf("%zu bytes, %zu printable, %zu zero\n", n, p, z);
}

// ---------------- the sample file: a packed record, little endian (Day 13) ----------------
struct __attribute__((packed)) record {
    char tag[4];       // "REC1", no '\0'
    uint8_t version;   // 2
    uint16_t count;    // 0x0102
    uint32_t value;    // 0x12345678
    int16_t temp;      // -2
};

int write_sample(const char *path) {
    struct record r;
    memcpy(r.tag, "REC1", 4);
    r.version = 2;
    r.count = 0x0102;
    r.value = 0x12345678;
    r.temp = -2;
    const char msg[] = "Hello, hexdump!\n";
    FILE *f = fopen(path, "wb");
    if (f == NULL) return -1;
    fwrite(&r, sizeof r, 1, f);
    fwrite(msg, 1, sizeof msg - 1, f);
    fclose(f);
    return 0;
}

// ---------------- tests: do not change ----------------
void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int run_tests(void) {
    check("1 is_printable", is_printable('A') && is_printable(' ') && is_printable('~') &&
                                !is_printable('\n') && !is_printable(0x7F) && !is_printable(0));

    const uint8_t data[] = {'a', 0, 'b', 0, 0, '\t'};
    check("2 count_bytes", count_bytes(data, 6, is_printable) == 2 &&
                               count_bytes(data, 6, is_zero) == 3 &&
                               count_bytes(data, 0, is_zero) == 0);

    const uint8_t hello[] = "Hello, world!\n\0\xff";
    char line[LINE_MAX_LEN];
    memset(line, 0, sizeof line);
    int len1 = format_line(line, 0, hello, 16);
    int ok3 = len1 == 78 &&
              strcmp(line, "00000000  48 65 6c 6c 6f 2c 20 77  6f 72 6c 64 21 0a 00 ff  "
                           "|Hello, world!...|") == 0;
    memset(line, 0, sizeof line);
    int len2 = format_line(line, 0x1230, (const uint8_t *)"AB", 2);
    ok3 = ok3 && len2 == 64 &&
          strcmp(line, "00001230  41 42                                             |AB|") == 0;
    check("3 format_line", ok3);

    size_t n = 0;
    uint8_t *buf = NULL;
    int ok4 = write_sample("sample.bin") == 0;
    if (ok4) buf = read_all("sample.bin", &n);
    ok4 = ok4 && buf != NULL && n == sizeof(struct record) + 16 && memcmp(buf, "REC1", 4) == 0 &&
          buf[7] == 0x78 && buf[n - 1] == '\n';
    size_t dummy = 123;
    ok4 = ok4 && read_all("no_such_file.bin", &dummy) == NULL;
    check("4 read_all", ok4);

    if (buf != NULL) {
        printf("\nsample.bin:\n");
        dump(buf, n);
        free(buf);
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) return run_tests();
    size_t n = 0;
    uint8_t *buf = read_all(argv[1], &n);
    if (buf == NULL) {
        fprintf(stderr, "cannot read %s\n", argv[1]);
        return 1;
    }
    dump(buf, n);
    free(buf);
    return 0;
}
