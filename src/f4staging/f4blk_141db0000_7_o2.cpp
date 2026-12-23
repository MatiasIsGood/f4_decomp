// src/f4staging/f4blk_141db0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141db70b0
namespace f4m_141db70b0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock141db70b0 {
    void* items[32];
    PointerBlock141db70b0* next;
};

struct SegmentIterator141db70b0 {
    void** current;
    PointerBlock141db70b0* block;

    SegmentIterator141db70b0(void** position, PointerBlock141db70b0* owner) : current(position), block(owner) {}
    SegmentIterator141db70b0(const SegmentIterator141db70b0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray141db70b0 {
    void* unk00;
    PointerBlock141db70b0* readBlock;
    void* unk10;
    PointerBlock141db70b0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock141db70b0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator141db70b0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator141db70b0(Normalize(writeCursor), 0)
                                         : SegmentIterator141db70b0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_141db70b0(SegmentedPointerArray141db70b0* array, void* const* value)
{
    int index = 0;
    SegmentIterator141db70b0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock141db70b0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_141db70b0

// @f4 0x141db7190
namespace f4m_141db7190 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern void FUN_1414b5d60(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141d7f280(uint64_t, uint64_t);
extern uint64_t FUN_141d7f660(uint64_t);
extern uint64_t FUN_141d7f7c0(uint64_t, uint64_t);
extern uint64_t FUN_141d7f880(uint64_t);

void FUN_141db7190(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;
  uint32_t * value4;
  uint64_t value5;
  int value6;
  uint8_t buffer8 [8];

  value1 = *(int64_t *)(argument1 + 0x18);
  int64_t value1_copy = value1;
  if ((value1) && (value6 = 0, 0 < *(int *)(value1 + 0x28))) {
    do {
      uint64_t arg2 = (uint64_t)(*(int64_t *)(value1 + 0x20) + (int64_t)value6 * 4);
      uint64_t arg1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x18) + 0x18);
      value2 = FUN_141d7f280(arg1, arg2);
      if ((0 != value2) && (value3 = FUN_141d7f660((uint64_t)(value2)), (*(uint32_t *)(value3 + 0x40) & 0x100) != 0)) {
        value4 = (uint32_t *)FUN_141d7f7c0((uint64_t)(value2), (uint64_t)(buffer8));
        value5 = FUN_141d7f880((uint64_t)(value2));
        FUN_1414b5d60((uint64_t)(value5), (uint64_t)(*value4), (uint64_t)(0x100), (uint64_t)(0));
      }
      value6 = value6 + 1;
    } while (value6 < *(int *)(value1 + 0x28));
  }
  return;
}
}   // namespace f4m_141db7190

// @f4 0x141db7240
namespace f4m_141db7240 {
struct Container_141db7240 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* lookup;                    
    uint32_t* elements;              
    int count;                       
};

struct Self_141db7240 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    Container_141db7240* container;  
};

struct Result_141db7240 {
    bool* value;                     
};

void* FUN_141d7f280(void* lookup, uint32_t* element);
bool FUN_141d80cd0(void* item);

void FUN_141db7240(Self_141db7240* self, Result_141db7240* result)
{
    Container_141db7240* container = self->container;
    if (!container)
        return;

    int proceed = 1;
    for (int index = 0; index < container->count && proceed == 1; ++index)
    {
        uint32_t* element = &container->elements[index];
        void* lookup = self->container->lookup;
        void* item = FUN_141d7f280(lookup, element);
        if (item)
        {
            *result->value = FUN_141d80cd0(item);
            bool value = *result->value;
            proceed = value == 0;
        }
    }
}
}   // namespace f4m_141db7240

// @f4 0x141db72e0
namespace f4m_141db72e0 {
struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* FUN_141d7f280(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int FUN_141db66b0(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void FUN_141db72e0(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = FUN_141d7f280(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = FUN_141db66b0(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace f4m_141db72e0

// @f4 0x141db7400
namespace f4m_141db7400 {
// twin propagate: copied from matched 0x141db72e0 (byte-identical normalised body), references renamed positionally

struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* FUN_141d7f280(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int FUN_141db65e0(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void FUN_141db7400(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = FUN_141d7f280(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = FUN_141db65e0(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace f4m_141db7400

// @f4 0x141db7520
namespace f4m_141db7520 {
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

int FUN_141db6a60(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141db7520(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141db6a60(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141db7520(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db7520

// @f4 0x141db7600
namespace f4m_141db7600 {
// src: PC_PDB_2019 0x0x141db7600
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x141db7600
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

struct Elem_141db7600
{
	hkaNpRagdollPenetrationDetector::BonePenetration m_data;
};

template void hkArrayUtil::destruct<Elem_141db7600>(Elem_141db7600* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141db7600

// @f4 0x141db7650
namespace f4m_141db7650 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141db7650: construct the array allocator and base, then return it.
void* FUN_141db7650(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141db7650

// @f4 0x141db7670
namespace f4m_141db7670 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141db7670(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141db7670

// @f4 0x141db76b0
namespace f4m_141db76b0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141db76b0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141db76b0

// @f4 0x141db7900
namespace f4m_141db7900 {
struct BhkRagdollPenetrationUtil_ConstrainedSystem;  // bhkRagdollPenetrationUtil::ConstrainedSystem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>
struct BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141db7900();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray::FUN_141db7900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141db7900

// @f4 0x141db7940
namespace f4m_141db7940 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141db7940(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141db7940

// @f4 0x141db7a60
namespace f4m_141db7a60 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141db7a60(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141db7a60

// @f4 0x141db7ba0
namespace f4m_141db7ba0 {
// src: PC_PDB_2019 0x141db7ba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut_141db7ba0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141db7ba0();
};

// src: PC_PDB_2019 0x141db7ba0
template <typename T, typename A>
hkArrayOut_141db7ba0<T, A>::~hkArrayOut_141db7ba0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141db7ba0<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut_141db7ba0();
}   // namespace f4m_141db7ba0

// @f4 0x141db7c40
namespace f4m_141db7c40 {
// src: reasoned name unknown; kept as the placeholder.

struct Elem141db7c40;
void FUN_141e19e40(Elem141db7c40* elem);

// Element of 0x30 bytes whose destructor is FUN_141e19e40.
struct Elem141db7c40 {
    uint8_t unk00[0x30];

    ~Elem141db7c40() { FUN_141e19e40(this); }
};

// Global heap allocator; the fifth virtual frees a buffer of a given byte size.
struct Allocator141db7c40 {
    virtual ~Allocator141db7c40();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* p, int32_t numBytes);
    virtual void* BufAlloc(int32_t& reqNumBytes);
    virtual void BufFree(void* p, int32_t numBytes);
};

extern Allocator141db7c40 DAT_14382a4d0;

// Runs the destructors of count elements, last first.
template <typename T>
inline void DestructRange(T* t, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; i--) {
        t[i].~T();
    }
}

// Array with data pointer, signed count and capacity; the capacity's top bit marks memory it does not own.
struct Array141db7c40 {
    Elem141db7c40* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Clear()
    {
        DestructRange(data, size);
        size = 0;
    }

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }

    void ClearAndDeallocate(Allocator141db7c40& alloc)
    {
        Clear();
        if ((capacityAndFlags & 0x80000000) == 0) {
            alloc.BufFree(data, GetCapacity() * (int32_t)sizeof(Elem141db7c40));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void FUN_141db7c40();
};

void Array141db7c40::FUN_141db7c40()
{
    ClearAndDeallocate(DAT_14382a4d0);
}
}   // namespace f4m_141db7c40

// @f4 0x141db7cf0
namespace f4m_141db7cf0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141db7cf0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db7cf0

// @f4 0x141db7d20
namespace f4m_141db7d20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141db7d20(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace f4m_141db7d20

// @f4 0x141db7d60
namespace f4m_141db7d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141db7d60(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141db7d60

// @f4 0x141db7da0
namespace f4m_141db7da0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141db7da0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_141db7da0

// @f4 0x141db7de0
namespace f4m_141db7de0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141db7de0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace f4m_141db7de0

// @f4 0x141db7e20
namespace f4m_141db7e20 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141db7e20(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141db7e20

// @f4 0x141db7f90
namespace f4m_141db7f90 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int DAT_145b02960;
void FUN_141e19e40();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 FUN_141db7f90(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	FUN_141e19e40();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(auiArg0, 0x30);
	}
	}
	return auiArg0;
}
}   // namespace f4m_141db7f90

// @f4 0x141db7fe0
namespace f4m_141db7fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141db6350(void*, int);

void* FUN_141db7fe0(void* apArg1, int apArg2)
{
    FUN_141db6350(apArg1, apArg2);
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
}   // namespace f4m_141db7fe0
