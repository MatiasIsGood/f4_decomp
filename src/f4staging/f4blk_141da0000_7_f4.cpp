// src/f4staging/f4blk_141da0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141da7c30
namespace f4m_141da7c30 {
extern void* DAT_14382a4d0;

void* FUN_141df8eb0(void* obj);
void FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
void FUN_1414b0180(void* dst, const void* src);
void FUN_1414b01c0(void* str);

struct RefObj_141da7c30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str_141da7c30 {
    void* ptr;
    __forceinline Str_141da7c30() {}
    __forceinline Str_141da7c30(const Str_141da7c30& o) { FUN_1414b0180(this, &o); }
    __forceinline ~Str_141da7c30() { FUN_1414b01c0(this); }
};

struct RefPtr_141da7c30 {
    RefObj_141da7c30* ptr;
    __forceinline RefPtr_141da7c30() {}
    __forceinline RefPtr_141da7c30(const RefPtr_141da7c30& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr_141da7c30() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry_141da7c30 {
    Str_141da7c30 a;
    Str_141da7c30 b;
    RefPtr_141da7c30 ref;
    __forceinline Entry_141da7c30() {}
    __forceinline Entry_141da7c30(const Entry_141da7c30& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry_141da7c30() {}
};

Entry_141da7c30* FUN_141748c60(Entry_141da7c30* dst, void* p1, void* p2, void* p3);

struct Arr_141da7c30 {
    Entry_141da7c30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx_141da7c30 {
    Arr_141da7c30* arr;
};

int32_t FUN_141da7c30(Ctx_141da7c30* ctx, void* arg)
{
    void* name = FUN_141df8eb0(ctx);
    Entry_141da7c30 tmp;
    Entry_141da7c30* src = FUN_141748c60(&tmp, 0, arg, name);
    Arr_141da7c30* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        FUN_1414d7200(&DAT_14382a4d0, arr, sizeof(Entry_141da7c30));
    }
    Entry_141da7c30* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry_141da7c30(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace f4m_141da7c30

// @f4 0x141da7d80
namespace f4m_141da7d80 {
extern void* DAT_14382a4d0;

void* FUN_1419b3bc0(void* obj);
void FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
void FUN_1414b0180(void* dst, const void* src);
void FUN_1414b01c0(void* str);

struct RefObj_141da7c30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str_141da7c30 {
    void* ptr;
    __forceinline Str_141da7c30() {}
    __forceinline Str_141da7c30(const Str_141da7c30& o) { FUN_1414b0180(this, &o); }
    __forceinline ~Str_141da7c30() { FUN_1414b01c0(this); }
};

struct RefPtr_141da7c30 {
    RefObj_141da7c30* ptr;
    __forceinline RefPtr_141da7c30() {}
    __forceinline RefPtr_141da7c30(const RefPtr_141da7c30& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr_141da7c30() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry_141da7c30 {
    Str_141da7c30 a;
    Str_141da7c30 b;
    RefPtr_141da7c30 ref;
    __forceinline Entry_141da7c30() {}
    __forceinline Entry_141da7c30(const Entry_141da7c30& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry_141da7c30() {}
};

Entry_141da7c30* FUN_141748c60(Entry_141da7c30* dst, void* p1, void* p2, void* p3);

struct Arr_141da7c30 {
    Entry_141da7c30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx_141da7c30 {
    Arr_141da7c30* arr;
};

int32_t FUN_141da7d80(Ctx_141da7c30* ctx, void* arg)
{
    void* name = FUN_1419b3bc0(ctx);
    Entry_141da7c30 tmp;
    Entry_141da7c30* src = FUN_141748c60(&tmp, 0, arg, name);
    Arr_141da7c30* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        FUN_1414d7200(&DAT_14382a4d0, arr, sizeof(Entry_141da7c30));
    }
    Entry_141da7c30* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry_141da7c30(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace f4m_141da7d80
