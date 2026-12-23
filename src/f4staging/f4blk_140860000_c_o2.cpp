// src/f4staging/f4blk_140860000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x14086c050
namespace f4m_14086c050 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void* FUN_141b0efd0(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

inline HeapManager* GetHeap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

inline void* Allocate(size_t size)
{
    return FUN_141b0efd0(GetHeap(), size, 0, false);
}

inline void Free(void* memory)
{
    FUN_141b0f2e0(GetHeap(), memory, false);
}

// Growable byte buffer: heap block, its capacity and the bytes in use.
struct ByteBuffer
{
    void* data;         // 00
    uint32_t capacity;  // 08
    uint32_t size;      // 0C

    void FUN_14086c050(uint32_t required);
};

// Grows the block to at least twice the requested size (minimum 16 bytes), keeping its contents.
void ByteBuffer::FUN_14086c050(uint32_t required)
{
    if (required > capacity)
    {
        required *= 2;
        capacity = required > 16 ? required : 16;
        void* old = data;
        data = Allocate(capacity);
        if (old)
        {
            memcpy_s(data, capacity, old, size);
            Free(old);
        }
    }
}
}   // namespace f4m_14086c050

// @f4 0x14086c110
namespace f4m_14086c110 {
class CombatPathingSearchArea
{
public:
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest
{
public:
    char pad[0xc0];
    float fRadius;
    char pad2[0x7c];
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    bool CheckGoalLocation(const NiPoint3& arLocation, float afGoalRadius) const;
    bool CheckLocationBlocked(const NiPoint3& arLocation, float afRadius) const;

    unsigned int hActor;
    unsigned int Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    char pad3[4];
    CombatPathingSearchArea* spSearchArea;
    void* spUpdatingPath;
};

// src: PC_PDB_2019 0x14086c110
bool CombatPathingRequest::CheckGoalLocation(const NiPoint3& arLocation, float afGoalRadius) const
{
    if (!spSearchArea || spSearchArea->CheckLocation(arLocation, fRadius))
    {
        if (!CheckLocationBlocked(arLocation, afGoalRadius))
            return true;
    }
    return false;
}
}   // namespace f4m_14086c110

// @f4 0x14086c1c0
namespace f4m_14086c1c0 {
class RangeChild;

// src: reasoned name. An object with a child at +0x158 and a radius at +0xc0.
struct RangeOwner {
    char unk000[0xc0];
    float radius;        // C0
    char unk0C4[0x94];
    RangeChild* child;   // 158
};

bool FUN_14086c1f0(RangeChild* child, float value, float radius);  // the child's test

// src: reasoned name (one instance of a template). The child's test with the owner's radius; true without a child.
bool FUN_14086c1c0(RangeOwner* owner, float value)
{
    if (owner->child && !FUN_14086c1f0(owner->child, value, owner->radius)) {
        return false;
    }
    return true;
}
}   // namespace f4m_14086c1c0

// @f4 0x14086c1f0
namespace f4m_14086c1f0 {
struct Point3_14086c1f0
{
    float x, y, z;
};

struct Query_14086c1f0
{
    uint16_t flags;             // 0x00
    uint8_t layer;              // 0x02
    uint8_t mode;               // 0x03
    Point3_14086c1f0 center;    // 0x04
    float radius;               // 0x10
};

struct QueryRef_14086c1f0
{
    Query_14086c1f0* query;
};

struct Owner_14086c1f0
{
    char pad00[0x10];
    char list[0x8];             // 0x10
};

extern uint8_t DAT_145a5cfb4;

int FUN_1408591e0(void* list, QueryRef_14086c1f0* visitor);

// True when FUN_1408591e0 reports 1 for the sphere query at the point.
bool FUN_14086c1f0(Owner_14086c1f0* owner, const Point3_14086c1f0* point, float radius)
{
    Query_14086c1f0 query;
    query.flags = 0;
    query.layer = DAT_145a5cfb4;
    query.mode = 0;
    query.center = *point;
    query.radius = radius;
    QueryRef_14086c1f0 ref = { &query };
    return FUN_1408591e0(owner->list, &ref) == 1;
}
}   // namespace f4m_14086c1f0

// @f4 0x14086c260
namespace f4m_14086c260 {
// A two-float result written back by the check.
struct Vec2 {
    float x;
    float y;
};

// A second result the callee writes alongside it.
struct Out2 {
    unsigned char pad00[0x10];
};

// A scoped helper the call constructs and destroys around the check.
struct Temp {
    unsigned char pad00[0x30];  // +0x00
};

void FUN_142488de0(Temp* temp);
void FUN_1424891c0(Temp* temp);
bool FUN_1411f9300(void* a1, Temp* temp, float pos, Out2* out2);

// Builds the scoped helper, runs the position check through it, and reports whether the
// check succeeded, tearing the helper down either way.
bool FUN_14086c260(void* a1, void* a2, float pos) {
    Temp temp;
    FUN_142488de0(&temp);
    Out2 out2;
    bool result = FUN_1411f9300(a1, &temp, pos, &out2);
    FUN_1424891c0(&temp);
    return result;
}
}   // namespace f4m_14086c260

// @f4 0x14086c2b0
namespace f4m_14086c2b0 {
struct Query {
    char data[0x30];
    void FUN_142488de0(void* src) throw();
    void FUN_1424891c0() throw();
};
bool FUN_1411f9300(void*, Query*, float, void*) throw();
bool FUN_14086c2b0(void* obj, void* src, float radius, void* out) {
    Query q;
    q.FUN_142488de0(src);
    bool r = FUN_1411f9300(obj, &q, radius, out);
    q.FUN_1424891c0();
    return r;
}
}   // namespace f4m_14086c2b0

// @f4 0x14086c310
namespace f4m_14086c310 {
class RangeChild;

// src: reasoned name. An object with a child at +0x158 and a radius at +0xc0.
struct RangeOwner {
    char unk000[0xc0];
    float radius;        // C0
    char unk0C4[0x94];
    RangeChild* child;   // 158
};

bool FUN_14086c350(RangeChild* child, float value, float radius);  // the child's test

// src: reasoned name (one instance of a template). The child's test with the owner's radius; false without a child.
bool FUN_14086c310(RangeOwner* owner, float value)
{
    if (owner->child && FUN_14086c350(owner->child, value, owner->radius)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14086c310

// @f4 0x14086c350
namespace f4m_14086c350 {
// src: PC_PDB_2019 0x14086c350

extern "C" const unsigned char DAT_145a5cfb4;
extern "C" int FUN_140859110(void const*, void const*);

namespace CombatMathUtilities {
    typedef struct {
        uint16_t unk00;
        uint8_t type;
        uint8_t flags;
        NiPoint3 center;
        float radius;
    } Sphere;
}

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(NiPoint3 const& arLocation, float afRadius) const;
    char pad00[16];
    char shapes[336];
};

bool CombatPathingSearchArea::CheckPreferredLocation(NiPoint3 const& arLocation, float afRadius) const
{
    CombatMathUtilities::Sphere sphere;
    sphere.unk00 = 0;
    sphere.type = DAT_145a5cfb4;
    sphere.flags = 0;
    sphere.center = arLocation;
    sphere.radius = afRadius;

    struct {
        CombatMathUtilities::Sphere const* sphere;
    } f = { &sphere };

    return !FUN_140859110(shapes, &f);
}
}   // namespace f4m_14086c350

// @f4 0x14086c3c0
namespace f4m_14086c3c0 {
// src: reasoned name. A timer: when it started (+0x128) and how long it runs (+0x130, zero when unset).
struct ElapsedTimer {
    char unk000[0x128];
    int64_t start;     // 128
    int64_t duration;  // 130
};

int64_t FUN_141b158f0();  // the current time

// src: reasoned name. Whether a duration is set and more than it has passed since the start.
bool FUN_14086c3c0(ElapsedTimer* timer)
{
    if (timer->duration && FUN_141b158f0() - timer->start > timer->duration) {
        return true;
    }
    return false;
}
}   // namespace f4m_14086c3c0

// @f4 0x14086c420
namespace f4m_14086c420 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18 bytes inline (count after the inline space).
struct SmallArrayClr18 : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_14086c420(SmallArrayClr18* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_14086c420

// @f4 0x14086c460
namespace f4m_14086c460 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatBehaviorTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c460

// @f4 0x14086c490
namespace f4m_14086c490 {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatStaticBlackboardMemberBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c490

// @f4 0x14086c4c0
namespace f4m_14086c4c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14086c4c0(bool enable);
};

void NiCamera::FUN_14086c4c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14086c4c0

// @f4 0x14086c4f0
namespace f4m_14086c4f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14086c4f0(bool enable);
};

void NiCamera::FUN_14086c4f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14086c4f0

// @f4 0x14086c520
namespace f4m_14086c520 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArrayClr30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_14086c520(SmallArrayClr30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_14086c520

// @f4 0x14086c560
namespace f4m_14086c560 {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode

// BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatNavmeshSearchNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c560

// @f4 0x14086c590
namespace f4m_14086c590 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatProblematicTargets_TargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14086c590

// @f4 0x14086c5e0
namespace f4m_14086c5e0 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void FUN_140856210(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void FUN_141b137e0(BlockPool* pool, PoolBlock* block);

void FUN_14086c5e0(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    FUN_140856210(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                FUN_141b137e0(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_14086c5e0

// @f4 0x14086c640
namespace f4m_14086c640 {
struct _14086c640_Item {
    uint8_t data[0x68];
};

struct _14086c640_Page {
    _14086c640_Item items[512];
    _14086c640_Page* next;
};


struct _14086c640_ChunkQueue {
    _14086c640_Page* head;
    _14086c640_Page** tailNext;
    _14086c640_Page* tail;
    _14086c640_Page* freeList;
    _14086c640_Item* headPtr;
    _14086c640_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall FUN_141b137e0(_14086c640_ChunkQueue* q, _14086c640_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _14086c640_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _14086c640_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_14086c640_Item*)nxt;
            }
            if (freeChunks) {
                FUN_141b137e0(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _14086c640_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_14086c640_Item*)nxt;
        }
        if (freeChunks) {
            FUN_141b137e0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _14086c640_Page* nxt = freeList->next;
            FUN_141b137e0(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_14086c640

// @f4 0x14086c770
namespace f4m_14086c770 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void IncRefHandle() {
        _InterlockedIncrement(&refCount);
    }
    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef;
};

struct RefPointer {
    __forceinline void Reset() {
        TESObjectREFR* old = object;
        if (old) {
            object = 0;
            old->handleRef.DecRefHandle();
        }
    }
    __forceinline RefPointer& operator=(TESObjectREFR* other) {
        TESObjectREFR* old = object;
        if (old != other) {
            if (other) {
                other->handleRef.IncRefHandle();
            }
            object = other;
            if (old) {
                old->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    TESObjectREFR* object;
};

struct TargetTracker {
    void FUN_14086c770();

    uint8_t unk00[0x10];
    RefPointer current;
    TESObjectREFR* previous;
    RefPointer pending;
    TESObjectREFR* next;
};

// Clears the pending target and makes next current.
void TargetTracker::FUN_14086c770() {
    next = 0;
    pending.Reset();
    previous = next;
    current = next;
}
}   // namespace f4m_14086c770

// @f4 0x14086c820
namespace f4m_14086c820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
    Object3* m88; // +0x88
    Object4* m90; // +0x90
    Object5* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x8];
    int mb0; // +0xb0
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

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b10d10(void*, void*, int, int, int, int);

void FUN_14086c820(Object* apArg1)
{
    if (apArg1->m80 != 0)
    {
        Object2* value = apArg1->m80;
        apArg1->m80 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m88 != 0)
    {
        Object3* value2 = apArg1->m88;
        apArg1->m88 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m90 != 0)
    {
        Object4* value3 = apArg1->m90;
        apArg1->m90 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m98 != 0)
    {
        Object5* value4 = apArg1->m98;
        apArg1->m98 = 0;
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->mb0 == 1)
    {
        if (apArg1->ma0 == 0)
        {
            return;
        }
        apArg1->mb0 = 0;
        return;
    }
    FUN_141b10d10(&apArg1->mb0, apArg1->ma0, 0, 1, apArg1->mb0 - 1, 4);
    --apArg1->mb0;
}
}   // namespace f4m_14086c820

// @f4 0x14086c920
namespace f4m_14086c920 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    Object4* m58; // +0x58
    Object5* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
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

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b10d10(void*, void*, int, int, int, int);

void FUN_14086c920(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        apArg1->m48 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value2 = apArg1->m50;
        apArg1->m50 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value3 = apArg1->m58;
        apArg1->m58 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value4 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->m78 == 1)
    {
        if (apArg1->m68 == 0)
        {
            return;
        }
        apArg1->m78 = 0;
        return;
    }
    FUN_141b10d10(&apArg1->m78, apArg1->m68, 0, 1, apArg1->m78 - 1, 4);
    --apArg1->m78;
}
}   // namespace f4m_14086c920

// @f4 0x14086ca10
namespace f4m_14086ca10 {
// src: reasoned name. A stack of 0x68-byte entries kept in 0xd000-byte blocks: the block, the top and the count.
struct BlockEntryStack {
    char* block;      // 00
    char unk08[0x20];
    char* top;        // 28
    uint32_t count;   // 30
};

void FUN_14087adf0(BlockEntryStack* stack);  // moves to the next block

// src: reasoned name (one instance of a template). Steps the top past one entry, moving to the next block at the end
// of this one, and counts one entry less.
void FUN_14086ca10(BlockEntryStack* stack)
{
    stack->top += 0x68;
    if (stack->top >= stack->block + 0xd000) {
        FUN_14087adf0(stack);
    }
    --stack->count;
}
}   // namespace f4m_14086ca10

// @f4 0x14086ca60
namespace f4m_14086ca60 {
struct TraversalNode
{
    uint8_t nodeData[0x540];
    TraversalNode* next;
};

struct TraversalState
{
    uint32_t status;
    TraversalNode* root;
    TraversalNode* allocatedNodes;
};

struct ClearVisitor {};

void FUN_140856210(TraversalState* state, TraversalNode** root, ClearVisitor* visitor, bool releaseNodes);
void FUN_141b137e0(TraversalState* state, TraversalNode* node);

void FUN_14086ca60(TraversalState* state, bool releaseNodes)
{
    ClearVisitor visitor;
    FUN_140856210(state, &state->root, &visitor, releaseNodes);
    if (releaseNodes)
    {
        TraversalNode* pending = state->allocatedNodes;
        while (pending)
        {
            TraversalNode* node = pending;
            pending = node->next;
            FUN_141b137e0(state, node);
        }
    }
    state->status = 0;
}
}   // namespace f4m_14086ca60

// @f4 0x14086cae0
namespace f4m_14086cae0 {
// src: PC_PDB_2019 (class keys and template arguments); only what this function needs
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;
// The heap behind an object arena: hands back blocks.
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apBlock) const;
};

template <class T, class E>
class AStarNode;

// The open list of an A* search.  src: PC_PDB_2019 (name, 0xa8 bytes)
template <class T, class E>
class AStarQueue {
public:
    void Clear() { memset(apBuckets, 0, sizeof(apBuckets)); }

    void* pUnknown00;                     // 0x00
    AStarNode<T, E>* apBuckets[20];       // 0x08
};

// The policy of a B-tree with K keys per node.  src: PC_PDB_2019 (name and template arguments)
template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public A {
public:
    struct Node {
        E aEntries[84];                   // 0x000
        Node* apChildren[85];             // 0x540 (children[0] links free nodes)
        unsigned int uiNumKeys;           // 0x7e8
    };
    struct NoOpFunctor {
        void operator()(E&) const {}
    };

    // Empties the tree; its nodes stay on the free list for the next search.
    __forceinline void Clear()
    {
        NoOpFunctor kFunctor;
        ClearNode(&pRoot, kFunctor, false);
        uiCount = 0;
        pRoot = 0;
    }

private:
    // Empties the subtree under *appNode: frees its nodes (abDeallocate) or keeps them on the free list, and nulls
    // the link.
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abDeallocate)
    {
        Node* pNode = *appNode;
        if (pNode)
        {
            unsigned int uiKeys = pNode->uiNumKeys;
            if (uiKeys)
            {
                Node** ppChild = pNode->apChildren;
                E* pEntry = pNode->aEntries;
                unsigned int uiLeft = uiKeys;
                do
                {
                    ClearNode(ppChild, arFunctor, abDeallocate);
                    arFunctor(*pEntry);
                    ++ppChild;
                    ++pEntry;
                } while (--uiLeft);
                ClearNode(ppChild, arFunctor, abDeallocate);
            }
            if (abDeallocate)
            {
                this->Deallocate(pNode);
                uiFreeEntries -= 84;
            }
            else
            {
                pNode->apChildren[0] = pFreeNodes;
                pNode->uiNumKeys = 0;
                pFreeNodes = pNode;
            }
            *appNode = 0;
        }
    }

    unsigned int uiCount;                 // 0x00
    unsigned int uiFreeEntries;           // 0x04 (name reasoned: drops by a node's entry count when a node is freed)
    Node* pRoot;                          // 0x08
    Node* pFreeNodes;                     // 0x10
};

// The arena the tree's nodes come from (0x08 bytes here; reasoned).
class BSTBTreeArena {
public:
    void* pArena;                         // 0x00
};

template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTree : public BSTBTreeArena, public BSTBTreePolicy<K, V, E, A, SIZE, FLAGS> {
};

class AStarSearchBase {
public:
    void* pUnknown00;
};

// src: PC_PDB_2019 (layout)
template <class T, class E, unsigned int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 uiKey;
        AStarNode<T, E>* pNode;
    };

    virtual ~AStarSearch();
    void ClearSearchNodes();

    char acNodeHeap[0x48 - 0x10];                                                                    // 0x10 NodeHeap
    BSTBTree<unsigned __int64, AStarNode<T, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;   // 0x48
    AStarQueue<T, E> SearchQueue;                                                                    // 0x68
};

// Forgets every node of the last search.  src: PC_PDB_2019 0x14086cae0
template <class T, class E, unsigned int N>
void AStarSearch<T, E, N>::ClearSearchNodes()
{
    SearchQueue.Clear();
    AStarNodeMap.Clear();
}

template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchNodes();
}   // namespace f4m_14086cae0

// @f4 0x14086cbb0
namespace f4m_14086cbb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_140860030(void* mem);
}

struct _14086cbb0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14086cbb0_Ref* other);
    long refCount;
};

struct _14086cbb0_Ptr {
    _14086cbb0_Ref* ptr;
    _14086cbb0_Ref* Assign(_14086cbb0_Ref* rhs) {
        _14086cbb0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1f8, attaches it, and updates the pointer.
// src: reasoned name
_14086cbb0_Ref* AttachNewChild_14086cbb0(_14086cbb0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1f8, 0, false);
    _14086cbb0_Ref* obj = mem ? (_14086cbb0_Ref*)FUN_140860030(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14086cbb0

// @f4 0x14086cc70
namespace f4m_14086cc70 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_14086cc70(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
class CombatPathingGoalPolicyWithdraw
{
public:
    CombatPathingGoalPolicyWithdraw() : a(0) {}

    void* a;                        // 0x168
    char pad170[0x190 - 0x170];
};

class CombatPathingSearchPolicyWithdraw
{
public:
    CombatPathingSearchPolicyWithdraw() : a(0), b(0), flags(0x10000), flag(0), c(0) {}

    void* a;                        // 0x190
    void* b;                        // 0x198
    uint32_t flags;                 // 0x1a0
    uint8_t flag;                   // 0x1a4
    uint32_t c;                     // 0x1a8
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) { return Allocate_14086cc70(size); }

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x190
};

template <class T>
class SmartPointer_14086cc70
{
public:
    SmartPointer_14086cc70& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw> WithdrawRequest;

// src: PC_PDB_2019 0x14086cc70
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_14086cc70<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template WithdrawRequest* CombatPathRequest<WithdrawRequest>::CloneRequest();
}   // namespace f4m_14086cc70

// @f4 0x14086cd80
namespace f4m_14086cd80 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14086cbb0(void*);

void FUN_14086cd80(Object* apArg1)
{
    FUN_14086cbb0(&apArg1->m110);
}
}   // namespace f4m_14086cd80

// @f4 0x14086cd90
namespace f4m_14086cd90 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14086cc70(void*);

void FUN_14086cd90(Object* apArg1)
{
    FUN_14086cc70(&apArg1->md0);
}
}   // namespace f4m_14086cd90

// @f4 0x14086cda0
namespace f4m_14086cda0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14086cbb0(void*);

void FUN_14086cda0(Object* apArg1)
{
    FUN_14086cbb0(&apArg1->md8);
}
}   // namespace f4m_14086cda0

// @f4 0x14086cdb0
namespace f4m_14086cdb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14086cc70(void*);

void FUN_14086cdb0(Object* apArg1)
{
    FUN_14086cc70(&apArg1->m98);
}
}   // namespace f4m_14086cdb0

// @f4 0x14086cdc0
namespace f4m_14086cdc0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14086cbb0(void*);

void FUN_14086cdc0(Object* apArg1)
{
    FUN_14086cbb0(&apArg1->mb8);
}
}   // namespace f4m_14086cdc0

// @f4 0x14086cdd0
namespace f4m_14086cdd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14086cc70(void*);

void FUN_14086cdd0(Object* apArg1)
{
    FUN_14086cc70(&apArg1->m78);
}
}   // namespace f4m_14086cdd0

// @f4 0x14086cde0
namespace f4m_14086cde0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14086cbb0(void*);

void FUN_14086cde0(Object* apArg1)
{
    FUN_14086cbb0(&apArg1->m80);
}
}   // namespace f4m_14086cde0

// @f4 0x14086cdf0
namespace f4m_14086cdf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14086cc70(void*);

void FUN_14086cdf0(Object* apArg1)
{
    FUN_14086cc70(&apArg1->m40);
}
}   // namespace f4m_14086cdf0

// @f4 0x14086ce00
namespace f4m_14086ce00 {
// src: reasoned name. An empty tag; its address is handed on.
struct EmptyTag {
};

void FUN_14249e9d0(void* target, float from, float to, EmptyTag* tag, void* extra);  // the general form

// src: reasoned name (one instance of a template; with an empty tag). Runs the general form from
// zero to the value.
void FUN_14086ce00(void* target, float value, void* extra)
{
    EmptyTag tag;
    FUN_14249e9d0(target, 0.0f, value, &tag, extra);
}
}   // namespace f4m_14086ce00

// @f4 0x14086ce20
namespace f4m_14086ce20 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle DAT_1438cce04;
extern float DAT_14371ffd0;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(ObjectRefHandle handle = DAT_1438cce04) : target(handle), time(DAT_14371ffd0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14086ce20
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target;
}
}   // namespace f4m_14086ce20

// @f4 0x14086cf10
namespace f4m_14086cf10 {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void FUN_14086cf10(PlacedRecord* place, void* owner, const uint32_t* value, void* const* pointer)
{
    if (place) {
        place->value = *value;
        place->pointer = *pointer;
        place->owner = owner;
    }
}
}   // namespace f4m_14086cf10

// @f4 0x14086cf30
namespace f4m_14086cf30 {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void FUN_14086cf30(PlacedRecord* place, void* owner, const uint32_t* value, void* const* pointer)
{
    if (place) {
        place->value = *value;
        place->pointer = *pointer;
        place->owner = owner;
    }
}
}   // namespace f4m_14086cf30

// @f4 0x14086cf50
namespace f4m_14086cf50 {
// name: placement copy

// src: reasoned name (null-checked copy of a small value struct into a destination)
void ConstructIdFlagsRecord_14086cf50(void* dest, void* value, const uint32_t* id, const uint8_t* flags)
{
    if (dest) {
        *static_cast<uint32_t*>(dest) = *id;
        static_cast<uint8_t*>(dest)[4] = flags[0];
        static_cast<uint8_t*>(dest)[5] = flags[1];
        *reinterpret_cast<void**>(static_cast<uint8_t*>(dest) + 8) = value;
    }
}
}   // namespace f4m_14086cf50

// @f4 0x14086cf70
namespace f4m_14086cf70 {
struct Object;
struct Arg1;

struct Member168_Object
{
	char data[0x38];
};

struct Member1a0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member1a0_Object k1a0;
};

struct Member168_Arg1
{
	char data[0x38];
};

struct Member1a0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x168];
	Member168_Arg1 k168;
	Member1a0_Arg1 k1a0;
};

void FUN_1411edc80();
void FUN_140864180(void*, void*);
void FUN_140853410(void*, void*);

void FUN_14086cf70(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	FUN_140864180(&apArg1->k168, &apThis->k168);
	FUN_140853410(&apArg1->k1a0, &apThis->k1a0);
}
}   // namespace f4m_14086cf70

// @f4 0x14086cfc0
namespace f4m_14086cfc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

void FUN_1411edc80();

void FUN_14086cfc0(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	apArg1->u168 = apThis->u168;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = apThis->u17c;
	apArg1->u180 = apThis->u180;
	apArg1->u184 = apThis->u184;
	apArg1->u188 = apThis->u188;
	apArg1->u190 = apThis->u190;
	apArg1->u198 = apThis->u198;
	apArg1->u1a0 = apThis->u1a0;
	unsigned int v0 = apThis->u1a8;
	apArg1->u1a8 = v0;
}
}   // namespace f4m_14086cfc0
