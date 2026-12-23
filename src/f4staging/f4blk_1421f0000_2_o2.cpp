// src/f4staging/f4blk_1421f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1421f2440
namespace f4m_1421f2440 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_1421281b0(void*, void*);

void* FUN_1421f2440(Object* apArg1, void* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = apArg2;
    if (apArg2 != 0)
    {
        FUN_1421281b0(apArg2, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f2440

// @f4 0x1421f2480
namespace f4m_1421f2480 {
struct TargetObject_1421f2480
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0xe4 - 0x08];
    int state;                  
    uint8_t unkE8[0x148 - 0xe8];
    CRITICAL_SECTION section;    
};

struct Handle_1421f2480
{
    TargetObject_1421f2480* target; 
};

Handle_1421f2480* FUN_1421f2480(Handle_1421f2480* handle, TargetObject_1421f2480* target)
{
    handle->target = 0;
    if (target->state < 2)
    {
        handle->target = target;
        EnterCriticalSection(&target->section);
    }
    return handle;
}
}   // namespace f4m_1421f2480

// @f4 0x1421f24e0
namespace f4m_1421f24e0 {
void FUN_1421247a0(void* dest, void* src, void* arg);
void FUN_1421f6840(void* dest, void* src, void* arg);

struct Source_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Dest_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

Dest_1421f24e0* FUN_1421f24e0(Dest_1421f24e0* dest, Source_1421f24e0* src)
{
    FUN_1421247a0(dest, src, src->unk08);
    dest->unk10 = src->unk10;
    dest->unk14 = src->unk14;
    uint64_t* slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = src->unk30;
    FUN_1421f6840(&dest->unk18, src->unk18, src->unk20);
    return dest;
}
}   // namespace f4m_1421f24e0

// @f4 0x1421f2540
namespace f4m_1421f2540 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

void FUN_1421247a0(void*, void*, void*, int);

void* FUN_1421f2540(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    FUN_1421247a0(apArg1, apArg3, apArg2, apArg4);
    apArg1->m10 = apArg4;
    (&apArg1->m10)[1] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f2540

// @f4 0x1421f25a0
namespace f4m_1421f25a0 {
void FUN_142124880(void*);

void* FUN_1421f25a0(void* apArg1)
{
    FUN_142124880(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f25a0

// @f4 0x1421f25c0
namespace f4m_1421f25c0 {
void FUN_142124880(void*);

void* FUN_1421f25c0(void* apArg1)
{
    FUN_142124880(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f25c0

// @f4 0x1421f25e0
namespace f4m_1421f25e0 {
// src: PC_PDB_2019 0x1421f25e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class TagInfo
{
public:
    TagInfo(Scaleform::String const&, int, int, int, int);

    Scaleform::String FileUrl;   // 00
    int TagType;   // 08
    int TagOffset;   // 0C
    int TagLength;   // 10
    int TagDataOffset;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::TagInfo::TagInfo(Scaleform::String const& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
    : FileUrl(fileUrl), TagType((int)tagType), TagOffset((int)tagOffset), TagLength((int)tagLength), TagDataOffset((int)tagDataOffset)
{
}
}   // namespace f4m_1421f25e0

// @f4 0x1421f26a0
namespace f4m_1421f26a0 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1421f26a0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1421f26a0

// @f4 0x1421f2750
namespace f4m_1421f2750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_1421f8670(void*, void*);

void FUN_1421f2750(Object* apArg1)
{
    FUN_1421f8670(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2750

// @f4 0x1421f2780
namespace f4m_1421f2780 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1421f2780(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1421f2780

// @f4 0x1421f27f0
namespace f4m_1421f27f0 {
class Allocator_1421f27f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1421f27f0* DAT_146577eb0;
inline Allocator_1421f27f0& GetAllocator_1421f27f0() { return *DAT_146577eb0; }

namespace Scaleform { namespace GFx { class Resource { public: void Release(); }; } }

struct ArrayBase_1421f27f0
{
    Scaleform::GFx::Resource** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_1421f27f0() throw();
};

// src: PC_PDB_2019 0x1421f27f0
ArrayBase_1421f27f0::~ArrayBase_1421f27f0() throw()
{
    Scaleform::GFx::Resource** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            (*p)->Release();
        p--;
    }
    GetAllocator_1421f27f0().Free(Data);
}
}   // namespace f4m_1421f27f0

// @f4 0x1421f28b0
namespace f4m_1421f28b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_1421f8670(void*, void*);

void FUN_1421f28b0(Object* apArg1)
{
    FUN_1421f8670(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f28b0

// @f4 0x1421f28e0
namespace f4m_1421f28e0 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1421f28e0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1421f28e0

// @f4 0x1421f2950
namespace f4m_1421f2950 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
}
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase() {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ~ArrayData();
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1421f2950
template <>
ArrayData<Ptr<GFx::MovieDefImpl>, AllocatorLH<Ptr<GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::~ArrayData() {
}
}   // namespace f4m_1421f2950

// @f4 0x1421f29f0
namespace f4m_1421f29f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct FrameLabelInfo
{
    void* allocation;
    uint8_t unknown008[0x10];
};

struct ArrayDataBase
{
    FrameLabelInfo* elements;
    uint64_t count;
};

struct AllocationHeader
{
    uint8_t unknown000[8];
    long refCount;
};

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1421f29f0(ArrayDataBase* object)
{
    uint64_t count = object->count;
    FrameLabelInfo* current = object->elements + (count - 1);
    if (count != 0)
    {
        do
        {
            void* header = (void*)((uint64_t)current->allocation & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&((AllocationHeader*)header)->refCount) == 0)
                DAT_146577eb0->unknown060(header);
            --count;
            --current;
        } while (count != 0);
    }
    DAT_146577eb0->unknown060(object->elements);
}
}   // namespace f4m_1421f29f0

// @f4 0x1421f2a70
namespace f4m_1421f2a70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_1421f8670(void*, void*);

void FUN_1421f2a70(Object* apArg1)
{
    FUN_1421f8670(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2a70

// @f4 0x1421f2aa0
namespace f4m_1421f2aa0 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1421f2aa0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1421f2aa0

// @f4 0x1421f2b10
namespace f4m_1421f2b10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_142128e20(void*);

void FUN_1421f2b10(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_142128e20(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2b10

// @f4 0x1421f2ba0
namespace f4m_1421f2ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_1421f8670(void*, void*);

void FUN_1421f2ba0(Object* apArg1)
{
    FUN_1421f8670(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2ba0

// @f4 0x1421f2bd0
namespace f4m_1421f2bd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_142128e20(void*);

void FUN_1421f2bd0(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_142128e20(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2bd0

// @f4 0x1421f2c30
namespace f4m_1421f2c30 {
// src: reasoned name unknown; kept as the placeholder (AutoPtr<ArrayLH<MovieDataDef::SceneInfo>>'s destructor).
// Deletes the owned scene array (destroying its elements and freeing its buffer) and clears the pointer.

struct SceneInfo1421f2c30;

void FUN_1421f8670(SceneInfo1421f2c30* data, size_t count);   // ConstructorMov<SceneInfo>::DestructArray

class MemoryHeap1421f2c30
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};

extern MemoryHeap1421f2c30* DAT_146577eb0;   // Scaleform's global heap

struct SceneArray1421f2c30
{
    ~SceneArray1421f2c30()
    {
        FUN_1421f8670(Data, Size);
        DAT_146577eb0->Free(Data);
    }

    static void operator delete(void* p) { DAT_146577eb0->Free(p); }

    SceneInfo1421f2c30* Data;
    size_t Size;
};

struct ScenesPtr1421f2c30
{
    void FUN_1421f2c30();

    SceneArray1421f2c30* pObject;
    bool Owner;
};

void ScenesPtr1421f2c30::FUN_1421f2c30()
{
    if (pObject)
    {
        if (Owner)
        {
            Owner = false;
            delete pObject;
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace f4m_1421f2c30

// @f4 0x1421f2d90
namespace f4m_1421f2d90 {
// src: PC_PDB_2019 0x1421f2d90
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1421f2d90
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1421f2d90* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

struct Entry_1421f2d90
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1421f2d90
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f2d90
{
    Entry_1421f2d90& E(unsigned __int64 index) { return ((Entry_1421f2d90*)(pTable + 1))[index]; }
    ~HashSet_1421f2d90()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1421f2d90* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1421f2d90* pTable;
};

void FUN_1421f2d90(HashSet_1421f2d90* p)
{
    p->~HashSet_1421f2d90();
}
}   // namespace f4m_1421f2d90

// @f4 0x1421f2e50
namespace f4m_1421f2e50 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class C>
struct FixedSizeHash {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    ~HashSetBase();

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421f2e50
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        DAT_146577eb0->Free(pTable);
        pTable = 0;
    }
}

template class HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>, HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >;

}
}   // namespace f4m_1421f2e50

// @f4 0x1421f2eb0
namespace f4m_1421f2eb0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual __int64 Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern __int64 DAT_146577eb0;

__int64 FUN_1421f2eb0(__int64 obj)
{
    __int64 value;
    __int64 index;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    __int64 result = *(__int64*)obj;
    if (result != 0) {
        value = *(__int64*)((char*)result + 8);
        index = 0;
        count = value + 1;
        do {
            ptr = *(__int64*)obj;
            if (*(__int64*)((char*)ptr + index + 16) != -2) {
                ptr2 = *(__int64*)((char*)ptr + index + 40);
                if (ptr2 != 0) {
                    ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x10) + 0x10))(ptr2 + 16);
                }
                *(__int64*)((char*)ptr + index + 16) = -2;
            }
            index += 32;
            --count;
        } while (count != 0);
        result = ((VObject*)DAT_146577eb0)->Unk_0C(*(__int64*)obj);
        *(__int64*)obj = count;
    }
    return result;
}
}   // namespace f4m_1421f2eb0

// @f4 0x1421f2f40
namespace f4m_1421f2f40 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f2f40 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Slot_1421f2f40 {
    int64_t key;            
    uint64_t unk08;         
    uint32_t handle;        
    uint32_t unk24;         
    void* object;           
};

struct Table_1421f2f40 {
    uint64_t unk00;         
    uint64_t lastIndex;     
    Slot_1421f2f40 slots[1];    
};

class HandleManager_1421f2f40;

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_142128e20(void* object);

void FUN_1421f2f40(Table_1421f2f40** self)
{
    Table_1421f2f40* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f2f40* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    FUN_142128e20(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f2f40*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f2f40

// @f4 0x1421f2fd0
namespace f4m_1421f2fd0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f2fd0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1421f2fd0
