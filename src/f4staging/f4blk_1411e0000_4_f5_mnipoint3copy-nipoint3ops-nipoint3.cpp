// src/f4staging/f4blk_1411e0000_4_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1411e46b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411e46b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *);
// The location constructors return their destination for the following copy and array insertion.
extern BSPathingLocation *FUN_142489070(BSPathingLocation *, const NiPoint3 &, const BSNavmeshInfo *);
extern BSPathingLocation *FUN_142488de0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
class BSPathingNode {
public:
    BSPathingLocation Location;
    void *spActionAtNode;
    NiPoint3 Tangent;
};
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
};
struct BSFastNavmeshEdgeHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
    char edgeData[14];
};
class CombatNavmeshSearchNode {
public:
    BSFastNavmeshTriLocation location;
    size_t flags;
};
extern void FUN_141b10fc0(BSTArrayBase *);
typedef BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> SearchNodes;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> SearchLinks;
typedef BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> PathNodes;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> PathLinks;
extern void FUN_1411e80c0(PathNodes *, const SearchNodes &);
extern void FUN_1411e7f80(PathLinks *, const SearchLinks &);
template <class T, class Alloc> static inline T &At(const BSTArray<T, Alloc> &a, unsigned index) {
    return static_cast<T *>(a.data)[index];
}
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(const SearchNodes &source) { FUN_1411e80c0(this, source); }
    BSScrapArray(const SearchLinks &source) { FUN_1411e7f80(this, source); }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};
class CombatNavmeshSearch {
public:
    char searchState[0x178];
    SearchNodes nodes;
    SearchLinks links;
    SearchNodes breakpoints;
};
extern float DAT_143724170;
extern const NiPoint3 DAT_145c08da0;
struct MovementMessage;
struct MessageTable {
    void (*destroy)(MovementMessage *, unsigned);
};
extern MessageTable DAT_142d79f78;
struct MovementMessage {
    MessageTable *vtable;
    long refCount;
};
struct CombatPathTeleportEvent;
template <class Event> struct CombatPathMovementMessageEvent : MovementMessage {
    CombatPathMovementMessageEvent() {
        vtable = &DAT_142d79f78;
        refCount = 0;
    }
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
struct MessagePointer {
    MovementMessage *ptr;
    MessagePointer(MovementMessage *p) : ptr(p) {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~MessagePointer() {
        MovementMessage *message = ptr;
        if (message && !_InterlockedDecrement(&message->refCount))
            message->vtable->destroy(message, 1);
    }
};
// The action is passed by reference to a single intrusive pointer.
extern void FUN_1424cb020(BSPathingNode *, const MessagePointer &);
typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> SolutionNodes;
// The by-value location is copied into a separate argument object before Add.
extern unsigned FUN_1407990d0(SolutionNodes *, BSPathingLocation *, NiPoint3);
class BSPathingSolution {
public:
    char virtualPath[0x90];
    SolutionNodes CurrentPathingNodes;
    BSPathingNode *back() {
        if (!CurrentPathingNodes.size)
            return 0;
        return &At(CurrentPathingNodes, CurrentPathingNodes.size - 1);
    }
    __forceinline void add(const BSPathingLocation &location) {
        BSPathingLocation copy;
        FUN_1407990d0(&CurrentPathingNodes, FUN_142488de0(&copy, location), DAT_145c08da0);
    }
};
class CombatPathBuilder;
typedef BSScrapArray<BSFastNavmeshTriLocation> NodeArray;
typedef BSScrapArray<BSFastNavmeshEdgeHandle> LinkArray;
namespace CombatPathBuilderUtilities {
bool SmoothPath(CombatPathBuilder *, const NodeArray &, const NodeArray &, const LinkArray &);
bool SmoothPath(CombatPathBuilder *, const NodeArray &, const LinkArray &, unsigned, unsigned);
} // namespace CombatPathBuilderUtilities
template <class T, class U> struct ArrayEqualFunctor {
    ArrayEqualFunctor() {}
};
typedef ArrayEqualFunctor<CombatNavmeshSearchNode, CombatNavmeshSearchNode> EqualNode;
extern unsigned FUN_1411e97a0(const SearchNodes &, const CombatNavmeshSearchNode &, unsigned, const EqualNode &);
class CombatPathBuilder {
public:
    void *vtable;
    class CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;

protected:
    bool ConstructPath(const CombatNavmeshSearch *);
};
// src: PC_PDB_2019 0x1411e46b0
bool CombatPathBuilder::ConstructPath(const CombatNavmeshSearch *apSearch) {
    bool success = true;
    NodeArray pathNodeArray(apSearch->nodes);
    LinkArray pathLinkArray(apSearch->links);
    if (!apSearch->breakpoints.size) {
        success = CombatPathBuilderUtilities::SmoothPath(this, pathNodeArray, pathNodeArray, pathLinkArray);
    } else {
        const SearchNodes &breakpoints = apSearch->breakpoints;
        unsigned start = 0;
        for (unsigned i = 0; i < breakpoints.size + 1 && success; ++i) {
            unsigned end = i < breakpoints.size ? FUN_1411e97a0(apSearch->nodes, At(breakpoints, i), 0, EqualNode())
                                                : apSearch->nodes.size - 1;
            success = CombatPathBuilderUtilities::SmoothPath(this, pathNodeArray, pathLinkArray, start, end);
            if (success && i < breakpoints.size) {
                if (!At(apSearch->links, end).mesh) {
                    FUN_1424cb020(spSolution->back(), new CombatPathMovementMessageEvent<CombatPathTeleportEvent>);
                    BSPathingSolution *solution = spSolution;
                    NiPoint3 raisedFrom = pathNodeArray[end].position + NiPoint3(0, 0, DAT_143724170);
                    {
                        BSPathingLocation loc;
                        solution->add(*FUN_142489070(&loc, raisedFrom, FUN_1424acdf0(pathNodeArray[end].mesh)));
                        FUN_1424891c0(&loc);
                    }
                    ++end;
                    solution = spSolution;
                    NiPoint3 raisedTo = pathNodeArray[end].position + NiPoint3(0, 0, DAT_143724170);
                    {
                        BSPathingLocation loc;
                        solution->add(*FUN_142489070(&loc, raisedTo, FUN_1424acdf0(pathNodeArray[end].mesh)));
                        FUN_1424891c0(&loc);
                    }
                    solution = spSolution;
                    {
                        BSPathingLocation loc;
                        solution->add(*FUN_142489070(&loc, pathNodeArray[end].position,
                                                     FUN_1424acdf0(pathNodeArray[end].mesh)));
                        FUN_1424891c0(&loc);
                    }
                } else if (At(apSearch->links, end).triangle == 0xffff)
                    ++end;
                At(spSolution->CurrentPathingNodes, spSolution->CurrentPathingNodes.size - 1)
                    .Location.uiClientData |= 8;
            }
            start = end;
        }
    }
    return success;
}
}   // namespace f4m_1411e46b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
