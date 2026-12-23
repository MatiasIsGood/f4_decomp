// src/f4staging/f4blk_141110000_4_f5_mbsuntypedpointerhandle-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "NiPointer.h"
#include "Actor.h"

// @f4 0x141114140
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141114140 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance;

class BSNavmesh {
public:
    int FindExitEdge(unsigned short triangle, const NiPoint3& start, const NiPoint3& end, NiPoint3& exit);
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;

    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& tri, int index)
        : BSFastNavmeshTriHandle(tri), edge(index) {}
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;

    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle& tri, const NiPoint3& pos)
        : handle(tri), point(pos) {}
};

template<class T> class CombatFlagsT {
public:
    T value;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    enum Phase { CheckRange, CheckAttack };
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

// BSPathingLocation.h supplies the fields. Its two constructors and destructor are external.
// Q14: Each branch owns one temporary until the copy into the working location completes.
extern "C" BSPathingLocation* FUN_142488e90(BSPathingLocation*, const BSFastNavmeshTriLocation&);
extern "C" BSPathingLocation* FUN_142488de0(BSPathingLocation*, const BSPathingLocation&);
extern "C" void FUN_1424891c0(BSPathingLocation*);

class PathingTemporary : public BSPathingLocation {
public:
    PathingTemporary() {}
    ~PathingTemporary() { FUN_1424891c0(this); }

    const BSPathingLocation& Init(const BSFastNavmeshTriLocation& point)
    {
        return *FUN_142488e90(this, point);
    }
};

class ScopedPathingLocation : public BSPathingLocation {
public:
    explicit ScopedPathingLocation(const BSPathingLocation& other) { FUN_142488de0(this, other); }
    ~ScopedPathingLocation() { FUN_1424891c0(this); }
};

class BSUtilities {
public:
    static void RotateVector(const NiPoint3& offset, float angle, NiPoint3& out, unsigned axis);
};

class CombatUtilities {
public:
    static bool CanTraverseEdge(const BSFastNavmeshEdgeHandle& edge, unsigned char flags);
    static bool FindValidNavmeshLocation(BSPathingLocation& from, float radius, unsigned char flags,
                                         BSPathingLocation& out);
    static bool CalculateExactLOS(Actor* actor, TESObjectREFR* target, const NiPoint3& origin,
                                  const NiPoint3& end, int filter);
};

class CombatPositionMap {
public:
    bool CheckLOF(Actor* actor, const NiPoint3& point) const;
};

class CombatThreatMap {
public:
    bool CheckLocationForThreats(ActorHandle actor, const NiPoint3& point, float radius, float time) const;

    bool CheckArrival(const ActorHandle& handle, const NiPoint3& point, float radius, float time) const
    {
        // Q14: The engine's nontrivial handle copy is passed indirectly on x64.
        // BSPointerHandle.h has only the layout, so pass a reference to the caller's private copy.
        typedef bool (CombatThreatMap::*Check)(const ActorHandle&, const NiPoint3&, float, float) const;
        Check check = reinterpret_cast<Check>(&CombatThreatMap::CheckLocationForThreats);
        return (this->*check)(handle, point, radius, time);
    }
};

extern "C" CombatPositionMap* DAT_145a5cd58;
extern "C" CombatThreatMap* DAT_1458d3478;

class CombatPathingRequest {
public:
    unsigned char requestState[0x10];
    BSPathingLocation start;
    unsigned char constraints[0x80];
    float radius;
    unsigned char actorData[0x18];
    unsigned char traversalFlags;
    unsigned char pathData[0x63];
    ActorHandle actor;

    float GetSpeed() const;
};

template<class Node, class Edge>
class AStarNode {
public:
    float cost;
    float heuristic;
    Node node;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
};

class CombatNavmeshSearch {
public:
    unsigned char searchState[0x118];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* fallback;
    unsigned char policyState[0x50];
    CombatPathingRequest* request;
};

struct AttackLocationChecks {
    unsigned short flags;
    bool checked;
    AttackLocationChecks() : flags(0), checked(false) {}
};

class CombatAimController {
    struct Methods {
        void (*beforeCheck[7])();
        bool (*CheckLocation)(const CombatAimController*, AttackLocationChecks&, const NiPoint3&);
        void (*beforeGetTarget[4])();
        const NiPoint3& (*GetTarget)(const CombatAimController*);
    };

    Methods* methods;
    unsigned char targetState[0x10];

public:
    NiPoint3 position;
    bool CheckLocation(AttackLocationChecks& checks, const NiPoint3& point) const
    {
        return methods->CheckLocation(this, checks, point);
    }

    const NiPoint3& GetTarget() const { return methods->GetTarget(this); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned& hash, unsigned key, unsigned seed);
}

template<class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template<class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned Hash(Key key) const
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template<class Entry>
struct BSTScatterTableHeapAllocator;

template<class Key, class Value, template<class, class> class Storage, class Hash, class Allocator, unsigned MinimumSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Hash HashPolicy;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;

public:
    struct NoOpPreviousValueFunctor {};

    template<class Previous>
    bool SetAt(Entry* table, unsigned hash, const Key& key, const Value& value, Previous& onPrevious);

    bool QContainsKey(const Entry* table, unsigned hash, const Key& key) const
    {
        if (table) {
            const Entry* entry = &table[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    unsigned allocatorState;
    Entry* entries;

    void Rehash();

public:
    bool QContainsKey(const Key& key) const
    {
        return Kernel::QContainsKey(entries, this->Hash(key), key);
    }

    // Q14: Inline the retry loop around the kernel insertion.
    __forceinline void SetAt(const Key& key, const Value& value, unsigned hash)
    {
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(entries, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<unsigned, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> CombatEntry;
typedef BSTScatterTableTraits<unsigned, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<CombatEntry>, 8> CombatTraits;

template<>
class BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable> {
    unsigned char mapState[8];
    BSTScatterTableBase<CombatTraits> table;

public:
    bool QContainsKey(const unsigned& key) const { return table.QContainsKey(key); }

    // Q14: Compute the hash once before any retries.
    __forceinline void SetAt(const unsigned& key, const CombatNavmeshSearchNode& value, unsigned hash)
    {
        table.SetAt(key, value, hash);
    }
    unsigned Hash(unsigned key) const { return table.Hash(key); }
};

static_assert(sizeof(BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable>) == 48, "Node map layout");
static_assert(sizeof(CombatEntry) == 56, "combat scatter entry layout");

class CombatPathingGoalPolicy {
protected:
    CombatNavmeshSearch* search;
    unsigned char goalState[0x10];
public:
    enum RESULT { ContinueSearch, Goal, Candidate = 3 };
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
protected:
    NiPoint3 target;
};

struct CombatRange {
    float minimum;
    float maximum;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicyLocation {
    NiPointer<CombatAimController> spAimController;
    CombatRange OptimalRange;
    CombatRange MaximumRange;
    NiPointer<Actor> spAttacker;
    NiPointer<Actor> spTarget;
    NiPoint3 LOSLocationOffset;
    NiPoint3 GoalLocation;
    BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable> NodeMap;

    static float Square(float value) { return value * value; }

    // Q14: Inline the range test in the first search phase.
    __forceinline bool InRange(const NiPoint3& point) const
    {
        const NiPoint3 delta = point - target;
        const float distance = delta.Dot(delta);
        return distance >= Square(MaximumRange.minimum) && distance <= Square(MaximumRange.maximum);
    }

    // Q14: Build the firing position before the target lookup.
    bool CheckLOS(Actor* source, TESObjectREFR* targetRef, const NiPoint3& origin) const
    {
        return CombatUtilities::CalculateExactLOS(source, targetRef, origin, spAimController->GetTarget(), -1);
    }

protected:
    unsigned CalculateKey(const NiPoint3& point);

public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);
};

static_assert(sizeof(CombatNavmeshSearchNode) == 40, "Search node layout");
static_assert(sizeof(CombatPathingGoalPolicyFindAttackLocation) == 152, "Attack location policy layout");

// src: PC_PDB_2019 0x141114140
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindAttackLocation::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    RESULT result = ContinueSearch;
    const BSFastNavmeshTriLocation& tri = arNode;

    switch (arNode.ucGoalIndex) {
    case CombatNavmeshSearchNode::CheckRange:
        if (search->fallback->parent) {
            const NiPoint3 delta = tri.point - search->request->start.Location;
            const float distance = delta.Dot(delta);
            if (distance > Square(fCombatFindAttackLocationMinimumDistance.Float()))
                result = InRange(tri.point) ? Candidate : ContinueSearch;
        }
        break;

    case CombatNavmeshSearchNode::CheckAttack: {
        NiPoint3 exitLocation;
        bool useExit = false;
        if (tri.point.z - target.z > fCombatFindAttackLocationLedgeHeight.Float()) {
            const int edge = tri.handle.mesh->FindExitEdge(tri.handle.triangle, tri.point, target, exitLocation);
            if (edge >= 0) {
                const unsigned char flags = search->request->traversalFlags;
                if (!CombatUtilities::CanTraverseEdge(BSFastNavmeshEdgeHandle(tri.handle, edge), flags))
                    useExit = true;
            }
        }

        ScopedPathingLocation pathLocation(useExit
            ? PathingTemporary().Init(BSFastNavmeshTriLocation(tri.handle, exitLocation))
            : PathingTemporary().Init(tri));
        CombatPathingRequest* request = search->request;
        if (CombatUtilities::FindValidNavmeshLocation(pathLocation, request->radius, request->traversalFlags, pathLocation)) {
            const unsigned key = CalculateKey(pathLocation.Location);
            // Q14: Keep the key passed by reference to the table separate from the hash input.
            const unsigned uikey = key;
            if (!NodeMap.QContainsKey(key) && DAT_145a5cd58->CheckLOF(spAttacker, pathLocation.Location)) {
                request = search->request;
                // Q14: Capture the cost and actor data before the speed query.
                const float cost = arNode.fDistance;
                CombatThreatMap* threats = DAT_1458d3478;
                const float radius = request->radius;
                const ActorHandle handle = request->actor;
                if (!threats->CheckArrival(handle, pathLocation.Location, radius, cost / request->GetSpeed())) {
                    AttackLocationChecks checks;
                    if (spAimController->CheckLocation(checks, pathLocation.Location)) {
                        NiPoint3 losOffset = NiPoint3::ZERO;
                        BSUtilities::RotateVector(LOSLocationOffset,
                            -(spAimController->position - pathLocation.Location).GetUnclampedZAngleFromVector(), losOffset, 2);
                        if (CheckLOS(spAttacker, spTarget, pathLocation.Location + losOffset)) {
                            GoalLocation = pathLocation.Location;
                            result = Goal;
                        }
                    }

                    // Avoid testing this location again even when its line of sight was blocked.
                    NodeMap.SetAt(uikey, arNode, NodeMap.Hash(key));
                }
            }
        }
        break;
    }
    }

    return result;
}
}   // namespace f4m_141114140
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
