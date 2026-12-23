// src/f4staging/f4blk_1414b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414b0010
namespace f4m_1414b0010 {
// src: reasoned layout: two 32-bit values
struct Pair_1414b0010 {
    unsigned int first;   // 00
    unsigned int second;  // 04
};

// src: reasoned; true when both values are non-zero. Name unknown.
bool FUN_1414b0010(const Pair_1414b0010* pair)
{
    Pair_1414b0010 copy = *pair;
    return copy.first != 0 && copy.second != 0;
}
}   // namespace f4m_1414b0010

// @f4 0x1414b0030
namespace f4m_1414b0030 {
void* FUN_140053f30(void* object, const char* name);

// src: a string in the executable ("Wrapping"); true when FUN_140053f30 finds that name. Name unknown.
bool FUN_1414b0030(void* object)
{
    return FUN_140053f30(object, "Wrapping") != 0;
}
}   // namespace f4m_1414b0030

// @f4 0x1414b0050
namespace f4m_1414b0050 {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void FUN_140550cf0(Object*, unsigned __int64, unsigned int);

Object* FUN_1414b0050(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	FUN_140550cf0(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_1414b0050

// @f4 0x1414b0080
namespace f4m_1414b0080 {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void FUN_140550cf0(Object*, unsigned __int64, unsigned int);

Object* FUN_1414b0080(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	FUN_140550cf0(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_1414b0080

// @f4 0x1414b00b0
namespace f4m_1414b00b0 {
void* FUN_141b10580(void* a, void* b, void* c, void* d, unsigned int e);

// src: reasoned; FUN_141b10580 with a zero fifth argument. Name unknown.
void* FUN_1414b00b0(void* a, void* b, void* c, void* d)
{
    return FUN_141b10580(a, b, c, d, 0);
}
}   // namespace f4m_1414b00b0

// @f4 0x1414b0100
namespace f4m_1414b0100 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1414b0100(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414b0100

// @f4 0x1414b0120
namespace f4m_1414b0120 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1414b04c0(Object*, unsigned __int64, unsigned int);

Object* FUN_1414b0120(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->u0 = 0;
	FUN_1414b04c0(apThis, auiArg1, (unsigned int)auiArg2 | 0xffffffff);
	return apThis;
}
}   // namespace f4m_1414b0120

// @f4 0x1414b0150
namespace f4m_1414b0150 {
// src: reasoned layout: a pointer cleared before FUN_1414b04c0 runs
struct Object_1414b0150 {
    void* value;  // 00
};

void FUN_1414b04c0(void* object, void* a, int count);

// src: reasoned; clears the pointer, calls FUN_1414b04c0 with the other arguments, returns the object. Name unknown.
Object_1414b0150* FUN_1414b0150(Object_1414b0150* object, void* a, int count)
{
    object->value = 0;
    FUN_1414b04c0(object, a, count);
    return object;
}
}   // namespace f4m_1414b0150

// @f4 0x1414b0180
namespace f4m_1414b0180 {
extern "C" void* FUN_1414b04c0(uint64_t* counter, void* value, int count);

// Initializes a lock-tagged pointer holder to empty and installs the
// untagged pointer from the source holder.
uint64_t* FUN_1414b0180(uint64_t* counter, void** src)
{
    *counter = 0;
    void* value = *src;
    value = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(value) & ~static_cast<uintptr_t>(1));
    FUN_1414b04c0(counter, value, -1);
    return counter;
}
}   // namespace f4m_1414b0180

// @f4 0x1414b01b0
namespace f4m_1414b01b0 {
void* FUN_1414b01b0(void* value)
{
    return value;
}
}   // namespace f4m_1414b01b0

// @f4 0x1414b01c0
namespace f4m_1414b01c0 {
void FUN_1414b04c0(void* a_object, int a_start, int a_count);

// Calls FUN_1414b04c0 on the object with 0 and -1 (from the start, no limit).
void FUN_1414b01c0(void* a_object)
{
	FUN_1414b04c0(a_object, 0, -1);
}
}   // namespace f4m_1414b01c0

// @f4 0x1414b01e0
namespace f4m_1414b01e0 {
void FUN_1414b04c0(void* object, void* a, int count);

// src: reasoned; FUN_1414b04c0 with count -1 (whole string), returns the object. Name unknown.
void* FUN_1414b01e0(void* object, void* a)
{
    FUN_1414b04c0(object, a, -1);
    return object;
}
}   // namespace f4m_1414b01e0

// @f4 0x1414b0210
namespace f4m_1414b0210 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_1414b04c0(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1414b0210(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	FUN_1414b04c0(auiArg0, apArg1->u0 & 0xfffffffffffffffe, (unsigned int)auiArg2 | 0xffffffff);
	return auiArg0;
}
}   // namespace f4m_1414b0210

// @f4 0x1414b0240
namespace f4m_1414b0240 {
void* FUN_1416549e0(void* object);

// src: reasoned layout: a tagged pointer (bit 0 is a flag)
struct Tagged_1414b0240 {
    unsigned long long bits;  // 00
};

// src: reasoned; FUN_1416549e0 on the untagged pointer, or null. Name unknown.
void* FUN_1414b0240(const Tagged_1414b0240* tagged)
{
    void* p = (void*)(tagged->bits & ~1ull);
    if (p) {
        return FUN_1416549e0(p);
    }
    return 0;
}
}   // namespace f4m_1414b0240

// @f4 0x1414b03b0
namespace f4m_1414b03b0 {
void FUN_1414b04c0();

void FUN_1414b03b0(void)
{
    FUN_1414b04c0();
    return;
}
}   // namespace f4m_1414b03b0

// @f4 0x1414b03c0
namespace f4m_1414b03c0 {
// Reference-counted pointer slot: bit 0 of the stored word marks a threaded reference.
struct RefPtrSlot {
    uintptr_t value;
};

// Releases the slot's current reference (delta -1) before the slot is overwritten.
void FUN_1414b04c0(RefPtrSlot* slot, void* value, int delta);

// Assigns a new reference to the slot, dropping the previous one.
void FUN_1414b03c0(RefPtrSlot* slot, uintptr_t value)
{
    if ((slot->value & ~(uintptr_t)1) == value)
        return;
    FUN_1414b04c0(slot, 0, -1);
    slot->value = value;
}
}   // namespace f4m_1414b03c0

// @f4 0x1414b0400
namespace f4m_1414b0400 {
extern int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern void* FUN_1414ae9f0(void* allocator, int size);
extern void FUN_141654990(char* dst, const char* src);
extern int FUN_1416549e0(const char* src);

struct StrDupTlsData
{
    uint8_t pad00[0x58];
    void* allocator;
};

// src: PC_PDB_2019 0x1414b0400
char* strDup(const char* src)
{
    char* dst;
    int length;

    length = FUN_1416549e0(src);
    dst = (char*)FUN_1414ae9f0(((StrDupTlsData*)TlsGetValue(DAT_145b02960))->allocator, length + 1);
    FUN_141654990(dst, src);
    return dst;
}
}   // namespace f4m_1414b0400

// @f4 0x1414b0450
namespace f4m_1414b0450 {
int FUN_1416549e0(void* source);
void* FUN_1414ae9f0(void* threadContext, uint32_t size);
void FUN_1416549c0(void* destination, void* source, int count);

struct ThreadContext_1414b0450
{
    uint8_t unk00[0x58];
    void* unk58;
};

extern uint32_t DAT_145b02960;

char* FUN_1414b0450(void* source, int maxLength)
{
    int length = FUN_1416549e0(source);
    int copyLength = length;
    if (length > maxLength)
        copyLength = maxLength;

    ThreadContext_1414b0450* threadContext = (ThreadContext_1414b0450*)TlsGetValue(DAT_145b02960);
    char* buffer = (char*)FUN_1414ae9f0(threadContext->unk58, copyLength + 1);

    FUN_1416549c0(buffer, source, copyLength);
    buffer[copyLength] = 0;
    return buffer;
}
}   // namespace f4m_1414b0450

// @f4 0x1414b04c0
namespace f4m_1414b04c0 {
char* strDup(const char* src);
// This file's own strNdup, whose decorated name is not in the symbol map.
char* FUN_1414b0450(const char* src, int maxlen);

// The low bit of a string pointer marks a string the pointer owns.
enum
{
    OWNED_FLAG = 1
};

// src: PC_PDB_2019 0x1414b04c0
// Points ptr at a copy of src, freeing the string it owned before.
void assign(const char*& ptr, const char* src, int len)
{
    if (reinterpret_cast<const char*>(reinterpret_cast<hkUlong>(ptr) & ~static_cast<hkUlong>(OWNED_FLAG)) != src)
    {
        if (reinterpret_cast<hkUlong>(ptr) & OWNED_FLAG)
        {
            hkDeallocate<char>(const_cast<char*>(ptr) - 1);
        }
        if (src)
        {
            ptr = (len == -1 ? strDup(src) : FUN_1414b0450(src, len)) + 1;
        }
        else
        {
            ptr = 0;
        }
    }
}
}   // namespace f4m_1414b04c0

// @f4 0x1414b0560
namespace f4m_1414b0560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext_1414b0560 {
    char unk00[0x58];
    void* allocator;  // 58
};

void FUN_1414ae9f0(void* allocator, unsigned int value);

// src: Windows import (TlsGetValue); FUN_1414ae9f0 on this thread context +0x58 allocator with the value. Name unknown.
void FUN_1414b0560(unsigned int value)
{
    ThreadContext_1414b0560* context = static_cast<ThreadContext_1414b0560*>(TlsGetValue(DAT_145b02960));
    FUN_1414ae9f0(context->allocator, value);
}
}   // namespace f4m_1414b0560

// @f4 0x1414b05f0
namespace f4m_1414b05f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1414b05f0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b05f0

// @f4 0x1414b0660
namespace f4m_1414b0660 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1414b0660(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b0660

// @f4 0x1414b06c0
namespace f4m_1414b06c0 {
// A handle holding a heap block: a data pointer, a word at +8 cleared on release,
// and a flags word whose sign bit marks the block as already released.
// The allocator's fifth virtual slot frees the block given the pointer and a
// 30-bit size (the top two bits are status flags).  // src: reasoned name
struct ReleaseAllocator {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void release(void* ptr, uint32_t count) = 0;
};

struct ReleaseHandle {
    void* data;
    uint32_t word;
    int32_t flags;
};

void releaseHandle(ReleaseHandle* self, ReleaseAllocator* alloc)
{
    int32_t flags = self->flags;
    ReleaseAllocator* a = alloc;
    ReleaseHandle* h = self;
    self->word = 0;
    if (flags >= 0) {
        void* p = self->data;
        flags &= 0x3fffffff;
        a->release(p, (uint32_t)flags);
        h->data = nullptr;
        h->flags = 0x80000000;
    } else {
        self->data = nullptr;
        self->flags = 0x80000000;
    }
}
}   // namespace f4m_1414b06c0

// @f4 0x1414b0720
namespace f4m_1414b0720 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414b0720(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414b0720

// @f4 0x1414b0790
namespace f4m_1414b0790 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1414b0790(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b0790

// @f4 0x1414b0800
namespace f4m_1414b0800 {
// A buffer whose storage is (re)allocated through the shared allocator functor.
// The two flag bits at the top of capacityFlags are separate from the count.
struct GrowableBuffer
{
    void* data;             // +0x00
    uint32_t count;         // +0x08
    uint32_t capacityFlags; // +0x0c
};

extern void* DAT_14382a4d0;

// Grows the buffer's storage to at least `capacity` elements.
void FUN_1414d7140(uint32_t* result, void* allocator, GrowableBuffer* buffer, int capacity, uint32_t itemSize);

uint32_t* FUN_1414b0800(GrowableBuffer* buffer, uint32_t* result, int count)
{
    int capacity = (int)(buffer->capacityFlags & 0x3fffffff);
    if (capacity < count)
    {
        capacity += capacity;
        if (count < capacity)
            count = capacity;

        FUN_1414d7140(result, &DAT_14382a4d0, buffer, count, 1);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1414b0800

// @f4 0x1414b0950
namespace f4m_1414b0950 {
void FUN_1414b01b0(void* apThis);

void* FUN_1414b0950(void* apThis)
{
	FUN_1414b01b0(apThis);
	return apThis;
}
}   // namespace f4m_1414b0950

// @f4 0x1414b0970
namespace f4m_1414b0970 {
extern "C" void FUN_1414b0100(void* self, void* src);
extern "C" void FUN_1414b0210(void* self, void* src);
extern "C" void FUN_1416550a0(void* dst, void* src, uint64_t size);

extern "C" void* FUN_1414b0970(void* self, void* src)
{
    FUN_1414b0100(self, src);
    FUN_1414b0210(self, src);
    FUN_1416550a0(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(src) + 8, 0x48);
    return self;
}
}   // namespace f4m_1414b0970

// @f4 0x1414b0e10
namespace f4m_1414b0e10 {
extern void* DAT_142dba168[];
void FUN_1414b0950(void* apThis);

void** FUN_1414b0e10(void** apThis)
{
	*apThis = DAT_142dba168;
	FUN_1414b0950(apThis + 2);
	return apThis;
}
}   // namespace f4m_1414b0e10

// @f4 0x1414b0e40
namespace f4m_1414b0e40 {
void FUN_1414b01b0(void* apThis);

void* FUN_1414b0e40(void* apThis)
{
	FUN_1414b01b0(apThis);
	return apThis;
}
}   // namespace f4m_1414b0e40
