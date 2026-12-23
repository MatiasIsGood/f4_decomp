// src/f4staging/f4blk_1422e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422e91c0
namespace f4m_1422e91c0 {
struct Interface1422e91c0_1422e91c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18(int index) = 0;
};

void* FUN_14210ec90(void* obj);

void* FUN_1422e91c0(Interface1422e91c0_1422e91c0* iface)
{
    void* result = iface->unk18(0x15);
    if (result != 0) {
        uint64_t flags = *(uint64_t*)((char*)result + 0x18) & 0xfffffffffffffffc;
        FUN_14210ec90(result);
        return (void*)(flags + 0xc);
    }
    return 0;
}
}   // namespace f4m_1422e91c0

// @f4 0x1422e94e0
namespace f4m_1422e94e0 {
struct ChainNode_1422e94e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    ChainNode_1422e94e0* next;          
};

struct Middle_1422e94e0 {
    uint8_t pad[0x120];                 
    ChainNode_1422e94e0* head;          
};

struct Element_1422e94e0 {
    uint8_t pad[0x40];                  
    Middle_1422e94e0* middle;           
};

struct Object_1422e94e0 {
    Element_1422e94e0** data;           
    uint64_t count;                     
};

struct Self_1422e94e0 {
    uint8_t pad[0x18];                  
    Object_1422e94e0* array;             
};

void FUN_1421ff130(void* object);
void FUN_1422e7e70(void* context, void* contextAgain, void* data);

void FUN_1422e94e0(Self_1422e94e0* self, void* context)
{
    if (self->array == 0)
        return;

    for (uint32_t i = 0; i < self->array->count; ++i)
    {
        Element_1422e94e0* element = self->array->data[i];
        FUN_1421ff130(element->middle);
        ChainNode_1422e94e0* node = element->middle->head;
        while (node != 0)
        {
            FUN_1422e7e70(context, context, &node->unk08);
            node = node->next;
        }
    }
}
}   // namespace f4m_1422e94e0

// @f4 0x1422e9590
namespace f4m_1422e9590 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1422e96f0(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1422e9590(Object* object, void* const& source)
{
    FUN_1422e96f0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1422e9590

// @f4 0x1422e95f0
namespace f4m_1422e95f0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_1422e96f0(Object* object, Object* target, uint64_t count);
void FUN_1421281b0(void* source);

void FUN_1422e95f0(Object* object, void* const& source)
{
    FUN_1422e96f0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_1421281b0(source);
        *last = source;
    }
}
}   // namespace f4m_1422e95f0

// @f4 0x1422e9650
namespace f4m_1422e9650 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDataDef;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422e9650
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422e9650

// @f4 0x1422e96f0
namespace f4m_1422e96f0 {
namespace Scaleform {

typedef size_t UPInt;

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {
};
} // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    C* pObject;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH {
    static void DestructArray(T* first, UPInt count) {
        first += count - 1;
        for (UPInt i = 0; i < count; ++i, --first) {
            first->~T();
        }
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x1422e96f0
template void ArrayDataBase<Ptr<GFx::MovieDataDef>, AllocatorGH<Ptr<GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize);

} // namespace Scaleform
}   // namespace f4m_1422e96f0

// @f4 0x1422e97a0
namespace f4m_1422e97a0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1422e7da0(void*, void*, void*);

void FUN_1422e97a0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1422e7da0(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1422e97a0

// @f4 0x1422e97d0
namespace f4m_1422e97d0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422e97d0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ee8510[];
uint8_t* FUN_1421236f0(uint8_t*);
void FUN_14210ec90(uint8_t*);
void FUN_142123970(uint8_t*, uint8_t*);

struct Vol1422e97d0_0_uint64_t
{
    uint64_t volatile f;
};

void FUN_1422e97d0(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x20, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol1422e97d0_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142d274a0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142ee8510;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10) = 0x15;
        FUN_1421236f0((uint8_t*)(r2 + (uint64_t)0x18));
        FUN_142123970((uint8_t*)(r2 + (uint64_t)0x18), a1);
        v0 = r2;
    } else {
        v0 = 0;
    }
    ((void (*)(uint8_t*, uint32_t, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))(self, 0x15, v0);
    if ((v0 != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)v0);
        return;
    } else {
        return;
    }
}
}   // namespace f4m_1422e97d0

// @f4 0x1422e9890
namespace f4m_1422e9890 {
namespace Scaleform { namespace GFx {

class Resource
{
public:
    void AddRef() throw();
    void Release() throw();
};

class MovieDef : public Resource {};
class FontResource : public Resource {};

class FontLib
{
public:
    class FontResult
    {
    public:
        void SetResult(MovieDef* pmovieDef, FontResource* pfont);

        MovieDef* pMovieDef;            // 0x00
        FontResource* pFontResource;    // 0x08
    };
};

// src: PC_PDB_2019 0x1422e9890
void FontLib::FontResult::SetResult(MovieDef* pmovieDef, FontResource* pfont)
{
    if (pmovieDef)
        pmovieDef->AddRef();
    if (pfont)
        pfont->AddRef();
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
    pMovieDef = pmovieDef;
    pFontResource = pfont;
}

} }
}   // namespace f4m_1422e9890

// @f4 0x1422e9ad0
namespace f4m_1422e9ad0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422e9ad0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422e9ad0

// @f4 0x1422e9ba0
namespace f4m_1422e9ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object7* m10; // +0x10
    Object6* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    Object4* m18; // +0x18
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object4
{
    uint8_t pad0[0x70];
    Object5* m70; // +0x70
};

struct Object5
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
    virtual void* vf10(int, int);
};

struct Object6
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

struct Object7
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object9* m18; // +0x18
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ee86b0[];
void* FUN_14210ec90(void*);
Object8* FUN_142129fc0(void*, void*);
void* FUN_142141270(void*, void*);
void* FUN_142141350(void*);
void* FUN_1423f1a60(void*);
void* FUN_1423f26b0(void*, void*, void*, void*);

void* FUN_1422e9ba0(Object* apArg1, Object2* apArg2)
{
    void* tmp;
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142ee86b0;
    if (apArg2 != 0)
    {
        ++apArg2->m8;
    }
    apArg1->m10 = (Object7*)apArg2;
    apArg1->m18 = 0;
    void* result = DAT_146577eb0->vf15(apArg1);
    apArg1->m20 = result;
    Object4* value2 = apArg2->m18;
    void* result2 = apArg2->m18->m70->vf10(0xb0, 0);
    if (result2 != 0)
    {
        FUN_1423f1a60(result2);
    }
    void* result4 = FUN_142141270(&value2->m70, result2);
    if (apArg1->m18 != 0)
    {
        void* value6 = apArg1->m18;
        if (--apArg1->m18->m8 == 0)
        {
            FUN_142141350(value6);
        }
    }
    (&apArg1->m18)[0] = (Object6*)result4;
    Object8* result6 = (Object8*)(FUN_142129fc0(&apArg1->m10->m10, &tmp));
    FUN_1423f26b0(apArg1->m18, apArg1->m10->m18->m18, apArg1->m10->m18->m20, result6->m0);
    if (tmp != 0)
    {
        FUN_14210ec90(tmp);
    }
    return apArg1;
}
}   // namespace f4m_1422e9ba0
