// src/f4staging/f4blk_1400a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"

// @f4 0x1400a4090
namespace f4m_1400a4090 {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void FUN_1400a40f0(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void FUN_141b138c0(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void FUN_1400a4090(NodeContainer* container, void* context, bool releaseNodes)
{
	FUN_1400a40f0(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			FUN_141b138c0(container, current);
		}
	}
	container->count = 0;
}
}   // namespace f4m_1400a4090

// @f4 0x1400a40f0
namespace f4m_1400a40f0 {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void FUN_141b138c0(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int FUN_1400a40f0(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        FUN_1400a40f0(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      FUN_1400a40f0(pool, cursor, context, release);
    }
    if (release) {
      FUN_141b138c0(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace f4m_1400a40f0

// @f4 0x1400a41d0
namespace f4m_1400a41d0 {
class BSTArrayBase {
public:
    uint32_t size;
};

extern "C" void FUN_141b10d10(BSTArrayBase* arrayBase,
                              void* data,
                              uint32_t dstIndex,
                              uint32_t srcIndex,
                              uint32_t count,
                              uint32_t elemSize);

struct HandleRefObject {
    void* vtable;
    uint32_t refCountAndHandle;
};

struct HandleEntry {
    uint32_t flags;
    HandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

struct ObjectRefHandle {
    uint32_t handle;

    bool IsValid() const {
        uint32_t h = handle;
        uint32_t index = h & 0x1FFFFFu;
        const HandleEntry& entry = DAT_1438cd030[index];
        if ((entry.flags & (1u << 26)) != 0 && ((entry.flags ^ h) & 0x03E00000u) == 0) {
            return (entry.object->refCountAndHandle >> 11) == index;
        }
        return false;
    }
};

struct HandleListEntry {
    uint64_t key;
    ObjectRefHandle handle;
    uint32_t flags;
};

struct InvalidHandlePredicate {
    bool operator()(const HandleListEntry& entry) const {
        return !entry.handle.IsValid();
    }
};

template <class T>
class BSTSmallArray {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        T* heapData;
        T localData[1];
    };
    BSTArrayBase base;

    class Iterator {
    public:
        T* ptr;

        explicit Iterator(T* p) : ptr(p) {}
        Iterator(BSTSmallArray* arr, bool isEnd) {
            if (arr->base.size == 0) {
                ptr = nullptr;
            } else {
                ptr = isEnd ? (arr->Data() + arr->base.size) : arr->Data();
            }
        }
        ~Iterator() {}

        bool operator!=(const Iterator& rhs) const {
            return ptr != rhs.ptr;
        }

        Iterator& operator++() {
            ++ptr;
            return *this;
        }

        T& operator*() const {
            return *ptr;
        }
    };

    __forceinline T* Data() {
        return isLocal ? localData : heapData;
    }

    __forceinline void Clear() {
        if (Data()) {
            base.size = 0;
        }
    }

    template <bool StopOnFirst>
    __forceinline void RemoveIfImpl(InvalidHandlePredicate pred, bool unordered) {
        Iterator it(this, false);
        bool done = false;
        while (!done && it != Iterator(this, true)) {
            if (pred(*it)) {
                if (unordered) {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    uint32_t tailCount = base.size - idx - 1;
                    uint32_t moveCount = (tailCount < 1) ? tailCount : 1;
                    uint32_t srcIdx = base.size - moveCount;
                    FUN_141b10d10(&base, Data(), idx, srcIdx, moveCount, sizeof(T));
                    --base.size;
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                } else {
                    uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
                    if (base.size == 1) {
                        Clear();
                    } else {
                        uint32_t moveCount = base.size - idx - 1;
                        FUN_141b10d10(&base, Data(), idx, idx + 1, moveCount, sizeof(T));
                        --base.size;
                    }
                    it.ptr = (base.size == 0) ? nullptr : (Data() + idx);
                }
                if (StopOnFirst) {
                    done = true;
                }
            } else {
                ++it;
            }
        }
    }

    // BSTSmallArray<T, 1>::RemoveIf  // src: reasoned
    void FUN_1400a41d0(InvalidHandlePredicate pred, bool unordered);
};

template <>
void BSTSmallArray<HandleListEntry>::FUN_1400a41d0(InvalidHandlePredicate pred, bool unordered) {
    RemoveIfImpl<false>(pred, unordered);
}
}   // namespace f4m_1400a41d0

// @f4 0x1400a48b0
namespace f4m_1400a48b0 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void FUN_1400a48b0(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a48b0

// @f4 0x1400a48e0
namespace f4m_1400a48e0 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void FUN_1400a48e0(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a48e0

// @f4 0x1400a4910
namespace f4m_1400a4910 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void FUN_1400a4910(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a4910

// @f4 0x1400a4940
namespace f4m_1400a4940 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void FUN_1400a4940(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a4940

// @f4 0x1400a4970
namespace f4m_1400a4970 {
class Actor;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class ExtraFollower {
public:
    struct FollowerInfo {
        ActorHandle hActor;
        float fIntendedFollowDistance;
    };
};
typedef ExtraFollower::FollowerInfo FollowerInfo;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1400a4970
void BSTArray<FollowerInfo, BSTArrayHeapAllocator>::ConstructItems<const FollowerInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const FollowerInfo& aP0)
{
    FollowerInfo* next = static_cast<FollowerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) FollowerInfo(aP0);
}
}   // namespace f4m_1400a4970

// @f4 0x1400a4b90
namespace f4m_1400a4b90 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400a4b90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1400a4b90Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A follower: its actor handle and how far behind it intends to follow.  src: PC_PDB_2019 ExtraFollower::FollowerInfo
struct FollowerInfo {
    FollowerInfo(const FollowerInfo& other) : hActor(other.hActor), fIntendedFollowDistance(other.fIntendedFollowDistance) {}
    FollowerInfo& operator=(const FollowerInfo& other)
    {
        hActor = other.hActor;
        fIntendedFollowDistance = other.fIntendedFollowDistance;
        return *this;
    }

    uint32_t hActor;
    float fIntendedFollowDistance;
};

// A position in the array.
class Unknown1400a4b90Iterator {
public:
    explicit Unknown1400a4b90Iterator(FollowerInfo* item) : item(item) {}
    FollowerInfo& operator*() const { return *item; }
    Unknown1400a4b90Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1400a4b90Iterator& other) const { return item != other.item; }

    FollowerInfo* item;
};

class Unknown1400a4b90Array;

bool FUN_1400b62c0(Unknown1400a4b90Array* array, uint32_t size);

// A BSTArray of followers on the heap allocator.  src: PC_PDB_2019 0x1400a4b90
class Unknown1400a4b90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1400a4b90Iterator begin()
    {
        FollowerInfo* first = nullptr;
        if (size) {
            first = static_cast<FollowerInfo*>(data);
        }
        return Unknown1400a4b90Iterator(first);
    }
    Unknown1400a4b90Iterator end()
    {
        FollowerInfo* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<FollowerInfo*>(data) + size;
        }
        return Unknown1400a4b90Iterator(last);
    }

    FollowerInfo& operator[](uint32_t index) { return static_cast<FollowerInfo*>(data)[index]; }

    // Copies every item of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1400a4b90(Unknown1400a4b90Array& arDestArray);
};

// src: PC_PDB_2019 0x1400a4b90
bool Unknown1400a4b90Array::FUN_1400a4b90(Unknown1400a4b90Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_1400b62c0(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1400a4b90Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(FollowerInfo))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1400a4b90Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(FollowerInfo));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) FollowerInfo(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1400a4b90

// @f4 0x1400a4d20
namespace f4m_1400a4d20 {
void FUN_1400a3e70(void*, void*);
void FUN_1400b1ec0(void*, int);

void FUN_1400a4d20(void* apArg1, void* apArg2)
{
    FUN_1400b1ec0(apArg2, 0);
    FUN_1400a3e70(apArg1, apArg2);
}
}   // namespace f4m_1400a4d20

// @f4 0x1400a4d50
namespace f4m_1400a4d50 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};

template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1400a4d50
template <>
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(SubgraphHandle)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1400a4d50

// @f4 0x1400a4ed0
namespace f4m_1400a4ed0 {
// src: PC_PDB_2019 0x1400a4ed0
// BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>
// (Shared/ExtraData/ExtraDataList.cpp): empties the destination arena, then appends this array's strings to it.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a queue of T kept in pages of N items)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];      // 000
        Page* pNext;     // N * sizeof(T)
    };

    __forceinline void Clear()
    {
        while (Size) {
            ((T*)pCurrHeadPos)->~T();
            Page* pPage = pHead;
            pCurrHeadPos += sizeof(T);
            if (pCurrHeadPos >= (char*)&pPage->pNext)
                ReleaseHeadPage(pPage);
            --Size;
        }
        while (pHead)
            ReleaseHeadPage(pHead, pHead->pNext);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

private:
    void ReleaseHeadPage(Page* pPage)
    {
        ReleaseHeadPage(pPage, pPage->pNext);
    }

    void ReleaseHeadPage(Page* pPage, Page* pNext)
    {
        if (pPage == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        pPage->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }

public:
    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int N>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int N>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const
    {
        arDestObjectArena.Clear();
        return AppendTo(arDestObjectArena);
    }
};

template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const;
}   // namespace f4m_1400a4ed0

// @f4 0x1400a4fd0
namespace f4m_1400a4fd0 {
class NiAVObject;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400a4fd0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1400a4fd0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<NiAVObject*, BSTArrayHeapAllocator>.
class Unknown1400a4fd0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<NiAVObject*,BSTArrayHeapAllocator>::SetSize)
    bool FUN_1400b60b0(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(NiAVObject* const& item)
    {
        Unknown1400a4fd0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(NiAVObject*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiAVObject** pSlot = static_cast<NiAVObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown1400a4fd0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return FUN_141b10f40(this, functor, capacity, auiSize, sizeof(NiAVObject*));
        }
        return true;
    }
    NiAVObject*& operator[](uint32_t auiIndex) { return static_cast<NiAVObject**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1400a4fd0
class Unknown1400a4fd0Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        NiAVObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(NiAVObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        NiAVObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            NiAVObject** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        NiAVObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        NiAVObject** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool FUN_1400a4fd0(Unknown1400a4fd0Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    NiAVObject** pCurrAddPos;
    NiAVObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown1400a4fd0Arena::FUN_1400a4fd0(Unknown1400a4fd0Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.FUN_1400b60b0(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400a4fd0
