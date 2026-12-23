// src/f4staging/f4blk_140cc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140cc7900
namespace f4m_140cc7900 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_140cc7010(void* self, uint32_t a, void* b, uint32_t c);

struct RefCounted_140cc7900 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140cc7900(void* self, void* arg)
{
    void* result = nullptr;
    FUN_14000ab60(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* r8 = *reinterpret_cast<void**>(self);
        FUN_140cc7010(ptr, 0, r8, 0);
        RefCounted_140cc7900* rc = reinterpret_cast<RefCounted_140cc7900*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7900

// @f4 0x140cc7a80
namespace f4m_140cc7a80 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_140cc10d0(void* self, uint32_t flags);

struct RefCounted_140cc7a80 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140cc7a80(void* self, void* a)
{
    void* result = nullptr;
    FUN_14000ab60(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        FUN_140cc10d0(ptr, 0);
        RefCounted_140cc7a80* rc = reinterpret_cast<RefCounted_140cc7a80*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7a80

// @f4 0x140cc7ae0
namespace f4m_140cc7ae0 {
extern "C" void FUN_14000ab60(void* a, void* b);
extern "C" void FUN_140cc10d0(void* self, int flag);

struct RefCounted_140cc7ae0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140cc7ae0(void* self)
{
    uint32_t value = *static_cast<uint32_t*>(self);
    void* result = nullptr;
    uint32_t key = value;
    FUN_14000ab60(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        FUN_140cc10d0(ptr, 0);
        RefCounted_140cc7ae0* rc = reinterpret_cast<RefCounted_140cc7ae0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140cc7ae0

// @f4 0x140cc7bb0
namespace f4m_140cc7bb0 {
extern unsigned char DAT_145a6be60[];
void FUN_140cd4720(void*, void*, void*);

int FUN_140cc7bb0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140cd4720(DAT_145a6be60, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc7bb0

// @f4 0x140cc7be0
namespace f4m_140cc7be0 {
extern unsigned char DAT_145a6be60[];
void FUN_140cd4720(void*);

int FUN_140cc7be0()
{
    FUN_140cd4720(DAT_145a6be60);
    return 1;
}
}   // namespace f4m_140cc7be0

// @f4 0x140cc7c10
namespace f4m_140cc7c10 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac88c0(void* self, uint32_t value);
extern "C" void FUN_140cd4490(void* self, void* obj);
extern "C" void* DAT_145a716b0;

extern "C" int FUN_140cc7c10(void* unused, void* unused2, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(obj);
    if (FUN_141ac81f0(p + 0x30)) {
        FUN_141ac88c0(p + 0x30, 0);
    }
    FUN_140cd4490(&DAT_145a716b0, obj);
    return 1;
}
}   // namespace f4m_140cc7c10

// @f4 0x140cc7c60
namespace f4m_140cc7c60 {
uint8_t FUN_141ac81f0(char*);
void FUN_141ac88c0(char*, uint32_t);
void FUN_140cd4490(char*, char*);
extern char DAT_145a716b0[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cc7c60(char* arg0, char* arg1)
{
    uint8_t result1 = FUN_141ac81f0((arg1 + 0x30));
    if (result1 != 0) {
        FUN_141ac88c0((arg1 + 0x30), 0);
    }
    FUN_140cd4490(DAT_145a716b0, arg1);
    return 1;
}
}   // namespace f4m_140cc7c60

// @f4 0x140cc7cc0
namespace f4m_140cc7cc0 {
extern unsigned char DAT_145a72ec0[];
void FUN_140cd4570(void*, void*, void*);

int FUN_140cc7cc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140cd4570(DAT_145a72ec0, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc7cc0

// @f4 0x140cc7cf0
namespace f4m_140cc7cf0 {
extern unsigned char DAT_145a72ec0[];
void FUN_140cd4570(void*);

int FUN_140cc7cf0()
{
    FUN_140cd4570(DAT_145a72ec0);
    return 1;
}
}   // namespace f4m_140cc7cf0

// @f4 0x140cc7d30
namespace f4m_140cc7d30 {
// The growing byte buffer a save writes into: the block, its capacity and the
// number of bytes already used.  src: reasoned name
typedef struct
{
    uint8_t pad00[8];   // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
} Writer;

// Makes room for the given total byte count in the buffer.
// src: reasoned name
extern "C" void FUN_140d0a110(Writer* writer, uint32_t size);

// The stream that owns the buffer.  src: reasoned name
typedef struct
{
    Writer* writer;     // 0x00
} Stream;

// The handle the writer is reached through.  src: reasoned name
typedef struct
{
    Stream* stream;     // 0x00
} Context;

// Appends one float to the buffer and reports success.
// src: reasoned name
int32_t WriteFloat(Context* self, float value)
{
    Writer* w = self->stream->writer;
    uint32_t newSize = w->size + 4;
    if (newSize > w->capacity)
        FUN_140d0a110(w, newSize);
    *(float*)((char*)w->data + w->size) = value;
    w->size = newSize;
    return 1;
}
}   // namespace f4m_140cc7d30

// @f4 0x140cc7da0
namespace f4m_140cc7da0 {
extern "C" void FUN_141b107a0(void* self, uint32_t a, uint32_t b);
extern "C" bool FUN_140cc8e60(void* self, void* a, void* b, void* c, void* d);
extern "C" void FUN_140cd4640(void* a, void* b);
extern "C" void* DAT_145a6ce70;

extern "C" uint32_t FUN_140cc7da0(void** self, uint32_t a, uint8_t* r8)
{
    void* rbx = *self;
    void* local50 = nullptr;
    uint8_t* rdi = r8 + 8;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rbx);
    uint32_t local40;
    FUN_141b107a0(&local40, edx, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(rdi + 0x20);
    void* rax = &local50;
    void* r9 = rbx;
    void* rcx = rdi;
    void* local58 = rax;
    void* local20 = &local58;
    bool al = FUN_140cc8e60(rcx, rdx, reinterpret_cast<void*>(static_cast<uintptr_t>(r8d)), r9, local20);
    if (al) {
        void* rdx2 = local50;
        FUN_140cd4640(&DAT_145a6ce70, rdx2);
    }
    return 1;
}
}   // namespace f4m_140cc7da0
