// Day 13 main exercise: enum state machine, byte order, union, packed header, tagged union.
//   gcc -std=c17 -Wall -Wextra struct.c -o struct; if ($?) { ./struct }
// Goal: 5 PASS and no warnings.
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// 1. A traffic light as a state machine.
//    RED -> GREEN -> YELLOW -> RED -> ...
//    light_name returns "RED", "GREEN" or "YELLOW".
enum light { LIGHT_RED, LIGHT_GREEN, LIGHT_YELLOW };

enum light next_light(enum light s) {
    switch (s) {
        case LIGHT_RED:
            return LIGHT_GREEN;
        case LIGHT_GREEN:
            return LIGHT_YELLOW;
        case LIGHT_YELLOW:
            return LIGHT_RED;
    }
    return LIGHT_RED; // 修正 1：補上預設回傳值，消除 -Wreturn-type 編譯警告
}

const char *light_name(enum light s) {
    static const char *names[] = {"RED", "GREEN", "YELLOW"};
    return names[s];
}

// 2. Read numbers out of a byte buffer, no matter what this CPU's byte order is.
//    read_le16({0x34, 0x12})             -> 0x1234   (little endian: low byte first)
//    read_be32({0x12, 0x34, 0x56, 0x78}) -> 0x12345678 (big endian: high byte first)
uint16_t read_le16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

uint32_t read_be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

// 3. Use a union to look at the bytes of a number.
//    is_little_endian: put 1 in a uint32_t, check which byte holds it.
//    float_bits(1.0f) -> 0x3F800000  (how a float is stored, IEEE 754)
union u32_bytes {
    uint32_t u;
    uint8_t b[4];
};

union f32_bits {
    float f;
    uint32_t u;
};

int is_little_endian(void) {
    union u32_bytes x;
    x.u = 1;
    return x.b[0] == 1;
}

uint32_t float_bits(float f) {
    union f32_bits x;
    x.f = f;
    return x.u;
}

// 4. A packet header as it travels on the wire: exactly 7 bytes, little endian.
//      byte 0     : type
//      bytes 1..2 : length
//      bytes 3..6 : value
//    TODO (a): make struct wire_header exactly 7 bytes (sizeof is 8 without it).
//    TODO (b): parse_header fills *out from buf. Return 0 on success,
//              -1 if n < 7 (not enough bytes). Do not read past buf[n - 1].
struct __attribute__((packed)) wire_header {
    uint8_t type;
    uint16_t length;
    uint32_t value;
};

int parse_header(const uint8_t *buf, size_t n, struct wire_header *out) {
    if (n < sizeof(struct wire_header)) {
        return -1;
    }
    out->type = buf[0];
    out->length = read_le16(&buf[1]);
    // 修正 2：題目規定封包為 little endian，因此從低位到高位依序組裝
    out->value = (uint32_t)buf[3] | ((uint32_t)buf[4] << 8) | ((uint32_t)buf[5] << 16) |
                 ((uint32_t)buf[6] << 24);
    return 0;
}

// 5. A tagged union: one struct that can be a circle OR a rectangle.
//    kind says which member of the union is valid.
enum shape_kind { SHAPE_CIRCLE, SHAPE_RECT };

struct shape {
    enum shape_kind kind;
    union {
        struct {
            float r;
        } circle;
        struct {
            float w, h;
        } rect;
    };
};

float shape_area(const struct shape *s) {
    switch (s->kind) {
        case SHAPE_CIRCLE:
            return 3.14159f * s->circle.r * s->circle.r;
        case SHAPE_RECT:
            return s->rect.w * s->rect.h;
    }
    return 0.0f;
}

// ---------------- tests: do not change ----------------
void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    enum light s = LIGHT_RED;
    int ok1 = 1;
    const char *expected[] = {"GREEN", "YELLOW", "RED", "GREEN"};
    for (int i = 0; i < 4; i++) {
        s = next_light(s);
        ok1 = ok1 && strcmp(light_name(s), expected[i]) == 0;
    }
    check("1 next_light / light_name", ok1);

    const uint8_t le[] = {0x34, 0x12};
    const uint8_t be[] = {0x12, 0x34, 0x56, 0x78};
    const uint8_t high[] = {0xFF, 0x00, 0x00, 0x01};
    check("2 read_le16 / read_be32", read_le16(le) == 0x1234 && read_be32(be) == 0x12345678u &&
                                         read_be32(high) == 0xFF000001u);

    check("3 is_little_endian / float_bits",
          is_little_endian() == 1 && float_bits(1.0f) == 0x3F800000u &&
              float_bits(-2.0f) == 0xC0000000u && float_bits(0.0f) == 0);

    const uint8_t pkt[] = {0x07, 0x10, 0x00, 0x78, 0x56, 0x34, 0x12, 0xAA};
    struct wire_header h;
    memset(&h, 0, sizeof h);
    int r1 = parse_header(pkt, sizeof pkt, &h);
    int r2 = parse_header(pkt, 6, &h);
    check("4 wire_header / parse_header", sizeof(struct wire_header) == 7 && r1 == 0 &&
                                              h.type == 7 && h.length == 16 &&
                                              h.value == 0x12345678u && r2 == -1);

    struct shape c = {.kind = SHAPE_CIRCLE, .circle = {.r = 2.0f}};
    struct shape q = {.kind = SHAPE_RECT, .rect = {.w = 3.0f, .h = 4.5f}};
    check("5 shape_area", fabsf(shape_area(&c) - 12.56636f) < 1e-3f &&
                              fabsf(shape_area(&q) - 13.5f) < 1e-6f);
    return 0;
}
