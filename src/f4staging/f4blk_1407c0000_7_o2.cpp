// src/f4staging/f4blk_1407c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407c7070
namespace f4m_1407c7070 {
extern "C" float DAT_1437498b8;
extern "C" float DAT_1437498d0;
extern "C" float DAT_1437498e8;
extern "C" float DAT_143749900;
extern "C" float DAT_143749918;
extern "C" float DAT_1437498a0;
extern "C" uint32_t DAT_143749978;
extern "C" uint32_t DAT_143749990;
extern "C" uint32_t DAT_1436d9b50;

extern "C" float DAT_145a54550;
extern "C" float DAT_145a54554;
extern "C" float DAT_145a54558;
extern "C" float DAT_145a5455c;
extern "C" float DAT_145a54560;
extern "C" float DAT_145a54564;
extern "C" uint32_t DAT_145a54568;
extern "C" uint32_t DAT_145a5456c;
extern "C" uint32_t DAT_145a54570;

// Fills the derived float table from the source values, squaring five of
// them and copying the remaining settings.  src: reasoned name
void InitGlobals()
{
    float a = DAT_1437498b8;
    float b = DAT_1437498d0;
    float c = DAT_1437498e8;

    DAT_145a54568 = DAT_143749978;
    DAT_145a5456c = DAT_143749990;

    DAT_145a54550 = a * a;
    DAT_145a54554 = b * b;
    DAT_145a54570 = DAT_1436d9b50;
    DAT_145a54558 = c * c;

    float d = DAT_143749900;
    DAT_145a5455c = d * d;

    float e = DAT_143749918;
    DAT_145a54560 = e * e;

    DAT_145a54564 = DAT_1437498a0;
}
}   // namespace f4m_1407c7070

// @f4 0x1407c7110
namespace f4m_1407c7110 {
struct Cell_1407c7110 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
};

struct Grid_1407c7110 {
    void* unk00;     
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    void* result;    
    uint64_t unk38;  
    uint64_t unk40;  
    uint16_t low;    
    uint16_t high;   
};

Cell_1407c7110* FUN_1407c2db0(void* arg);
void* FUN_1407c4e50(Cell_1407c7110* cell, void* owner, Grid_1407c7110* grid, uint32_t a, uint16_t b, uint32_t c);

void FUN_1407c7110(Grid_1407c7110* self, uint32_t size)
{
    uint16_t low = self->low;
    uint16_t high = self->high;
    uint32_t half = size >> 1;
    uint16_t lowEnd = low + (uint16_t)half;
    uint16_t highEnd = high + (uint16_t)half;

    Cell_1407c7110* cell = FUN_1407c2db0(self->unk00);
    if (!cell)
        return;

    self->result = FUN_1407c4e50(cell, self->unk00, self, self->low, self->high, half);

    cell = cell + 1;
    if (cell)
        FUN_1407c4e50(cell, self->unk00, self, self->low, highEnd, half);

    cell = cell + 1;
    if (cell)
        FUN_1407c4e50(cell, self->unk00, self, lowEnd, self->high, half);

    if (cell + 1)
        FUN_1407c4e50(cell + 1, self->unk00, self, lowEnd, highEnd, half);
}
}   // namespace f4m_1407c7110

// @f4 0x1407c72f0
namespace f4m_1407c72f0 {
// BGSTerrainNode::ShouldSplitObjects  // src: PDB 1.10.155

struct TESWorldSpace {
    char pad0[0x220];
    float fDistantLODMult;  // +0x220  // src: PDB 1.10.155
};

struct BGSTerrainManager {
    bool bMapMode;                 // +0x00
    char pad0[7];
    TESWorldSpace* pWorld;         // +0x08
    char pad1[0x10];
    unsigned int iMinLevel;        // +0x20
    char pad2[0x84];
    bool bLockedLOD;               // +0xa8
    char pad3[3];
    unsigned int uiLockedTerrainLOD;  // +0xac
};

struct BGSTerrainNode {
    BGSTerrainManager* pManager;   // +0x00
    char pad0[0x38];
    unsigned int uiNodeState;      // +0x40  // src: PDB 1.10.155

    bool QIntersectsLoadedRange() const { return ((uiNodeState >> 14) & 1) != 0; }  // src: reasoned
    BGSTerrainManager* QManager() { return pManager; }  // src: PDB 1.10.155

    char ShouldSplitObjects(const NiPoint3& viewPosition);
};

struct PlayerRegionState {
    char pad0[0x18];
    struct Data {
        char pad0[0x40];
        float OcclusionAccuracy;   // +0x58
        float LODMult;             // +0x5c  // src: PDB 1.10.155
    } MyData;
};

struct TerrainSettings {  // BGSTerrainNode::TerrainSettings  // src: PDB 1.10.155
    float fBlockLevel0DistanceSq;
    float fBlockLevel1DistanceSq;
    float fBlockLevel2DistanceSq;
    float fBlockMaximumDistanceSq;
    float fTreeLoadDistanceSq;
    float fSplitDistanceMult;
    unsigned int uLockedTerrainLOD;
    unsigned int uLockedObjectMapLOD;
    unsigned int uGridsToLoad;
};

struct TES {
    char pad0[0xd8];
    TESWorldSpace* pWorldSpace;  // +0xd8, returned by TES::GetWorldSpace
};

extern "C" TES* DAT_145aa4288;
extern "C" PlayerRegionState* DAT_1458d3300;  // PlayerRegionState::QInstancePtr::pinstanceS  // src: PDB 1.10.155
extern "C" TerrainSettings DAT_145a54550;     // BGSTerrainNode::Settings  // src: PDB 1.10.155

extern "C" TESWorldSpace* FUN_1400f7a80(const TES* tes);  // TES::GetWorldSpace  // src: PDB 1.10.155
extern "C" float FUN_1407c8090(const BGSTerrainNode* node, const NiPoint3& viewPosition);  // BGSTerrainNode::GetRangeSq  // src: PDB 1.10.155

char BGSTerrainNode::ShouldSplitObjects(const NiPoint3& viewPosition)
{
    unsigned int level = (uiNodeState >> 21) & 0x3FC;

    float distantLODMult;
    if (FUN_1400f7a80(DAT_145aa4288) != nullptr)
        distantLODMult = FUN_1400f7a80(DAT_145aa4288)->fDistantLODMult;
    else
        distantLODMult = pManager->pWorld->fDistantLODMult;
    distantLODMult *= DAT_1458d3300->MyData.LODMult;

    if (level == pManager->iMinLevel)
        return false;
    if (pManager->bLockedLOD)
        return level != pManager->uiLockedTerrainLOD;
    if (QIntersectsLoadedRange())
        return true;

    float rangeSq = FUN_1407c8090(this, viewPosition);

    float distanceSq;
    switch (level) {
    case 8:
        distanceSq = DAT_145a54550.fBlockLevel0DistanceSq;
        break;
    case 0x10:
        distanceSq = DAT_145a54550.fBlockLevel1DistanceSq;
        break;
    case 0x20:
        distanceSq = DAT_145a54550.fBlockLevel2DistanceSq;
        break;
    default:
        return false;
    }
    return (distanceSq * distantLODMult > rangeSq) ? 1 : 0;
}
}   // namespace f4m_1407c72f0

// @f4 0x1407c73f0
namespace f4m_1407c73f0 {
extern float DAT_145a5455c;
float FUN_1407c8090(void* a);

bool FUN_1407c73f0(void* a)
{
    return DAT_145a5455c > FUN_1407c8090(a);
}
}   // namespace f4m_1407c73f0

// @f4 0x1407c7420
namespace f4m_1407c7420 {
extern float DAT_145a54560;  // threshold

struct ThresholdSubject
{
	float FUN_1407c8090();  // current value

	bool FUN_1407c7420();
};

// src: reasoned - true while the subject's value is below the threshold.
bool ThresholdSubject::FUN_1407c7420()
{
	return FUN_1407c8090() < DAT_145a54560;
}
}   // namespace f4m_1407c7420

// @f4 0x1407c7450
namespace f4m_1407c7450 {
class BGSTerrainNode;
class TESWorldSpace;

// Switches that turn terrain visibility checks on or off (unnamed data).
extern bool DAT_1437497f2;
extern bool DAT_145a54483;

// Reasoned: an unnamed global whose pointer at +0x58 turns the checks off while set.
struct UnkVisibilityOwner {
    uint8_t unk00[0x58];
    void* pOverride;
};
extern UnkVisibilityOwner* DAT_145aa4288;

// src: PC_PDB_2019 (class and member names)
class BGSTerrainVisibilityData {
public:
    bool QVisible(BGSTerrainNode* apNode) const;
};

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace {
public:
    class TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

// src: PC_PDB_2019 (class and member names)
class TESObjectCELL {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : pWorldSpace; }
    BGSTerrainVisibilityData* GetVisibilityData();
    void GetDataXandY(int& arX, int& arY) const;

    uint8_t unk00[0x40];
    unsigned short sCellFlags;
    uint8_t unk42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace* pWorld;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abStrict);

    BGSTerrainManager* pManager;
};

// src: PC_PDB_2019 0x1407c7450
bool BGSTerrainNode::CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abStrict)
{
    if (!DAT_1437497f2) {
        return true;
    }
    if (DAT_145aa4288->pOverride || DAT_145a54483) {
        return true;
    }

    TESWorldSpace* pManagerWorld = pManager->pWorld;
    const bool bSameWorld = pManagerWorld == apCurrentCell->GetWorldSpace();
    if (abStrict) {
        BGSTerrainVisibilityData* pData = apCurrentCell->GetVisibilityData();
        if (pData && bSameWorld) {
            return pData->QVisible(this);
        }
        return true;
    }

    {
        int iY;
        int iX;
        apCurrentCell->GetDataXandY(iX, iY);
        TESWorldSpace* pWorld = apCurrentCell->GetWorldSpace();
        if (bSameWorld) {
            const int iCellX = static_cast<short>(iX);
            const int iCellY = static_cast<short>(iY);
            for (short i = -1; i <= 1; ++i) {
                for (short j = -1; j <= 1; ++j) {
                    const unsigned int uiKey = ((iCellX + i) << 16) | static_cast<unsigned short>(iCellY + j);
                    TESObjectCELL* pCell = pWorld->GetCellFromKey(uiKey);
                    if (!pCell) {
                        return true;
                    }
                    BGSTerrainVisibilityData* pData = pCell->GetVisibilityData();
                    if (!pData) {
                        return true;
                    }
                    if (pData->QVisible(this)) {
                        return true;
                    }
                }
            }
            return false;
        }
        return true;
    }
}
}   // namespace f4m_1407c7450

// @f4 0x1407c75e0
namespace f4m_1407c75e0 {
class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2 operator-(const NiPoint2& other) const
    {
        NiPoint2 difference = *this;
        difference.x -= other.x;
        difference.y -= other.y;
        return difference;
    }
};

class BGSTerrainNode
{
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2& start, const NiPoint2& end, const NiPoint2* const corners);
};

// src: PC_PDB_2019 0x1407c75e0
bool BGSTerrainNode::CheckBoxOnPositiveSideOfLine(const NiPoint2& start, const NiPoint2& end,
                                                 const NiPoint2* const corners)
{
    {
        const NiPoint2 edge = end - start;
        const NiPoint2 offset = corners[0] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    {
        const NiPoint2 edge = end - start;
        const NiPoint2 offset = corners[1] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    {
        const NiPoint2 edge = end - start;
        const NiPoint2 offset = corners[2] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    const NiPoint2 edge = end - start;
    const NiPoint2 offset = corners[3] - start;
    if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
        return false;
    }
    return true;
}
}   // namespace f4m_1407c75e0

// @f4 0x1407c78d0
namespace f4m_1407c78d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407c78d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c78d0

// @f4 0x1407c79c0
namespace f4m_1407c79c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407c79c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407c79c0

// @f4 0x1407c79e0
namespace f4m_1407c79e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407c79e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407c79e0

// @f4 0x1407c7a80
namespace f4m_1407c7a80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c510(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_1407c7a80(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c510(owner->context, node, index);
    }
}
}   // namespace f4m_1407c7a80

// @f4 0x1407c7ef0
namespace f4m_1407c7ef0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        uint32_t currentCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class TESWorldSpace;
class BGSTerrainNode;

class BGSTerrainManager {
public:
    struct CullState {
        bool unk0;
        bool unk1;
        bool unk2;
        bool unk3;
        bool unk4;
    };

    struct QuickCullData {
        float unk00[8];
    };

    void AddFadeNode(BGSTerrainNode* apNode);

    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    int16_t sMinCellX;
    int16_t sMinCellY;
    uint32_t iMaxLevel;
    uint32_t iMinLevel;
    uint32_t iRootLevel;
    uint32_t iSegmentedBlockLevel;
    uint32_t iTreeLevel;
    CullState SavedCullState;
    CullState ActiveCullState;
    bool bCullActive;
    bool bNeedsImmediateUpdate;
    bool bInitialUpdateDone;
    bool bHasLOD;
    QuickCullData CullData;
    bool bStaticDataLoaded;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> UpdateNodes;
    uint32_t uiNextUpdateNode;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    uint32_t uiLockedTerrainLOD;
    uint32_t uiLockedObjectLOD;
    uint32_t uiTotalChildNodes;
    uint8_t* pChildNodeBufferStart;
    uint8_t* pChildNodeBufferCurr;
    uint8_t* pChildNodeBufferEnd;
    uint32_t uiNodeCount;
    uint32_t LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> FadeNodeA;
};

// src: PC_PDB_2019 0x1407c7ef0
void BGSTerrainManager::AddFadeNode(BGSTerrainNode* apNode)
{
    FadeNodeA.Add(apNode);
}
}   // namespace f4m_1407c7ef0

// @f4 0x1407c7f50
namespace f4m_1407c7f50 {
struct ListedObject;

// BSTArray<ListedObject*>: the shared heap block followed by the element count.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ListedObject** items() const { return static_cast<ListedObject**>(data); }

    // Grows the array by one slot and stores the pointer in it.
    void PushBack(ListedObject* const& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(ListedObject*));
        if (index != (uint32_t)-1)
            new (&items()[index]) ListedObject*(item);
    }
};

// Owner of an object list at 0x68.
struct ObjectListOwner
{
    uint8_t unk00[0x68];
    ObjectPointerArray objects;  // 0x68

    void FUN_1407c7f50(ListedObject* object);
};

// Appends an object to the list.
void ObjectListOwner::FUN_1407c7f50(ListedObject* object)
{
    objects.PushBack(object);
}
}   // namespace f4m_1407c7f50
