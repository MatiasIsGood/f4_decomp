// src/f4staging/f4blk_140af0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <cstdint>

// @f4 0x140afe310
namespace f4m_140afe310 {
extern unsigned char DAT_142c52e70[];

struct FakeFunctor {
    void* vtable;
    void* allocator;
};

struct Container {
    uint32_t flags;
    uint32_t unused;
    void* data;
    uint8_t pad[0x8];
    BSTArrayBase array;
};

class Owner2 {
public:
    int Add(uint32_t value);
    Container* container;
};

int Owner2::Add(uint32_t value)
{
    Container* c = container;
    uint32_t cap = c->flags & 0x7fffffff;
    FakeFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = c;
    uint32_t index = c->array.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), cap, 4);
    if (index != 0xffffffff)
    {
        uint32_t* items;
        if ((c->flags & 0x80000000) != 0)
            items = (uint32_t*)((uint8_t*)c + 8);
        else
            items = (uint32_t*)c->data;
        new (items + index) uint32_t(value);
    }
    return 1;
}
}   // namespace f4m_140afe310

// @f4 0x140afe3c0
namespace f4m_140afe3c0 {
class TESObjectREFR;
struct TESObjectREFR_140afe3c0;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr_14000ac90& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference() const throw();
};



struct HandleRefObject_140afe3c0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140afe3c0
{
    char pad00[0x20];
    HandleRefObject_140afe3c0 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140afe3c0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void FUN_1403fa9c0(TESObjectREFR_140afe3c0* refr, void* global, int count);
extern void* DAT_145aa4388;

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr_14000ac90& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle_14000ac90(&this->bits, sp);
}

struct Context_140afe3c0
{
    char pad00[0x18];
    ExtraDataList* list;              // 0x18
    int amount;                       // 0x20
};

struct Capture_140afe3c0
{
    int* remaining;                   // 0x00
    int* removedCount;                // 0x08

    int FUN_140afe3c0(Context_140afe3c0* ctx);
};

int Capture_140afe3c0::FUN_140afe3c0(Context_140afe3c0* ctx)
{
    SmartPtr_14000ac90 sp;
    ctx->list->GetOriginalReference().Get(sp);
    int count = -*remaining;
    if (ctx->amount < count)
        count = ctx->amount;
    TESObjectREFR_140afe3c0* refr = sp.ptr;
    FUN_1403fa9c0(refr, DAT_145aa4388, count);
    *remaining += count;
    ++*removedCount;
    int result = *remaining != 0;
    if (refr)
    {
        HandleRefObject_140afe3c0* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140afe3c0

// @f4 0x140afe490
namespace f4m_140afe490 {
struct Item_140afe490
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Item_140afe490* next;                 
    void* data;                           
    uint32_t unk20;                       
    uint16_t flags;                       
};

struct CountHolder_140afe490
{
    uint32_t flag;                        
    uint32_t unk04;                       
    union
    {
        uint32_t* external;               
        uint32_t inlineCounter[2];        
    };                                    
};

struct CompareObject_140afe490
{
    void** source;                        
    Item_140afe490** current;             
    bool* found;                          
    CountHolder_140afe490* counts;        
};

struct Subject_140afe490
{
    void* identity;                       
    Item_140afe490* items;                
};

extern uint8_t DAT_140afd7b0;

bool FUN_140082770(void* first, void* second, void* options);

int FUN_140afe490(CompareObject_140afe490* cmp, Subject_140afe490* subject)
{
    void** source = cmp->source;
    void* identity = subject->identity;
    if (*source == identity)
    {
        Item_140afe490* item = subject->items;
        uint16_t mask = 0xffe8;
        bool* found = cmp->found;
        CountHolder_140afe490* counts = cmp->counts;
        Item_140afe490** current = cmp->current;

        for (;;)
        {
            if (item == 0)
                break;

            Item_140afe490* target = *current;
            uint16_t difference = target->flags ^ item->flags;
            if ((mask & difference) != 0 ||
                FUN_140082770(target->data, item->data, &DAT_140afd7b0))
            {
                uint32_t* counter = (counts->flag & 0x80000000)
                    ? &counts->inlineCounter[0]
                    : counts->external;
                ++*counter;
            }
            else
            {
                *found = true;
            }
            item = item->next;
            if (!*found)
                continue;
            break;
        }
        return 0;
    }
    return 1;
}
}   // namespace f4m_140afe490

// @f4 0x140afe570
namespace f4m_140afe570 {
class BSExtraData;
class ExtraDataList {
public:
    bool CompareList(const ExtraDataList& other, bool (*filter)(const BSExtraData*)) const;
};

extern bool DAT_140afd7b0(const BSExtraData*);

struct StackItem {
    uint8_t pad00[0x18];
    ExtraDataList* extra;
    uint32_t pad20;
    uint16_t flags;
};

struct SmallCount {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapPtr;
        uint32_t inlineVal;
    };
    uint32_t& GetRef() {
        return (flags & 0x80000000u) ? inlineVal : *heapPtr;
    }
};

struct CompareFunctor {
    StackItem** target;
    bool* matched;
    SmallCount* counter;
};

uint32_t FUN_140afe570(CompareFunctor* self, const StackItem* item) {
    const StackItem* tgt = *self->target;
    if (((tgt->flags ^ item->flags) & 0xffe8) == 0 &&
        !tgt->extra->CompareList(*item->extra, DAT_140afd7b0)) {
        *self->matched = true;
    } else {
        ++self->counter->GetRef();
    }
    return (*self->matched == false) ? 1u : 0u;
}
}   // namespace f4m_140afe570

// @f4 0x140afec40
namespace f4m_140afec40 {
class VisitedItem;

void FUN_140afc6a0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140afec40(VisitedItem* const& item)
{
    FUN_140afc6a0(item);
    return 1;
}
}   // namespace f4m_140afec40

// @f4 0x140afec80
namespace f4m_140afec80 {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};



unsigned int FUN_140afec80(Object* apThis, void*, unsigned int auiArg2)
{
	Type2_0* v0 = (Type2_0*)apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)auiArg2, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return 1;
}
}   // namespace f4m_140afec80

// @f4 0x140afed40
namespace f4m_140afed40 {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};



unsigned int FUN_140afed40(Object* apThis, void*, unsigned int auiArg2)
{
	Type2_0* v0 = (Type2_0*)apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)auiArg2, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return 1;
}
}   // namespace f4m_140afed40

// @f4 0x140afee20
namespace f4m_140afee20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140afee20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afee20

// @f4 0x140afeea0
namespace f4m_140afeea0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140afeea0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afeea0

// @f4 0x140afef20
namespace f4m_140afef20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140afef20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afef20

// @f4 0x140afefa0
namespace f4m_140afefa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140afefa0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afefa0
