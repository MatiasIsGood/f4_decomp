// src/f4staging/f4blk_141700000_4_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1417043f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1417043f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class hkbVariableValueSet;
class hkbBehaviorGraph {
public:
    char graphData[0x110];
    hkbVariableValueSet* m_variableValueSet;
    char runtimeState[0x92];
    bool m_isActive;

    void initVariablesBeforeActivate();
    hkbVariableValueSet* accessVariableValues() { return m_variableValueSet; }
    bool isActive() const { return m_isActive; }
};

namespace BSContainer {
    enum ForEachResult : int { kStop, kContinue };
}

template<class K, class V> struct BSTDefaultScatterTable;
template<class K, class V, template<class, class> class Table>
class BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    char hashState[12];
    unsigned capacity;
    char scatterState[24];
    Entry* entries;

    static bool IsEmpty(Entry* cur, Entry* end) { return cur < end && !cur->next; }

public:
    template<class F> void ForEach(F& visit) const {
        Entry* cur = 0;
        Entry* limit = 0;
        if (entries) {
            cur = entries;
            limit = entries + capacity;
            while (IsEmpty(cur, limit))
                ++cur;
        }
        Entry* end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (cur != end && result == BSContainer::kContinue) {
            result = visit(cur->key, cur->value);
            do {
                ++cur;
            } while (cur < limit && !cur->next);
        }
    }
};

class BSTObjectArenaScrapAllocBase {
    void* pScrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};

struct StateEntry {
    BSFixedString name;
    unsigned index;
};

class ChunkQueue_14170be70 : public BSTObjectArenaScrapAllocBase {
    struct Page {
        StateEntry entries[32];
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    StateEntry* pCurrAddPos;
    StateEntry* pCurrHeadPos;
    unsigned Size;

public:
    ChunkQueue_14170be70()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~ChunkQueue_14170be70();

    struct Iterator {
        StateEntry* entry;
        Page* page;
        Iterator(StateEntry* p, Page* b) : entry(p), page(b) {}
        Iterator(const Iterator& other) : entry(other.entry), page(other.page) {}
        void advance() {
            ++entry;
            if (entry >= page->entries + 32) {
                page = page->next;
                if (page)
                    entry = page->entries;
            }
        }
    };

    Iterator end() const {
        StateEntry* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + 32 && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> StateArray;
extern bool FUN_1400dd920(StateArray* self, unsigned aiNewSize);

namespace BShkbUtils {
    class CreateStateArrayFunctor {
    public:
        ChunkQueue_14170be70 states;
        hkbVariableValueSet* values;
        int maxIndex;
        explicit CreateStateArrayFunctor(hkbVariableValueSet* set) : values(set), maxIndex(-1) {}
        BSContainer::ForEachResult operator()(const BSFixedString& arVariableName, int aiVariableID);
    };

    // src: PC_PDB_2019 0x1417043f0
    void CreateStateArrayFromVariables(hkbBehaviorGraph& arhkbBehaviorGraph,
                                       const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& armVariableToID,
                                       StateArray& arPossibleStatesA) {
        hkbBehaviorGraph* graph = &arhkbBehaviorGraph;
        hkbVariableValueSet* values = graph ? graph->accessVariableValues() : 0;
        if (!values) {
            if (!graph || graph->isActive())
                return;
            graph->initVariablesBeforeActivate();
            values = graph->accessVariableValues();
            if (!values)
                return;
        }

        CreateStateArrayFunctor functor(values);
        armVariableToID.ForEach(functor);
        if (functor.maxIndex >= 0) {
            FUN_1400dd920(&arPossibleStatesA, functor.maxIndex + 1);
            ChunkQueue_14170be70::Iterator it = functor.states.begin();
            ChunkQueue_14170be70::Iterator end = functor.states.end();
            for (; it.entry != end.entry; it.advance())
                static_cast<BSFixedString*>(arPossibleStatesA.data)[it.entry->index] = it.entry->name;
        }
    }
}
}   // namespace f4m_1417043f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
