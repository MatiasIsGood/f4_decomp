// src/f4staging/f4blk_141340000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1413490e0
namespace f4m_1413490e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413490e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141345e60(HashMap_1413490e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141348280(HashMap_1413490e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1413490e0(HashMap_1413490e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141345e60(map, map->entries, hash, key, value, &existed))
    {
        FUN_141348280(map);
    }
}
}   // namespace f4m_1413490e0

// @f4 0x141349170
namespace f4m_141349170 {
struct HashMap_141349170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141345fd0(HashMap_141349170* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141348390(HashMap_141349170* map);

void FUN_141349170(HashMap_141349170* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141345fd0(map, map->entries, keyHash, key, value, &result))
        FUN_141348390(map);
}
}   // namespace f4m_141349170

// @f4 0x141349200
namespace f4m_141349200 {
struct HashMap_141349200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141346140(HashMap_141349200* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1413484a0(HashMap_141349200* map);

void FUN_141349200(HashMap_141349200* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141346140(map, map->entries, keyHash, key, value, &result))
        FUN_1413484a0(map);
}
}   // namespace f4m_141349200

// @f4 0x1413493a0
namespace f4m_1413493a0 {
struct FixedString_1413493a0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int FUN_1413493a0(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1413493a0::FUN_1413493a0(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 36;
        if (needed > 36) {
            needed = 36;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1413493a0

// @f4 0x1413494c0
namespace f4m_1413494c0 {
struct FixedString_1413494c0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint32_t b020;
    uint8_t b024;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int FUN_1413494c0(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1413494c0::FUN_1413494c0(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 37;
        if (needed > 37) {
            needed = 37;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1413494c0

// @f4 0x1413496c0
namespace f4m_1413496c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1413496c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413496c0

// @f4 0x1413496f0
namespace f4m_1413496f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1413496f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413496f0

// @f4 0x141349820
namespace f4m_141349820 {
uint64_t FUN_140436ff0();
uint64_t FUN_140437080(uint64_t);
uint64_t FUN_1404347e0(uint64_t);
uint64_t FUN_14134e0a0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14134e2d0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14134e3f0(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142d90f70[];
extern unsigned char DAT_142d90f88[];
extern unsigned char DAT_142d90fa0[];
extern unsigned char DAT_141352540[];
extern unsigned char DAT_141352560[];
extern unsigned char DAT_141352570[];
extern unsigned char DAT_142d42448[];
extern unsigned char DAT_142d90f58[];
extern unsigned char DAT_142d04548[];
extern uint64_t DAT_145adcff0;

uint64_t FUN_141349820(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d90f70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d90f88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d90fa0);
    FUN_140436ff0();
    FUN_140437080(arg1 + 0x8);
    FUN_1404347e0(arg1 + 0x10);
    FUN_14134e0a0(arg1 + 0xa0, reinterpret_cast<uintptr_t>(DAT_141352540), 1);
    FUN_14134e2d0(arg1 + 0x68, reinterpret_cast<uintptr_t>(DAT_141352560), 1);
    FUN_14134e3f0(arg1 + 0x30, reinterpret_cast<uintptr_t>(DAT_141352570), 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d42448);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d90f58);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d04548);
    DAT_145adcff0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d04548);
}
}   // namespace f4m_141349820
