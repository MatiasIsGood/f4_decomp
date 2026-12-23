// src/f4staging/f4blk_141100000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141105090
namespace f4m_141105090 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_141104f30(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141105090(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_141104f30(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141105090

// @f4 0x141105160
namespace f4m_141105160 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_141104f30(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141105160(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_141104f30(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141105160

// @f4 0x141105230
namespace f4m_141105230 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_141104f30(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141105230(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_141104f30(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141105230

// @f4 0x141105300
namespace f4m_141105300 {
struct Object_141105300
{
    void* unk00;   
};

void FUN_1411ee360(Object_141105300* self);
void FUN_1411fac20(void* self, void* arg);
void FUN_1411ece80(void* self, void* arg);

void FUN_141105300(Object_141105300* self, void* arg)
{
    FUN_1411ee360(self);
    FUN_1411fac20((char*)self + 0x168, arg);
    FUN_1411ece80((char*)self + 0x180, arg);
}
}   // namespace f4m_141105300

// @f4 0x141105340
namespace f4m_141105340 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_140879730(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_141105340(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_140879730(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_141105340

// @f4 0x141105400
namespace f4m_141105400 {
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

extern int32_t FUN_1408b1760(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1408b1760(Shapes, fn) == 1;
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
            if (FUN_1408b1760(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x141105400
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141105400

// @f4 0x141105570
namespace f4m_141105570 {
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

extern int32_t FUN_1408b1760(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1408b1760(Shapes, fn) == 1;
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
            if (FUN_1408b1760(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

class CombatPathingSearchPolicyWithdraw {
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

// src: PC_PDB_2019 0x141105570
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141105570

// @f4 0x141105960
namespace f4m_141105960 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141105960(char* rcx)
{
    return FUN_1411dd480(rcx + 264, rcx);
}
}   // namespace f4m_141105960

// @f4 0x141105970
namespace f4m_141105970 {
// Destination state object; only its address is taken here.
struct PathTarget
{
    void* unk00;   // 0x00
};

// Path object whose destination state begins at 0xd0.
struct PathObject
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    PathTarget target;   // 0x0d0
};

// Points the path's destination state at a fresh state.
void FUN_1411dd480(PathTarget* destination, PathObject* owner);

// Resets the destination state of the path.
void FUN_141105970(PathObject* self)
{
    FUN_1411dd480(&self->target, self);
}
}   // namespace f4m_141105970

// @f4 0x141105980
namespace f4m_141105980 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141105980(char* rcx)
{
    return FUN_1411dd480(rcx + 176, rcx);
}
}   // namespace f4m_141105980

// @f4 0x141105990
namespace f4m_141105990 {
// src: reasoned name

void* FUN_1411dd480(void*, void*);

void* FUN_141105990(char* rcx)
{
    return FUN_1411dd480(rcx + 120, rcx);
}
}   // namespace f4m_141105990

// @f4 0x1411059a0
namespace f4m_1411059a0 {
// Does nothing (an empty override or callback).
void FUN_1411059a0()
{
}
}   // namespace f4m_1411059a0

// @f4 0x1411059b0
namespace f4m_1411059b0 {
// Does nothing (an empty override or callback).
void FUN_1411059b0()
{
}
}   // namespace f4m_1411059b0

// @f4 0x1411059c0
namespace f4m_1411059c0 {
// Does nothing (an empty override or callback).
void FUN_1411059c0()
{
}
}   // namespace f4m_1411059c0

// @f4 0x1411059d0
namespace f4m_1411059d0 {
// Does nothing (an empty override or callback).
void FUN_1411059d0()
{
}
}   // namespace f4m_1411059d0

// @f4 0x1411059e0
namespace f4m_1411059e0 {
// Does nothing (an empty override or callback).
void FUN_1411059e0()
{
}
}   // namespace f4m_1411059e0

// @f4 0x1411059f0
namespace f4m_1411059f0 {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3_1411059f0 {
    float x, y, z;
    NiPoint3_1411059f0& operator=(const NiPoint3_1411059f0& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol_1411059f0 {
    uint64_t f00;
    NiPoint3_1411059f0 pos;
    float f14;
};
struct SearchPol_1411059f0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool FUN_1411eda30(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol_1411059f0* FUN_1410fe480(CombatNavmeshSearch* search);
extern "C" SearchPol_1411059f0* FUN_141016240(CombatNavmeshSearch* search);

struct SetupReq_1411059f0 {
    uint8_t unk00[0x168];
    GoalPol_1411059f0 goal;
    SearchPol_1411059f0 searchPol;

    bool SetupSearch_1411059f0(CombatNavmeshSearch* search);
};

bool SetupReq_1411059f0::SetupSearch_1411059f0(CombatNavmeshSearch* search) {
    bool ok = FUN_1411eda30(this, search);
    if (ok) {
        GoalPol_1411059f0* dstGoal = FUN_1410fe480(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol_1411059f0* dstSearch = FUN_141016240(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace f4m_1411059f0

// @f4 0x141105b80
namespace f4m_141105b80 {
// src: reasoned name

void* FUN_141105aa0(void*, void*);

void* FUN_141105b80(char* rcx)
{
    return FUN_141105aa0(rcx + 208, rcx);
}
}   // namespace f4m_141105b80

// @f4 0x141105b90
namespace f4m_141105b90 {
// src: reasoned name

void* FUN_141105aa0(void*, void*);

void* FUN_141105b90(char* rcx)
{
    return FUN_141105aa0(rcx + 152, rcx);
}
}   // namespace f4m_141105b90

// @f4 0x141105ba0
namespace f4m_141105ba0 {
// src: reasoned name

void* FUN_141105aa0(void*, void*);

void* FUN_141105ba0(char* rcx)
{
    return FUN_141105aa0(rcx + 120, rcx);
}
}   // namespace f4m_141105ba0

// @f4 0x141105bb0
namespace f4m_141105bb0 {
// src: reasoned name

void* FUN_141105aa0(void*, void*);

void* FUN_141105bb0(char* rcx)
{
    return FUN_141105aa0(rcx + 64, rcx);
}
}   // namespace f4m_141105bb0

// @f4 0x141105bc0
namespace f4m_141105bc0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_141105bc0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141105bc0

// @f4 0x141105c10
namespace f4m_141105c10 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_141105c10(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141105c10

// @f4 0x141105c60
namespace f4m_141105c60 {
struct LoadContext;

extern __declspec(thread) LoadContext* DAT_146a8c8f0;
void FUN_1410c7be0(LoadContext* context);

void FUN_141105c60()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141105c60

// @f4 0x141105c90
namespace f4m_141105c90 {
void FUN_1410fb200(void *adjusted);

void FUN_141105c90(void *, void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t offset = *reinterpret_cast<const uint32_t *>(bytes + 0x120);
  char *base = static_cast<char *>(*reinterpret_cast<void **>(object));
  FUN_1410fb200(base + offset);
}
}   // namespace f4m_141105c90

// @f4 0x141105ca0
namespace f4m_141105ca0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141105ca0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f9900(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141105ca0 {
    void FUN_141105ca0(BehaviorThread141105ca0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141105ca0::FUN_141105ca0(BehaviorThread141105ca0* thread)
{
    FUN_1410f9900(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141105ca0

// @f4 0x141105cb0
namespace f4m_141105cb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141105cb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c5090(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141105cb0 {
    void FUN_141105cb0(BehaviorThread141105cb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141105cb0::FUN_141105cb0(BehaviorThread141105cb0* thread)
{
    FUN_1410c5090(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141105cb0

// @f4 0x141105cc0
namespace f4m_141105cc0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_CloseMovement_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_141105cc0

// @f4 0x141105cf0
namespace f4m_141105cf0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141105cf0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141105cf0

// @f4 0x141105d20
namespace f4m_141105d20 {
struct CombatPathRetreat {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;

    int GetResult() const
    {
        if (state == 2 && (flags & 1))
            return 2;
        return 0;
    }

    void FUN_1411d9940();
    void FUN_1411dc520(int reason);
    void FUN_141105d20();
};

// Dispatches on the request result: 1 passes code 6 to FUN_1411dc520, 2 calls FUN_1411d9940.
void CombatPathRetreat::FUN_141105d20()
{
    switch (GetResult()) {
    case 1:
        FUN_1411dc520(6);
        break;
    case 2:
        FUN_1411d9940();
        break;
    }
}
}   // namespace f4m_141105d20

// @f4 0x141105d50
namespace f4m_141105d50 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141105d50(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141105d50

// @f4 0x141105d80
namespace f4m_141105d80 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141105d80(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141105d80

// @f4 0x141105db0
namespace f4m_141105db0 {
// FUN_141105db0: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_141105db0(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_141105db0

// @f4 0x141105dc0
namespace f4m_141105dc0 {
// FUN_141105dc0: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_141105dc0(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_141105dc0

// @f4 0x141105dd0
namespace f4m_141105dd0 {
// FUN_141105dd0: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3fb0 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3fb0(TestedObject* object);

struct ObjectFilter
{
    bool FUN_141105dd0(TestedObject* object);
};

bool ObjectFilter::FUN_141105dd0(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3fb0(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_141105dd0

// @f4 0x141105e10
namespace f4m_141105e10 {
class CombatBehaviorCircleDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141105e10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141105e10

// @f4 0x141105e20
namespace f4m_141105e20 {
class CombatBehaviorFallbackToRanged;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141105e20(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141105e20

// @f4 0x141105e30
namespace f4m_141105e30 {
class CombatBehaviorMovementIdle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141105e30(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141105e30

// @f4 0x141105e40
namespace f4m_141105e40 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141105e40(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141105e40

// @f4 0x141105e60
namespace f4m_141105e60 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_141105e60(void **item);
};

bool HolderStub::FUN_141105e60(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141105e60

// @f4 0x141105ea0
namespace f4m_141105ea0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141105ea0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141105ea0

// @f4 0x141105eb0
namespace f4m_141105eb0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141105eb0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141105eb0

// @f4 0x141105f00
namespace f4m_141105f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141105f00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141105f00

// @f4 0x141105f50
namespace f4m_141105f50 {
class CombatFormObject {
public:
    virtual ~CombatFormObject();
    virtual void DeleteThis();
    volatile long m_refCount;
    void IncRefCount(){_InterlockedIncrement(&m_refCount);}
    void DecRefCount(){if(_InterlockedDecrement(&m_refCount)==0)DeleteThis();}
};
class CombatInventoryItem:public CombatFormObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer():ptr(0) {}
    NiPointer& operator=(T* value) {
        T* old=ptr;
        if(old!=value){if(value)value->IncRefCount();ptr=value;if(old)old->DecRefCount();}
        return *this;
    }
};
class CombatEquipment {public:CombatInventoryItem* GetItem(unsigned short slots) const;};
class CombatInventory {
public:
    unsigned char reserved[352];
    CombatEquipment CurrentEquipment;
};
class CombatController {
public:
    unsigned char reserved[80];
    CombatInventory* pCombatInventory;
};
class CombatBehaviorThread;
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
class CombatBehaviorController {
public:
    unsigned char reserved[48];
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char reserved[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
class CombatBehaviorEquipContext:public CombatBehaviorContext<CombatBehaviorEquipContext> {
public:
    unsigned int uiSlot;
    NiPointer<CombatInventoryItem> spItem;
    bool bEquipped;
    CombatBehaviorEquipContext(unsigned int slot);
};
// src: PC_PDB_2019 0x141105f50
CombatBehaviorEquipContext::CombatBehaviorEquipContext(unsigned int slot):uiSlot(slot),bEquipped(false) {
    CombatInventory* inventory=DAT_146a8c8f0->pController->pCombatController->pCombatInventory;
    unsigned short mask=1;
    mask=static_cast<unsigned short>(mask<<uiSlot);
    spItem=inventory->CurrentEquipment.GetItem(mask);
}



}   // namespace f4m_141105f50

// @f4 0x141105ff0
namespace f4m_141105ff0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long refCount;
};

class CombatInventoryItemPtr {
public:
    CombatInventoryItemPtr& operator=(CombatInventoryItem* p) throw()
    {
        CombatInventoryItem* old = object;
        if (old != p) {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    CombatInventoryItem* object;
};

class CombatEquipment {
public:
    CombatInventoryItem* GetItem(uint16_t slotMask) const;
};

class CombatInventory {
public:
    bool CanEquip(uint32_t slot, CombatInventoryItem* item);
    bool IsItemEquipped(CombatInventoryItem* item) const;

    char pad000[0x160];
    CombatEquipment equipment;      // 0x160
};

struct CombatController_141105ff0 {
    char pad000[0x50];
    CombatInventory* inventory;     // 0x50
};

struct CombatObj68_141105ff0 {
    char pad000[0x68];
    CombatController_141105ff0* controller; // 0x68
};

struct CombatActor_141105ff0 {
    char pad000[0x158];
    CombatObj68_141105ff0* obj;     // 0x158
};

struct ThreadData_141105ff0 {
    char pad000[0x8f0];
    CombatActor_141105ff0* actor;   // 0x8f0
};

extern __declspec(thread) CombatActor_141105ff0* DAT_146a8c8f0;

class CombatBehaviorEquipContext {
public:
    bool CheckEquipmentChanged();

    uint32_t uiSlot;                // 0x00
    CombatInventoryItemPtr spItem;  // 0x08
    bool bEquipped;                 // 0x10
};

// src: PC_PDB_2019 0x141105ff0
bool CombatBehaviorEquipContext::CheckEquipmentChanged()
{
    CombatInventory* inventory = DAT_146a8c8f0->obj->controller->inventory;
    CombatInventoryItem* item = inventory->equipment.GetItem((uint16_t)(1 << uiSlot));
    if (item == spItem.object || !inventory->CanEquip(uiSlot, item)) {
        if (!bEquipped || !spItem.object || inventory->IsItemEquipped(spItem.object))
            return false;
    }
    spItem = item;
    bEquipped = false;
    return true;
}
}   // namespace f4m_141105ff0
