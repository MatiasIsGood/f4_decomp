// src/f4staging/f4blk_140130000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x14013d530
namespace f4m_14013d530 {
// The manager's singleton storage and its initialisation state.
// src: reasoned name (the object passed to every allocation in this unit)
extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void FUN_141b0f450(void* heap, int32_t* state);

// A pooled block header: a flag byte, then the payload pointer.  src: reasoned name
struct PooledBlock {
    char pad00[4];
    uint8_t flag;     // +0x04
    char pad05[3];
    void* payload;    // +0x08
};

// The object whose pool block is released here.  src: reasoned name
struct PooledObject {
    char pad00[8];
    PooledBlock* block;   // +0x08
};

// Clears the block's flag, returns its payload to the heap manager and drops
// the block pointer.  src: reasoned name
void FUN_14013d530(PooledObject* self)
{
    if (self->block == NULL)
        return;

    self->block->flag = 0;
    void* payload = self->block->payload;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(payload, false);
    self->block->payload = NULL;
}
}   // namespace f4m_14013d530

// @f4 0x14013d5b0
namespace f4m_14013d5b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013d5b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d5b0

// @f4 0x14013d600
namespace f4m_14013d600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013d600(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14013d600

// @f4 0x14013d650
namespace f4m_14013d650 {
// Lazily constructed global NiTMap of TESObjectREFR handles.  The thread-local
// slot guards against re-entrant initialization; the global flag records that
// the one-time setup has already run.  src: RTTI (NiTMap vtables)

extern __declspec(thread) int DAT_146a8c9c0;     // thread-local initialization guard
extern int _tls_index;

extern int DAT_1458d3470;                        // one-time initialization flag
extern unsigned int DAT_1458d3458;               // bucket count
extern void* DAT_1458d3450;                      // vtable slot of the static map
extern void* DAT_1458d3460;                      // bucket array
extern int DAT_1458d3468;                        // map field

extern char DAT_142c57fd8[];                     // NiTMapBase vtable
extern char DAT_142c58018[];                     // NiTMap vtable

void* FUN_141b3d6c0(unsigned __int64 size);
void FUN_142936bcc(void (*callback)());
void FUN_142b57250();

struct TlsSave { int value; };

void* FUN_14013d650()
{
    TlsSave saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    int flags = DAT_1458d3470;
    if (!(flags & 1)) {
        DAT_1458d3458 = 37;
        DAT_1458d3470 = flags | 1;
        DAT_1458d3450 = DAT_142c57fd8;
        DAT_1458d3468 = 0;
        void* buckets = FUN_141b3d6c0(0x128);
        DAT_1458d3460 = buckets;
        memset(buckets, 0, (unsigned __int64)DAT_1458d3458 * 8);
        DAT_1458d3450 = DAT_142c58018;
        FUN_142936bcc(&FUN_142b57250);
    }
    DAT_146a8c9c0 = saved.value;
    return &DAT_1458d3450;
}
}   // namespace f4m_14013d650

// @f4 0x14013d7a0
namespace f4m_14013d7a0 {
struct Local18;
struct Result0;
struct Object;
struct Type3_0;
struct Arg1;
class Type5_10;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	Type5_10* p10;
};

class Type5_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char, unsigned int);
};

Result0* FUN_141d80640(Arg1*, void*);

unsigned int FUN_14013d7a0(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	Result0* r0 = FUN_141d80640(apArg1, &kLocal18);
	unsigned int v0 = r0->u0 & 0x7f;
	if ((unsigned char)(v0) == 0x13)
	{
	apThis->p0->u0 = 1;
	apArg1->p10->V45(1, v0);
	}
	return 0;
}
}   // namespace f4m_14013d7a0

// @f4 0x14013d810
namespace f4m_14013d810 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013d810(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d810

// @f4 0x14013d890
namespace f4m_14013d890 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013d890(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d890

// @f4 0x14013d910
namespace f4m_14013d910 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013d910(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d910

// @f4 0x14013d9a0
namespace f4m_14013d9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013d9a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14013d9a0

// @f4 0x14013d9f0
namespace f4m_14013d9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013d9f0(ManagedObject* const& object)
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
}   // namespace f4m_14013d9f0

// @f4 0x14013da70
namespace f4m_14013da70 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14013da70(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14013da70

// @f4 0x14013da90
namespace f4m_14013da90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14013da90(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14013da90

// @f4 0x14013dac0
namespace f4m_14013dac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013dac0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14013dac0

// @f4 0x14013db10
namespace f4m_14013db10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013db10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14013db10

// @f4 0x14013dbb0
namespace f4m_14013dbb0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry_14013dbb0 {
    void* m_object;
    float m_weight;

    WeightedEntry_14013dbb0(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray_14013dbb0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14013dbb0(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray_14013dbb0::FUN_14013dbb0(void* a_object, float a_weight)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry_14013dbb0));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry_14013dbb0*>(data)[index]) WeightedEntry_14013dbb0(a_object, a_weight);
    return index;
}
}   // namespace f4m_14013dbb0

// @f4 0x14013dc20
namespace f4m_14013dc20 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14013dc20(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14013dc20

// @f4 0x14013dc80
namespace f4m_14013dc80 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_14013dc80 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14013dc80(PointerArray_14013dc80* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14013dc80

// @f4 0x14013dce0
namespace f4m_14013dce0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_14013dce0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14013dce0(PointerArray_14013dce0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14013dce0

// @f4 0x14013de50
namespace f4m_14013de50 {
extern float DAT_142c48d60;
extern const float DAT_142c4b198;

class ActorValueInfo;

struct BGSdamageType : public TESForm {
    ActorValueInfo* pResistance;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArrayConstIterator {
    const T* item;
public:
    BSTArrayConstIterator() : item(0) {}
    explicit BSTArrayConstIterator(const T* p) : item(p) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* last) const { return item != last; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0) return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }
    const T* end() const {
        if (size == 0) return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

struct ApplyDamageResistance {
    ActorValueInfo* const& pResistance;
    float& fDamage;
};

void FUN_14013de50(const ApplyDamageResistance& arFunc, const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* apPairs)
{
    if (apPairs) {
        BSTArrayConstIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > current = apPairs->begin();
        const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = apPairs->end();
        if (current != end) {
            float fScale = DAT_142c4b198;
            float fMax = DAT_142c48d60;
            do {
                const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& pair = *current;
                TESForm* form = pair.first;
                int64_t value = pair.second.i;
                if (form != 0 && form->cFormType == 0x0c && (int)value != 0 &&
                    static_cast<BGSdamageType*>(form)->pResistance == arFunc.pResistance) {
                    float fPercent = (float)value * fScale;
                    if (fPercent > fMax)
                        fPercent = fMax;
                    arFunc.fDamage = (fMax - fPercent) * arFunc.fDamage;
                }
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace f4m_14013de50

// @f4 0x14013def0
namespace f4m_14013def0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_14013def0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14013def0

// @f4 0x14013df60
namespace f4m_14013df60 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14013d7a0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14013df60(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14013d7a0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14013df60(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14013df60
