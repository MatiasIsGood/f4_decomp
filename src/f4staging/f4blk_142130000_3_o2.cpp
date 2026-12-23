// src/f4staging/f4blk_142130000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142133560
namespace f4m_142133560 {
namespace Scaleform {
struct StringLH {
    void* pData;
    StringLH() throw();
};

namespace GFx {

template <class T> struct AtomicPtr {
    T* volatile Value;
    T* Exchange(T* newValue) {
        T* old = Value;
        Value = newValue;
        return old;
    }
    AtomicPtr() {
        Exchange(0);
    }
};

struct ArrayDefaultPolicy {
    unsigned long long Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

struct ArrayData {
    void* Data;
    unsigned long long Size;
    ArrayDefaultPolicy Policy;
    ArrayData() : Data(0), Size(0) {}
};

struct ImportData {
    ArrayData Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;

    ImportData()
        : Frame(0), ImportIndex(0) {}
};

struct DataAllocator {
    char* pCursor;
    unsigned long long remaining;
    void* OverflowAlloc(unsigned long long size);
    void* Alloc(unsigned long long size) {
        void* p;
        if (remaining >= size) {
            p = pCursor;
            pCursor += size;
            remaining -= size;
        } else {
            p = OverflowAlloc(size);
        }
        return p;
    }
};

struct LoadTaskData {
    char reserved[0x10];
    DataAllocator Allocator;
};

struct LoadProcess {
    char reserved[0x38];
    LoadTaskData* pLoadData;
    template <class T> T* AllocMovieDefClass();
};

// src: PC_PDB_2019 0x142133560
template <>
ImportData* LoadProcess::AllocMovieDefClass<ImportData>() {
    void* mem = pLoadData->Allocator.Alloc(sizeof(ImportData));
    return mem ? new (mem) ImportData() : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142133560

// @f4 0x1421335f0
namespace f4m_1421335f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern unsigned char DAT_142eba610[];
void* FUN_1421fc420(void*, int, void*);

void* FUN_1421335f0(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = FUN_1421fc420(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m8 = 0;
        value6->m0 = DAT_142eba610;
        return value6;
    }
    return 0;
}
}   // namespace f4m_1421335f0

// @f4 0x142133650
namespace f4m_142133650 {
extern uint8_t* DAT_142eba410;
uint8_t * FUN_1421fc420(uint8_t *, uint64_t);

uint8_t * FUN_142133650(uint8_t *self,uint64_t a1)
{
    int64_t v1;
    uint8_t *v2;
    uint64_t v3;

    v1 = *(int64_t *)(self + 0x38);
    v3 = a1 + 0x16 & 0xfffffffffffffff8;
    if (!(v3 > *(uint64_t *)(v1 + 0x18))) {
        v2 = *(uint8_t **)(v1 + 0x10);
        *(uint8_t **)(v1 + 0x10) = v2 + v3;
        *(uint64_t *)(v1 + 0x18) = *(uint64_t *)(v1 + 0x18) - v3;
    }
    else {
        v2 = FUN_1421fc420((uint8_t *)(v1 + 0x10),v3);
    }
    if (v2 != (uint8_t *)0x0) {
        *(uint8_t ***)v2 = &DAT_142eba410;
        return v2;
    }
    return (uint8_t *)0x0;
}
}   // namespace f4m_142133650

// @f4 0x1421336b0
namespace f4m_1421336b0 {
extern uint8_t* DAT_142eba470;
uint8_t * FUN_1421fc420(uint8_t *, uint64_t);

uint8_t * FUN_1421336b0(uint8_t *self,uint64_t a1)
{
    int64_t v1;
    uint8_t *v2;
    uint64_t v3;

    v1 = *(int64_t *)(self + 0x38);
    v3 = a1 + 0x16 & 0xfffffffffffffff8;
    if (!(v3 > *(uint64_t *)(v1 + 0x18))) {
        v2 = *(uint8_t **)(v1 + 0x10);
        *(uint8_t **)(v1 + 0x10) = v2 + v3;
        *(uint64_t *)(v1 + 0x18) = *(uint64_t *)(v1 + 0x18) - v3;
    }
    else {
        v2 = FUN_1421fc420((uint8_t *)(v1 + 0x10),v3);
    }
    if (v2 != (uint8_t *)0x0) {
        *(uint8_t ***)v2 = &DAT_142eba470;
        return v2;
    }
    return (uint8_t *)0x0;
}
}   // namespace f4m_1421336b0

// @f4 0x142133710
namespace f4m_142133710 {
extern void* DAT_142eba4d0[];

namespace Scaleform
{
    namespace GFx
    {
        class PlaceObject3Tag
        {
        public:
            PlaceObject3Tag() : vptr(DAT_142eba4d0) {}

            void* vptr;
            uint8_t m_pad[0x8];
        };

        class DataAllocator
        {
        public:
            void* Alloc(size_t size)
            {
                size = (size + 7) & ~static_cast<size_t>(7);
                if (size <= BytesLeft)
                {
                    void* p = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }

        private:
            void* OverflowAlloc(size_t bytes);

            uint8_t* pCurrent;
            size_t BytesLeft;
        };

        class LoadTaskData
        {
        public:
            uint8_t m_pad[0x10];
            DataAllocator TagDataAllocator;
        };

        class LoadProcess
        {
        public:
            template <class TagType>
            TagType* AllocTag(unsigned __int64 len);

            uint8_t m_pad[0x38];
            LoadTaskData* pLoadData;
        };
    }
}

// src: PC_PDB_2019 0x142133710
template <>
Scaleform::GFx::PlaceObject3Tag* Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObject3Tag>(unsigned __int64 len)
{
    void* mem = pLoadData->TagDataAllocator.Alloc(sizeof(PlaceObject3Tag) + len - 1);
    if (mem)
    {
        return new (mem) PlaceObject3Tag();
    }
    return 0;
}
}   // namespace f4m_142133710

// @f4 0x1421337c0
namespace f4m_1421337c0 {
extern void* DAT_142eba530;
void* FUN_1421fc420(void* buffer, uint32_t size);

struct Pool_1421337c0
{
    uint8_t* buffer;                      
    uint64_t remaining;                   
};

struct Object_1421337c0
{
    uint8_t unk00[0x10];                  
    Pool_1421337c0 pool;                  
};

struct Context_1421337c0
{
    uint8_t unk00[0x38];                  
    Object_1421337c0* allocator;       
};

void* FUN_1421337c0(Context_1421337c0* context)
{
    Object_1421337c0* allocator = context->allocator;
    Pool_1421337c0* pool = &allocator->pool;
    uint64_t remaining = pool->remaining;
    void* result;

    if (remaining >= 0x10)
    {
        result = pool->buffer;
        pool->buffer = (uint8_t*)result + 0x10;
        pool->remaining = remaining - 0x10;
        result = result;
    }
    else
    {
        result = FUN_1421fc420(pool, 0x10);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba530;
        return result;
    }

    result = 0;
    return result;
}
}   // namespace f4m_1421337c0

// @f4 0x142133820
namespace f4m_142133820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// RemoveObjectTag's vtable
extern unsigned char DAT_142eba580[];

namespace Scaleform {
namespace GFx {
class DataAllocator
{
public:
    void* OverflowAlloc(unsigned __int64 bytes, void* owner);
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

struct LoadTaskData
{
    uint8_t pad0[0x10];
    DataAllocator TagMemAllocator;
};

class RemoveObjectTag
{
public:
    void* vtable;
    uint8_t pad8[0x8];
    unsigned short Id;
};

class LoadProcess
{
public:
    template <class T>
    T* AllocTag();
    uint8_t pad0[0x38];
    LoadTaskData* pLoadData;
};
}
}

void* FUN_1421fc420(Scaleform::GFx::DataAllocator*, unsigned __int64, void*);

namespace Scaleform {
namespace GFx {
// src: PC_PDB_2019 0x142133820
template <>
RemoveObjectTag* LoadProcess::AllocTag<RemoveObjectTag>()
{
    void* mem;
    if (pLoadData->TagMemAllocator.BytesLeft >= sizeof(RemoveObjectTag))
    {
        LoadTaskData* data = pLoadData;
        unsigned __int64 left = pLoadData->TagMemAllocator.BytesLeft;
        unsigned char* current = pLoadData->TagMemAllocator.pCurrent;
        pLoadData->TagMemAllocator.pCurrent = current + sizeof(RemoveObjectTag);
        data->TagMemAllocator.BytesLeft = left - sizeof(RemoveObjectTag);
        mem = current;
    }
    else
    {
        mem = FUN_1421fc420(&pLoadData->TagMemAllocator, sizeof(RemoveObjectTag), pLoadData);
    }
    if (mem != 0)
    {
        RemoveObjectTag* tag = static_cast<RemoveObjectTag*>(mem);
        tag->vtable = DAT_142eba580;
        return tag;
    }
    return 0;
}
}
}
}   // namespace f4m_142133820

// @f4 0x142133880
namespace f4m_142133880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba5d0[];
void* FUN_1421fc420(void*, int, void*);

void* FUN_142133880(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = FUN_1421fc420(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = DAT_142eba5d0;
        return value6;
    }
    return 0;
}
}   // namespace f4m_142133880

// @f4 0x142133c80
namespace f4m_142133c80 {
struct RefObject_142133c80 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_142133c80 {
    RefObject_142133c80* ref;
};

struct Holder_142133c80 {
    RefObject_142133c80* ref;
};

Holder_142133c80* FUN_142133c80(Holder_142133c80* holder, Source_142133c80* source)
{
    RefObject_142133c80* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_142133c80

// @f4 0x142133e70
namespace f4m_142133e70 {
namespace Scaleform {

class MemoryHeap_133e70;

struct MemoryHeapVTable {
    uint8_t pad00[0x50];
    void* (*Alloc)(MemoryHeap_133e70* heap, uint64_t size, uint32_t flags);
};

class MemoryHeap_133e70 {
public:
    MemoryHeapVTable* vtable;
};

namespace Render {
namespace JPEG {

class ExtraData {
public:
    ExtraData(MemoryHeap_133e70* heap, uint64_t sz);

    const void* vtable;
    volatile uint32_t refCount;
    uint32_t pad0C;
    uint8_t* Data;
    uint64_t Size;
};

}
}
}

extern const void* const DAT_142d274a0;
extern const void* const DAT_142eba320;

// src: PC_PDB_2019 0x142133e70
Scaleform::Render::JPEG::ExtraData::ExtraData(Scaleform::MemoryHeap_133e70* heap, uint64_t sz)
{
    Size = sz;
    vtable = &DAT_142d274a0;
    refCount = 1;
    vtable = &DAT_142eba320;
    Data = (uint8_t*)heap->vtable->Alloc(heap, sz, 0);
}
}   // namespace f4m_142133e70

// @f4 0x142133ec0
namespace f4m_142133ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void FUN_1421247a0(void*, Object*, void*);

void* FUN_142133ec0(Object2* apArg1, Object* apArg2)
{
    FUN_1421247a0(apArg1, apArg2, apArg2->m8);
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_142133ec0

// @f4 0x142133ef0
namespace f4m_142133ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void FUN_1421247a0(void*, void*, void*, int);

void* FUN_142133ef0(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    FUN_1421247a0(apArg1, apArg3, apArg2, apArg4);
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_142133ef0

// @f4 0x142133f50
namespace f4m_142133f50 {
extern "C" {
extern uint8_t DAT_142eba300[];
void FUN_142127050(void*);
void FUN_142122ec0(void*);
}

struct ResourceFileInfo
{
    void* vftable;
    uint64_t reserved8;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
};

struct String
{
    void* data;
};

struct ImageFileInfo : ResourceFileInfo
{
    uint16_t TargetWidth;
    uint16_t TargetHeight;
    uint32_t Use;
    String ExportName;

    ImageFileInfo* FUN_142133f50();
};

ImageFileInfo* ImageFileInfo::FUN_142133f50()
{
    FUN_142127050(this);
    vftable = DAT_142eba300;
    FUN_142122ec0(&ExportName);
    TargetWidth = static_cast<uint16_t>(0);
    TargetHeight = static_cast<uint16_t>(0);
    Use = 1;
    return this;
}
}   // namespace f4m_142133f50

// @f4 0x142133f90
namespace f4m_142133f90 {
// Scaleform's tag loader builds an ImportData record for every <Import> tag it reads.
// Only the pieces this constructor touches are spelled out: the dynamic array of the
// imported symbols, the URL they come from, the frame that requested them and the link
// to the next record of the same frame.

namespace Scaleform {

// The allocation policy the lightweight arrays use when they grow.
class ArrayDefaultPolicy {
};

// ArrayLH: a dynamic array with a small static reserve.
template <class T, int STATIC_SIZE, class POLICY>
class ArrayLH {
public:
    ArrayLH();

    T* pData;                   // +0x00  heap block holding the elements
    unsigned __int64 Size;      // +0x08  element count
    unsigned __int64 Capacity;  // +0x10  elements the block holds
};

template <class T, int STATIC_SIZE, class POLICY>
ArrayLH<T, STATIC_SIZE, POLICY>::ArrayLH() : pData(0), Size(0), Capacity(0) {}

// StringLH: a heap string with a small static reserve.
class StringLH {
public:
    StringLH();

    const char* pData;  // +0x00
};

// AtomicPtr: a pointer that is published whole, so the loader never caches it in a
// register across an access.  A pointer is published explicitly, so the field holds
// nothing until the owning object assigns one.
template <class T>
class AtomicPtr {
public:
    AtomicPtr() {}

    // Publishes a pointer and answers with the value now published.
    T* operator=(T* value)
    {
        p = value;
        return p;
    }

    T* volatile p;
};

}  // namespace Scaleform

namespace Scaleform {
namespace GFx {

// One imported symbol: the name it is bound to and the value it resolves to.
struct ImportSymbol {
    const char* pName;
    void* pValue;
};

class ImportData {
public:
    explicit ImportData();

    Scaleform::ArrayLH<ImportSymbol, 2, Scaleform::ArrayDefaultPolicy> Imports;  // +0x00
    Scaleform::StringLH SourceUrl;  // +0x18

    // The frame that requested the imports and the index of this record in it share
    // one word, and the constructor clears both of them at once.
    union {
        struct {
            unsigned int Frame;        // +0x20
            unsigned int ImportIndex;  // +0x24
        };
        volatile unsigned __int64 FrameAndIndex;  // +0x20
    };

    Scaleform::AtomicPtr<ImportData> pNext;  // +0x28
};

// src: PC_PDB_2019 0x142133f90
ImportData::ImportData()
    : SourceUrl(), FrameAndIndex(0)
{
    pNext = 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142133f90
