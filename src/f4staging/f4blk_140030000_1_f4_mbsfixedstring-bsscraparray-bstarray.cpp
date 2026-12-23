// src/f4staging/f4blk_140030000_1_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"

// @f4 0x140031f30
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140031f30 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BGSKeyword : public TESForm {
  public:
    bool IsAnimationKeyword() const { return (static_cast<unsigned char>(sInGameFormFlags) & 1) != 0; }
};
class BGSAnimationSubGraphDataSingleton {
  public:
    enum Role : unsigned;
};
typedef BGSAnimationSubGraphDataSingleton::Role Role;
template <class T, class A, unsigned N> class BSTObjectArena;
struct BSTObjectArenaScrapAlloc;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> PathArena;

enum VisitAction { Stop, Continue };
struct FilterKeywords {
    VisitAction operator()(const BGSKeyword* keyword, bool& remove) const {
        remove = !keyword->IsAnimationKeyword();
        return Continue;
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(unsigned count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        InitialReserve(allocator, count, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        T* item;
        explicit Iterator(T* p) : item(p) {}
        Iterator(const Iterator& rhs) : item(rhs.item) {}
        Iterator& operator=(const Iterator& rhs) {
            if (this != &rhs)
                item = rhs.item;
            return *this;
        }
        bool operator==(const Iterator& other) const { return item == other.item; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
        T& operator*() const { return *item; }
        void operator++() { ++item; }
    };
    Iterator GetIterator(unsigned index) { return Iterator(empty() ? 0 : buffer() + index); }
    T* buffer() { return static_cast<T*>(QBuffer()); }
    unsigned GetSize() const { return size; }
    bool empty() const { return GetSize() == 0; }
    Iterator begin() {
        T* p = buffer();
        if (empty())
            p = 0;
        return Iterator(p);
    }
    Iterator end() { return GetIterator(size); }
    void RemoveSwap(unsigned index) {
        unsigned count = 1;
        unsigned avail = size - index - count;
        if (avail < count)
            count = avail;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
    Iterator RemoveSwap(Iterator pos) {
        unsigned index = static_cast<unsigned>(pos.item - buffer());
        RemoveSwap(index);
        return GetIterator(index);
    }
    template <class F> __forceinline void ConditionalRemove(const F& visit) {
        VisitAction action = Continue;
        Iterator it = begin();
        while (it != end() && action == Continue) {
            bool remove;
            action = visit(*it, remove);
            if (remove)
                it = RemoveSwap(it);
            else
                ++it;
        }
    }
    T& operator[](int i) { return buffer()[i]; }
    int Find(const T& item) {
        int index = -1;
        for (unsigned i = 0; i < GetSize() && index == -1; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
    bool Contains(const T& item) { return Find(item) != -1; }
};

typedef BSScrapArray<const BGSKeyword*> ActorKeywords;
typedef BSScrapArray<const IKeywordFormBase*> Targets;
// Slot two takes the output array and a zero flag. Its shared declaration lacks both parameters.
struct KeywordFormVTable {
    void* destroy;
    void* hasKeyword;
    void (*CollectKeywords)(const IKeywordFormBase*, ActorKeywords&, bool);
};

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};
struct SmallKeywordArray : BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8>> {
    struct Storage {
        unsigned capacity : 31;
        unsigned local : 1;
        union {
            const BGSKeyword** heap;
            const BGSKeyword* buffer[1];
        };
    };
    const Storage& GetStorage() const { return *reinterpret_cast<const Storage*>(ExtendedBuffer); }
    const BGSKeyword* const* buffer() const {
        const Storage& storage = GetStorage();
        return storage.local ? storage.buffer : storage.heap;
    }
    const BGSKeyword* const& operator[](unsigned index) const { return buffer()[index]; }
};
typedef BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> AnimationPaths;
struct SubGraphData {
    SubgraphIdentifier Identifier;
    SmallKeywordArray ActorKeywordA;
    SmallKeywordArray TargetKeywordA;
    AnimationPaths AnimationPathA;
    Role eRole;
    BSFixedString GraphName;
    unsigned uiRank;
    unsigned uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;

    int GetTargetKeywordCount() const { return static_cast<int>(TargetKeywordA.size); }
};
struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    BSTArray<unsigned, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
    const SubGraphData* buffer() const { return static_cast<const SubGraphData*>(data); }
    const SubGraphData& operator[](unsigned i) const { return buffer()[i]; }
};
// The call passes the target collection first and the small keyword array second.n
extern bool FUN_140031680(const Targets& targets, const SmallKeywordArray& keywords);
extern bool FUN_1400330c0(const AnimationPaths* self, PathArena& arDestObjectArena);

class RaceSubGraphData {
  public:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8>> OwnedRaceA;
    unsigned char ucUseCount;

    bool GetBestMatch(const Role& areRole, const IKeywordFormBase& arActor, const Targets& arTargetA,
                      bool abFirst, SubgraphIdentifier& arIdentifier, BSFixedString& arGraphName,
                      PathArena& arAnimationPathA) const;
};

// src: PC_PDB_2019 0x140031f30
bool RaceSubGraphData::GetBestMatch(const Role& areRole, const IKeywordFormBase& arActor,
                                    const Targets& arTargetA, bool abFirst, SubgraphIdentifier& arIdentifier,
                                    BSFixedString& arGraphName, PathArena& arAnimationPathA) const {
    unsigned best = -1;
    unsigned rank = -1;
    unsigned actorCount = 0;
    int targetCount = -1;
    unsigned roleOffset = areRole * 2;
    unsigned graphIndex = roleOffset | static_cast<unsigned>(abFirst);
    const SubGraphDataArray& graphs = SubGraphDataArrayA[graphIndex];
    ActorKeywords actorkeywordA(32);
    const KeywordFormVTable* methods = *reinterpret_cast<const KeywordFormVTable* const*>(&arActor);
    methods->CollectKeywords(&arActor, actorkeywordA, false);
    actorkeywordA.ConditionalRemove(FilterKeywords());

    const BSTArray<unsigned, BSTArrayHeapAllocator>& starts = graphs.ActorKeywordCountStartIndexA;
    unsigned start = actorkeywordA.GetSize() < starts.size
                         ? static_cast<unsigned*>(starts.data)[actorkeywordA.GetSize()]
                         : 0;
    bool done = false;
    for (unsigned i = start; i < graphs.size && !done; ++i) {
        const SubGraphData& graph = graphs[i];
        const unsigned& actors = graph.ActorKeywordA.size;
        if (actors >= actorCount && (actors != actorCount || (graph.GetTargetKeywordCount() >= targetCount &&
                                                              (graph.GetTargetKeywordCount() != targetCount ||
                                                               rank > graph.uiRank)))) {
            bool match = actorkeywordA.GetSize() >= graph.ActorKeywordA.size;
            for (unsigned j = 0; j < graph.ActorKeywordA.size && match; ++j)
                match = actorkeywordA.Contains(graph.ActorKeywordA[j]);
            if (match && FUN_140031680(arTargetA, graph.TargetKeywordA)) {
                best = i;
                actorCount = graph.ActorKeywordA.size;
                targetCount = graph.GetTargetKeywordCount();
                rank = graph.uiRank;
            }
        } else {
            done = true;
        }
    }
    bool result;
    if (best != -1) {
        result = true;
        arIdentifier = graphs[best].Identifier;
        arGraphName = graphs[best].GraphName;
        FUN_1400330c0(&graphs[best].AnimationPathA, arAnimationPathA);
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140031f30
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
