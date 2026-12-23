// src/f4staging/f4blk_1400b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1400bd490
namespace f4m_1400bd490 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: RTTI (class name; its destructor is inline and empty)
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint8_t pad08[0x18];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class ExtraFactionChanges : public BSExtraData {
public:
    ~ExtraFactionChanges();
    HeapArray unk20;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x1400bd490
ExtraFactionChanges::~ExtraFactionChanges()
{
}
}   // namespace f4m_1400bd490

// @f4 0x1400bd540
namespace f4m_1400bd540 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class TESFaction;

struct FACTION_RANK {
    bool operator==(const TESFaction* apFaction) const { return faction == apFaction; }

    TESFaction* faction;
    char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }

    template <class A1, class A2>
    uint32_t Add(A1, A2);
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;

    void AddToFaction(TESFaction* apFaction, int aiRank);
};

// src: PC_PDB_2019 0x1400bd540
void ExtraFactionChanges::AddToFaction(TESFaction* apFaction, int aiRank)
{
    AutoMemContext memContext(0x5E);
    FACTION_RANK* it = FactionChangesA.begin();
    FACTION_RANK* end = FactionChangesA.end();
    bool bFound = false;
    for (; it != end; ++it) {
        bFound = *it == apFaction;
        if (bFound)
            break;
    }
    if (bFound)
        it->rank = static_cast<char>(aiRank);
    else
        FactionChangesA.Add<TESFaction*, char>(apFaction, static_cast<char>(aiRank));
}
}   // namespace f4m_1400bd540

// @f4 0x1400bd740
namespace f4m_1400bd740 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        HeapArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    char formState[24];
};
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    char cType[8];
};
class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK> FactionChangesA;
    TESFaction* pCrimeFaction;

    __forceinline void SetFactionRankImpl(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        bool found = false;
        for (FACTION_RANK& entry : FactionChangesA) {
            found = (entry.pFaction == apFaction);
            if (found) {
                entry.cRank = acRank;
                break;
            }
        }
        if (!found)
            FactionChangesA.Add(FACTION_RANK(apFaction, acRank));
    }
    __forceinline void SetFactionRank(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        if (apFaction)
            SetFactionRankImpl(apFaction, acRank);
    }
    void ExpelFromAllFactions(TESActorBase* apActorBase);
};

// src: PC_PDB_2019 0x1400bd740
void ExtraFactionChanges::ExpelFromAllFactions(TESActorBase* apActorBase)
{
    MemoryContextScope context(0x5e);
    for (FACTION_RANK& rank : apActorBase->FactionsA)
        SetFactionRank(rank.pFaction, -1);
    for (FACTION_RANK& rank : FactionChangesA)
        rank.cRank = -1;
}
}   // namespace f4m_1400bd740
