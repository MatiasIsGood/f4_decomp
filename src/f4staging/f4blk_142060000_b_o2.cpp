// src/f4staging/f4blk_142060000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14206b430
namespace f4m_14206b430 {
extern "C" void* DAT_142eb1ff0;
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_142128e20(void* self);
extern "C" void FUN_1421a8ae0(void* self);

extern "C" void FUN_14206b430(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142eb1ff0;
    void* a = *reinterpret_cast<void**>(p + 0x178);
    if (a != nullptr) {
        FUN_14210ec90(a);
    }
    void* b = *reinterpret_cast<void**>(p + 0x170);
    if (b != nullptr) {
        FUN_142128e20(b);
    }
    FUN_1421a8ae0(self);
}
}   // namespace f4m_14206b430

// @f4 0x14206b550
namespace f4m_14206b550 {
extern "C" void FUN_142084af0(void* self);
extern "C" void FUN_14206b480(void* self);
extern "C" void* DAT_146577eb0;

struct Node_14206b550 {
    Node_14206b550* next;
};

struct Cls_14206b550 {
    uint8_t unk00[0xb0];
    Node_14206b550* head;
};

extern "C" void FUN_14206b550(Cls_14206b550* self)
{
    FUN_142084af0(self);
    Node_14206b550* node = self->head;
    if (node != nullptr) {
        do {
            Node_14206b550* next = node->next;
            FUN_14206b480(node);
            void* obj = DAT_146577eb0;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_14206b550

// @f4 0x14206b5a0
namespace f4m_14206b5a0 {
class HandleManager_142068630;

class Manager_14206b5a0
{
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

extern HandleManager_142068630* DAT_146577eb0;

struct TableEntry_14206b5a0
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_14206b5a0
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry_14206b5a0 entries[1];
};

struct TableRef_14206b5a0
{
    Table_14206b5a0* table;

    void Clear()
    {
        if (table)
        {

            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }

            ((Manager_14206b5a0*)DAT_146577eb0)->unk60(table);
            table = 0;
        }
    }
};

struct Object_14206b5a0
{
    const void* vtable;
    uint64_t unk08;
    TableRef_14206b5a0 second;   // 10
    TableRef_14206b5a0 first;    // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t member38;
};

extern const char DAT_142eb0d80;

void FUN_14226ea00(void* member);
void FUN_14210eae0(void* object);

void FUN_14206b5a0(Object_14206b5a0* object)
{
    object->vtable = &DAT_142eb0d80;
    FUN_14226ea00(&object->member38);
    object->first.Clear();
    object->second.Clear();
    FUN_14210eae0(object);
}
}   // namespace f4m_14206b5a0

// @f4 0x14206b670
namespace f4m_14206b670 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_14206b670 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    void** unk18;
    uint64_t unk20;
};

struct RefCounted_14206b670 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14206b670(Cls_14206b670* self)
{
    uint64_t count = self->unk20;
    void** ptr = self->unk18 + (count - 1);
    if (count != 0) {
        do {
            void* p = *ptr;
            if (p != nullptr) {
                FUN_14210ec90(p);
            }
            --ptr;
            --count;
        } while (count != 0);
    }
    void* mgr = DAT_146577eb0;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, self->unk18);
    RefCounted_14206b670* rc = reinterpret_cast<RefCounted_14206b670*>(self->unk10 & 0xfffffffffffffffcULL);
    if (_InterlockedDecrement(&rc->refCount) == 0) {
        void* mgr2 = DAT_146577eb0;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, rc);
    }
    FUN_14210ead0(self);
}
}   // namespace f4m_14206b670

// @f4 0x14206b700
namespace f4m_14206b700 {
struct MovieResource;
struct MovieHeap;

struct MovieRuntime
{
    void* dispatch;
    void* state;
    MovieHeap* heap;
};

struct MovieCache
{
    const void* dispatch;
};

struct MovieInstance
{
    const void* dispatch;
    uint64_t runtimeFlags;
    void* movieDefinition;
    const void* contextDispatch;
    MovieRuntime* runtime;

    bool& IsActive()
    {
        return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x6d);
    }

    MovieCache& Cache()
    {
        return *reinterpret_cast<MovieCache*>(reinterpret_cast<char*>(this) + 0x90);
    }

    MovieResource*& Movie()
    {
        return *reinterpret_cast<MovieResource**>(reinterpret_cast<char*>(this) + 0xc8);
    }

    MovieResource*& Overlay()
    {
        return *reinterpret_cast<MovieResource**>(reinterpret_cast<char*>(this) + 0xd0);
    }
};

extern const void* DAT_142eb08b0[];
extern const void* DAT_142eb0b58[];
extern const void* DAT_142eb0b70[];

void FUN_1420fbca0(MovieHeap* heap, MovieResource* movie);
void FUN_142128e20(MovieResource* resource);
void FUN_14206b7c0(MovieCache* cache);
void FUN_1421e3ef0(MovieInstance* movie);

void FUN_14206b700(MovieInstance* instance)
{
    MovieResource* movie = instance->Movie();
    instance->dispatch = DAT_142eb08b0;
    instance->contextDispatch = DAT_142eb0b58;
    instance->Cache().dispatch = DAT_142eb0b70;
    if (movie)
        FUN_1420fbca0(instance->runtime->heap, movie);

    instance->IsActive() &= false;
    if (MovieResource* overlay = instance->Overlay())
        FUN_142128e20(overlay);
    if (MovieResource* movieToRelease = instance->Movie())
        FUN_142128e20(movieToRelease);
    FUN_14206b7c0(&instance->Cache());
    FUN_1421e3ef0(instance);
}
}   // namespace f4m_14206b700

// @f4 0x14206b7c0
namespace f4m_14206b7c0 {
class DispatchInterface14206b7c0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_1420c6790(uint64_t);

extern unsigned char DAT_142eb0450[];
extern uint64_t DAT_146577eb0;
extern unsigned char DAT_142eb0180[];

uint64_t FUN_14206b7c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0450);
    const uint64_t value3 = DAT_146577eb0;
    reinterpret_cast<DispatchInterface14206b7c0_21*>(value3)->Invoke(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value6 == 0)) {
        if (!((static_cast<uint8_t>(value6) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value6 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0180);
            return reinterpret_cast<uintptr_t>(DAT_142eb0180);
        }
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x20);
        if (!((value7 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value6 + 0x20) = (value7 - 1);
            FUN_1420c6790(value6);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0180);
            return reinterpret_cast<uintptr_t>(DAT_142eb0180);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0180);
        return reinterpret_cast<uintptr_t>(DAT_142eb0180);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0180);
    return reinterpret_cast<uintptr_t>(DAT_142eb0180);
}
}   // namespace f4m_14206b7c0

// @f4 0x14206b8a0
namespace f4m_14206b8a0 {
extern "C" void* DAT_142eb0180;
extern "C" void* DAT_142eb2640;
extern "C" void* DAT_142eb2a20;
extern "C" void* DAT_142eb2b20;
extern "C" void* DAT_142eb2bd0;
extern "C" void* DAT_142eb0e20;
extern "C" void FUN_14206b7c0(void* self);
extern "C" void FUN_142208840(void* self);

struct Cls_14206b8a0 {
    uint8_t unk00[0x6d];
    uint8_t unk6d;
    uint8_t unk6e[0xda];
    void* unk148;
    uint8_t unk150[8];
    void* unk158;
};

extern "C" void FUN_14206b8a0(Cls_14206b8a0* self)
{
    uint8_t* rcx = (uint8_t*)self + 0x110;
    void* rdx = &DAT_142eb0180;
    self->unk6d = 0;
    *(void**)(rcx - 0x110) = &DAT_142eb2640;
    *(void**)(rcx - 0xf8) = &DAT_142eb2a20;
    self->unk148 = &DAT_142eb2b20;
    self->unk158 = &DAT_142eb2bd0;
    *(void**)(rcx + 0x48) = rdx;
    *(void**)(rcx) = &DAT_142eb0e20;
    *(void**)(rcx + 0x38) = rdx;
    FUN_14206b7c0(rcx);
    FUN_142208840(self);
}
}   // namespace f4m_14206b8a0

// @f4 0x14206b950
namespace f4m_14206b950 {
struct MemoryHeap
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void Free(void* ptr);
};

extern const void* const DAT_142eb1240;
extern const void* const DAT_142eb1330;
extern const void* const DAT_142eb13e0;
extern const void* const DAT_142eb14a0;
extern const void* const DAT_142eb0180;
extern const void* const DAT_142eb0e20;
extern MemoryHeap* DAT_146577eb0;

struct AvmSpriteLocal;
void FUN_14206b7c0(AvmSpriteLocal* self);

struct AvmSpriteLocal
{
    const void* vftable00;
    uint8_t pad08[0x30];
    const void* vftable38;
    uint8_t pad40[0x08];
    const void* vftable48;
    const void* vftable50;
    void* pData;

    void FUN_14206b950();
};

void AvmSpriteLocal::FUN_14206b950()
{
    vftable00 = &DAT_142eb1240;
    vftable38 = &DAT_142eb1330;
    vftable48 = &DAT_142eb13e0;
    vftable50 = &DAT_142eb14a0;
    DAT_146577eb0->Free(pData);
    vftable50 = &DAT_142eb0180;
    vftable00 = &DAT_142eb0e20;
    vftable48 = &DAT_142eb0180;
    vftable38 = &DAT_142eb0180;
    FUN_14206b7c0(this);
}
}   // namespace f4m_14206b950

// @f4 0x14206ba40
namespace f4m_14206ba40 {
// vtables of the owning object's class hierarchy  src: RTTI
extern "C" char DAT_142eaf6b0;
extern "C" char DAT_142eaf630;

// The engine's default block allocator, held in a global.  src: RTTI (vtable of the global)
class IBlockHeap {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* block) = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
};
extern IBlockHeap* DAT_146577eb0;

// One element of the owned array.
struct Element {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Destroys one element of the owned array.
extern "C" void FUN_14206ccf0(Element* element);
// Releases a reference-counted target.
extern "C" void FUN_1420c6790(void* target);
// Destroys the base subobject (tail call).
extern "C" void FUN_14206e3c0(void* owner);

// A reference-counted target; the count word sits at +0x20.  src: RTTI
struct RefTarget {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;
};

// The owning object.  src: RTTI (the two vtables stored at +0)
struct Owner {
    void* vftable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* refPtr;
    void* unkD0;
    void* data;
    uint64_t count;

    // Tears down the owned element array and releases its block and reference.  src: reasoned name
    void ReleaseResources();
};

void Owner::ReleaseResources()
{
    void** slot = &this->vftable;
    *slot = &DAT_142eaf6b0;

    Element* element = (Element*)this->data - 1;
    uint64_t count = this->count;
    element += count;
    while (count != 0) {
        FUN_14206ccf0(element);
        --element;
        --count;
    }

    DAT_146577eb0->Release(this->data);

    void** baseSlot = &this->vftable;
    *baseSlot = &DAT_142eaf630;

    RefTarget* target = (RefTarget*)this->refPtr;
    if (target != nullptr) {
        if (((uintptr_t)target & 1) != 0) {
            this->refPtr = (RefTarget*)((uintptr_t)target - 1);
        } else {
            uint32_t refs = target->refCount;
            if ((refs & 0x3fffff) != 0) {
                target->refCount = refs - 1;
                FUN_1420c6790(target);
            }
        }
    }

    FUN_14206e3c0(this);
}
}   // namespace f4m_14206ba40

// @f4 0x14206bb00
namespace f4m_14206bb00 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;
class ValueRegisterFile;
class MemoryHeap;
class VMAbcFile;
class Traits;
class Namespace;

struct AbcMbiInd
{
    int value;
};

template<class T> class ArrayDH;

template<int N>
class RefCountBaseGC
{
    unsigned char pad[0x20];
    unsigned int refCount;
    void ReleaseInternal() const throw();
    template<class U> friend class SPtr;
    friend class CallFrame;
};

class Namespace : public RefCountBaseGC<328>
{
};

class Value
{
public:
    int Flags;
    unsigned int field04;
    unsigned __int64 Bonus;
    unsigned __int64 v[2];

private:
    void ReleaseInternal() throw();
    friend class CallFrame;
};

class ValueStack
{
public:
    void ReleaseReserved(Value* value);
};

class ValueRegisterFile
{
public:
    void ReleaseReserved(unsigned short count);
};

class MethodBodyInfo
{
public:
    unsigned char pad[0x20];
    unsigned short maxRegisters;
};

class MethodBodyTable
{
public:
    unsigned char pad[0x158];
    MethodBodyInfo** bodies;
};

template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject)
    {
        if (pObject)
            pObject->refCount = (pObject->refCount + 1) & 0x8fbfffff;
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((unsigned __int64)p & 1)
                pObject = (T*)((unsigned __int64)p - 1);
            else if (p->refCount & 0x3fffff)
            {
                p->refCount--;
                p->ReleaseInternal();
            }
        }
    }
    SPtr& operator=(const SPtr& o)
    {
        if (&o != this)
        {
            if (o.pObject)
            {
                T* q = o.pObject;
                q->refCount = (q->refCount + 1) & 0x8fbfffff;
            }
            T* p = pObject;
            if (p)
            {
                if ((unsigned __int64)p & 1)
                    pObject = (T*)((unsigned __int64)p - 1);
                else if (p->refCount & 0x3fffff)
                {
                    p->refCount--;
                    p->ReleaseInternal();
                }
            }
            pObject = o.pObject;
        }
        return *this;
    }
};

class VMImpl
{
public:
    unsigned char pad0[0x40];
    ValueStack stack;
    unsigned char pad1[0x280 - 0x40 - sizeof(ValueStack)];
    SPtr<Namespace> nsSlot;
};

class VMAbcFileImpl
{
public:
    unsigned char pad0[0x28];
    VMImpl* pVM;
    unsigned char pad1[0x98 - 0x30];
    MethodBodyTable* pMethodBodies;
};

class CallFrame
{
public:
    bool DiscardResult;
    bool ACopy;
    unsigned char pad02[6];
    unsigned __int64 ScopeStackBaseInd;
    const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    AbcMbiInd MBIIndex;
    unsigned char pad34[4];
    const ArrayDH<Value>* pSavedScope;
    const Traits* OriginationTraits;
    ArrayDH<Value>* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;

    void ClearScopeStack();
    ~CallFrame() throw();
};

extern void* DAT_146577eb0;

// src: PC_PDB_2019 0x14206bb00
CallFrame::~CallFrame() throw()
{
    if (pRegisterFile && pScopeStack && ACopy)
    {
        ((VMImpl*)((VMAbcFileImpl*)pFile)->pVM)->stack.ReleaseReserved(PrevFirstStackPos);

        int index = MBIIndex.value;
        MethodBodyInfo* body = ((VMAbcFileImpl*)pFile)->pMethodBodies->bodies[index];
        pRegisterFile->ReleaseReserved(body->maxRegisters);

        ClearScopeStack();

        SPtr<Namespace> ns = DefXMLNamespace;
        ((VMImpl*)((VMAbcFileImpl*)pFile)->pVM)->nsSlot = ns;
    }

    if ((Invoker.Flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)Invoker.Flags >> 9;
        bool isRef = (shifted & 1) != 0;
        if (isRef)
        {
            unsigned int* ref = (unsigned int*)Invoker.Bonus;
            if (--*ref)
            {
            }
            else
            {
                void** router = (void**)DAT_146577eb0;
                void** vtable = (void**)*router;
                void (*release)(void*, void*) = (void (*)(void*, void*))vtable[12];
                release(DAT_146577eb0, ref);
            }
            Invoker.Bonus = 0;
            Invoker.Flags &= 0xfffffde0;
            Invoker.v[0] = 0;
            Invoker.v[1] = 0;
        }
        else
        {
            Invoker.ReleaseInternal();
        }
    }
}

}
}
}
}   // namespace f4m_14206bb00

// @f4 0x14206bcd0
namespace f4m_14206bcd0 {
uint64_t FUN_14206ce30(uint64_t);
uint64_t FUN_1420c6790(uint64_t);

extern unsigned char DAT_142eaf4a0[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[56];
    uint64_t field40;
    uint64_t field48;
};

uint64_t FUN_14206bcd0(ObservedLayout1* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(DAT_142eaf4a0);
    const uint64_t value191 = typed1->field48;
    if (!(value191 == 0)) {
        if (!((static_cast<uint8_t>(value191) & 1) == 0)) {
            typed1->field48 = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if (!((value431 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                FUN_1420c6790(value191);
            }
        }
    }
    const uint64_t value631 = typed1->field40;
    if (!(value631 == 0)) {
        if (!((static_cast<uint8_t>(value631) & 1) == 0)) {
            typed1->field40 = value631 - 0x1;
        } else {
            const uint32_t value981 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if (!((value981 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value631 + 0x20) = (value981 - 1);
                FUN_1420c6790(value631);
            }
        }
    }
    return FUN_14206ce30(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace f4m_14206bcd0

// @f4 0x14206bd60
namespace f4m_14206bd60 {
extern "C" void* DAT_146577eb0;

struct VTable_14206bd60 {
    uint64_t unk_field_1[12];
    void (*func60)(void*, void*);
};

struct Object_14206bd60 {
    void* unk00;
    uint64_t unk_field_2[5];
    void* unk30;
    uint64_t unk_field_3[2];
    void* unk48;
};

extern "C" void FUN_14206bd60(Object_14206bd60* self)
{
    void* global = DAT_146577eb0;
    VTable_14206bd60* vt = *reinterpret_cast<VTable_14206bd60**>(global);
    vt->func60(global, self->unk48);

    global = DAT_146577eb0;
    vt = *reinterpret_cast<VTable_14206bd60**>(global);
    vt->func60(global, self->unk30);

    global = DAT_146577eb0;
    vt = *reinterpret_cast<VTable_14206bd60**>(global);
    vt->func60(global, self->unk00);
}
}   // namespace f4m_14206bd60

// @f4 0x14206bdb0
namespace f4m_14206bdb0 {
extern "C" void* DAT_146577eb0;

struct Cls_14206bdb0 {
    void** data;
    uint64_t count;
};

struct Elem_14206bdb0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x10];
    void* unk48;
};

extern "C" void FUN_14206bdb0(Cls_14206bdb0* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            Elem_14206bdb0* elem = static_cast<Elem_14206bdb0*>(self->data[i]);
            if (elem != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, elem->unk48);
                void** vtbl2 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(DAT_146577eb0, elem->unk30);
                void** vtbl3 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(DAT_146577eb0, *reinterpret_cast<void**>(elem));
                void** vtbl4 = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0xc])(DAT_146577eb0, elem);
            }
            ++i;
        } while (i < self->count);
    }
    void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, self->data);
}
}   // namespace f4m_14206bdb0

// @f4 0x14206be50
namespace f4m_14206be50 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);

struct Obj_14206be50 {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
};

extern "C" void FUN_14206be50(Obj_14206be50* self)
{
    if (self->ptr18 != nullptr) {
        FUN_14210ec90(self->ptr18);
    }
    if (self->ptr10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(self->ptr10);
        reinterpret_cast<void(*)(void*)>(vt[2])(self->ptr10);
    }
    FUN_14210ead0(self);
}
}   // namespace f4m_14206be50

// @f4 0x14206be90
namespace f4m_14206be90 {
class DispatchInterface14206be90_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206be90_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206be90_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206be90_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206be90_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206be90_74 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14206be90(uint64_t arg1)
{
    const uint64_t value1 = DAT_146577eb0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    reinterpret_cast<DispatchInterface14206be90_1a*>(value1)->Invoke(value3);
    const uint64_t value5 = DAT_146577eb0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    reinterpret_cast<DispatchInterface14206be90_2b*>(value5)->Invoke(value6);
    const uint64_t value9 = DAT_146577eb0;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    reinterpret_cast<DispatchInterface14206be90_3c*>(value9)->Invoke(value10);
    const uint64_t value13 = DAT_146577eb0;
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface14206be90_4d*>(value13)->Invoke(value14);
    const uint64_t value17 = DAT_146577eb0;
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    reinterpret_cast<DispatchInterface14206be90_5e*>(value17)->Invoke(value18);
    const uint64_t value21 = DAT_146577eb0;
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return reinterpret_cast<DispatchInterface14206be90_74*>(value21)->Invoke(value22);
}
}   // namespace f4m_14206be90

// @f4 0x14206bfa0
namespace f4m_14206bfa0 {
extern "C" void FUN_14210ecb0(void* self);
extern "C" void FUN_142203e10(void* self);
extern "C" void* DAT_142eb2e00;
extern "C" void* DAT_142eb31b0;

extern "C" void FUN_14206bfa0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142eb2e00;
    *reinterpret_cast<void**>(p + 0x18) = &DAT_142eb31b0;
    void* ptr = *reinterpret_cast<void**>(p + 0xD8);
    if (ptr != nullptr) {
        FUN_14210ecb0(ptr);
    }
    FUN_142203e10(self);
}
}   // namespace f4m_14206bfa0
