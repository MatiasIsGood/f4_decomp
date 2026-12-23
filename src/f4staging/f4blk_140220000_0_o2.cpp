// src/f4staging/f4blk_140220000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140220020
namespace f4m_140220020 {
class TESFileArray;
struct TESFileContainer { const TESFileArray* array; };
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
};
template<class Interface>
class BSPointerHandleSmartPointer {
public:
    typename Interface::Object* ptr;
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSPointerHandleSmartPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrPointer;

template<class A, class B>
struct BSTTuple2 {
    A first;
    B second;
    BSTTuple2(A a, B b) : first(a), second(b) {}
};
template<class A, class B, class C>
struct BSTTuple3 : BSTTuple2<A, B> {
    C third;
    BSTTuple3(A a, B b, C c) : BSTTuple2<A, B>(a, b), third(c) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};
typedef BSTTuple3<TESObjectREFR*, float, unsigned> Entry;
template<> template<>
// src: PC_PDB_2019 0x140220020
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<RefrPointer, float, int>(
    unsigned aiStartIndex, unsigned aiCount, RefrPointer aP0, float aP1, int aP2) {
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0.ptr, aP1, aP2);
}
}   // namespace f4m_140220020

// @f4 0x140220180
namespace f4m_140220180 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140220180Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140220180Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140220180Iterator {
public:
    explicit Unknown140220180Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140220180Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140220180Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140220180Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140220180Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140220180Item* T;

    Unknown140220180Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140220180Iterator<const T>(first);
    }
    Unknown140220180Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140220180Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140220180Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140220180Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_14024cb10(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140220180(const Unknown140220180Array* source, Unknown140220180Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_14024cb10(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140220180

// @f4 0x140220310
namespace f4m_140220310 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140220310Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140220310Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESBoundObject;

// An object and a count.  src: PC_PDB_2019 0x140220310 (BSTTuple<TESBoundObject*, unsigned int>)
struct Unknown140220310Tuple {
    Unknown140220310Tuple(const Unknown140220310Tuple& other) : first(other.first), second(other.second) {}
    Unknown140220310Tuple& operator=(const Unknown140220310Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    TESBoundObject* first;
    uint32_t second;
};

// A position in an array.
class Unknown140220310Iterator {
public:
    explicit Unknown140220310Iterator(const Unknown140220310Tuple* item) : item(item) {}
    const Unknown140220310Tuple& operator*() const { return *item; }
    Unknown140220310Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140220310Iterator& other) const { return item != other.item; }

    const Unknown140220310Tuple* item;
};

class Unknown140220310Array;

bool FUN_14024ccc0(Unknown140220310Array* array, uint32_t size);

// A BSTArray of tuples on the heap allocator.
class Unknown140220310Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140220310Tuple& operator[](uint32_t index) { return static_cast<Unknown140220310Tuple*>(data)[index]; }
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown140220310ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArray of tuples on the scrap heap.  src: PC_PDB_2019 0x140220310
class Unknown140220310ScrapArray : public Unknown140220310ScrapAllocator, public BSTArrayBase {
public:
    Unknown140220310Iterator begin() const
    {
        const Unknown140220310Tuple* first = nullptr;
        if (size) {
            first = static_cast<const Unknown140220310Tuple*>(pBuffer);
        }
        return Unknown140220310Iterator(first);
    }
    Unknown140220310Iterator end() const
    {
        const Unknown140220310Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140220310Tuple*>(pBuffer) + size;
        }
        return Unknown140220310Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_140220310(Unknown140220310Array& arDestArray) const;
};

// src: PC_PDB_2019 0x140220310
bool Unknown140220310ScrapArray::FUN_140220310(Unknown140220310Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        FUN_14024ccc0(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown140220310Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown140220310Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140220310Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown140220310Tuple));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown140220310Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140220310

// @f4 0x1402204a0
namespace f4m_1402204a0 {
class bhkNPCollisionObject;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402204a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1402204a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>.
class Unknown1402204a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkNPCollisionObject*,BSTArrayHeapAllocator>::SetSize)
    bool FUN_14024cba0(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown1402204a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            bhkNPCollisionObject** pSlot = static_cast<bhkNPCollisionObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown1402204a0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return FUN_141b10f40(this, functor, capacity, auiSize, sizeof(bhkNPCollisionObject*));
        }
        return true;
    }
    bhkNPCollisionObject*& operator[](uint32_t auiIndex) { return static_cast<bhkNPCollisionObject**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1402204a0
class Unknown1402204a0Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkNPCollisionObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkNPCollisionObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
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

        bhkNPCollisionObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkNPCollisionObject** pPos = pCurrAddPos;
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
    bool FUN_1402204a0(Unknown1402204a0Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown1402204a0Arena::FUN_1402204a0(Unknown1402204a0Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.FUN_14024cba0(Size);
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
}   // namespace f4m_1402204a0

// @f4 0x140220720
namespace f4m_140220720 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220720(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key, uint32_t start, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220720

// @f4 0x140220770
namespace f4m_140220770 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220770(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220770

// @f4 0x1402207c0
namespace f4m_1402207c0 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1402207c0(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402207c0

// @f4 0x140220810
namespace f4m_140220810 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220810(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220810

// @f4 0x140220860
namespace f4m_140220860 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220860(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220860

// @f4 0x1402208b0
namespace f4m_1402208b0 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1402208b0(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402208b0

// @f4 0x140220900
namespace f4m_140220900 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220900(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220900

// @f4 0x140220950
namespace f4m_140220950 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220950(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220950

// @f4 0x1402209a0
namespace f4m_1402209a0 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1402209a0(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402209a0

// @f4 0x1402209f0
namespace f4m_1402209f0 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1402209f0(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402209f0

// @f4 0x140220a40
namespace f4m_140220a40 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220a40(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220a40

// @f4 0x140220a90
namespace f4m_140220a90 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220a90(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220a90

// @f4 0x140220ae0
namespace f4m_140220ae0 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220ae0(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220ae0

// @f4 0x140220b30
namespace f4m_140220b30 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220b30(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220b30

// @f4 0x140220b80
namespace f4m_140220b80 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220b80(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key, uint32_t start, BSTEventSinkPickRefUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220b80

// @f4 0x140220bd0
namespace f4m_140220bd0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220bd0(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220bd0

// @f4 0x140220c20
namespace f4m_140220c20 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTEventSink<Workshop::PlacementStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PlacementStatusEvent* a, const BSTEventSinkWorkshop_PlacementStatusEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220c20(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key, uint32_t start, BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220c20

// @f4 0x140220c70
namespace f4m_140220c70 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220c70(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220c70

// @f4 0x140220cc0
namespace f4m_140220cc0 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent>*, BSTEventSink<Workshop::PowerOffEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOffEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOffEvent* a, const BSTEventSinkWorkshop_PowerOffEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220cc0(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key, uint32_t start, BSTEventSinkWorkshop_PowerOffEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220cc0

// @f4 0x140220d10
namespace f4m_140220d10 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220d10(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220d10

// @f4 0x140220d60
namespace f4m_140220d60 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent>*, BSTEventSink<Workshop::PowerOnEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOnEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOnEvent* a, const BSTEventSinkWorkshop_PowerOnEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220d60(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key, uint32_t start, BSTEventSinkWorkshop_PowerOnEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220d60

// @f4 0x140220db0
namespace f4m_140220db0 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220db0(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220db0

// @f4 0x140220e00
namespace f4m_140220e00 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTEventSink<Workshop::WorkshopModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_WorkshopModeEvent* a, const BSTEventSinkWorkshop_WorkshopModeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220e00(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key, uint32_t start, BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220e00

// @f4 0x140220e50
namespace f4m_140220e50 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220e50(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220e50

// @f4 0x140220ea0
namespace f4m_140220ea0 {
int32_t FUN_140220ea0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140220ea0

// @f4 0x140220ef0
namespace f4m_140220ef0 {
// A table of 64-bit values.  src: reasoned name
struct LookupTable {
    void* unknown00;             // 0x00
    uint64_t* values;            // 0x08
    unsigned char unknown10[8];  // 0x10
    uint32_t count;              // 0x18
};

// Finds the index of the value, or -1.  src: reasoned name
int32_t LookupTable_FindIndex(LookupTable* table, const uint64_t* value)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < table->count; ++i) {
        if (index != -1)
            break;
        if (table->values[i] == *value)
            index = i;
    }
    return index;
}
}   // namespace f4m_140220ef0

// @f4 0x140220f40
namespace f4m_140220f40 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<PowerUtils::PowerGrid*, PowerUtils::PowerGrid*>: tells whether two items are the same.
struct PowerUtils_PowerGridEqualFunctor {
    bool operator()(const PowerUtils_PowerGrid* a, const PowerUtils_PowerGrid* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140220f40(PowerUtils_PowerGridPtrArray& array, PowerUtils_PowerGrid*& key, uint32_t start, PowerUtils_PowerGridEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<PowerUtils_PowerGrid**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220f40

// @f4 0x140220f90
namespace f4m_140220f90 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140220f90(PowerUtils_PowerGridPtrArray& array, PowerUtils_PowerGrid*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<PowerUtils_PowerGrid**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140220f90

// @f4 0x140220fe0
namespace f4m_140220fe0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140220fe0 {
    void* items[32];
    PointerBlock140220fe0* next;
};

struct SegmentIterator140220fe0 {
    void** current;
    PointerBlock140220fe0* block;

    SegmentIterator140220fe0(void** position, PointerBlock140220fe0* owner) : current(position), block(owner) {}
    SegmentIterator140220fe0(const SegmentIterator140220fe0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140220fe0 {
    void* unk00;
    PointerBlock140220fe0* readBlock;
    void* unk10;
    PointerBlock140220fe0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140220fe0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140220fe0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140220fe0(Normalize(writeCursor), 0)
                                         : SegmentIterator140220fe0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140220fe0(SegmentedPointerArray140220fe0* array, void* const* value)
{
    int index = 0;
    SegmentIterator140220fe0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140220fe0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140220fe0
