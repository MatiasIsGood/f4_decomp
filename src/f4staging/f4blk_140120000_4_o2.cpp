// src/f4staging/f4blk_140120000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140124060
namespace f4m_140124060 {
uint64_t FUN_141b50290(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);

uint64_t FUN_140124060(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b50290(arg1, arg2, 1, 4, 0x800, 8, 0, 0, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_140124060

// @f4 0x140124190
namespace f4m_140124190 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140124190(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140124190

// @f4 0x1401241c0
#pragma push_macro("ProjectileLaunchData_1401241c0")
namespace f4m_1401241c0 {
// addr: 0x1401241c0
// src: reasoned from PC_PDB_2019 0x1401241c0

#define ProjectileLaunchData_1401241c0 ProjectileLaunchData

class AlchemyItem;
class BGSProjectile;
class CombatController;
class MagicItem;
class TBO_InstanceData;
class TESAmmo;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void* FUN_1402f7b50(void* self, TESForm*, TBO_InstanceData*);

struct NP_1401241c0 { float unk00; float unk04; float unk08; NP_1401241c0(){unk00=DAT_145c08da0;unk04=DAT_145c08da4;unk08=DAT_145c08da8;} };

class ProjectileLaunchData_1401241c0
{
public:
    ProjectileLaunchData_1401241c0();

    NP_1401241c0 Origin;   // 00 NiPoint3
    NP_1401241c0 ContactNormal;   // 0C NiPoint3
    BGSProjectile* pProjectileBase;   // 18
    TESObjectREFR* pShooter;   // 20
    CombatController* pShooterCombatController;   // 28
    uint8_t FromWeapon[0x10];   // 30 BGSObjectInstanceT<TESObjectWEAP>
    TESAmmo* pFromAmmo;   // 40
    struct { uint32_t unk00; } EquipIndex;   // 48 BGSEquipIndex
    float fZAngle;   // 4C
    float fXAngle;   // 50
    float fYAngle;   // 54
    TESObjectREFR* pHomingTarget;   // 58
    TESObjectCELL* pParentCell;   // 60
    MagicItem* pSpell;   // 68
    struct { uint32_t unk00; uint8_t pad04[0x4]; } eCastingSource;   // 70 MagicSystem::CastingSource
    AlchemyItem* pPoison;   // 78
    int iArea;   // 80
    float fPower;   // 84
    float fScale;   // 88
    float fConeOfFireRadiusMult;   // 8C
    struct { uint32_t unk00; } eTargetLimb;   // 90 BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;   // 94
    bool bNoDamageOutsideCombat;   // 95
    bool bAutoAim;   // 96
    bool bUseOrigin;   // 97
    bool bDeferInitialization;   // 98
    bool bTracer;   // 99
    bool bForceConeOfFire;   // 9A
    bool bIntentionalMiss;   // 9B
    bool bAllow3D;   // 9C
    bool bPenetrates;   // 9D
    bool bIgnoreNearCollisions;   // 9E
};

ProjectileLaunchData_1401241c0::ProjectileLaunchData_1401241c0()
    : Origin(), ContactNormal()
{
    pProjectileBase = 0;
    pShooter = 0;
    pShooterCombatController = 0;
    FUN_1402f7b50(&FromWeapon, 0, 0);
    pFromAmmo = 0;
    EquipIndex.unk00 = (uint32_t)0xffffffff;
    fZAngle = 0.0f;
    fXAngle = 0.0f;
    fYAngle = 0.0f;
    pHomingTarget = 0;
    pParentCell = 0;
    pSpell = 0;
    eCastingSource.unk00 = (uint32_t)0x4;
    pPoison = 0;
    iArea = 0;
    fPower = 1.0f;
    fScale = 1.0f;
    fConeOfFireRadiusMult = 1.0f;
    eTargetLimb.unk00 = (uint32_t)0xffffffff;
    bAlwaysHit = false;
    bNoDamageOutsideCombat = false;
    bAutoAim = false;
    bUseOrigin = false;
    bDeferInitialization = false;
    bTracer = false;
    bForceConeOfFire = false;
    bIntentionalMiss = false;
    bAllow3D = true;
    bPenetrates = false;
    bIgnoreNearCollisions = false;
}
}   // namespace f4m_1401241c0
#pragma pop_macro("ProjectileLaunchData_1401241c0")

// @f4 0x140124340
namespace f4m_140124340 {
// addr: 0x140124340
// src: reasoned from BSTArray pair layout and callee store widths

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);

struct ArrayPairMember140124340
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct PairedArrays140124340
{
    ArrayPairMember140124340 first;
    ArrayPairMember140124340 second;

    PairedArrays140124340* FUN_140124340();
};

PairedArrays140124340* PairedArrays140124340::FUN_140124340()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace f4m_140124340

// @f4 0x1401243b0
namespace f4m_1401243b0 {
struct NavMesh;  // NavMesh
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NavMesh*, BSScrapArrayAllocator>
struct NavMeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401243b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshPtrArrayScrap::FUN_1401243b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401243b0

// @f4 0x1401243e0
namespace f4m_1401243e0 {
struct TESFile;  // TESFile
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESFile*, BSScrapArrayAllocator>
struct TESFilePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401243e0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFilePtrArrayScrap::FUN_1401243e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401243e0

// @f4 0x140124410
namespace f4m_140124410 {
struct TESForm;  // TESForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESForm*, BSScrapArrayAllocator>
struct TESFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140124410();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFormPtrArrayScrap::FUN_140124410()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140124410

// @f4 0x140124440
namespace f4m_140124440 {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140124440();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectWEAPPtrArrayScrap::FUN_140124440()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140124440

// @f4 0x140124470
namespace f4m_140124470 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140124470(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140124470(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140124470

// @f4 0x140124510
namespace f4m_140124510 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140124510();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::FUN_140124510()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140124510

// @f4 0x140124550
namespace f4m_140124550 {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140124550();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryManagerNodeBasePtrArray::FUN_140124550()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140124550

// @f4 0x140124590
namespace f4m_140124590 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140124590();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140124590()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140124590

// @f4 0x1401245c0
namespace f4m_1401245c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401245c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401245c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401245c0

// @f4 0x1401245f0
namespace f4m_1401245f0 {
struct TESFile;  // TESFile
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401245f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFilePtrArray::FUN_1401245f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401245f0

// @f4 0x140124630
namespace f4m_140124630 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140124630();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140124630()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140124630

// @f4 0x140124660
namespace f4m_140124660 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140124660();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140124660()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140124660

// @f4 0x140124690
namespace f4m_140124690 {
// A NavMesh as the array sees it: a virtual destroyer and its intrusive reference count.
struct NavMesh  // src: PDB 1.10.155
{
    virtual void Destroy(int freeBlock);
    char pad28[0x28];
    long refCount;
};

// BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct NavMeshArray  // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

// BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void FUN_140124690(NavMeshArray* self)
{
    NavMesh** pBuffer = (NavMesh**)self->allocator.data;
    if (self->allocator.data != nullptr) {
        unsigned int size = self->base.size;
        if (size != 0) {
            __int64 remaining = size;
            do {
                NavMesh* mesh = *pBuffer;
                if (mesh != nullptr && _InterlockedDecrement(&mesh->refCount) == 0)
                    mesh->Destroy(1);
                ++pBuffer;
            } while (--remaining);
        }
        self->allocator.Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140124690

// @f4 0x140124870
namespace f4m_140124870 {
void FUN_141b111f0(void* alloc);
void FUN_141b10fc0(void* size);
void FUN_141b11250(void* arr);

struct ArrayAlloc {  // src: reasoned
    void* data;
    uint32_t capacity;
};

struct SubArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    ~SubArray() {
        if (alloc.data) {
            FUN_141b111f0(&alloc);
            count = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(this);
    }
};

struct Container {  // src: reasoned
    uint64_t unk00;
    SubArray arr1;
    SubArray arr2;
    SubArray arr3;

    void FUN_140124870();  // src: reasoned
};

void Container::FUN_140124870() {
    arr3.~SubArray();
    arr2.~SubArray();
    arr1.~SubArray();
}
}   // namespace f4m_140124870

// @f4 0x1401249a0
namespace f4m_1401249a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140129bf0(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1401249a0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140129bf0(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1401249a0

// @f4 0x140124a60
namespace f4m_140124a60 {
struct MapEntry_140124a60
{
    uint32_t key;                   
    uint32_t unk04;                 
    uint64_t value;                 
    uint64_t unk10;                 
};

struct HashMap_140124a60
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    void* allocator;                
    MapEntry_140124a60* buckets;    
};

void FUN_140129c00(uint32_t* key, uint64_t* value);
void FUN_141b14580(void* allocator, void* memory);

void FUN_140124a60(HashMap_140124a60* map)
{
    MapEntry_140124a60* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    FUN_140129c00(&key, &entry->value);
                    entry->unk10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_140124a60

// @f4 0x140124b30
namespace f4m_140124b30 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
};

void FUN_140124b30(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long value = refCounted->refCount;
        long comparand;
        long newRef;
        long result;
        do
        {
            comparand = value;
            newRef = comparand - 0x1000;
            result = _InterlockedCompareExchange(&refCounted->refCount, newRef, comparand);
            value = result;
        } while (result != comparand);
        if ((newRef & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140124b30

// @f4 0x140124bc0
namespace f4m_140124bc0 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
    uint64_t unknown010;
};

void FUN_140124bc0(Object* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->refCount;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->refCount, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140124bc0

// @f4 0x140124c70
namespace f4m_140124c70 {
void FUN_140124c70()
{
}
}   // namespace f4m_140124c70

// @f4 0x140124c80
namespace f4m_140124c80 {
// Does nothing (an empty override or callback).
void FUN_140124c80()
{
}
}   // namespace f4m_140124c80

// @f4 0x140124c90
namespace f4m_140124c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140124a60(void*);

void FUN_140124c90(Object* apArg1)
{
    FUN_140124a60(&apArg1->m8);
}
}   // namespace f4m_140124c90

// @f4 0x140124ca0
namespace f4m_140124ca0 {
extern uint64_t DAT_1458cf080;

void FUN_140124ca0()
{
    DAT_1458cf080 = 0;
}
}   // namespace f4m_140124ca0

// @f4 0x140124cb0
namespace f4m_140124cb0 {
extern void* DAT_1458cf080;

void FUN_140124cb0()
{
    DAT_1458cf080 = 0;
}
}   // namespace f4m_140124cb0

// @f4 0x140124cc0
namespace f4m_140124cc0 {
// Does nothing (an empty override or callback).
void FUN_140124cc0()
{
}
}   // namespace f4m_140124cc0

// @f4 0x140124cd0
namespace f4m_140124cd0 {
class FUN_140124cd0_Object
{
public:
    virtual void DeleteThis(uint32_t flags) throw();
    volatile long refCount; // 0x08
};

// Reasoned: a NiPointer's destructor.
struct FUN_140124cd0_Ptr
{
    void FUN_140124cd0();
    FUN_140124cd0_Object* object;
};

void FUN_140124cd0_Ptr::FUN_140124cd0()
{
    FUN_140124cd0_Object* p = object;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}
}   // namespace f4m_140124cd0

// @f4 0x140124cf0
namespace f4m_140124cf0 {
struct RefCounted_140124cf0 {
    void** vtable;
    uint8_t unk08[0x28];
    long refCount;
};

extern "C" void FUN_140124cf0_Destructor(RefCounted_140124cf0* self);

extern "C" void FUN_140124cf0(RefCounted_140124cf0* rcx)
{
    RefCounted_140124cf0* self = rcx;
    RefCounted_140124cf0* obj = *reinterpret_cast<RefCounted_140124cf0**>(self);

    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = (void**)obj->vtable;
            void (*dtor)(RefCounted_140124cf0*, int) = (void (*)(RefCounted_140124cf0*, int))vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace f4m_140124cf0

// @f4 0x140124d10
namespace f4m_140124d10 {
void NiFree(void* block); // src: the import's mangled name

extern void* DAT_142c564a8[]; // ??_7?$NiTArray@PEAVBGSAddonNode@@V?$NiTMallocInterface@PEAVBGSAddonNode@@@@@@6B@

// src: RTTI (NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>)
struct NiTArray_140124d10
{
    void FUN_140124d10(); // destructor

    void** vtable; // 0x00
    void*  base;   // 0x08
};

void NiTArray_140124d10::FUN_140124d10()
{
    vtable = DAT_142c564a8;
    NiFree(base);
}
}   // namespace f4m_140124d10

// @f4 0x140124d30
namespace f4m_140124d30 {
// The vtable of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>.
// src: RTTI
extern "C" char DAT_142c56488[];

// Frees a block through the engine allocator.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void FUN_141b3d920(void* pBlock);

// The array's two leading fields: the vtable and the element block.
struct CellArray
{
    void* m_pVtable;   // +0x00
    void* m_pData;     // +0x08
};

// Destroys the array: restores the vtable and frees the block.  src: reasoned name
void FUN_140124d30(CellArray* self)
{
    self->m_pVtable = DAT_142c56488;
    FUN_141b3d920(self->m_pData);
}
}   // namespace f4m_140124d30

// @f4 0x140124d50
namespace f4m_140124d50 {
extern "C" void FUN_14012ba60(void* self);
// src: PC_PDB_2019 0x140124d50
void FUN_140124d50(void* self) { FUN_14012ba60(self); }
}   // namespace f4m_140124d50

// @f4 0x140124d60
namespace f4m_140124d60 {
// Does nothing (an empty override or callback).
void FUN_140124d60()
{
}
}   // namespace f4m_140124d60

// @f4 0x140124d70
namespace f4m_140124d70 {
extern "C" void FUN_14012ba60(void* self);
// src: PC_PDB_2019 0x140124d70
void FUN_140124d70(void* self) { FUN_14012ba60(self); }
}   // namespace f4m_140124d70

// @f4 0x140124d80
namespace f4m_140124d80 {
// src: RTTI (the class key names NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>)
class BGSAddonNode;

// src: modding community (Gamebryo's default allocation functor)
template <class T>
class NiTMallocInterface {
};

// src: RTTI (the class vftable; m_pBase is the first member after the vfptr)
template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray();
    T* m_pBase;
};

// Releases memory through the engine's global allocator.  src: modding community
void FUN_141b3d920(void* memory);

// Returns the array's heap block to the allocator.
template <class T, class Alloc>
NiTArray<T, Alloc>::~NiTArray()
{
    FUN_141b3d920(m_pBase);
}

template class NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*> >;
}   // namespace f4m_140124d80

// @f4 0x140124da0
namespace f4m_140124da0 {
void NiFree(void* block); // src: the import's mangled name

extern void* DAT_142c56488[]; // ??_7?$NiTArray@PEAVTESObjectCELL@@V?$NiTMallocInterface@PEAVTESObjectCELL@@@@@@6B@

// src: RTTI (NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>)
struct NiTArray_140124da0
{
    void FUN_140124da0(); // destructor

    void** vtable; // 0x00
    void*  base;   // 0x08
};

void NiTArray_140124da0::FUN_140124da0()
{
    vtable = DAT_142c56488;
    NiFree(base);
}
}   // namespace f4m_140124da0

// @f4 0x140124dc0
namespace f4m_140124dc0 {
struct MemoryManager;
struct OwnedObject;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b50370(OwnedObject* object);

// Owning pointer to a heap object (destroys and frees it when the holder goes away).
struct OwnedObjectHolder
{
    OwnedObject* object;

    void FUN_140124dc0();
};

// Destroys the held object and returns its memory to the game heap.
void OwnedObjectHolder::FUN_140124dc0()
{
    OwnedObject* held = object;
    if (held)
    {
        FUN_141b50370(held);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_140124dc0

// @f4 0x140124e60
namespace f4m_140124e60 {
struct HeapArray_140124e60
{
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase base;                 
};

struct StoryNode_140124e60
{
    void* vtable;                      
    uint8_t unk08[0x38];               
    void* unk40;                       
    HeapArray_140124e60 data;          
};

extern void* DAT_142c569c8[];
extern void* DAT_142c56748[];

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_1407f1db0(StoryNode_140124e60* node);
void FUN_14072aa20(void* item);
void FUN_140152030(StoryNode_140124e60* node);

static inline void ClearArray_140124e60(HeapArray_140124e60* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void FUN_140124e60(StoryNode_140124e60* node)
{
    node->vtable = DAT_142c569c8;
    ClearArray_140124e60(&node->data);
    ClearArray_140124e60(&node->data);
    FUN_141b10fc0(&node->data.base);
    FUN_141b11250(&node->data.allocator);
    node->vtable = DAT_142c56748;
    FUN_1407f1db0(node);
    FUN_14072aa20(&node->unk40);
    FUN_140152030(node);
}
}   // namespace f4m_140124e60

// @f4 0x140124ef0
namespace f4m_140124ef0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c56748[];
void FUN_1407f1db0(Object* apThis);
void FUN_14072aa20(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_140124ef0(Object* apThis)
{
	apThis->pVtable = DAT_142c56748;
	FUN_1407f1db0(apThis);
	FUN_14072aa20(&apThis->k40);
	FUN_140152030(apThis);
}
}   // namespace f4m_140124ef0

// @f4 0x140124f80
namespace f4m_140124f80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Record_140080790
{
    volatile long refCount;     // 0x00
    char data[0x3c];

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }
};

void ClearEmbeddedList(Record_140080790* record);

class Owner_140124f80
{
public:
    void FUN_140124f80();

    char pad00[0x50];
    Record_140080790* record;   // 0x50
};

void Owner_140124f80::FUN_140124f80()
{
    Record_140080790* r = record;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
    {
        ClearEmbeddedList(r);
        delete r;
    }
}
}   // namespace f4m_140124f80
