// src/f4staging/f4blk_142820000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x142823060
namespace f4m_142823060 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142823060(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142823060

// @f4 0x1428230f0
namespace f4m_1428230f0 {
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1428230f0(void* context, void* const& item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1428230f0

// @f4 0x142823110
namespace f4m_142823110 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142823110(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142823110

// @f4 0x142823160
namespace f4m_142823160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_142823160(void* context, ManagedObject* const& object)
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
}   // namespace f4m_142823160

// @f4 0x1428231b0
namespace f4m_1428231b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1428231b0(ManagedObject* const& object)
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
}   // namespace f4m_1428231b0

// @f4 0x142823210
namespace f4m_142823210 {
// src: PC_PDB_2019 0x142823210
// BSTObjectArena<Bucket, BSTObjectArenaScrapAlloc, 32>::ForEach: walks the arena's filled buckets and offers each of
// them to the functor until the functor asks to stop. BSShaderUtil::CombineObjects uses it to group the triangles of a
// node into buckets that share a key.

class BSTriShape;

namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

// Allocator base of the arena (the arena's own fields start at offset 8).
class BSTObjectArenaScrapAlloc
{
public:
    void* pAllocator;
};

struct BSTObjectArenaBucket
{
    BSTriShape* pShapes[512];    // 0x0000: the shapes that share this bucket's key
    unsigned int uCount;         // 0x1000: how many of them are used
    unsigned int uKey;           // 0x1004: the key the bucket collects
};

// The functor CombineObjects hands to ForEach: remember the shape under the bucket with the matching key.
struct BucketMatchFunctor
{
    const unsigned int* pKey;
    BSTriShape* const* ppShape;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BSTObjectArenaBucket& aBucket) const
    {
        if (aBucket.uKey == *pKey)
        {
            aBucket.pShapes[aBucket.uCount++] = *ppShape;
            *pbFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class BSTObjectArena : public BSTObjectArenaScrapAlloc
{
public:
    struct Page
    {
        BSTObjectArenaBucket aBuckets[32];   // 0x00000: 32 buckets of 0x1008 bytes
        Page* pNext;                         // 0x20100
    };

    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30: first bucket handed out
    unsigned int Size;      // 0x38: how many buckets are in use

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& aFunctor) const;
};

template <class Functor>
BSContainer::ForEachResult BSTObjectArena::ForEach(Functor const& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Page* pPage = pHead;
    unsigned int uiLeft = Size;
    BSTObjectArenaBucket* pCurr = reinterpret_cast<BSTObjectArenaBucket*>(pCurrHeadPos);
    BSTObjectArenaBucket* pEnd = pPage->aBuckets + 32;

    while (uiLeft != 0)
    {
        --uiLeft;
        if (eResult != BSContainer::kContinue)
            break;

        eResult = aFunctor(*pCurr);

        ++pCurr;
        if (pCurr >= pEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                pCurr = pPage->aBuckets;
                pEnd = pCurr + 32;
            }
        }
    }
    return eResult;
}

template BSContainer::ForEachResult BSTObjectArena::ForEach<BucketMatchFunctor>(BucketMatchFunctor const& aFunctor) const;
}   // namespace f4m_142823210

// @f4 0x1428232b0
namespace f4m_1428232b0 {
class NiNode;
class BSTriShape;

class BSShaderUtil
{
public:
    // src: PC_PDB_2019 0x142820e60
    static void CombineSortedObjects(NiNode* a_root, BSTriShape** a_shapes, uint32_t a_count, bool a_flag);
};

struct UnkShapeBucket
{
    BSTriShape* shapes[0x200];
    uint32_t count;
    uint32_t unk1004;
};

struct UnkShapeBlock
{
    UnkShapeBucket buckets[0x20];
    UnkShapeBlock* next;
};

struct UnkShapeBucketList
{
    void* unk00;
    UnkShapeBlock* firstBlock;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    UnkShapeBucket* first;
    uint32_t size;
};

struct UnkCombineContext
{
    NiNode** root;
    bool* flag;
};

uint32_t FUN_1428232b0(UnkShapeBucketList* a_list, UnkCombineContext* a_context)
{
    UnkShapeBlock* block = a_list->firstBlock;
    uint32_t remaining = a_list->size;
    UnkShapeBucket* it = a_list->first;
    UnkShapeBucket* end = block->buckets + 0x20;
    while (remaining) {
        --remaining;
        if (it->count) {
            BSShaderUtil::CombineSortedObjects(*a_context->root, it->shapes, it->count, *a_context->flag);
        }
        ++it;
        if (it >= end) {
            block = block->next;
            if (block) {
                it = block->buckets;
                end = block->buckets + 0x20;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1428232b0

// @f4 0x142823360
namespace f4m_142823360 {
class VirtualTarget
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8(uint64_t value);
};

struct Intermediate
{
    uint8_t unknown000[0x138];
    VirtualTarget* unknown138;
};

struct Entry
{
    uint8_t unknown000[0x10];
    Intermediate* unknown010;
    uint8_t unknown018[0x8];
};

struct Container
{
    uint8_t unknown000[0x168];
    Entry* entries;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void FUN_142823360(Container* object, const uint64_t& value)
{
    uint32_t count = object->count;
    Entry* last = 0;
    Entry* first = last;
    if (count != 0)
    {
        first = object->entries;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
    {
        VirtualTarget* target = entry->unknown010->unknown138;
        if (target != 0)
            target->unknown1a8(value);
    }
}
}   // namespace f4m_142823360

// @f4 0x1428233e0
namespace f4m_1428233e0 {
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall FUN_1400f1720(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall FUN_1428233e0(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        FUN_1400f1720(*database, entry, step);
    }
}
}   // namespace f4m_1428233e0

// @f4 0x1428234e0
namespace f4m_1428234e0 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void FUN_1405506b0(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void FUN_1428234e0(BucketPool* pool, PoolOwner* owner) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        FUN_1405506b0(owner->target, node, index);
    }
}
}   // namespace f4m_1428234e0

// @f4 0x1428235d0
namespace f4m_1428235d0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_142824390(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1428235d0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_142824390(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1428235d0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1428235d0

// @f4 0x1428236a0
namespace f4m_1428236a0 {
struct Leaf_1428236a0;
struct Node_1428236a0;

class Object_1428236a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1428236a0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1428236a0* unk40();
};

struct Flags_1428236a0 {
    uint8_t unk00[0x28];          
    uint16_t flags;               
    uint8_t value;                
};

struct Leaf_1428236a0 {
    uint8_t unk00[0x130];         
    Flags_1428236a0* flags;       
};

struct Node_1428236a0 {
    uint8_t unk00[0x128];         
    Object_1428236a0** children;  
    uint16_t capacity;            
    uint16_t count;               
};

struct Object2_1428236a0 {
    bool (*callback)(Leaf_1428236a0* leaf); 
    uint8_t byte08;               
    uint8_t unk09;                
    uint8_t unk0a;                
    uint8_t unk0b;                
    uint8_t flag0c;               
};

int FUN_1428236a0(Object_1428236a0* object, Object2_1428236a0* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1428236a0* leaf = object->unk40()) {
            if (Flags_1428236a0* flags = leaf->flags) {
                if (visitor->callback(leaf)) {
                    if (visitor->flag0c == 0 || (flags->flags & 1)) {
                        flags->flags |= 0x200;
                        flags->value = visitor->byte08;
                    }
                }
            }
        }
        if (Node_1428236a0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1428236a0* child = node->children[i];
                result = FUN_1428236a0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1428236a0

// @f4 0x142823770
namespace f4m_142823770 {
struct NiRTTI;
class NiNode;
class BSGeometry;
class NiCollisionObject;
class NiTimeController;
class NiExtraData;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiAlphaProperty;
class NiSkinInstance;
class BSGraphicsGeometryData;

struct NiTransform { // src: modding community
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound { // src: modding community
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* AsNodeConst() const;
    virtual NiNode* AsNode();
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

class NiObjectNET : public NiObject { // src: RTTI
public:
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    uint32_t lastUpdate;
    uint32_t updateFlags;
};

template <class T>
class NiPointer { // src: RTTI
public:
    T* pointer;
};

template <class T>
class NiTObjectArray { // src: RTTI
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t activeCount;
    uint16_t growBy;
};

class NiNode : public NiAVObject { // src: RTTI
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

class BSShaderProperty : public NiObjectNET { // src: RTTI
public:
    float alpha;
    uint32_t lastRenderPassState;
    uint64_t flags;
};

class BSGeometry : public NiAVObject { // src: RTTI
public:
    BSGraphicsGeometryData* geometryData;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    BSShaderProperty* shaderProperty;
};

enum VisitResult { // src: reasoned from the traversal control flow
    kContinue,
    kStop,
    kSkipChildren,
};

// src: reasoned from the shader test and scene traversal
VisitResult FindGeometryByShaderFlags(NiAVObject* object, NiAVObject*& found)
{
    const uint64_t decalFlag = 1ULL << 26;
    const uint64_t secondaryShaderFlag = 1ULL << 49;
    VisitResult result = kContinue;
    if (object) {
        BSGeometry* geometry = object->AsGeometry();
        if (geometry && geometry->shaderProperty) {
            const uint64_t flags = geometry->shaderProperty->flags;
            if ((flags & decalFlag) > 0 || (flags & secondaryShaderFlag) > 0) {
                found = object;
            }
        }


        result = found ? kStop : kContinue;
        if (result == kSkipChildren) {
            result = kContinue;
        } else {
            NiNode* node = object->AsNode();
            if (node) {
                const uint32_t numChildren = node->children.size;
                for (uint32_t childIndex = 0; childIndex < numChildren; ++childIndex) {
                    if (result == kStop) {
                        break;
                    }
                    NiAVObject* child = node->children.data[childIndex].pointer;
                    result = FindGeometryByShaderFlags(child, found);
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_142823770

// @f4 0x142823850
namespace f4m_142823850 {
struct SceneNode;
struct SceneGeometry;

// A scene-graph object with the type-cast virtuals at slots 4 (node) and 8 (geometry).
struct SceneObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual SceneGeometry* AsGeometry();
};

struct SceneObjectArray
{
	SceneObject** m_data;
	unsigned short m_capacity;
	unsigned short m_size;
};

struct SceneNode
{
	void* m_vtable;
	unsigned long long m_unk008;
	unsigned long long m_unk010;
	unsigned long long m_unk018;
	unsigned long long m_unk020;
	unsigned long long m_unk028;
	unsigned long long m_unk030;
	unsigned long long m_unk038;
	unsigned long long m_unk040;
	unsigned long long m_unk048;
	unsigned long long m_unk050;
	unsigned long long m_unk058;
	unsigned long long m_unk060;
	unsigned long long m_unk068;
	unsigned long long m_unk070;
	unsigned long long m_unk078;
	unsigned long long m_unk080;
	unsigned long long m_unk088;
	unsigned long long m_unk090;
	unsigned long long m_unk098;
	unsigned long long m_unk0A0;
	unsigned long long m_unk0A8;
	unsigned long long m_unk0B0;
	unsigned long long m_unk0B8;
	unsigned long long m_unk0C0;
	unsigned long long m_unk0C8;
	unsigned long long m_unk0D0;
	unsigned long long m_unk0D8;
	unsigned long long m_unk0E0;
	unsigned long long m_unk0E8;
	unsigned long long m_unk0F0;
	unsigned long long m_unk0F8;
	unsigned long long m_unk100;
	unsigned long long m_unk108;
	unsigned long long m_unk110;
	unsigned long long m_unk118;
	unsigned long long m_unk120;
	SceneObjectArray m_children;
};

typedef int (*GeometryVisitor)(SceneGeometry* a_geometry);

// Visits every geometry under an object until the visitor returns 1.
int FUN_142823850(SceneObject* a_object, GeometryVisitor a_visitor)
{
	int result = 0;
	if (a_object)
	{
		SceneGeometry* geometry = a_object->AsGeometry();
		if (geometry)
		{
			result = a_visitor(geometry);
		}
		else
		{
			SceneNode* node = a_object->AsNode();
			if (node)
			{
				unsigned int count = node->m_children.m_size;
				for (unsigned int i = 0; i < count && result != 1; ++i)
				{
					SceneObject* child = node->m_children.m_data[i];
					result = FUN_142823850(child, a_visitor);
				}
			}
		}
	}
	return result;
}
}   // namespace f4m_142823850

// @f4 0x142823900
namespace f4m_142823900 {
struct Node_142823900;
struct Leaf_142823900;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823900 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823900* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823900* AsLeaf();
};

struct Node_142823900 {
    uint8_t unk00[0x128];
    Object_142823900** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1428227c0(void* visitor, Leaf_142823900* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_142823900(Object_142823900* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823900* leaf = object->AsLeaf()) {
            result = FUN_1428227c0(visitor, leaf);
        } else if (Node_142823900* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823900* child = node->children[i];
                result = FUN_142823900(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823900

// @f4 0x1428239c0
namespace f4m_1428239c0 {
class NiNode;
class BSGeometry;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct NiMatrix3 {
    float m_pEntry[3][4];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void IsNodeConst();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiShadeProperty {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Apply(void* apData);
};

class BSGeometry : public NiAVObject {
public:
    NiBound m_kModelBound;
    NiPointer<NiShadeProperty> m_spEffectState;
    NiPointer<NiShadeProperty> m_spShaderProperty;
};

namespace BSVisit {

enum BSVisitControl {
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

struct GeometryVisitor {
    void* pData;
    BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        NiShadeProperty* pProperty = apGeometry->m_spShaderProperty;
        if (pProperty)
            pProperty->Apply(pData);
        return BSVISIT_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1428239c0
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const GeometryVisitor& visitor)
{
    BSVisitControl eResult = BSVISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eResult = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                unsigned int uiCount = pNode->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.m_pBase[i], visitor);
            }
        }
    }
    return eResult;
}

}
}   // namespace f4m_1428239c0

// @f4 0x142823a80
namespace f4m_142823a80 {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiNode;
class BSGeometry;

class BSShaderProperty
{
public:
    unsigned char pad00[0x28];
    unsigned short usFlags;
    unsigned char ucAlphaTestRef;
    bool GetFlag15() const { return ((usFlags >> 15) & 1) != 0; }
};

class NiAVObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad08[0x120];
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pBase[i]; }
};

class BSGeometry : public NiAVObject
{
public:
    unsigned char pad08[0x128];
    BSShaderProperty* m_pShaderProperty;
};

class DoGetEditorAlphaTestRef
{
public:
    short sAlphaTestRef;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeom)
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        BSShaderProperty* p = apGeom->m_pShaderProperty;
        if (p && p->GetFlag15()) {
            sAlphaTestRef = p->ucAlphaTestRef;
            eResult = BSVisit::BSVISIT_STOP;
        }
        return eResult;
    }
};

namespace BSVisit
{
    template <class T>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apAVObject) {
            BSGeometry* pGeom = apAVObject->IsGeometry();
            if (pGeom) {
                eResult = visitor(pGeom);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    unsigned int uiCount = pNode->GetArrayCount();
                    for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                        eResult = TraverseScenegraphGeometries(pNode->GetAt(i), visitor);
                }
            }
        }
        return eResult;
    }

    // src: PC_PDB_2019 0x142823a80
    template BSVisitControl TraverseScenegraphGeometries<DoGetEditorAlphaTestRef>(NiAVObject*, DoGetEditorAlphaTestRef&);
}
}   // namespace f4m_142823a80

// @f4 0x142823b50
namespace f4m_142823b50 {
struct Node_142823b50;
struct Leaf_142823b50;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823b50 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823b50* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823b50* AsLeaf();
};

struct Node_142823b50 {
    uint8_t unk00[0x128];
    Object_142823b50** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1428244f0(void* visitor, Leaf_142823b50* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_142823b50(Object_142823b50* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823b50* leaf = object->AsLeaf()) {
            result = FUN_1428244f0(visitor, leaf);
        } else if (Node_142823b50* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823b50* child = node->children[i];
                result = FUN_142823b50(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823b50

// @f4 0x142823c10
namespace f4m_142823c10 {
struct Node_142823c10;
struct Leaf_142823c10;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823c10 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823c10* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823c10* AsLeaf();
};

struct Node_142823c10 {
    uint8_t unk00[0x128];
    Object_142823c10** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_142824570(void* visitor, Leaf_142823c10* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_142823c10(Object_142823c10* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823c10* leaf = object->AsLeaf()) {
            result = FUN_142824570(visitor, leaf);
        } else if (Node_142823c10* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823c10* child = node->children[i];
                result = FUN_142823c10(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823c10

// @f4 0x142823cd0
namespace f4m_142823cd0 {
struct Node_142823cd0;
struct Leaf_142823cd0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142823cd0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142823cd0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142823cd0* AsLeaf();
};

struct Node_142823cd0 {
    uint8_t unk00[0x128];
    Object_142823cd0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_142824640(void* visitor, Leaf_142823cd0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_142823cd0(Object_142823cd0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142823cd0* leaf = object->AsLeaf()) {
            result = FUN_142824640(visitor, leaf);
        } else if (Node_142823cd0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142823cd0* child = node->children[i];
                result = FUN_142823cd0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142823cd0

// @f4 0x142823d90
namespace f4m_142823d90 {
struct Node_142823d90;
struct Geometry_142823d90;

class Object_142823d90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_142823d90* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry_142823d90* unk40();
};

struct FlagsHolder_142823d90 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t flags; 
};

struct Geometry_142823d90 {
    uint8_t unk00[0x138]; 
    FlagsHolder_142823d90* holder; 
};

struct Node_142823d90 {
    uint8_t unk00[0x128]; 
    Object_142823d90** children; 
    uint16_t capacity; 
    uint16_t count; 
};

struct Visitor_142823d90 {
    uint8_t flag0; 
    uint8_t flag1; 
};

// src: PC_PDB_2019 0x142823d90
int FUN_142823d90(Object_142823d90* object, Visitor_142823d90* visitor)
{
    int result = 0;

    if (object) {
        if (Geometry_142823d90* geometry = object->unk40()) {
            uint64_t flags = geometry->holder->flags;
            if (!((flags & 0x4000000) > 0 || (flags & 0x8000000) > 0)) {
                visitor->flag1 |= (flags & 0x200) > 0;
            }
            if (visitor->flag0 != 0 && visitor->flag1 != 0)
                return 1;
        } else if (Node_142823d90* node = object->unk20()) {
            uint32_t count = node->count;
            uint32_t index = 0;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                Object_142823d90* child = node->children[index];
                result = FUN_142823d90(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace f4m_142823d90

// @f4 0x142823e60
namespace f4m_142823e60 {
void FUN_142823e90(void* apThis);

void* FUN_142823e60(void* apThis)
{
	FUN_142823e90(apThis);
	return apThis;
}
}   // namespace f4m_142823e60

// @f4 0x142823e90
namespace f4m_142823e90 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* FUN_142823e90(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::FUN_142823e90(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142823e90

// @f4 0x142823f20
namespace f4m_142823f20 {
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

void* FUN_142823f20(void* apArg1)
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
}   // namespace f4m_142823f20
