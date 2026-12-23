// src/f4staging/f4blk_141610000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>

// @f4 0x1416150c0
namespace f4m_1416150c0 {
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1414ae400(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1414ad010();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAnimationDBData>* creator = this;
        FUN_1414ad010()->creators.FUN_1414ae400(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >(key)
{
}
}   // namespace f4m_1416150c0

// @f4 0x141615110
namespace f4m_141615110 {
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SubgraphAndOffsetDBData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1414ae400(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1414ad010();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    FUN_1414ad010()->creators.FUN_1414ae400(key, creator);
}
}   // namespace f4m_141615110

// @f4 0x141615160
namespace f4m_141615160 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,BSFixedString>>: a BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>.
class BSTTupleFloatBSFixedStringScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatBSFixedStringScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatBSFixedStringScrapArray* BSTTupleFloatBSFixedStringScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
    return this;
}
}   // namespace f4m_141615160

// @f4 0x1416151d0
namespace f4m_1416151d0 {
void FUN_141b10d00(void* apThis);

void** FUN_1416151d0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1416151d0

// @f4 0x141615200
namespace f4m_141615200 {
void FUN_141b10d00(void* array);
void FUN_141b10d50(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Stand-in for the object laid out as: 20 bytes of allocator state, then a BSTArray.
class BSScrapArrayAllocator {
public:
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

BSScrapArrayAllocator* FUN_141615200(BSScrapArrayAllocator* self, uint32_t count)
{
    self->unk00 = nullptr;
    self->unk08 = nullptr;
    self->unk10 = 0;
    FUN_141b10d00(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    FUN_141b10d50(&self->array, functor, count, 0x10);
    return self;
}
}   // namespace f4m_141615200

// @f4 0x1416152a0
namespace f4m_1416152a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,NiQuaternion>>: a BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>.
class BSTTupleFloatNiQuaternionScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapArray* BSTTupleFloatNiQuaternionScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace f4m_1416152a0

// @f4 0x141615310
namespace f4m_141615310 {
void FUN_141b10d00(void* apThis);

void** FUN_141615310(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615310

// @f4 0x141615340
namespace f4m_141615340 {
void FUN_141b10d00(void* apThis);

void** FUN_141615340(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615340

// @f4 0x141615370
namespace f4m_141615370 {
struct ScratchHeap;
struct ArrayEntry;

struct ScratchStorage
{
    ScratchHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;

    ScratchStorage() : heap(0), entries(0), capacity(0) {}
};

struct ArrayCount
{
    uint32_t count;
};

struct ScratchAllocatorBinding
{
    const void* dispatch;
    ScratchStorage* storage;
};

extern const void* const DAT_142c49db8[];

void FUN_141b10d00(ArrayCount* count);
void FUN_141b10d50(ArrayCount* count, ScratchAllocatorBinding* allocator,
                   uint32_t capacity, uint32_t elementSize);

struct ScratchArray
{
    ScratchStorage storage;
    ArrayCount count;

    ScratchArray(uint32_t capacity)
    {
        FUN_141b10d00(&count);
        ScratchAllocatorBinding allocator = { DAT_142c49db8, &storage };
        FUN_141b10d50(&count, &allocator, capacity, 0x10);
    }

    ScratchArray* FUN_141615370(uint32_t capacity);
};

ScratchArray* ScratchArray::FUN_141615370(uint32_t capacity)
{
    this->ScratchArray::ScratchArray(capacity);
    return this;
}
}   // namespace f4m_141615370

// @f4 0x1416153e0
namespace f4m_1416153e0 {
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

class Obj_1416153e0
{
public:
    Obj_1416153e0() throw();
    void* a;                       // 0x00
    void* b;                       // 0x08
    uint32_t c;                    // 0x10
    uint32_t pad14;
    ArrayBase_FUN_141b10d00 base;  // 0x18
};

Obj_1416153e0::Obj_1416153e0() throw()
    : a(0), b(0), c(0)
{
}
}   // namespace f4m_1416153e0

// @f4 0x141615410
namespace f4m_141615410 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
class BSTTupleFloatNiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiPoint3ScrapBSTArray* BSTTupleFloatNiPoint3ScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
    return this;
}
}   // namespace f4m_141615410

// @f4 0x141615480
namespace f4m_141615480 {
void FUN_141b10d00(void* apThis);

void** FUN_141615480(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615480

// @f4 0x1416154b0
namespace f4m_1416154b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
class BSTTupleFloatNiQuaternionScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatNiQuaternionScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatNiQuaternionScrapBSTArray* BSTTupleFloatNiQuaternionScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
    return this;
}
}   // namespace f4m_1416154b0

// @f4 0x141615520
namespace f4m_141615520 {
void FUN_141b10d00(BSTArrayBase* base) throw();

struct Obj_141615520
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t pad14;
    BSTArrayBase base;    // 0x18
};

Obj_141615520* FUN_141615520(Obj_141615520* self)
{
    self->field00 = 0;
    self->field08 = 0;
    self->field10 = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141615520

// @f4 0x141615550
namespace f4m_141615550 {
void FUN_141b10d00(void* apThis);

void** FUN_141615550(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141615550

// @f4 0x141615580
namespace f4m_141615580 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_141615580(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141615580

// @f4 0x1416155e0
namespace f4m_1416155e0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1416155e0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1416155e0

// @f4 0x1416156b0
namespace f4m_1416156b0 {
void FUN_141615900(void* apThis);

void* FUN_1416156b0(void* apThis)
{
	FUN_141615900(apThis);
	return apThis;
}
}   // namespace f4m_1416156b0

// @f4 0x1416157e0
namespace f4m_1416157e0 {
void FUN_141615900(void*);

void* FUN_1416157e0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141615900(ptr);
    return apArg1;
}
}   // namespace f4m_1416157e0

// @f4 0x141615900
namespace f4m_141615900 {
// src: PC_PDB_2019 0x141615900
// Constructs a scrap-allocated BSTScatterTableBase with power-of-two capacity >= auiSize.

class ScrapHeap
{
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
};

class BSFixedString
{
public:
    const char* data;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class KeyT>
struct BSTScatterTableDefaultHashPolicy {};

template <class KeyT, class ValT, class KVStorage>
struct BSTScatterTableEntry
{
    KeyT key;
    ValT value;
    BSTScatterTableEntry* pNext;
};

extern BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> DAT_14382b068;

template <class EntryT>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pHeap;

    BSTScatterTableScrapAllocator()
    {
        pHeap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    }

    EntryT* Allocate(uint32_t count)
    {
        return static_cast<EntryT*>(pHeap->Allocate(static_cast<size_t>(count) * sizeof(EntryT), 0x10));
    }
};

template <class KeyT, class ValT, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef KeyT KeyType;
    typedef ValT ValueType;
    typedef BSTScatterTableEntry<KeyT, ValT, KVStorage> EntryType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    typename Traits::EntryType* pSentinel;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t cap = 1;
            uint32_t shifts = 31;
            while (cap < auiSize && shifts-- != 0)
                cap += cap;
            return cap;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t cap = NextPowerOfTwo(auiSize);
        uiSize = cap;
        uiFreeCount = cap;
        pSentinel = &DAT_14382b068;
        uiFreeIdx = cap;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typename Traits::EntryType* pTable;

protected:
    BSTScatterTableBase(unsigned int auiSize);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTTuple<float, bool>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >,
    8> ClipDataTableTraits;

template <>
BSTScatterTableBase<ClipDataTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ClipDataTableTraits>(auiSize)
    , BSTScatterTableScrapAllocator<ClipDataTableTraits::EntryType>()
{
    pTable = auiSize ? this->Allocate(this->uiSize) : 0;
    if (auiSize && pTable)
    {
        uint32_t count = this->uiSize;
        ClipDataTableTraits::EntryType* cur = pTable;
        for (; count != 0; --count, ++cur)
            cur->pNext = 0;
    }
}
}   // namespace f4m_141615900

// @f4 0x141615a10
namespace f4m_141615a10 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141615a10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a10

// @f4 0x141615a40
namespace f4m_141615a40 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141615a40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a40

// @f4 0x141615a70
namespace f4m_141615a70 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141615a70(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141615a70

// @f4 0x141615aa0
namespace f4m_141615aa0 {
uint64_t FUN_141b41d70();

uint64_t FUN_141615aa0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b41d70();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg3 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    return arg1;
}
}   // namespace f4m_141615aa0

// @f4 0x141615ad0
namespace f4m_141615ad0 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_141615ad0(NiObject* object1, NiObject* object2, NiObject* object3)
{
    FUN_141b41d70(object1, object2);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_141615ad0

// @f4 0x141615b20
namespace f4m_141615b20 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_141615b20
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_141615b20(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_141615b20::FUN_141615b20(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615b20

// @f4 0x141615b60
namespace f4m_141615b60 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_141615b60
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_141615b60(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_141615b60::FUN_141615b60(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615b60

// @f4 0x141615ba0
namespace f4m_141615ba0 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_141615ba0
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_141615ba0(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_141615ba0::FUN_141615ba0(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_141615ba0

// @f4 0x141615be0
namespace f4m_141615be0 {
struct BSFixedString;
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { FUN_141b41d70(this, &other); }

    void* data;
};

// The settings an entry starts with.
struct EntryInfo {
    uint32_t value;
    uint8_t flag;
};

// A named entry that belongs to an owner.
struct Entry {
    Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw();

    BSFixedString name;
    uint32_t value;
    uint8_t flag;
    void* owner;
};

Entry::Entry(void* owner, const BSFixedString& name, const EntryInfo& info) throw()
    : name(name), value(info.value), flag(info.flag), owner(owner)
{
}
}   // namespace f4m_141615be0

// @f4 0x141615c30
namespace f4m_141615c30 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141615c30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    FUN_141b41d70(arg1 + 0x8, arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_141615c30

// @f4 0x141615d90
namespace f4m_141615d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141615d90(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141615d90

// @f4 0x141615dd0
namespace f4m_141615dd0 {
void FUN_141615900(void*);

void* FUN_141615dd0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141615900(ptr);
    return apArg1;
}
}   // namespace f4m_141615dd0

// @f4 0x141615e90
namespace f4m_141615e90 {
struct ChainTarget;
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};
void FUN_141b41d70(ChainTarget*,void*);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* FUN_141615e90(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    FUN_141b41d70((ChainTarget*)((unsigned char*)self + 8), other);
    return self;
}
}   // namespace f4m_141615e90

// @f4 0x141615f90
namespace f4m_141615f90 {
class BSFixedString { void* entry; public: BSFixedString(const char*); };
class NiPoint3;
class NiQuaternion;
template<class T,class U> class BSTTuple;
extern "C" void FUN_141b10d00(BSTArrayBase*);
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    void swap(BSScrapArray& other) {
        std::swap(size, other.size);
        std::swap(heap, other.heap);
        std::swap(data, other.data);
        std::swap(capacity, other.capacity);
    }
};
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;
class AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;
public:
    AnimBoundDataTemp(const char*, float, Translations&, Rotations&, Events&);
};

// src: PC_PDB_2019 0x141615f90
AnimBoundDataTemp::AnimBoundDataTemp(const char* apAnimationName, float afDuration, Translations& arTranslationA, Rotations& arQuaterionA, Events& arEventA)
    : name(apAnimationName), duration(afDuration) {
    translations.swap(arTranslationA);
    rotations.swap(arQuaterionA);
    events.swap(arEventA);
}
}   // namespace f4m_141615f90
