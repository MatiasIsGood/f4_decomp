// src/f4staging/f4blk_142870000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142875330
namespace f4m_142875330 {
void FUN_142875c10();

void FUN_142875330(void)
{
    FUN_142875c10();
    return;
}
}   // namespace f4m_142875330

// @f4 0x142875c90
namespace f4m_142875c90 {
// NiTArray<bool, NiTMallocInterface<bool>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_bool {
    const void* const* vtable;
    bool* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<bool, NiTMallocInterface<bool>> (src: RTTI)
extern const void* const DAT_143098c78[];
// NiTMallocInterface allocation (bytes)
void* FUN_141b3d6c0(size_t count);

// src: RTTI: constructor of NiTArray<bool, NiTMallocInterface<bool>>(maxSize, growBy)
NiTArray_bool* ConstructNiTArray_bool(NiTArray_bool* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_143098c78;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (bool*)FUN_141b3d6c0(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_142875c90

// @f4 0x142875ce0
namespace f4m_142875ce0 {
struct NiTArray_bool_142875ce0 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_143098c78[]; extern const void* const DAT_143098c88[];
void* FUN_141b3d6c0(size_t count);
NiTArray_bool_142875ce0* ConstructNiTPrimitiveArray_bool(NiTArray_bool_142875ce0* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_143098c78; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)FUN_141b3d6c0(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_143098c88; return a; }
}   // namespace f4m_142875ce0

// @f4 0x142875d40
namespace f4m_142875d40 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(uint16_t initialSize, uint16_t grow) throw()
        : maxSize(initialSize), size(0), usedSize(0), growBy(grow)
    {
        if (initialSize)
            base = (T*)FUN_141b3d6c0(initialSize * sizeof(T));
        else
            base = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(uint16_t initialSize, uint16_t grow) throw()
        : NiTArray<T, NiTMallocInterface<T> >(initialSize, grow)
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

template class NiTPrimitiveArray<bool>;

// Stand-in for ImageSpaceEffect (src: RTTI); its constructor is FUN_1428ce0b0.
class ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffect_FUN_1428ce0b0();
    virtual ~ImageSpaceEffect_FUN_1428ce0b0();

    char pad08[0xb0 - 8];
};

// src: RTTI (class name)
class ImageSpaceEffectOption : public ImageSpaceEffect_FUN_1428ce0b0
{
public:
    ImageSpaceEffectOption();
    virtual ~ImageSpaceEffectOption();

    NiTPrimitiveArray<bool> options;    // 0xb0
};

ImageSpaceEffectOption::ImageSpaceEffectOption() : options(0, 1)
{
}
}   // namespace f4m_142875d40

// @f4 0x142875dd0
namespace f4m_142875dd0 {
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_1428ce190(uint64_t);

extern unsigned char DAT_143098c78[];

uint64_t FUN_142875dd0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0xb0) = reinterpret_cast<uintptr_t>(DAT_143098c78);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    FUN_141b3d920(value2);
    return FUN_1428ce190(arg1);
}
}   // namespace f4m_142875dd0

// @f4 0x142875e60
namespace f4m_142875e60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143098c78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_142875e60(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143098c78;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_142875e60

// @f4 0x142875ed0
namespace f4m_142875ed0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143098c78;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_142875ed0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143098c78;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_142875ed0

// @f4 0x142875f40
namespace f4m_142875f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142874cf0(void*, int);

void* FUN_142875f40(void* apArg1, int apArg2)
{
    FUN_142874cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142875f40

// @f4 0x142875fa0
namespace f4m_142875fa0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
};

extern int DAT_1438cce00;
extern unsigned char DAT_143098c78[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);
void* FUN_1428ce190(void*);

void* FUN_142875fa0(Object* apArg1, int apArg2)
{
    apArg1->mb0 = DAT_143098c78;
    FUN_141b3d920(apArg1->mb8, apArg2);
    FUN_1428ce190(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142875fa0
