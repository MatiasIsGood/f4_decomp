// src/f4staging/f4blk_140f50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f55350
namespace f4m_140f55350 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self) throw();
extern void FUN_141b10d00(BSTArrayBase* self) throw();

class PackageTarget {
public:
    int GetTargValue() const throw();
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
        uiRefCount = 0;
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned unk14;
    unsigned uiRefCount;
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

class FleePackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray();

    char pad[0x40];
    PackageTarget* pTarget;
    char pad48[0xc8 - 0x48];
    AvoidRefs AvoidRefsA;
};

struct AvoidVisitor {
    BSPathingAvoidNodeArray** ppavoidNodeArray;
    float* pfavoidNodeRadius;
    AvoidVisitor(BSPathingAvoidNodeArray** a, float* r) : ppavoidNodeArray(a), pfavoidNodeRadius(r) {}
};
enum VisitAction { Stop, Continue };
extern VisitAction FUN_140f55b40(AvoidVisitor* visitor, unsigned* handle, bool* remove) throw();

// src: PC_PDB_2019 0x140f55350
BSPathingAvoidNodeArray* FleePackage::CreateAvoidNodeArray()
{
    BSPathingAvoidNodeArray* pavoidNodeArray = new BSPathingAvoidNodeArray;
    float favoidNodeRadius;
    if (pTarget) {
        favoidNodeRadius = (float)pTarget->GetTargValue();
        if (!(favoidNodeRadius > 256.0f))
            favoidNodeRadius = 256.0f;
    } else {
        favoidNodeRadius = 512.0f;
    }
    {
        AvoidVisitor visitor(&pavoidNodeArray, &favoidNodeRadius);
        AvoidIterator it(AvoidRefsA, false);
        VisitAction action = Continue;
        while (it != AvoidIterator(AvoidRefsA, true) && action == Continue) {
            bool remove = false;
            action = FUN_140f55b40(&visitor, it.pointer, &remove);
            if (remove) {
                it.Erase(AvoidRefsA);
            } else {
                ++it.pointer;
            }
        }
    }
    return pavoidNodeArray;
}
}   // namespace f4m_140f55350
