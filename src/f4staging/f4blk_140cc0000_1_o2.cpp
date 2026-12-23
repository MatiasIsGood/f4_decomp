// src/f4staging/f4blk_140cc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x140cc10b0
namespace f4m_140cc10b0 {
void FUN_140cc0bc0(int value);

void FUN_140cc10b0()
{
	FUN_140cc0bc0(0);
}
}   // namespace f4m_140cc10b0

// @f4 0x140cc10c0
namespace f4m_140cc10c0 {
void FUN_140cc7010(void*, void*, void*, unsigned char);

void FUN_140cc10c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140cc7010(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_140cc10c0

// @f4 0x140cc1860
namespace f4m_140cc1860 {
// Returns zero.
float FUN_140cc1860()
{
    return 0.0f;
}
}   // namespace f4m_140cc1860

// @f4 0x140cc1870
namespace f4m_140cc1870 {
extern unsigned char DAT_143789690[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_145a6d678[];
void FUN_140c4c720(__int64, __int64);
void FUN_140cc96b0(__int64, __int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b10930(__int64);
__int64 FUN_141b10bf0(__int64);

__int64 FUN_140cc1870(__int64 obj)
{
    unsigned int count;
    __int64 value;
    __int64 cursor = *(__int64*)((char*)obj + 0x28);
    if (cursor != 0) {
        count = *(int*)((char*)obj + 0xc);
        if (count != 0) {
            do {
                --count;
                if (*(__int64*)((char*)cursor + 8) != 0) {
                    FUN_140c4c720(cursor, cursor);
                    *(__int64*)((char*)cursor + 8) = 0;
                }
                cursor += 16;
            } while (count != 0);
        }
        value = *(__int64*)((char*)obj + 0x28);
        if (*(int*)DAT_1438cce00 != 2) {
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        FUN_141b0f2e0((__int64)DAT_1438cc980, value, 0);
        *(int*)((char*)obj + 0xc) = 0;
        *(__int64*)((char*)obj + 0x28) = 0;
    } else {
        *(int*)((char*)obj + 0xc) = 0;
    }
    *(int*)((char*)obj + 0x10) = 0;
    *(int*)((char*)obj + 0x14) = 0;
    FUN_141b10930((__int64)DAT_145a6d678);
    FUN_140cc96b0((__int64)DAT_143789690, obj);
    return FUN_141b10bf0((__int64)DAT_145a6d678);
}
}   // namespace f4m_140cc1870

// @f4 0x140cc1950
namespace f4m_140cc1950 {
extern uint8_t DAT_145a6d678;
extern uint8_t DAT_1437895d8;

extern "C" void FUN_141b10930(void* allocator);
extern "C" void FUN_140cca610(void* receiver, void** items);
extern "C" void FUN_141b10bf0(void* allocator);

struct FloatBox_140cc1950
{
    float value;
};

void* FUN_140cc1950(float arg)
{
    void* result = 0;
    bool flag = false;

    FUN_141b10930(&DAT_145a6d678);
    void* items[3];
    items[0] = &arg;
    items[1] = &flag;
    items[2] = &result;
    FUN_140cca610(&DAT_1437895d8, items);
    void* captured = result;
    FUN_141b10bf0(&DAT_145a6d678);
    return captured;
}
}   // namespace f4m_140cc1950

// @f4 0x140cc19d0
namespace f4m_140cc19d0 {
struct StackObj60
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_145a73290[];
extern void* DAT_145aa4388;
void* FUN_140411410(void*, void*);
void* FUN_140cc3340(void*, float);
void* FUN_140cd2b30(void*, void*);

void FUN_140cc19d0(float apArg1, unsigned char apArg2)
{
    int tmp;
    StackObj60 tmp2;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x2f;
    void* result = FUN_140411410(DAT_145aa4388, &tmp);
    FUN_140cc3340(result, apArg1);
    tmp2.m0 = apArg1;
    tmp2.m4 = apArg2;
    FUN_140cd2b30(DAT_145a73290, &tmp2);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140cc19d0

// @f4 0x140cc1a60
namespace f4m_140cc1a60 {
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);
extern "C" void* DAT_145a6be30;
extern "C" uint8_t DAT_145a6d678;

extern "C" float FUN_140cc1a60()
{
    FUN_141b10930(&DAT_145a6d678);
    void* p = DAT_145a6be30;
    float result;
    if (p != nullptr) {
        result = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x4C);
    } else {
        result = 0.0f;
    }
    FUN_141b10bf0(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1a60

// @f4 0x140cc1ab0
namespace f4m_140cc1ab0 {
extern char DAT_145a6d678;
extern void* DAT_145a6be30;
extern char DAT_1437895d8;

struct Query_140cc1ab0 {
    float* value;
    bool* result;
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_140cca6c0(void* table, Query_140cc1ab0* q);

bool FUN_140cc1ab0(float value)
{
    bool result = false;
    FUN_141b10930(&DAT_145a6d678);
    if (DAT_145a6be30) {
        Query_140cc1ab0 q;
        q.value = &value;
        q.result = &result;
        FUN_140cca6c0(&DAT_1437895d8, &q);
    }
    bool r = result;
    FUN_141b10bf0(&DAT_145a6d678);
    return r;
}
}   // namespace f4m_140cc1ab0

// @f4 0x140cc1cf0
namespace f4m_140cc1cf0 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_141b10bf0(void* self);
extern "C" void* DAT_145a6d678;
extern "C" void* DAT_145a6be30;

extern "C" bool FUN_140cc1cf0()
{
    FUN_141b10930(&DAT_145a6d678);
    void* p = DAT_145a6be30;
    bool result;
    if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x5c) != 0) {
        result = true;
    } else {
        result = false;
    }
    FUN_141b10bf0(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1cf0
