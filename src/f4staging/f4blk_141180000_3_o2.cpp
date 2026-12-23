// src/f4staging/f4blk_141180000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1411831a0
namespace f4m_1411831a0 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_141171ee0(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_141171ee0(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_141171ee0(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411831a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411831a0

// @f4 0x141183900
namespace f4m_141183900 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141183900(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141183900

// @f4 0x141183a90
namespace f4m_141183a90 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141183a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1411725c0(HashMap_141183a90* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141181e00(HashMap_141183a90* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141183a90(HashMap_141183a90* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1411725c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141181e00(map);
    }
}
}   // namespace f4m_141183a90

// @f4 0x141183bc0
namespace f4m_141183bc0 {
struct CombatPath;
struct PathQuery;
struct PathResult;

bool FUN_14108e9c0(CombatPath* path, const PathQuery* query, PathResult* result,
                  uint32_t options, bool allowPartial);

bool FUN_141183bc0(CombatPath* path, const PathQuery* query, PathResult* result, uint32_t options)
{
    return FUN_14108e9c0(path, query, result, options, false);
}
}   // namespace f4m_141183bc0

// @f4 0x141183c00
namespace f4m_141183c00 {
uint64_t FUN_1411ec750(uint64_t, uint64_t);

uint64_t FUN_141183c00(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    FUN_1411ec750(arg1, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x168);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    *reinterpret_cast<uint8_t*>(value6 + 0xad) = 1;
    return value6;
}
}   // namespace f4m_141183c00

// @f4 0x141183c40
namespace f4m_141183c40 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141183c40(char* rcx)
{
    return FUN_1411dd480(rcx + 264, rcx);
}
}   // namespace f4m_141183c40

// @f4 0x141183c50
namespace f4m_141183c50 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141183c50(char* rcx)
{
    return FUN_1411dd4b0(rcx + 304, rcx);
}
}   // namespace f4m_141183c50

// @f4 0x141183c60
namespace f4m_141183c60 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141183c60(char* rcx)
{
    return FUN_1411dd480(rcx + 208, rcx);
}
}   // namespace f4m_141183c60

// @f4 0x141183c70
namespace f4m_141183c70 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141183c70(char* rcx)
{
    return FUN_1411dd4b0(rcx + 248, rcx);
}
}   // namespace f4m_141183c70

// @f4 0x141183c80
namespace f4m_141183c80 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141183c80(char* rcx)
{
    return FUN_1411dd480(rcx + 176, rcx);
}
}   // namespace f4m_141183c80

// @f4 0x141183c90
namespace f4m_141183c90 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141183c90(char* rcx)
{
    return FUN_1411dd4b0(rcx + 216, rcx);
}
}   // namespace f4m_141183c90

// @f4 0x141183ca0
namespace f4m_141183ca0 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141183ca0(char* rcx)
{
    return FUN_1411dd480(rcx + 120, rcx);
}
}   // namespace f4m_141183ca0

// @f4 0x141183cb0
namespace f4m_141183cb0 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141183cb0(char* rcx)
{
    return FUN_1411dd4b0(rcx + 160, rcx);
}
}   // namespace f4m_141183cb0

// @f4 0x141183cc0
namespace f4m_141183cc0 {
// Does nothing (an empty override or callback).
void FUN_141183cc0()
{
}
}   // namespace f4m_141183cc0

// @f4 0x141183cd0
namespace f4m_141183cd0 {
// Does nothing (an empty override or callback).
void FUN_141183cd0()
{
}
}   // namespace f4m_141183cd0

// @f4 0x141183ce0
namespace f4m_141183ce0 {
// Does nothing (an empty override or callback).
void FUN_141183ce0()
{
}
}   // namespace f4m_141183ce0

// @f4 0x141183cf0
namespace f4m_141183cf0 {
// Does nothing (an empty override or callback).
void FUN_141183cf0()
{
}
}   // namespace f4m_141183cf0

// @f4 0x141183d00
namespace f4m_141183d00 {
// Does nothing (an empty override or callback).
void FUN_141183d00()
{
}
}   // namespace f4m_141183d00

// @f4 0x141183d10
namespace f4m_141183d10 {
// Does nothing (an empty override or callback).
void FUN_141183d10()
{
}
}   // namespace f4m_141183d10

// @f4 0x141183d20
namespace f4m_141183d20 {
// Does nothing (an empty override or callback).
void FUN_141183d20()
{
}
}   // namespace f4m_141183d20

// @f4 0x141183d30
namespace f4m_141183d30 {
// Does nothing (an empty override or callback).
void FUN_141183d30()
{
}
}   // namespace f4m_141183d30

// @f4 0x141183d40
namespace f4m_141183d40 {
// Does nothing (an empty override or callback).
void FUN_141183d40()
{
}
}   // namespace f4m_141183d40

// @f4 0x141183d50
namespace f4m_141183d50 {
// Does nothing (an empty override or callback).
void FUN_141183d50()
{
}
}   // namespace f4m_141183d50

// @f4 0x141183d60
namespace f4m_141183d60 {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3_141183d60 {
    float x, y, z;
    NiPoint3_141183d60& operator=(const NiPoint3_141183d60& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol_141183d60 {
    uint64_t f00;
    NiPoint3_141183d60 pos;
    bool f14;
};
struct SearchPol_141183d60 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool FUN_1411eda30(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol_141183d60* FUN_1411722f0(CombatNavmeshSearch* search);
extern "C" SearchPol_141183d60* FUN_141016240(CombatNavmeshSearch* search);

struct SetupReq_141183d60 {
    uint8_t unk00[0x168];
    GoalPol_141183d60 goal;
    SearchPol_141183d60 searchPol;

    bool SetupSearch_141183d60(CombatNavmeshSearch* search);
};

bool SetupReq_141183d60::SetupSearch_141183d60(CombatNavmeshSearch* search) {
    bool ok = FUN_1411eda30(this, search);
    if (ok) {
        GoalPol_141183d60* dstGoal = FUN_1411722f0(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol_141183d60* dstSearch = FUN_141016240(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace f4m_141183d60

// @f4 0x141183e10
namespace f4m_141183e10 {
struct Vec3_141183e10 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Owner_141183e10 {
    uint8_t unk000[0x168];
    uint8_t unk168[0x40];
    Vec3_141183e10 unk1a8;
};

bool FUN_1411eda30(Owner_141183e10* owner, void* target);
void* FUN_141172360(void* target);
void FUN_1411763a0(void* object, void* data);
Vec3_141183e10* FUN_141016240(void* target);

bool FUN_141183e10(Owner_141183e10* owner, void* target)
{
    bool result = FUN_1411eda30(owner, target);
    if (result)
    {
        void* object = FUN_141172360(target);
        if (object)
            FUN_1411763a0(object, owner->unk168);
        Vec3_141183e10* destination = FUN_141016240(target);
        if (destination)
            *destination = owner->unk1a8;
    }
    return result;
}
}   // namespace f4m_141183e10
