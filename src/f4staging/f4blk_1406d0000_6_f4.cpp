// src/f4staging/f4blk_1406d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1406d6240
namespace f4m_1406d6240 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence);
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern void FUN_141b10d00(BSTArrayBase* self);
extern const void* DAT_142c4a948[];

struct AvoidFunctor {
    AvoidFunctor(BSTArrayHeapAllocator* allocator) : allocator(allocator) { vtable = DAT_142c4a948; }
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool FUN_141b10f40(BSTArrayBase* self, const AvoidFunctor& arFunctor, unsigned auiAllocSize, unsigned auiNewAllocSize, unsigned auiElemSize);

struct BSPathingAvoidNode {
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    int eType;
};

struct BSPathingAvoidNodeArray {
    static void* operator new(size_t) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, sizeof(BSPathingAvoidNodeArray), 0, false);
    }
    BSPathingAvoidNodeArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        unk18 = 0;
    }
    void Reserve(unsigned count) {
        FUN_141b10f40(&base, AvoidFunctor(&allocator), allocator.capacity, count, sizeof(BSPathingAvoidNode));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned unk14;
    unsigned unk18;
};

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x70; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class Actor {
public:
    char pad[0xd0];
    char field;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<unsigned, BSTArrayHeapAllocator> AvoidRefs;

struct AvoidIterator {
    AvoidIterator(AvoidRefs& refs, bool atEnd) {
        pointer = refs.size == 0 ? 0 : static_cast<unsigned*>(refs.data) + (atEnd ? refs.size : 0);
    }
    AvoidIterator(const AvoidIterator& other) : pointer(other.pointer) {}
    ~AvoidIterator() {}
    bool operator!=(const AvoidIterator& other) const { return pointer != other.pointer; }
    void Erase(AvoidRefs& refs) {
        unsigned* data = static_cast<unsigned*>(refs.data);
        unsigned index = static_cast<unsigned>(pointer - data);
        if (refs.size == 1) {
            if (data)
                refs.size = 0;
        } else {
            unsigned remaining = refs.size - index - 1;
            refs.MoveItems(data, index, index + 1, remaining, sizeof(unsigned));
            --refs.size;
        }
        pointer = !refs.size ? 0 : static_cast<unsigned*>(refs.data) + index;
    }
    unsigned* pointer;
};

class BGSProcedureFleeExecState {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray(const Actor& arActor);

    char pad[0x40];
    AvoidRefs AvoidRefsA;
};

struct AvoidVisitor {
    BGSProcedureFleeExecState* self;
    const char* field;
    const Actor* actor;
    BSPathingAvoidNodeArray** out;
    AvoidVisitor(BGSProcedureFleeExecState* self, const Actor& actor, BSPathingAvoidNodeArray** out)
        : self(self), field(&actor.field), actor(&actor), out(out) {}
};
enum VisitAction { Stop, Continue };
extern VisitAction FUN_1406d73c0(AvoidVisitor* visitor, unsigned* handle, bool* remove);

// src: PC_PDB_2019 0x1406d6240
BSPathingAvoidNodeArray* BGSProcedureFleeExecState::CreateAvoidNodeArray(const Actor& arActor)
{
    MemoryContext context;
    BSPathingAvoidNodeArray* pavoidNodeArray = new BSPathingAvoidNodeArray;
    pavoidNodeArray->Reserve(AvoidRefsA.size);
    {
        AvoidVisitor visitor(this, arActor, &pavoidNodeArray);
        AvoidIterator it(AvoidRefsA, false);
        VisitAction action = Continue;
        while (it != AvoidIterator(AvoidRefsA, true) && action == Continue) {
            bool remove = false;
            action = FUN_1406d73c0(&visitor, it.pointer, &remove);
            if (remove) {
                it.Erase(AvoidRefsA);
            } else {
                ++it.pointer;
            }
        }
    }
    return pavoidNodeArray;
}
}   // namespace f4m_1406d6240
