// src/f4staging/f4blk_140fb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140fb6020
namespace f4m_140fb6020 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_140fb5cb0(void* self);

struct Param_140d21dc0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* FUN_140fb6020(uint32_t* self, Param_140d21dc0* param)
{
    if (param != nullptr && (param->unk28 & 0x3FF) == 0) {
        *self = DAT_1438cce04;
        return self;
    }
    FUN_140fb5cb0(self);
    return self;
}
}   // namespace f4m_140fb6020

// @f4 0x140fb6150
namespace f4m_140fb6150 {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool FUN_140fb6150(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace f4m_140fb6150

// @f4 0x140fb61e0
namespace f4m_140fb61e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140fb61e0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140fb61e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace f4m_140fb61e0

// @f4 0x140fb6240
namespace f4m_140fb6240 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Explosion_Manager_TransientRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace f4m_140fb6240

// @f4 0x140fb6270
namespace f4m_140fb6270 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fb6270

// @f4 0x140fb62a0
namespace f4m_140fb62a0 {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void FUN_140fb62a0(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_140fb62a0

// @f4 0x140fb6330
namespace f4m_140fb6330 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_140fb6330(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140fb6330

// @f4 0x140fb63a0
namespace f4m_140fb63a0 {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool FUN_140fb63a0(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_140fb63a0

// @f4 0x140fb6580
namespace f4m_140fb6580 {
struct Object;

struct Member5b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x5b0];
	Member5b0_Object k5b0;
};

void FUN_1402f7bf0(unsigned __int64, void*);

unsigned __int64 FUN_140fb6580(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1402f7bf0(auiArg1, &apThis->k5b0);
	return auiArg1;
}
}   // namespace f4m_140fb6580

// @f4 0x140fb65c0
namespace f4m_140fb65c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140fb65c0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140fb65c0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140fb65c0

// @f4 0x140fb66a0
namespace f4m_140fb66a0 {
void FUN_140fb66a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fb66a0

// @f4 0x140fb6700
namespace f4m_140fb6700 {
void FUN_140fb6700(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace f4m_140fb6700

// @f4 0x140fb6760
namespace f4m_140fb6760 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_140fb65c0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140fb6760(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_140fb65c0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140fb6760

// @f4 0x140fb6830
namespace f4m_140fb6830 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char FUN_140fb42c0(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);

int FUN_140fb6830(Object* apArg1, void* apArg2, void* apArg3)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = FUN_141b138a0(apArg1, 0x80);
            apArg1->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = FUN_140fb42c0(apArg1, value5, &tmp4, &tmp3, apArg2, apArg3, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = FUN_141b138a0(apArg1, 0x80);
            apArg1->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_140fb6830

// @f4 0x140fb6a30
namespace f4m_140fb6a30 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_140fb5c20(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Explosion_Manager_TransientRefDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        }
        if (result) {
            FUN_140fb5c20(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_140fb5c20(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140fb6a30

// @f4 0x140fb6ae0
namespace f4m_140fb6ae0 {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*DAT_142c18040)(void*, uint64_t, const void*, uint64_t);

void FUN_140fb6ae0(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    DAT_142c18040(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    DAT_142c18040(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace f4m_140fb6ae0

// @f4 0x140fb6b50
namespace f4m_140fb6b50 {
// src: reasoned layout from this function: a ray hit (its fraction at +0x20, the hit body's ID at +0x40)
struct ExplosionRayHit {
    uint8_t unk00[0x20];
    float hitFraction;  // 20
    uint8_t unk24[0x1c];
    uint32_t bodyID;    // 40
};

void* FUN_141d8c5f0(void* world, uint32_t bodyID);  // the world's body for an ID
void* FUN_140408580(void* body);                    // the reference that owns a body

// src: RTTI (.?AVExplosionClosestHitCollector@@, a closest-hit ray collector); fields from this function
struct ExplosionClosestHitCollectorView {
    uint8_t unk00[0x40];
    float earlyOutHitFraction;  // 40
    uint32_t unk44;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* ignoredA;             // 90
    void* ignoredB;             // 98
    void* world;                // A0
};

void FUN_1414ae7e0(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit);  // the base collector's addition

// src: RTTI (slot 3 of ExplosionClosestHitCollector's vtable); the function's name is not known. Takes a closer hit
// unless it belongs to one of the two references the explosion ignores.
void FUN_140fb6b50(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit)
{
    if (collector->earlyOutHitFraction > hit.hitFraction) {
        if (!collector->ignoredA) {
            FUN_1414ae7e0(collector, hit);
        } else {
            void* owner = FUN_140408580(FUN_141d8c5f0(collector->world, hit.bodyID));
            if (owner != collector->ignoredA && owner != collector->ignoredB) {
                FUN_1414ae7e0(collector, hit);
            }
        }
    }
}
}   // namespace f4m_140fb6b50

// @f4 0x140fb6d60
namespace f4m_140fb6d60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb6d60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb6d60

// @f4 0x140fb6db0
namespace f4m_140fb6db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb6db0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fb6db0

// @f4 0x140fb6e00
namespace f4m_140fb6e00 {
// addr: 0x140fb6e00
// src: public symbol name, PC_PDB_2019 0x140fb6e00
// FlameProjectile::FlameProjectile()
extern void* DAT_142d55368;
extern void* DAT_142d55ac0;
extern void* DAT_142d55ad8;
extern void* DAT_142d55af0;
extern void* DAT_142d55b08;
extern void* DAT_142d55b28;
extern void* DAT_142d55c00;
extern void* DAT_142d55c28;
void FUN_140fc99a0(void* self);

struct FlameProjectile_140fb6e00
{
    void* vtblTESForm;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
    void* vtblHandleRefObject;
    char pad28[8];
    void* vtblActiveGraphSink;
    void* vtblAnimationGraphSink;
    void* vtblInventoryListSink;
    void* vtblAnimationGraphManagerHolder;
    void* vtblKeywordFormBase;
    void* vtblActorValueOwner;
    char pad60[0x210];
    float fExpirationTimer;
    float fConeAngle;
};

FlameProjectile_140fb6e00* FUN_140fb6e00(FlameProjectile_140fb6e00* self)
{
    FUN_140fc99a0(self);
    self->vtblTESForm = &DAT_142d55368;
    self->vtblHandleRefObject = &DAT_142d55ac0;
    self->vtblActiveGraphSink = &DAT_142d55ad8;
    self->vtblAnimationGraphSink = &DAT_142d55af0;
    self->vtblInventoryListSink = &DAT_142d55b08;
    self->vtblAnimationGraphManagerHolder = &DAT_142d55b28;
    self->vtblKeywordFormBase = &DAT_142d55c00;
    self->vtblActorValueOwner = &DAT_142d55c28;
    self->formType = 0x46;
    self->fExpirationTimer = 0.0f;
    self->fConeAngle = 0.0f;
    return self;
}
}   // namespace f4m_140fb6e00

// @f4 0x140fb6e90
namespace f4m_140fb6e90 {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};

class BSHandleRefObject
{
public:
    virtual void RefSlot0() = 0;
    uint32_t refCount;                  // 0x28
    uint32_t pad2c;
};

template <class Event>
class BSTEventSink
{
public:
    virtual void SinkSlot0() = 0;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderSlot0() = 0;
};

class IKeywordFormBase
{
public:
    virtual void KeywordSlot0() = 0;
};

class ActorValueOwner
{
public:
    virtual void ValueSlot0() = 0;
};

class Projectile_FUN_140fc9bc0 : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    Projectile_FUN_140fc9bc0() throw();
    char pad60[0x270 - 0x60];
    uint32_t field270[2];               // 0x270
};

class FlameProjectile : public Projectile_FUN_140fc9bc0
{
public:
    FlameProjectile() throw();
};

FlameProjectile::FlameProjectile() throw()
{
    formType = 0x46;
    field270[0] = field270[1] = 0;
}
}   // namespace f4m_140fb6e90

// @f4 0x140fb6f20
namespace f4m_140fb6f20 {
// src: PC_PDB_2019 0x140fb6f20
class FlameProjectile {
public:
    void ResetExpirationTimer();
    char pad00[0x260];
    unsigned __int64 flags260;
    char pad268[0x8];
    unsigned int field270;
};
void FlameProjectile::ResetExpirationTimer()
{
    unsigned __int64 mask = 0x8000000000ull;
    unsigned __int64 v = flags260;
    field270 = 0;
    v ^= (v ^ 0) & (1ull << 22);
    flags260 = v | mask;
}
}   // namespace f4m_140fb6f20
