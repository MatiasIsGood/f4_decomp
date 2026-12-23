// src/f4staging/f4blk_1406b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <stddef.h>

// @f4 0x1406b0060
namespace f4m_1406b0060 {
struct HandleRefObject_1406b0060
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class Reference_1406b0060
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject_1406b0060 handleRef;     // 0x20
};

struct ReferencePtr_1406b0060
{
    Reference_1406b0060* pointer;
};

struct HandleEntry_1406b0060
{
    char data[0x30];
};

struct HandleArray_1406b0060
{
    char* data;             // 0x00
    char pad08[8];
    uint32_t size;          // 0x10

    uint32_t FUN_1406b0060(Reference_1406b0060* target, uint32_t start);
};

void FUN_14000ac90(void* handle, ReferencePtr_1406b0060* reference);

uint32_t HandleArray_1406b0060::FUN_1406b0060(Reference_1406b0060* target, uint32_t start)
{
    uint32_t found = (uint32_t)-1;
    uint32_t count = size;
    for (uint32_t i = start; i < count && found == (uint32_t)-1; ++i)
    {
        ReferencePtr_1406b0060 ref;
        ref.pointer = 0;
        FUN_14000ac90(&((HandleEntry_1406b0060*)(data + 0x10))[i], &ref);
        Reference_1406b0060* r = ref.pointer;
        bool same = r == target;
        if (r)
        {
            HandleRefObject_1406b0060* h = &r->handleRef;
            if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
                h->DeleteThis();
        }
        if (same)
            found = i;
    }
    return found;
}
}   // namespace f4m_1406b0060

// @f4 0x1406b0120
namespace f4m_1406b0120 {
void FUN_1406b0140(void* apA, void* apB, void* apC, void* apOut);

void FUN_1406b0120(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_1406b0140(apA, apB, apC, acBuffer);
}
}   // namespace f4m_1406b0120

// @f4 0x1406b0230
namespace f4m_1406b0230 {
int FUN_1406b0060(void* self, void* arg0, int arg1, void* arg2);

bool FUN_1406b0230(void* self, void* arg0, void* arg2)
{
    return FUN_1406b0060(self, arg0, 0, arg2) != -1;
}
}   // namespace f4m_1406b0230

// @f4 0x1406b0250
namespace f4m_1406b0250 {
extern "C" int32_t FUN_1406b0140(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void FUN_1406b0c90(void* self, uint32_t index, void* value);

extern "C" int32_t FUN_1406b0250(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FUN_1406b0140(self, param_rdx, param_r8, &local);
    if (index != -1) {
        FUN_1406b0c90(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_1406b0250

// @f4 0x1406b02a0
namespace f4m_1406b02a0 {
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class TESBoundObject;

class ObjectListItem : public IAITarget
{
public:
    unsigned int hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;

    bool operator>(const ObjectListItem& arThat) const
    {
        return uiAcquireType == arThat.uiAcquireType
            ? !(fSortDist <= arThat.fSortDist)
            : uiAcquireType > arThat.uiAcquireType;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

extern bool FUN_1406b0c90(void* self, unsigned int aiIndex, ObjectListItem const& aValue);

template<class T, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue);

template<>
// src: PC_PDB_2019 0x1406b02a0
unsigned int SortedInsert(BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arArray, const ObjectListItem& arValue)
{
    unsigned int index = -1;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && index == -1) {
            unsigned int mid = low + ((high - low) >> 1);
            const ObjectListItem& item = static_cast<ObjectListItem*>(arArray.data)[mid];
            if (!(arValue > item)) {
                if (item > arValue)
                    high = mid - 1;
                else
                    index = mid;
            } else {
                low = mid + 1;
            }
        }
        if (index == -1)
            index = low;
    }
    if (index != -1)
        FUN_1406b0c90(&arArray, index, arValue);
    return index;
}
}   // namespace f4m_1406b02a0

// @f4 0x1406b0370
namespace f4m_1406b0370 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef188;
// vtable of AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef1a8;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef188;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142cef1a8;
    return creator;
}
}   // namespace f4m_1406b0370

// @f4 0x1406b03c0
namespace f4m_1406b03c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef188;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef188;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b03c0

// @f4 0x1406b0410
namespace f4m_1406b0410 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406b0410(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406b0410

// @f4 0x1406b05b0
namespace f4m_1406b05b0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1406b05b0(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 6;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1406b05b0

// @f4 0x1406b0630
namespace f4m_1406b0630 {
uint64_t FUN_1406b05b0(uint64_t);
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_142cef078[];
extern unsigned char DAT_142cef0e8[];
extern unsigned char DAT_142cee638[];
extern unsigned char DAT_142cee6a8[];
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];

uint64_t FUN_1406b0630(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x20) = reinterpret_cast<uintptr_t>(DAT_142cef078);
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142cef0e8);
    FUN_1406b05b0((arg1 + 0x20));
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee638);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee6a8);
    FUN_141b41e60(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
}
}   // namespace f4m_1406b0630

// @f4 0x1406b0750
namespace f4m_1406b0750 {
struct HandleRefObject_1406b0750
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class Reference_1406b0750
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject_1406b0750 handleRef;     // 0x20
};

struct ReferencePtr_1406b0750
{
    Reference_1406b0750* pointer;
};

struct Holder_1406b0750
{
    char pad00[0x10];
    char handle[0x10];                  // 0x10
};

void FUN_14000ac90(void* handle, ReferencePtr_1406b0750* reference);

struct Owner_1406b0750
{
    bool FUN_1406b0750(Holder_1406b0750* holder, Reference_1406b0750* target);
};

bool Owner_1406b0750::FUN_1406b0750(Holder_1406b0750* holder, Reference_1406b0750* target)
{
    ReferencePtr_1406b0750 ref;
    ref.pointer = 0;
    FUN_14000ac90(holder->handle, &ref);
    Reference_1406b0750* r = ref.pointer;
    bool same = r == target;
    if (r)
    {
        HandleRefObject_1406b0750* h = &r->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
    return same;
}
}   // namespace f4m_1406b0750

// @f4 0x1406b07c0
namespace f4m_1406b07c0 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b07c0

// @f4 0x1406b0810
namespace f4m_1406b0810 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b0810

// @f4 0x1406b0860
namespace f4m_1406b0860 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataObjectList, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b0860

// @f4 0x1406b08b0
namespace f4m_1406b08b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406b0630(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406b08b0(void* object, uint32_t flags)
{
    FUN_1406b0630(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b08b0

// @f4 0x1406b0910
namespace f4m_1406b0910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    int m28; // +0x28
    float m2c; // +0x2c
};

extern float DAT_14371b438;
extern int DAT_1438cce00;
extern int DAT_1438cce04;
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];
extern unsigned char DAT_142ceef98[];
extern unsigned char DAT_142cef008[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1406b0910(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ceef98;
    apArg1->m8 = DAT_142cef008;
    (&apArg1->m10)[0] = DAT_1438cce04;
    apArg1->m24 = 0xffffffff;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m2c = DAT_14371b438;
    apArg1->m8 = DAT_142cee048;
    apArg1->m0 = DAT_142cee0b8;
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
}   // namespace f4m_1406b0910

// @f4 0x1406b09b0
namespace f4m_1406b09b0 {
class TESObjectREFR;
class TESBoundObject;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (name)
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle hHandle;
};

// The AI world-location interface.  src: RTTI (vtable ??_7IAIWorldLocationHandle@@6B@)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The package-data interface.  src: RTTI (vtable ??_7IAITarget@@6BIPackageData@@@)
class IPackageData {
public:
    virtual ~IPackageData();
};

// A package target: both interfaces.  src: RTTI (vtables ??_7IAITarget@@6BIAIWorldLocationHandle@@@ / 6BIPackageData@@@)
class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

// One entry of a package's object list, kept sorted by acquire type, then by distance.  src: PC_PDB_2019 (layout)
class ObjectListItem : public IAITarget {
public:
    // Orders by acquire type, then by sort distance.
    bool operator>(const ObjectListItem& arRHS) const {
        return uiAcquireType == arRHS.uiAcquireType ? fSortDist > arRHS.fSortDist : uiAcquireType > arRHS.uiAcquireType;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 10
    TESBoundObject* pObject;                                                // 18
    int iAmount;                                                            // 20
    unsigned int uiAcquireType;                                             // 24
    float fSortDist;                                                        // 28
    float fRadius;                                                          // 2C
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue);

private:
    // Copy-constructs uiCount items from aP0, starting at uiStart (the out-of-line ObjectListItem copy at 0x1406afcf0
    // compiles byte-exact from this loop).  src: PC_PDB_2019 (BSTArray::ConstructItems<P0>)
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a copy of aValue, growing the buffer through the allocator functor; returns the new element's index, or -1
// when the buffer could not grow. The capacity is read before the functor is built (as an inline accessor evaluated
// first would); that read's temporary is what gives the game's register choice for the new element's address.
// src: PC_PDB_2019 0x1406b09b0
template <>
unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Add(const ObjectListItem& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(ObjectListItem));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const ObjectListItem&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_1406b09b0

// @f4 0x1406b0a50
namespace f4m_1406b0a50 {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace f4m_1406b0a50

// @f4 0x1406b0a90
namespace f4m_1406b0a90 {
extern "C" void FUN_141b111f0(void* self);

struct Element_1406b0a90 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Array_1406b0a90 {
    Element_1406b0a90* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void FUN_1406b0a90(Array_1406b0a90* self, uint8_t deallocate)
{
    Element_1406b0a90* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1406b0a90* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void** vtable = p->vtable;
                typedef void (*Dtor)(void*, void*);
                Dtor dtor = reinterpret_cast<Dtor>(vtable[0]);
                dtor(p, nullptr);
                p = reinterpret_cast<Element_1406b0a90*>(reinterpret_cast<uint8_t*>(p) + 0x30);
            }
        }
        if (deallocate != 0) {
            FUN_141b111f0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1406b0a90

// @f4 0x1406b0b00
namespace f4m_1406b0b00 {
// Always true (a trivial override).
bool FUN_1406b0b00()
{
    return true;
}
}   // namespace f4m_1406b0b00

// @f4 0x1406b0b10
namespace f4m_1406b0b10 {
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class TESForm;
class ObjectRefHandle {
    unsigned value;
public:
    ObjectRefHandle(const ObjectRefHandle& other) : value(other.value) {}
};
extern const ObjectRefHandle DAT_1438cce04;
extern const float DAT_14371b438;

class ObjectListItem : public IAITarget {
    ObjectRefHandle handle;
    TESForm* form;
    unsigned count;
    int index;
    unsigned flags;
    float percent;
public:
    virtual ~ObjectListItem();
    ObjectListItem()
        : handle(DAT_1438cce04), form(0), count(1), index(-1), flags(0), percent(DAT_14371b438) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1406b0b10
void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectListItem* next = static_cast<ObjectListItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectListItem;
}
}   // namespace f4m_1406b0b10

// @f4 0x1406b0b80
namespace f4m_1406b0b80 {
// Does nothing (an empty override or callback).
void FUN_1406b0b80()
{
}
}   // namespace f4m_1406b0b80

// @f4 0x1406b0b90
namespace f4m_1406b0b90 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t type, uint32_t a, uint32_t b);
extern "C" void* FUN_1406b0470(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_1406b0b90()
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, 0);
    if (p != nullptr) {
        void* q = FUN_1406b0470(p);
        if (q != nullptr) {
            return static_cast<uint8_t*>(q) + 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_1406b0b90

// @f4 0x1406b0bf0
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b0bf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406b0bf0(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b0bf0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b0c10
namespace f4m_1406b0c10 {
struct Element48_1406b0c10
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementOwner_1406b0c10
{
    Element48_1406b0c10* elements;
};

void FUN_1406b0c10(ElementOwner_1406b0c10* owner, uint32_t index, uint32_t count)
{
    Element48_1406b0c10* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_1406b0c10

// @f4 0x1406b0c50
namespace f4m_1406b0c50 {
// Does nothing (an empty override or callback).
void FUN_1406b0c50()
{
}
}   // namespace f4m_1406b0c50

// @f4 0x1406b0c60
namespace f4m_1406b0c60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406b0c60 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1406b0c60(Owner_1406b0c60* p) { return p->value; }
}   // namespace f4m_1406b0c60

// @f4 0x1406b0c70
namespace f4m_1406b0c70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1406b0c70(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1406b0c70

// @f4 0x1406b0c80
namespace f4m_1406b0c80 {
// Does nothing (an empty override or callback).
void FUN_1406b0c80()
{
}
}   // namespace f4m_1406b0c80

// @f4 0x1406b0c90
namespace f4m_1406b0c90 {
struct IAIWorldLocationHandle
{
    virtual void v0();
};

struct IPackageData
{
    virtual void p0();
};

struct ObjectListItem : public IAIWorldLocationHandle, public IPackageData
{
    ObjectListItem(const ObjectListItem& other)
        : f10(other.f10), f18(other.f18), f20(other.f20), f24(other.f24), f28(other.f28), f2c(other.f2c) {}

    uint32_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
};

struct ObjectList_1406b0c90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1406b0c90(ObjectList_1406b0c90* array, uint32_t index, const ObjectListItem* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = FUN_141b10e10(&array->base, &functor, data, cap, index, sizeof(ObjectListItem));
    if (ok) {
        ObjectListItem* slot = (ObjectListItem*)array->data + index;
        if (slot)
            new (slot) ObjectListItem(*item);
    }
    return ok;
}
}   // namespace f4m_1406b0c90

// @f4 0x1406b0d40
namespace f4m_1406b0d40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1406b0d40(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1406b0d40(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 48);
}
}   // namespace f4m_1406b0d40

// @f4 0x1406b0d80
namespace f4m_1406b0d80 {
// Does nothing (an empty override or callback).
void FUN_1406b0d80()
{
}
}   // namespace f4m_1406b0d80

// @f4 0x1406b0d90
namespace f4m_1406b0d90 {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObjectListItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace f4m_1406b0d90

// @f4 0x1406b0dd0
namespace f4m_1406b0dd0 {
class BSFixedString;
extern const BSFixedString DAT_145a03000;

class BGSPackageDataObjectList {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataObjectList::GetTypeName() const
{
    return DAT_145a03000;
}
}   // namespace f4m_1406b0dd0

// @f4 0x1406b0de0
namespace f4m_1406b0de0 {
// An object that hands out the pointer it holds.  src: reasoned from the field read
struct Holder
{
    void* value;   // 00
};

void* FUN_1406b0de0(Holder* holder)
{
    return holder->value;
}
}   // namespace f4m_1406b0de0

// @f4 0x1406b0df0
namespace f4m_1406b0df0 {
struct Item_1406b0df0 {
    virtual void Destroy(bool free);
    uint8_t unk08[0x28];
};

struct Arr_1406b0df0 {
    Item_1406b0df0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void FUN_1406b0df0(Arr_1406b0df0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_1406b0df0* it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    it->Destroy(false);
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_1406b0df0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->Destroy(false);
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_1406b0df0));
    arr->base.size -= count;
}
}   // namespace f4m_1406b0df0

// @f4 0x1406b0ec0
namespace f4m_1406b0ec0 {
// Does nothing (an empty override or callback).
void FUN_1406b0ec0()
{
}
}   // namespace f4m_1406b0ec0

// @f4 0x1406b0ed0
namespace f4m_1406b0ed0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1406b0ed0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1406b0ed0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_1406b0ed0

// @f4 0x1406b0f10
namespace f4m_1406b0f10 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_1406b0b10(void*, uint32_t, uint32_t);
void __fastcall FUN_1406b0c10(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x28];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1406b0f10
    bool FUN_1406b0f10(uint32_t newSize);
};

bool DynArray::FUN_1406b0f10(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_1406b0b10(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1406b0c10(this, newSize, size - newSize);
    } else {
        FUN_1406b0b10(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1406b0f10
