// src/f4staging/f4blk_140780000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140788750
namespace f4m_140788750 {
struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& o)
        : qword00(o.qword00), word08(o.word08), pt(o.pt) {}
    uint64_t qword00;
    uint16_t word08;
    uint8_t pad0a[0x06];
    NiPoint3 pt;
};

template <class Loc, class UserData>
class AStarNode {
public:
    AStarNode(const Loc& loc)
        : field00(0), location(loc), field30(0), field38(0), field40(0), field48(0) {}

    uint64_t field00;
    Loc location;
    uint64_t pad28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
};

struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc, uint32_t N>
class BSTObjectArena {
private:
    void* Reserve();
public:
    __forceinline void* AllocRaw() { return Reserve(); }
};

typedef AStarNode<BSFastNavmeshTriLocation, void*> NavAStarNode;
typedef BSTObjectArena<NavAStarNode, BSTObjectArenaHeapAlloc, 0x200> NavNodeArena;

struct NodeCreator {
    NavNodeArena* arena;
    const BSFastNavmeshTriLocation* loc;
};

extern "C" NavAStarNode* FUN_140788750(NodeCreator* self) {
    const BSFastNavmeshTriLocation* loc = self->loc;
    void* mem = self->arena->AllocRaw();
    return new (mem) NavAStarNode(*loc);
}
}   // namespace f4m_140788750
