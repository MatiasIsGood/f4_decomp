// src/f4staging/f4blk_142830000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>

// @f4 0x142835080
namespace f4m_142835080 {
extern char DAT_1467230e8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142835080() const;
};

const void* BGSProcedureRangeExecState::FUN_142835080() const
{
    return &DAT_1467230e8;
}
}   // namespace f4m_142835080

// @f4 0x1428350e0
namespace f4m_1428350e0 {
struct UnkObject {
    void* unk00;
};

void* FUN_1428350e0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428350e0

// @f4 0x1428352a0
namespace f4m_1428352a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x178];
    Object3* m180; // +0x180
    Object2* m188; // +0x188
    unsigned char m190; // +0x190
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143097338[];
void FUN_1428354a0(Object*);
void FUN_142838020(void*);
void FUN_1428dc470(void*);

void FUN_1428352a0(Object* apArg1)
{
    apArg1->m0 = DAT_143097338;
    FUN_1428354a0(apArg1);
    FUN_142838020(&apArg1->m190);
    Object2* hoist0 = apArg1->m188;
    if (hoist0 != 0)
    {
        Object2* value3 = hoist0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m188->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m180 != 0)
    {
        Object3* value5 = apArg1->m180;
        if (_InterlockedDecrement((long*)&apArg1->m180->m8) == 0)
        {
            value5->vf1();
        }
    }
    FUN_1428dc470(apArg1);
}
}   // namespace f4m_1428352a0

// @f4 0x142835310
namespace f4m_142835310 {
extern const void* DAT_1430976c8[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void FUN_1428356d0(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedPredicate(void* collection, void* capture)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = DAT_1430976c8;
    predicate.capture = capture;
    predicate.implementation = &predicate;
    FUN_1428356d0(collection, &predicate);
}
}   // namespace f4m_142835310

// @f4 0x142835350
namespace f4m_142835350 {
extern const void* DAT_143097708[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void FUN_1428356d0(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedFilter(void* collection, void* capture)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = DAT_143097708;
    predicate.capture = capture;
    predicate.implementation = &predicate;
    FUN_1428356d0(collection, &predicate);
}
}   // namespace f4m_142835350

// @f4 0x142835390
namespace f4m_142835390 {
extern void* DAT_142c4a948;
extern uint32_t FUN_141b10d80(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_142835390 {
    void* m_o0;
    void* m_o8;
};

struct SubObj_142835390 {
    uint8_t m_o0[0x108];
    uint64_t m_o108;
};

struct ElemObj_142835390 {
    uint8_t m_o0[8];
    long m_o8;
    uint8_t m_oC[0x148 - 0xC];
    SubObj_142835390* m_o148;
};

struct Array_142835390 {
    ElemObj_142835390** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[1];
};

struct This_142835390 {
    uint8_t m_o0[0x190];
    Array_142835390 m_o190;
};

void FUN_142835390(This_142835390* self, ElemObj_142835390* a2) {
    Array_142835390* arr = &self->m_o190;
    Functor_142835390 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = arr;
    uint32_t idx = FUN_141b10d80(&arr->m_o10, &functor, arr->m_o8, 8);
    if (idx != 0xFFFFFFFFu) {
        ElemObj_142835390** elem = &arr->m_o0[idx];
        if (elem) {
            *elem = a2;
            if (a2) {
                _InterlockedIncrement(&a2->m_o8);
            }
        }
    }
    a2->m_o148->m_o108 |= 0x800000000ULL;
}
}   // namespace f4m_142835390

// @f4 0x142835420
namespace f4m_142835420 {
// src: PC_PDB_2019 0x142835420
template <class T> class NiPointer
{
public:
    T* get() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase
{
public:
    template <class U> unsigned int Find(U* const& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if (((T*)this->data)[i].get() == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);
};

namespace NVFlex {

class DebrisInstanceNode;

struct DebrisRenderData_x
{
    char pad[0x108];
    unsigned __int64 uiFlags; // 0x108
};

class DebrisInstanceNode
{
public:
    char pad[0x148];
    DebrisRenderData_x* pRenderData; // 0x148
};

class DebrisInstanceGroup
{
public:
    void Remove(DebrisInstanceNode* instance);
    char pad[0x190];
    BSTArray<NiPointer<DebrisInstanceNode>, BSTArrayHeapAllocator> kInstances; // 0x190
};

void DebrisInstanceGroup::Remove(DebrisInstanceNode* instance)
{
    unsigned int uiIndex = kInstances.Find(instance);
    if (uiIndex != (unsigned int)-1)
    {
        kInstances.RemoveFast(uiIndex, 1);
        instance->pRenderData->uiFlags &= ~((unsigned __int64)1 << 35);
    }
}

}
}   // namespace f4m_142835420

// @f4 0x1428354a0
namespace f4m_1428354a0 {
template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
    T* m_pObject;
};

class BSGeometry;

namespace NVFlex
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class Array : public Allocator, public BSTArrayBase
{
public:
    class Iter
    {
    public:
        Iter(T* ap) : p(ap) {}
        Iter(const Iter& ar) : p(ar.p) {}
        bool operator!=(const Iter& ar) const { return p != ar.p; }
        bool operator==(const Iter& ar) const { return p == ar.p; }
        Iter& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
        T* p;
    };
    Iter begin() { return Iter(size == 0 ? 0 : static_cast<T*>(data)); }
    Iter end() { return Iter(size == 0 ? 0 : static_cast<T*>(data) + size); }
    // Q14: the first iterator is taken by value (it has a copy constructor), which keeps it in memory across
    // the loop as the game's code does; a plain loop over begin()/end() keeps it in a register.
    template <class F> void ForEachFrom(Iter aFirst, F aFunctor)
    {
        for (Iter itEnd = end(); aFirst != itEnd; ++aFirst)
            aFunctor(*aFirst);
    }
    template <class F> void ForEach(F aFunctor) { ForEachFrom(begin(), aFunctor); }
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

// Per-instance simulation data; only the flag word is needed here.
struct DebrisInstanceNodeData
{
    unsigned char pad_0000[0x108];
    unsigned __int64 uiFlags;   // 0x108
};

class DebrisInstanceNode : public NiRefObject
{
public:
    unsigned char pad_0010[0x138];
    DebrisInstanceNodeData* pData;   // 0x148
};

class DebrisInstanceData;

class DebrisInstanceDataOwner
{
public:
    unsigned char pad_0000[0x180];
};

class DebrisInstanceGroup : public DebrisInstanceDataOwner
{
public:
    void RemoveAll();

    DebrisInstanceData* m_visibleInstances;                 // 0x180 (a NiPointer in the game)
    BSGeometry* m_geometry;                                 // 0x188 (a NiPointer in the game)
    Array<NiPointer<DebrisInstanceNode> > m_instanceNodes;   // 0x190
};

// src: PC_PDB_2019 0x1428354a0
void DebrisInstanceGroup::RemoveAll()
{
    // Clear bit 35 of every node's flag word before the nodes are released.
    m_instanceNodes.ForEach([](NiPointer<DebrisInstanceNode>& arNode)
    {
        if (arNode)
            arNode->pData->uiFlags &= ~0x800000000ui64;
    });
    m_instanceNodes.Clear();
}
}
}   // namespace f4m_1428354a0

// @f4 0x142835570
namespace f4m_142835570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143097748[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
__declspec(noalias) void* FUN_142835800(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    Impl* p = (Impl*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void FUN_142835570(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = DAT_143097748;
    (&p->callable)[0] = c;
    FUN_142835800(self, &fn);
}
}   // namespace f4m_142835570

// @f4 0x142835620
namespace f4m_142835620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143097788[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
__declspec(noalias) void* FUN_142835800(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    Impl* p = (Impl*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void FUN_142835620(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = DAT_143097788;
    (&p->callable)[0] = c;
    FUN_142835800(self, &fn);
}
}   // namespace f4m_142835620

// @f4 0x142835b00
namespace f4m_142835b00 {
extern "C" void* DAT_143097550;
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;

struct Ref_142835b00 {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Cls_142835b00 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Ref_142835b00* ref18;
};

extern "C" void FUN_142835b00(Cls_142835b00* self)
{
    self->vtable = &DAT_143097550;
    Ref_142835b00* ref = self->ref18;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_142835b00

// @f4 0x142835b50
namespace f4m_142835b50 {
struct Object;
struct Type1_10;
struct Localm28;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x4c];
	unsigned char u4c;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	char pad10[0x8];
	void* p18;
};

extern void* DAT_143097808[];
void FUN_142835bd0(Object*, void*);

void FUN_142835b50(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm28 kLocalm28;
	if (apThis->p10->u4c == (unsigned int)auiArg2)
	{
	kLocalm28.pVtable = DAT_143097808;
	kLocalm28.p8 = &auiArg1;
	kLocalm28.p18 = &kLocalm28;
	FUN_142835bd0(apThis, &kLocalm28);
	}
}
}   // namespace f4m_142835b50

// @f4 0x142835ba0
namespace f4m_142835ba0 {
uint64_t FUN_142835bd0(uint64_t, uint64_t);

extern unsigned char DAT_143097848[];

uint64_t FUN_142835ba0(uint64_t arg1)
{
    struct LocalRecord1 {
        uint64_t value0;
        uint8_t unusedData8[16];
        uint64_t value18;
    };
    LocalRecord1 localRecord1;
    localRecord1.value0 = reinterpret_cast<uintptr_t>(DAT_143097848);
    localRecord1.value18 = reinterpret_cast<uintptr_t>(&localRecord1);
    const uint64_t callResult311 = FUN_142835bd0(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
    return callResult311;
}
}   // namespace f4m_142835ba0

// @f4 0x142835fa0
namespace f4m_142835fa0 {
struct Element142835fa0 {
    uint8_t data[0x90];
};

struct ElementArray142835fa0 {
    Element142835fa0* entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Target142835fa0 {
    uint8_t unk00[0x10];
    void* sink;
};

struct Uploader142835fa0 {
    std::function<void(uint32_t)>* callback;
    Target142835fa0* target;
};

extern uint8_t DAT_1461e0900[];

void FUN_141d11b00(void* buffer, const void* source, uint32_t size);
void FUN_14287f9f0(void* sink, uint32_t count);

// Sends the elements in batches of up to 455 through the shared buffer, reporting each batch.
void FUN_142835fa0(Uploader142835fa0* uploader, ElementArray142835fa0* elements)
{
    uint32_t done = 0;
    uint32_t left = elements->size;
    while (left) {
        uint32_t count = 0x1c7;
        if (left < count)
            count = left;
        FUN_141d11b00(DAT_1461e0900, &elements->entries[done], count * sizeof(Element142835fa0));
        (*uploader->callback)(count);
        FUN_14287f9f0(uploader->target->sink, count);
        done += count;
        left = elements->size - done;
    }
}
}   // namespace f4m_142835fa0
