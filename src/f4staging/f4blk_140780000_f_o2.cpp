// src/f4staging/f4blk_140780000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x14078f030
namespace f4m_14078f030 {
extern int DAT_145a074f0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14078f030()
{
    if (DAT_145a074f0 == 0)
    {
        FUN_141b10470(&DAT_145a074f0, "PathingRequestClosestGoal", 0, 0);
    }
    return DAT_145a074f0;
}
}   // namespace f4m_14078f030

// @f4 0x14078f070
namespace f4m_14078f070 {
struct Object_14078f070;
struct Object2_14078f070;

struct Object_14078f070
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
    uint8_t pad148[0x8];
    int m150; // +0x150
    uint8_t pad154[0x4];
    int m158; // +0x158
};

struct Object2_14078f070
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(int);
};

void* FUN_14077b680(void*, void*);
void* FUN_14248b260(void*, void*);

void FUN_14078f070(Object_14078f070* apArg1, Object2_14078f070* apArg2)
{
    FUN_14077b680(apArg1, apArg2);
    int value2 = apArg1->m150;
    apArg2->unk20(apArg1->m150);
    unsigned __int64 value7 = value2;
    if (value2 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value2;
        do
        {
            FUN_14248b260((uint8_t*)apArg1->m140 + cur, apArg2);
            cur = cur + 0x30;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur2;
    }
    apArg2->unk20(apArg1->m158);
}
}   // namespace f4m_14078f070

// @f4 0x14078f100
namespace f4m_14078f100 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(void*);
};

void FUN_14077b690();
void FUN_140790a00(Arg1*, void*);

void FUN_14078f100(Object* apThis, Arg1* apArg1)
{
	FUN_14077b690();
	FUN_140790a00(apArg1, &apThis->k140);
	apArg1->V4(&apThis->k158);
}
}   // namespace f4m_14078f100

// @f4 0x14078f7a0
namespace f4m_14078f7a0 {
void FUN_142488de0(void* entry, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

struct SlotTable
{
    Slot* slots;
};

void FUN_14078f7a0(SlotTable* table, uint32_t startIndex, uint32_t count, void* context)
{
    Slot* slot = &table->slots[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
            FUN_142488de0(slot, context);
        ++slot;
    }
}
}   // namespace f4m_14078f7a0

// @f4 0x14078f800
namespace f4m_14078f800 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f800
template <>
template <>
bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f800

// @f4 0x14078f940
namespace f4m_14078f940 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f940
template <>
template <>
bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14078f940

// @f4 0x14078fa80
namespace f4m_14078fa80 {
extern "C" void FUN_14248b260(void* elem, void* dst);

uint8_t FUN_14078fa80(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 0x10);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[0x20 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14248b260(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 0x30;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_14078fa80

// @f4 0x14078fae0
namespace f4m_14078fae0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d005d0[];
extern const void* const DAT_142d005f0[];

struct FixedString14078fae0 {
    const char* data;
};

struct FactoryManager14078fae0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14078fae0* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString14078fae0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14078fae0 {
    const void* const* vftable;

    AutoRegisterCreator14078fae0* FUN_14078fae0(const FixedString14078fae0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14078fae0* AutoRegisterCreator14078fae0::FUN_14078fae0(const FixedString14078fae0& name)
{
    vftable = DAT_142d005d0;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d005f0;
    return this;
}
}   // namespace f4m_14078fae0

// @f4 0x14078fb30
namespace f4m_14078fb30 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosestGoal;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_14078fb30

// @f4 0x14078fb80
namespace f4m_14078fb80 {
class PathingRequestClosestGoal
{
public:
    struct PathBuilder;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14078fb80

// @f4 0x14078fc40
namespace f4m_14078fc40 {
extern const uint8_t DAT_142d005d0;
extern const uint8_t DAT_142d00610;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_14078fc40(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d005d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00610;
    return factory;
}
}   // namespace f4m_14078fc40

// @f4 0x14078fd00
namespace f4m_14078fd00 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeHandle>: a BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeHandleScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeHandleScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeHandleScrapArray* BSFastNavmeshEdgeHandleScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
    return this;
}
}   // namespace f4m_14078fd00

// @f4 0x14078fd70
namespace f4m_14078fd70 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSScrapArray<BSFastNavmeshTriLocation> here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Scrap allocator state: a spin lock, the current block and its capacity.  src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    PairOfUInt32 lock;
    void* block;
    uint32_t capacity;
};

void FUN_141b10d00(void* array);
void FUN_141b10d50(void* array, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// A BSTArray whose storage comes from the process-wide scrap allocator.  src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
    BSScrapArray(uint32_t capacity);
};

BSScrapArray::BSScrapArray(uint32_t capacity) {
    lock.first = 0;
    lock.second = 0;
    block = 0;
    this->capacity = 0;
    FUN_141b10d00(&array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&array, &functor, capacity, 0x20);
}
}   // namespace f4m_14078fd70

// @f4 0x14078fde0
namespace f4m_14078fde0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_140790930(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14078fde0(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_140790930(object, count, flags);
    return object;
}
}   // namespace f4m_14078fde0

// @f4 0x14078fe30
namespace f4m_14078fe30 {
struct FUN_14078fe30_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: clears the scrap allocator, initialises the array base and reserves room for the requested count of 24-byte items.
FUN_14078fe30_Array* FUN_14078fe30(FUN_14078fe30_Array* array, uint32_t reserve)
{
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, reserve, 0x18);
    return array;
}
}   // namespace f4m_14078fe30

// @f4 0x14078fea0
namespace f4m_14078fea0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
class BSFastNavmeshTriLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshTriLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshTriLocationScrapBSTArray* BSFastNavmeshTriLocationScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 32  /* sizeof(BSFastNavmeshTriLocation) */);
    return this;
}
}   // namespace f4m_14078fea0

// @f4 0x14078ff10
namespace f4m_14078ff10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14078ff10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14078ff10

// @f4 0x14078ff30
namespace f4m_14078ff30 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_140790930(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14078ff30(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_140790930(object, count, flags);
    return object;
}
}   // namespace f4m_14078ff30
