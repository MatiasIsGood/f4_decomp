// src/f4staging/f4blk_140030000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400330c0
namespace f4m_1400330c0 {
// src: PC_PDB_2019 0x1400330c0

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arSource);

    void* pData;
};

struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int auiSize) const;

    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        Page() : pNext(0) {}

        char data[N * sizeof(T)];
        Page* pNext;
    };

    __forceinline Page* AllocatePage()
    {
        Page* pMem = pAvail;
        if (pMem)
            pAvail = pMem->pNext;
        else
            pMem = static_cast<Page*>(this->Allocate(sizeof(Page)));
        Page* pPage = new (pMem) Page;
        if (pPage) {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void Add(const T& arValue)
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = AllocatePage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++uiSize;
        pCurrAddPos = pPos + sizeof(T);
        new (pPos) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class Alloc, int N>
    bool AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const;

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class Alloc, int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const
{
    for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        arDestObjectArena.Add(*it);
    return true;
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace f4m_1400330c0

// @f4 0x1400339b0
namespace f4m_1400339b0 {
struct Item_1400339b0 { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx_1400339b0 {
    int operator()(Item_1400339b0* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc_1400339b0 {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array_1400339b0 : public ScrapAlloc_1400339b0, public BSTArrayBase {
    Item_1400339b0** Data() const { return static_cast<Item_1400339b0**>(data); }

    struct Iter {
        Item_1400339b0** ptr;
        Iter(Item_1400339b0** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1400339b0& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x1400339b0
void Array_1400339b0::ForEachRemovable(Ctx_1400339b0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item_1400339b0*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item_1400339b0*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1400339b0

// @f4 0x140033b00
namespace f4m_140033b00 {
struct Item_140033b00 { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx_140033b00 {
    int operator()(Item_140033b00* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc_140033b00 {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array_140033b00 : public ScrapAlloc_140033b00, public BSTArrayBase {
    Item_140033b00** Data() const { return static_cast<Item_140033b00**>(data); }

    struct Iter {
        Item_140033b00** ptr;
        Iter(Item_140033b00** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140033b00& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x140033b00
void Array_140033b00::ForEachRemovable(Ctx_140033b00& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item_140033b00*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item_140033b00*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140033b00

// @f4 0x140033e20
namespace f4m_140033e20 {
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
class BGSKeyword;
class BSFixedString;
struct SubgraphIdentifier;
template<class T> class BSScrapArray;
template<class T, unsigned N> class BSTSmallArray;
struct BSTObjectArenaScrapAlloc;
template<class T, class A, unsigned N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;
typedef BSScrapArray<const BGSKeyword*> Keywords;

extern void FUN_1414a5bd0(SubgraphIdentifier*);
extern void FUN_140032ba0(BSTSmallArray<const BGSKeyword*, 1>*, const Keywords&);
extern void FUN_140032cc0(BSTSmallArray<BSFixedString, 1>*, const AnimationPaths&);
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern const char* FUN_141b41fe0(const BSFixedString* self);
extern bool FUN_1414afeb0(const char* apGraphFilename, const AnimationPaths& arAnimationPathA,
                          SubgraphIdentifier& arIdentifier);
extern unsigned FUN_1400328a0(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA);

struct SubgraphIdentifier {
    unsigned __int64 identifier;
    SubgraphIdentifier() { FUN_1414a5bd0(this); }
};

class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R, class S, class U>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1, R aP2, S aP3, U aP4);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
public:
    explicit BSTSmallArray(const BSScrapArray<T>& other) { FUN_140032ba0(this, other); }
    explicit BSTSmallArray(const AnimationPaths& other) { FUN_140032cc0(this, other); }
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const BGSAnimationSubGraphDataSingleton::Role& areRole,
                 const Keywords& arActorKeywordA, const Keywords& arTargetKeywordA,
                 const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
        : ActorKeywordA(arActorKeywordA), TargetKeywordA(arTargetKeywordA), AnimationPathA(arAnimationPathA),
          eRole(areRole), GraphName(arGraphName), uiRank(0), uiOrder(0), bFirst(false)
    {
        FUN_1414afeb0(FUN_141b41fe0(&GraphName), arAnimationPathA, Identifier);
        uiRank = FUN_1400328a0(ActorKeywordA);
    }
};

typedef BGSAnimationSubGraphDataSingleton::Role Role;
template<> template<>
// src: PC_PDB_2019 0x140033e20
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::ConstructItems<const Role&, const Keywords&, const Keywords&,
                                                                  const BSFixedString&, const AnimationPaths&>(
    unsigned aiStartIndex, unsigned aiCount, const Role& aP0, const Keywords& aP1, const Keywords& aP2,
    const BSFixedString& aP3, const AnimationPaths& aP4)
{
    SubGraphData* next = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SubGraphData(aP0, aP1, aP2, aP3, aP4);
}
}   // namespace f4m_140033e20

// @f4 0x140033f20
namespace f4m_140033f20 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140033f20Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator() and BSTArrayBase::BSTArrayBase().  src: symbol map
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140033f20HeapArray {
public:
    Unknown140033f20HeapArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sub-graph data of one race and one set of keywords.  src: PC_PDB_2019 SubGraphDataArray
class SubGraphDataArray {
public:
    Unknown140033f20HeapArray SubGraphDataA;
    Unknown140033f20HeapArray ActorKeywordCountStartIndexA;
};

// A BSTSmallArray<unsigned int, 2>.  src: PC_PDB_2019 BSTSmallArray<unsigned int,2>
class Unknown140033f20SmallArray {
public:
    Unknown140033f20SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    uint32_t* Data()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(local);
        } else {
            pData = static_cast<uint32_t*>(heap);
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown140033f20Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            uint32_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

// The animation sub-graph data shared by some races.  src: PC_PDB_2019 RaceSubGraphData
class RaceSubGraphData {
public:
    explicit RaceSubGraphData(uint32_t auiRace) : ucUseCount(0) { OwnedRaceA.Add(auiRace); }

    SubGraphDataArray SubGraphDataArrayA[10];
    Unknown140033f20SmallArray OwnedRaceA;
    uint8_t ucUseCount;
};

// A BSTArray<RaceSubGraphData> on the heap allocator.  src: PC_PDB_2019 BSTArray<RaceSubGraphData,BSTArrayHeapAllocator>
class Unknown140033f20 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ConstructItems<unsigned int>: builds aiCount items from aiStartIndex on, each from aP0.
    void FUN_140033f20(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0);
};

// src: PC_PDB_2019 0x140033f20
void Unknown140033f20::FUN_140033f20(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0)
{
    RaceSubGraphData* item = static_cast<RaceSubGraphData*>(data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) RaceSubGraphData(aP0);
        ++item;
    }
}
}   // namespace f4m_140033f20
