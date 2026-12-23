// src/f4staging/f4blk_1402a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>

// @f4 0x1402ac0e0
namespace f4m_1402ac0e0 {
// The scrap-heap array: heap, data, capacity and the element count.
struct ScrapArray
{
    void* heap;              // 0x00
    void* data;              // 0x08
    uint32_t capacity;       // 0x10
    uint32_t pad14;          // 0x14
    BSTArrayBase base;       // 0x18
};

// The object that owns the array.
struct Holder
{
    ScrapArray* array;       // 0x00
};

// The allocator functor passed to AddUninitialized.
struct Functor
{
    void* vtable;            // 0x00
    void* allocator;         // 0x08
};

extern "C" void* DAT_142c49db8[];
extern "C" uint32_t FUN_141b10d80(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

// Appends a copy of the value and returns whether it worked.
extern "C" uint32_t FUN_1402ac0e0(Holder* self, uint32_t* value)
{
    ScrapArray* array = self->array;
    uint32_t capacity = array->capacity;

    Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = array;

    uint32_t index = FUN_141b10d80(&array->base, &functor, capacity, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = &((uint32_t*)array->data)[index];
        if (slot != 0)
            *slot = *value;
    }
    return 1;
}
}   // namespace f4m_1402ac0e0

// @f4 0x1402ac290
namespace f4m_1402ac290 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ac290(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ac290

// @f4 0x1402ac310
namespace f4m_1402ac310 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ac310(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ac310

// @f4 0x1402ac3a0
namespace f4m_1402ac3a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ac3a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ac3a0

// @f4 0x1402ac3f0
namespace f4m_1402ac3f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ac3f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ac3f0

// @f4 0x1402ac470
namespace f4m_1402ac470 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402ac470(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402ac470

// @f4 0x1402ac490
namespace f4m_1402ac490 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402ac490(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402ac490

// @f4 0x1402ac4c0
namespace f4m_1402ac4c0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int FUN_1402ac4c0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1402ac4c0

// @f4 0x1402ac510
namespace f4m_1402ac510 {
struct ScrapHeap;

struct IdArray
{
    ScrapHeap* heap;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t FUN_1402ac510(const IdArray* array, const uint32_t* id)
{
    int32_t found = -1;
    for (uint32_t index = 0; index < array->count && found == -1; ++index)
    {
        if (array->entries[index] == *id)
            found = index;
    }
    return found;
}
}   // namespace f4m_1402ac510

// @f4 0x1402ac560
namespace f4m_1402ac560 {
int FUN_1402ac170( void* target, const uint32_t* item );

struct SmallUIntArray  // src: reasoned
{
	uint32_t flags;
	uint32_t unk04;
	union
	{
		uint32_t inlineItems[2];
		uint32_t* heapItems;
	};
	uint32_t count;

	uint32_t* begin()
	{
		if ( !count )
		{
			return nullptr;
		}
		if ( flags & 0x80000000 )
		{
			return inlineItems;
		}
		return heapItems;
	}
	uint32_t* end() { return count ? ( ( ( flags & 0x80000000 ) ? inlineItems : heapItems ) + count ) : nullptr; }

	int FUN_1402ac560( void* target );  // src: reasoned
};

int SmallUIntArray::FUN_1402ac560( void* target )
{
	uint32_t* it = begin();
	uint32_t* stop = end();
	int status = 1;
	while ( it != stop )
	{
		uint32_t value = *it;
		status = FUN_1402ac170( target, &value );
		if ( status != 1 )
		{
			break;
		}
		++it;
	}
	return status;
}
}   // namespace f4m_1402ac560

// @f4 0x1402ac600
namespace f4m_1402ac600 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402ac600Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown1402ac600Handle {
public:
    Unknown1402ac600Handle(const Unknown1402ac600Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSScrapArray<BSPointerHandle<TESObjectREFR> >.
class Unknown1402ac600ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1402ac600Handle& item)
    {
        Unknown1402ac600Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1402ac600Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1402ac600Handle*>(data) + index) Unknown1402ac600Handle(item);
        }
    }
};

// The lambda visited on every handle: copies it into a scrap array.
struct Unknown1402ac600Lambda {
    Unknown1402ac600ScrapArray* pArray;

    BSContainer::ForEachResult operator()(Unknown1402ac600Handle hRef) const
    {
        pArray->Add(hRef);
        return BSContainer::kContinue;
    }
};

// The allocator of a BSTSmallArray with room for 4 handles in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator<4>)
struct Unknown1402ac600Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint32_t localData[1];
    };
};

// A position in the array.
class Unknown1402ac600Iterator {
public:
    explicit Unknown1402ac600Iterator(const Unknown1402ac600Handle* item) : item(item) {}
    const Unknown1402ac600Handle*& Get() { return item; }
    const Unknown1402ac600Handle& operator*() const { return *item; }
    Unknown1402ac600Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1402ac600Iterator& other) const { return item != other.item; }

    const Unknown1402ac600Handle* item;
};

// A BSTSmallArray<BSPointerHandle<TESObjectREFR>, 4>.  src: PC_PDB_2019 0x1402ac600
class Unknown1402ac600Array {
public:
    const Unknown1402ac600Handle* Data() const
    {
        const void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<const Unknown1402ac600Handle*>(items);
    }
    Unknown1402ac600Iterator begin() const
    {
        const Unknown1402ac600Handle* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown1402ac600Iterator(first);
    }
    Unknown1402ac600Iterator end() const
    {
        const Unknown1402ac600Handle* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1402ac600Iterator(last);
    }

    // Visits every handle with the copying lambda.  src: PC_PDB_2019 0x1402ac600
    BSContainer::ForEachResult FUN_1402ac600(const Unknown1402ac600Lambda& functor) const;

    Unknown1402ac600Allocator allocator;
    BSTArrayBase base;
};

BSContainer::ForEachResult Unknown1402ac600Array::FUN_1402ac600(const Unknown1402ac600Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Unknown1402ac600Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402ac600

// @f4 0x1402ac6e0
namespace f4m_1402ac6e0 {
struct Object;
struct Type1_70;
class Elem2_0;
struct Result1;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x40];
	unsigned __int64 ub8;
};

struct Type1_70
{
	Elem2_0* a0[1];
};

class Elem2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result1* V3();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458e29a8;
unsigned int FUN_1405e2ba0(Object*, unsigned int);
void FUN_1402ac560(unsigned __int64, unsigned __int64);

void FUN_1402ac6e0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned int r0 = FUN_1405e2ba0(apThis, (unsigned int)auiArg2);
	if ((unsigned int)r0 != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)r0;
	Elem2_0* v1 = apThis->p70->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->V3();
	if (r1->u0 == DAT_1458e29a8)
	{
	FUN_1402ac560(apThis->ub8 + (((unsigned __int64)v0 * 3) * 8), auiArg1);
	}
	}
	}
}
}   // namespace f4m_1402ac6e0

// @f4 0x1402ac750
namespace f4m_1402ac750 {
struct Object;
struct Type1_70;
class Elem2_0;
struct Result1;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x40];
	unsigned __int64 ub8;
};

struct Type1_70
{
	Elem2_0* a0[1];
};

class Elem2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result1* V3();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458e29a8;
unsigned int FUN_1405e2ba0(Object*, unsigned int);
void FUN_1402ac600(unsigned __int64, unsigned __int64);

void FUN_1402ac750(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned int r0 = FUN_1405e2ba0(apThis, (unsigned int)auiArg2);
	if ((unsigned int)r0 != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)r0;
	Elem2_0* v1 = apThis->p70->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->V3();
	if (r1->u0 == DAT_1458e29a8)
	{
	FUN_1402ac600(apThis->ub8 + (((unsigned __int64)v0 * 3) * 8), auiArg1);
	}
	}
	}
}
}   // namespace f4m_1402ac750

// @f4 0x1402ac7c0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402ac7c0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402ac7c0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_1402ac7c0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402ac830
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402ac830 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402ac830(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_1402ac830
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402ac8d0
namespace f4m_1402ac8d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_14057a030(void* object);

// src: RTTI (BGSRefCollectionAlias, vtable slot 0 is its scalar deleting destructor)
class BGSRefCollectionAlias
{
public:
	virtual ~BGSRefCollectionAlias() { FUN_14057a030(this); }

	void* FUN_1402ac8d0(unsigned int flags);
};

void* BGSRefCollectionAlias::FUN_1402ac8d0(unsigned int flags)
{
	this->BGSRefCollectionAlias::~BGSRefCollectionAlias();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402ac8d0

// @f4 0x1402ac930
namespace f4m_1402ac930 {
struct S { char pad[0x20]; uint16_t type; char pad2[6]; void* ptr; };
void FUN_1402ac930(S* self)
{
    if (self->type == 5) self->ptr = 0;
}
}   // namespace f4m_1402ac930

// @f4 0x1402ac950
namespace f4m_1402ac950 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1402ac950(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1402ac950(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_1402ac950

// @f4 0x1402ac990
namespace f4m_1402ac990 {
extern "C" void* DAT_1458e29a8;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* FUN_1402ac990(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == DAT_1458e29a8) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1402ac990

// @f4 0x1402ac9d0
namespace f4m_1402ac9d0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize4(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x4);
}
}   // namespace f4m_1402ac9d0

// @f4 0x1402aca30
namespace f4m_1402aca30 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x6];
    void* m_value;
};

void* FUN_1402aca30(Obj* self) { return self->m_type == 5 ? self->m_value : 0; }
}   // namespace f4m_1402aca30

// @f4 0x1402aca40
namespace f4m_1402aca40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int FUN_1402aca40(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1402aca40

// @f4 0x1402aca50
namespace f4m_1402aca50 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals5(uint16_t* fields) {
    if (fields[16] == 0x5) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1402aca50

// @f4 0x1402aca60
namespace f4m_1402aca60 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals5_1402aca60(uint16_t* fields) {
    if (fields[16] == 0x5) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1402aca60

// @f4 0x1402aca70
namespace f4m_1402aca70 {
class BSFixedString;
class BGSRefCollectionAlias;
extern const BSFixedString DAT_1458e29a8;

// src: RTTI identifies BGSRefCollectionAlias at FUN_1402aca70. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefCollectionAlias_QType(const BGSRefCollectionAlias*)
{
    return DAT_1458e29a8;
}
}   // namespace f4m_1402aca70

// @f4 0x1402aca80
namespace f4m_1402aca80 {
class IntArray_1402aca80
{
public:
    uint64_t pad00;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;

    void FUN_1402aca80(uint32_t index, uint32_t count);
};

void IntArray_1402aca80::FUN_1402aca80(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
            base.size = 0;
        return;
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 4);
    base.size -= count;
}
}   // namespace f4m_1402aca80

// @f4 0x1402acc00
namespace f4m_1402acc00 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402acc00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402acc00

// @f4 0x1402acc50
namespace f4m_1402acc50 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_1402acc50(const void* visitor, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1402acc50

// @f4 0x1402acca0
namespace f4m_1402acca0 {
// Does nothing (an empty override or callback).
void FUN_1402acca0()
{
}
}   // namespace f4m_1402acca0
