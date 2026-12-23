// src/f4staging/f4blk_140c30000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x140c334d0
namespace f4m_140c334d0 {
// PipboyPerksData::Populate (0x140c334d0): listens for perk changes, empties the Pip-Boy perk data and refills it from
// every perk the game defines.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The thread's current task, restored on scope exit.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TaskScope
{
    explicit TaskScope(uint32_t auiTask) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiTask; }
    ~TaskScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it)
            {
                if (!arFunctor(*it))
                    break;
            }
        }
    }

    void Clear()
    {
        if (data)
            size = 0;
    }
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void* Allocate(uint32_t auiSize) const;
};

template <class K, class V, class E, class A, int BLOCK, int FLAGS>
class BSTBTreePolicy
{
public:
    struct Node
    {
        K Keys[6];              // 00
        Node* pChildren[7];     // 30
        uint32_t uiCount;       // 68
        uint32_t uiPad6c;
        uint64_t uiPad70[2];
    };

    BSTBTreePolicy() : uiSize(0), uiOrder(6), pRoot(0), pCache(0) { pRoot = NewNode(); }
    ~BSTBTreePolicy();

    Node* NewNode()
    {
        Node* pNode = (Node*)kAllocator.Allocate(sizeof(Node));
        pNode->uiCount = 0;
        pNode->pChildren[0] = 0;
        return pNode;
    }

    A kAllocator;
    uint32_t uiSize;
    uint32_t uiOrder;
    Node* pRoot;            // 10
    void* pCache;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

class BGSPerk;

class TESDataHandler
{
public:
    char cPad000[0x950];
    BSTArray<BGSPerk*> Perks;   // 950
};
extern TESDataHandler* DAT_1458cf080;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
}

class PlayerCharacter
{
public:
    char cPad000[0x1c8];
    BSTEventSource<PerkValueEvents::PerkValueChangedEvent> PerkValueChangedSource;    // 1c8
};
extern PlayerCharacter* DAT_145aa4388;

class PipboyArray
{
public:
    void Clear();
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool abForce) = 0;

    char cPad08[0x98 - 0x08];
};

class PipboyPerksData : public PipboyDataGroup, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
{
public:
    virtual void Populate(bool abForce);

    PipboyArray* pPerksArray;           // a0
    BSTArray<const BGSPerk*> PerkA;     // a8
    BSTArray<const BGSPerk*> RankA;     // c0
};

// Adds each perk the player can see to the Pip-Boy perk data.
struct AddPerkFunctor
{
    AddPerkFunctor(BSTScrapSet<const BGSPerk*>& arAdded, PipboyPerksData* apData) : rAdded(arAdded), pData(apData) {}
    __forceinline BSContainer::ForEachResult operator()(BGSPerk* apPerk) const { return FUN_140c33930(apPerk); }
    BSContainer::ForEachResult FUN_140c33930(BGSPerk* apPerk) const;

    BSTScrapSet<const BGSPerk*>& rAdded;
    PipboyPerksData* pData;
};

// src: PC_PDB_2019 0x140c334d0
void PipboyPerksData::Populate(bool)
{
    TaskScope kScope(0x42);
    DAT_145aa4388->PerkValueChangedSource.RegisterSink(this);
    pPerksArray->Clear();
    PerkA.Clear();
    RankA.Clear();
    BSTScrapSet<const BGSPerk*> kAdded;
    {
        AddPerkFunctor kFunctor(kAdded, this);
        DAT_1458cf080->Perks.ForEach(kFunctor);
    }
}
}   // namespace f4m_140c334d0

// @f4 0x140c33930
namespace f4m_140c33930 {
class BSFixedStringCS {
  public:
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSStringPool::Entry* pData;
};
class TESDescription {
  public:
    void* component;
    unsigned uiFileOffset, uiChunkOffset;
    void* DescriptionText;
};
class PipboyObject;
class PipboyArray;
class BGSPerk : public TESForm {
  public:
    void* fullNameComponent;
    void* strFullName;
    TESDescription description;
    void* iconComponent;
    const char* iconPath;
    struct PerkData {
        char trait, level, numRanks, playable, hidden;
    } Data;
    void* PerkConditions;
    BSTArray<void*, BSTArrayHeapAllocator> PerkEntries;
    BGSPerk* pNextPerk;
    void* pSound;
    BSFixedStringCS SWFFile;
};
class PipboyPerksData {
  public:
    char dataGroupAndEventSink[0xa0];
    PipboyArray& rPerkChains;
    BSTArray<const BGSPerk*, BSTArrayHeapAllocator> PerkChainRoots;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> PerksArray;
};
extern Actor* DAT_145aa4388;
extern BSFixedString DAT_145a69850, DAT_145a69858, DAT_145a69860, DAT_145a69868, DAT_145a69870,
    DAT_145a69878, DAT_145a69880, DAT_145a69888;
extern const char DAT_142c4bb83[];
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
class ActorValueInfo;
extern unsigned char FUN_140da6600(Actor*, const BGSPerk*);
extern bool FUN_140570ef0(const BGSPerk*, TESObjectREFR*);
extern PipboyObject& FUN_140c152f0(PipboyArray*);
extern void FUN_140571690(const BGSPerk*, ActorValueInfo*&, unsigned&);
extern unsigned FUN_1412c1500(const ActorValueInfo*);
extern const char* FUN_140c338d0(const BGSPerk*);
template <class T> class PipboyPrimitiveValue;
extern PipboyPrimitiveValue<BSFixedStringCS>& FUN_140c156a0(PipboyObject*, const BSFixedString&,
                                                            const BSFixedStringCS&);
class PipboyValue {
  public:
    // The constructor takes its parent as a pointer-sized integer.
    explicit PipboyValue(uint64_t parent);
    virtual ~PipboyValue();
    unsigned id;
    PipboyObject* parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
  public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    PipboyPrimitiveValue(PipboyObject* owner, T value)
        : PipboyValue(reinterpret_cast<uint64_t>(owner)), value(value) {}
    T value;
};
extern void FUN_140c31a60(PipboyObject*, const BSFixedString&, PipboyValue*);

// The allocation failure path returns null, so expose the reference result as a pointer.
// @f4-second-body 0x140c15550
PipboyPrimitiveValue<unsigned>* FUN_140c15550(PipboyObject* self, const BSFixedString& arName,
                                              const unsigned& aValue) {
    auto* member = new PipboyPrimitiveValue<unsigned>(self, aValue);
    FUN_140c31a60(self, arName, member);
    return member;
}
extern PipboyPrimitiveValue<bool>& FUN_140c15760(PipboyObject*, const BSFixedString&, const bool&);
extern PipboyArray& FUN_140c06960(PipboyObject*, const BSFixedString&);
struct PerkDescription;
extern void FUN_14014faf0(const TESDescription*, PerkDescription*, const TESForm*);
extern bool FUN_140044040(PerkDescription*, const char*, unsigned __int64);
extern PipboyPrimitiveValue<PerkDescription>& FUN_140c299f0(PipboyObject*, const BSFixedString&,
                                                            const PerkDescription&);
struct PerkDescription {
    char* pString;
    unsigned short sLen, sMaxLen;
    PerkDescription() : pString(0), sLen(0), sMaxLen(0) {}
    explicit PerkDescription(const char* text) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(this, text, 0);
    }
    ~PerkDescription() {
        char* buffer = pString;
        if (buffer) {
            MemoryManager::Instance().Deallocate(buffer, false);
            pString = 0;
        }
    }
};
struct PerkSet {
    struct Node {
        const BGSPerk* keys[6];
        Node* children[7];
        unsigned count;
    };
    void* arena[2];
    Node* root;
    __forceinline bool contains(const BGSPerk* perk) const {
        for (Node* node = root; node;) {
            unsigned lo = 0, hi = node->count;
            if (hi) {
                do {
                    unsigned mid = (lo + hi) >> 1;
                    if (perk <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < node->count && node->keys[hi] == perk)
                    return true;
            }
            node = node->children[hi];
        }
        return false;
    }
};
extern bool FUN_140c34db0(PerkSet*, const BGSPerk* const&, const BGSPerk* const&);

template <class T>
static inline void appendPerk(BSTArray<T, BSTArrayHeapAllocator>& array, T const& item,
                              bool checkIndex) {
    struct AppendFunctor {
        const void** vtable;
        BSTArrayHeapAllocator* allocator;
    };
    AppendFunctor functor = {DAT_142c4a948, &array};
    unsigned index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                            array.capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (!checkIndex || index != ~0u) {
        T* slot = static_cast<T*>(array.data) + index;
        if (slot)
            *slot = item;
    }
}
static inline bool testFormFlag(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }
struct PerkVisitor {
    PerkSet& visited;
    PipboyPerksData* data;
    unsigned operator()(BGSPerk* apForm) const;
};

// The closure captures the visited set and the data group in this order.
// src: PC_PDB_2019 0x140c33930
unsigned PerkVisitor::operator()(BGSPerk* apForm) const {
    if (testFormFlag(apForm->iFormFlags, 5))
        return true;
    unsigned highestPlayerPerkRank;
    unsigned rankCount = 0;
    const BGSPerk* prootPerk = 0;
    BGSPerk* next = apForm->pNextPerk;
    while (next && next->Data.level > apForm->Data.level)
        next = next->pNextPerk;
    if (next) {
        // A rank chain closes when the walk returns to its first perk.
        const BGSPerk* first = next;
        prootPerk = first;
        unsigned ownedRank = 0;
        do {
            ++rankCount;
            if (FUN_140da6600(DAT_145aa4388, next))
                ownedRank = rankCount;
            next = next->pNextPerk;
        } while (next != first);
        highestPlayerPerkRank = ownedRank;
    } else {
        prootPerk = apForm;
        highestPlayerPerkRank = FUN_140da6600(DAT_145aa4388, apForm);
        rankCount = static_cast<unsigned char>(apForm->Data.numRanks);
    }

    PipboyObject* chain;
    bool basePerk;
    ActorValueInfo* pSPECIALInfo;
    {
        const unsigned maxPerkRank = rankCount;
        if (!prootPerk || !maxPerkRank || prootPerk->Data.hidden || visited.contains(prootPerk) ||
            !FUN_140570ef0(prootPerk, DAT_145aa4388))
            return true;
        chain = &FUN_140c152f0(&data->rPerkChains);
        pSPECIALInfo = 0;
        unsigned SPECIALValue = 0;
        FUN_140571690(prootPerk, pSPECIALInfo, SPECIALValue);
        bool invalidIndex = FUN_1412c1500(pSPECIALInfo) == ~0u;
        basePerk = SPECIALValue == 0 && !invalidIndex;
        FUN_140c156a0(chain, DAT_145a69850, BSFixedStringCS(FUN_140c338d0(prootPerk)));
        FUN_140c15550(chain, DAT_145a69860, maxPerkRank);
    }
    FUN_140c15550(chain, DAT_145a69868, prootPerk->GetFormID());
    FUN_140c156a0(chain, DAT_145a69870, prootPerk->SWFFile);
    FUN_140c15760(chain, DAT_145a69880, !basePerk);
    FUN_140c15550(chain, DAT_145a69858, highestPlayerPerkRank);

    PipboyArray& ranks = FUN_140c06960(chain, DAT_145a69878);
    const BGSPerk* current = prootPerk;
    for (unsigned rank = 0; rank < rankCount && current; ++rank) {
        PipboyObject& entry = FUN_140c152f0(&ranks);
        PerkDescription description;
        FUN_14014faf0(&current->description, &description, 0);
        FUN_140c299f0(&entry, DAT_145a69888,
                      PerkDescription(description.pString ? description.pString : DAT_142c4bb83));
        appendPerk(data->PerksArray, &entry, false);
        if (current->pNextPerk)
            current = current->pNextPerk;
    }
    FUN_140c34db0(&visited, prootPerk, prootPerk);
    appendPerk(data->PerkChainRoots, prootPerk, true);
    return true;
}
}   // namespace f4m_140c33930
