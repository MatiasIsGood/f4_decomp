// src/f4staging/f4blk_1412c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1412cd160
namespace f4m_1412cd160 {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct BSAnimationGraphEvent;
class ScrapHeap;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) { if (apPtr) _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); return apPtr; }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager<T>::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* const& source = aRhs.pPtr;
        T* pNew = source;
        T* pOld = pPtr;
        if (source != pOld)
        {
            if (pNew) RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    ScrapHeap* uiUnknown00;   // meaning unknown
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        char uiUnknown00[sizeof(T) * N];   // meaning unknown. Storage for N objects constructed by Add
        Page* uiUnknown100;   // meaning unknown
    };

    unsigned int Add(const T& aItem)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(aItem);
        return Size - 1;
    }

private:
    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->uiUnknown00 + sizeof(pCurr->uiUnknown00))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->uiUnknown100;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->uiUnknown100 = 0;
                *ppTail = pPage;
                ppTail = &pPage->uiUnknown100;
            }
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        ++Size;
        char* pSlot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pSlot;
    }

    Page* pHead;           // +08
    Page** ppTail;         // +10
    Page* pCurr;           // +18
    Page* pAvail;          // +20
    char* pCurrAddPos;     // +28
    char* pCurrHeadPos;    // +30
    unsigned int Size;     // +38
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    bool empty() const { return uiSize == uiFree; }
    unsigned int size() const { return uiSize - uiFree; }
    unsigned int QSize() const { return uiSize; }

    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    entry_type* pTerminator;                   // +10
};

namespace GameScript { namespace { class CleanupCallbacksFunctor; } }

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct Iterator
    {
        static bool IsEmptySlot(const entry_type* apEntry, const entry_type* apLast) { return apEntry < apLast && !apEntry->pNext; }
        Iterator() : uiUnknown00(0), uiUnknown08(0) {}
        Iterator(entry_type* apTable, unsigned int auiSize)
        {
            entry_type* pFirst = 0;
            entry_type* pLast = 0;
            if (apTable)
            {
                pLast = apTable + auiSize;
                pFirst = apTable;
                while (IsEmptySlot(pFirst, pLast))
                    ++pFirst;
            }
            uiUnknown00 = pFirst;
            uiUnknown08 = pLast;
        }
        Iterator& operator=(const Iterator& aRhs)
        {
            if (this != &aRhs)
            {
                uiUnknown00 = aRhs.uiUnknown00;
                uiUnknown08 = aRhs.uiUnknown08;
            }
            return *this;
        }
        Iterator& operator++()
        {
            while (++uiUnknown00 < uiUnknown08 && !uiUnknown00->pNext)
            {
            }
            return *this;
        }
        bool operator!=(const Iterator& aRhs) const { return uiUnknown00 != aRhs.uiUnknown00; }
        entry_type* operator->() const { return uiUnknown00; }

        entry_type* uiUnknown00;   // meaning unknown
        entry_type* uiUnknown08;   // meaning unknown
    };

protected:
    Iterator RemoveAtImpl(const Iterator& curr)
    {
        entry_type* pEntry = curr.uiUnknown00;
        entry_type* pNextPos = pEntry;
        if (pEntry)
        {
            entry_type* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pTerminator)
                {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->Key, 0);
                    entry_type* pPrev = &pTable[uiHash & (this->uiSize - 1)];
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = this->pTerminator;
                    }
                    pNext = pEntry;
                    ++pNextPos;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pNextPos;
                }
                pNext->~entry_type();
                ++this->uiFree;
            }
            while (Iterator::IsEmptySlot(pNextPos, curr.uiUnknown08))
                ++pNextPos;
        }
        Iterator result;
        result.uiUnknown00 = pNextPos;
        result.uiUnknown08 = curr.uiUnknown08;
        return result;
    }

    friend class GameScript::CleanupCallbacksFunctor;
    template <class Functor> void ConditionalRemoveImpl(Functor& aFunctor);
    template <class Functor> void ConditionalRemoveImpl(const Functor& aFunctor);

    entry_type* pTable;                        // +20
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();

        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        void IncRef();
        unsigned int DecRef();
    };
}

namespace BSContainer { enum ForEachResult : int; }

namespace GameScript
{
    namespace Internal
    {
        class CallbackList;

        class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
        {
        public:
            virtual ~AnimationCallbacks();
            unsigned int uiFormID;

            BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kCallbackList;
        };
    }

    namespace
    {
        class CleanupListFunctor
        {
        public:
            BSScript::Object* uiUnknown00;   // meaning unknown
        };
    }
}

// Defined elsewhere in this unit.
template <>
template <>
void BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >::BSTScatterTableBase::ConditionalRemoveImpl<
    GameScript::CleanupListFunctor>(const GameScript::CleanupListFunctor& aFunctor);

namespace GameScript
{
    namespace
    {
        class CleanupCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks>& rValue, bool& bRemove)
            {
                const auto pCallbacks = rValue.pPtr;
                {
                    const auto pObject = uiUnknown40.pPtr;
                    const CleanupListFunctor kListFunctor = { pObject };
                    if (pObject)
                        pObject->IncRef();
                    pCallbacks->kCallbackList.ConditionalRemoveImpl(kListFunctor);
                    if (pObject && !pObject->DecRef())
                        delete pObject;
                }
                const auto& rTable = rValue.pPtr->kCallbackList;
                if (rTable.size() == 0)
                {
                    uiUnknown00.Add(rValue);
                    bRemove = true;
                }
                else
                {
                    bRemove = false;
                }
                return static_cast<BSContainer::ForEachResult>(1);
            }

            BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32> uiUnknown00;   // meaning unknown
            BSTSmartPointer<BSScript::Object> uiUnknown40;   // meaning unknown
        };
    }
}

typedef BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage> CallbacksEntry;
typedef BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<CallbacksEntry>, 8> CallbacksTraits;

// src: PC_PDB_2019 0x1412cd160
template <>
template <>
void BSTScatterTableBase<CallbacksTraits>::ConditionalRemoveImpl(GameScript::CleanupCallbacksFunctor& aFunctor)
{
    Iterator curr(pTable, uiSize);
    Iterator last;
    last.uiUnknown00 = pTable ? pTable + uiSize : 0;
    last.uiUnknown08 = last.uiUnknown00;
    while (curr != last)
    {
        bool bRemove = false;
        aFunctor(curr->Key, curr->Value, bRemove);
        if (bRemove)
        {
            curr = RemoveAtImpl(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_1412cd160

// @f4 0x1412cd450
namespace f4m_1412cd450 {
namespace GameScript {
namespace Internal {
struct CallbackList {
    volatile long uiRefCount;
    char pad04[0x1c];
    long kLatentCallbacks_iSize;
    char pad24[0x10];
    unsigned int kEventCallbacks_uiSize;
    unsigned int kEventCallbacks_uiFree;
};
}
}

using GameScript::Internal::CallbackList;

void FUN_1412d36d0(CallbackList* list, const void* targetObj);
void FUN_141b10830(unsigned int& hash, const void* data, unsigned int seed);
void* FUN_1412d1420(CallbackList* list, unsigned int flags);
void FUN_141b41e60(BSFixedString* str);
void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);

struct CallbackPtr {
    CallbackList* pObject;

    CallbackPtr& operator=(const CallbackPtr& rhs) {
        CallbackList* pNew = rhs.pObject;
        CallbackList* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                FUN_1412d1420(pOld, 1);
        }
        return *this;
    }

    void Release() {
        CallbackList* pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            FUN_1412d1420(pOld, 1);
    }
};

struct CleanupListFunctor {
    void* spTargetObj;

    unsigned int operator()(const BSFixedString&, CallbackPtr& value, bool& bShouldDelete) const {
        FUN_1412d36d0(value.pObject, &spTargetObj);
        CallbackList* list = value.pObject;
        if (list->kLatentCallbacks_iSize == 0 && (list->kEventCallbacks_uiSize - list->kEventCallbacks_uiFree) == 0)
            bShouldDelete = true;
        return 1;
    }
};

struct CallbackEntry {
    BSFixedString key;
    CallbackPtr value;
    CallbackEntry* next;
};

struct ScatterCursor {
    CallbackEntry* p;
    CallbackEntry* limit;
    ScatterCursor() : p(0), limit(0) {}
};

static inline bool IsEmpty(CallbackEntry* p, CallbackEntry* end) {
    return p < end && !p->next;
}

static inline CallbackEntry* Seek(CallbackEntry* p, CallbackEntry* end) {
    while (IsEmpty(p, end))
        ++p;
    return p;
}

struct CallbackScatterTable {
    unsigned int policy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    CallbackEntry* sentinel;
    void* allocator;
    CallbackEntry* pTable;

    void FUN_1412cd450(const CleanupListFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412cd450
void CallbackScatterTable::FUN_1412cd450(const CleanupListFunctor& aFunctor) {
    CallbackEntry* first = 0;
    CallbackEntry* bound = 0;
    if (pTable) {
        bound = pTable + capacity;
        first = Seek(pTable, bound);
    }
    ScatterCursor iter;
    iter.p = first;
    iter.limit = bound;
    CallbackEntry*& curr = iter.p;
    CallbackEntry* limit = iter.limit;
    CallbackEntry* end = pTable ? pTable + capacity : 0;

    while (curr != end) {
        bool bShouldDelete = false;
        aFunctor(curr->key, curr->value, bShouldDelete);
        if (bShouldDelete) {
            CallbackEntry* following = curr;
            if (curr) {
                CallbackEntry* next = curr->next;
                if (next) {
                    CallbackEntry* removed;
                    if (next == sentinel) {
                        unsigned int hash;
                        FUN_141b10830(hash, curr->key.pData, 0);
                        CallbackEntry* chain = pTable + (hash & (capacity - 1));
                        if (chain != curr) {
                            while (chain->next != curr)
                                chain = chain->next;
                            chain->next = sentinel;
                        }
                        removed = curr;
                    } else {
                        FUN_141b41ed0(&curr->key, &next->key);
                        curr->value = next->value;
                        curr->next = next->next;
                        removed = next;
                        if (next >= curr)
                            goto clearEntry;
                    }
                    ++following;
                clearEntry:
                    removed->next = 0;
                    removed->value.Release();
                    FUN_141b41e60(&removed->key);
                    ++freeCount;
                }
                following = Seek(following, limit);
            }
            curr = following;
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace f4m_1412cd450

// @f4 0x1412cd650
namespace f4m_1412cd650 {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// One array element: a 32-bit value and a string.  src: reasoned name
struct ArrayElement {
    ArrayElement(const ArrayElement& other) : value(other.value), text(other.text) {}

    uint32_t value;       // +0x00
    char pad04[4];        // +0x04
    BSFixedString text;   // +0x08
};

// The array that receives the elements.  src: reasoned name
struct ElementArray {
    ArrayElement* data;  // +0x00
};

// Fills count elements from the given value.  src: reasoned name
void FillElements(ElementArray* self, uint32_t index, uint32_t count, const ArrayElement* value)
{
    ArrayElement* dest = &self->data[index];
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (dest != NULL)
            new (dest) ArrayElement(*value);
        ++dest;
    } while (--remaining != 0);
}
}   // namespace f4m_1412cd650

// @f4 0x1412cd6f0
namespace f4m_1412cd6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8e138[];

void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);
void* FUN_141b0e470(void*);
void FUN_141b41d70(void*, void*);
void* FUN_141b13f70(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct AnimationEventArguments {
    void* pSender;
    void* sEventName;
    void* rVM;
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

struct Object3 {
    virtual void vf0();
    virtual void* vf1(ReturnedFunction*);
    virtual void vf2();
    virtual void* vf3();
    virtual void vf4(void*);
};

static inline Object3* ConstructImpl(Object3* impl, AnimationEventArguments* tmp)
{
    ((void**)impl)[0] = (void*)DAT_142d8e138;
    ((void**)impl)[1] = tmp->pSender;
    FUN_141b41d70((uint8_t*)impl + 0x10, &tmp->sEventName);
    ((void**)impl)[3] = tmp->rVM;
    return impl;
}

ReturnedFunction FUN_1412cd6f0(AnimationEventArguments&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    AnimationEventArguments tmp;
    FunctionStorage storage;

    zero.value = 0;

    tmp.pSender = arFunctor.pSender;
    FUN_141b41d70(&tmp.sEventName, &arFunctor.sEventName);
    tmp.rVM = arFunctor.rVM;

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = FUN_141b0e470(DAT_1438cc980);
    Object3* mem = (Object3*)FUN_141b13f70(heap, 0x28, 8);
    Object3* impl = mem ? ConstructImpl(mem, &tmp) : 0;

    FUN_141b41e60(&tmp.sEventName);

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (Object3*)&storage) {
        void* moved = impl->vf1(&result);
        result.p18 = (__int64)moved;
        impl->vf4(0);
        return result;
    }

    result.p18 = (__int64)impl;
    return result;
}
}   // namespace f4m_1412cd6f0

// @f4 0x1412cd880
namespace f4m_1412cd880 {
// For every non-null element of the array: records that one was seen and calls FUN_1404338f0 with the captured
// argument. Returns 1. Real name unknown.

struct Element1412cd880;
void FUN_1404338f0(Element1412cd880* element, void* argument);

struct ScrapArray1412cd880
{
    Element1412cd880** begin() { Element1412cd880** p = 0; if (size) p = data; return p; }
    Element1412cd880** end() { Element1412cd880** p = 0; if (size) p = data + size; return p; }

    void* heap;                  // 00
    Element1412cd880** data;     // 08
    uint32_t capacity;           // 10
    uint32_t unk14;              // 14
    uint32_t size;               // 18
};

struct Captures1412cd880
{
    bool* found;
    void* argument;
};

int FUN_1412cd880(ScrapArray1412cd880& elements, const Captures1412cd880& captures)
{
    for (Element1412cd880** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        Element1412cd880* element = *it;
        if (element) {
            *captures.found = true;
            FUN_1404338f0(element, captures.argument);
        }
    }
    return 1;
}
}   // namespace f4m_1412cd880

// @f4 0x1412cd8f0
namespace f4m_1412cd8f0 {
class Visitor;

extern "C" void FUN_1404338f0(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t FUN_1412cd8f0(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_1412cd8f0(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_1404338f0(item, visitor);
    }
    return 1;
}
}   // namespace f4m_1412cd8f0

// @f4 0x1412cd950
namespace f4m_1412cd950 {
class Visitor;

extern "C" void FUN_140433d30(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t FUN_1412cd950(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_1412cd950(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_140433d30(item, visitor);
    }
    return 1;
}
}   // namespace f4m_1412cd950

// @f4 0x1412cd9e0
namespace f4m_1412cd9e0 {
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback>,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::SaveArrayFunctor<...> >
// src: PC_PDB_2019 0x1412cd9e0
class BSStorage;
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {
namespace Internal {
class LatentAnimationCallback
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

template <class T> class SaveArrayFunctor_1412cd9e0
{
public:
    bool bSuccess;
    BSStorage* pStorage;
    BSContainer::ForEachResult operator()(const T& akItem)
    {
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback> CallbackPtr_1412cd9e0;

struct CallbackArray_1412cd9e0
{
    CallbackPtr_1412cd9e0* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    const CallbackPtr_1412cd9e0* begin() const { return uiSize == 0 ? NULL : pData; }
    const CallbackPtr_1412cd9e0* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult FUN_1412cd9e0(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr_1412cd9e0>& functor) const;
};

BSContainer::ForEachResult CallbackArray_1412cd9e0::FUN_1412cd9e0(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr_1412cd9e0>& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const CallbackPtr_1412cd9e0* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1412cd9e0

// @f4 0x1412cdab0
namespace f4m_1412cdab0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
}

namespace GameScript {
namespace Internal {
// A script's animation event callback.  src: RTTI
class AnimationEventCallback;
}
}

// A hash table: script objects to animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimEventTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412cdab0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimEventTable::FUN_1412cdab0<BSContainer::ForEachResult(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&)>(BSContainer::ForEachResult (&functor)(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdab0

// @f4 0x1412cdb50
namespace f4m_1412cdb50 {
// One slot of a scatter table: key, value and the chain link (null when the slot is free).
template <class Value>
struct ScatterEntry_1412cdb50 {
    uint64_t key;
    Value* value;
    ScatterEntry_1412cdb50* next;
};

// Walks the occupied slots of a scatter table.
template <class Value>
struct ScatterIterator_1412cdb50 {
    typedef ScatterEntry_1412cdb50<Value> Entry;

    ScatterIterator_1412cdb50(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    ScatterIterator_1412cdb50& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }
    Entry* operator->() const { return current; }

    Entry* current;
    Entry* end;
};

template <class Value>
struct ScatterTable_1412cdb50 {
    typedef ScatterEntry_1412cdb50<Value> Entry;
    typedef ScatterIterator_1412cdb50<Value> Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Item_1412cdb50;

// The four values handed to every item.
struct Visitor_1412cdb50 {
    uint64_t arg0;
    uint64_t arg1;
    uint64_t arg2;
    uint64_t arg3;
};

void FUN_1412c92d0(Item_1412cdb50* item, uint64_t arg0, uint64_t arg1, uint64_t arg2, uint64_t arg3);

struct Group_1412cdb50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterTable_1412cdb50<Item_1412cdb50> items;
};

// Calls FUN_1412c92d0 on every item of every group in the table.
void FUN_1412cdb50(ScatterTable_1412cdb50<Group_1412cdb50>* groups, Visitor_1412cdb50 visitor)
{
    ScatterTable_1412cdb50<Group_1412cdb50>::Iterator group = groups->begin();
    ScatterEntry_1412cdb50<Group_1412cdb50>* lastGroup = groups->end();
    for (; group != lastGroup; ++group) {
        if (group->value) {
            Visitor_1412cdb50 copy = visitor;
            ScatterTable_1412cdb50<Item_1412cdb50>& items = group->value->items;
            ScatterTable_1412cdb50<Item_1412cdb50>::Iterator item = items.begin();
            ScatterEntry_1412cdb50<Item_1412cdb50>* lastItem = items.end();
            for (; item != lastItem; ++item) {
                if (item->value) {
                    FUN_1412c92d0(item->value, copy.arg0, copy.arg1, copy.arg2, copy.arg3);
                }
            }
        }
    }
}
}   // namespace f4m_1412cdb50

// @f4 0x1412cdcf0
namespace f4m_1412cdcf0 {
extern "C" {
extern const unsigned char DAT_142c4bb83[];
void FUN_1412cdb50(void* aTable, void* aFunctor);
}

struct AnimCallbackEntry;

struct AnimationCallbacks {
    char pad[0x18];
    void* kCallbackList;
};

struct AnimCallbackEntry {
    unsigned int key;
    AnimationCallbacks* value;
    AnimCallbackEntry* next;
};

struct ScatterTable {
    char pad0[4];
    unsigned int uiSize;
    char pad8[0x18];
    AnimCallbackEntry* pTable;
};

struct IndentPrefix {
    char pad[0x40];
    const char* pString;
};

struct OuterFunctor {
    IndentPrefix* indentedPrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

struct InnerFunctor {
    const char* apLinePrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

static unsigned int GetSize(const volatile ScatterTable* table) {
    return table->uiSize;
}

static AnimCallbackEntry* TableEnd(const volatile ScatterTable* table, AnimCallbackEntry* pTable) {
    return &pTable[GetSize(table)];
}

__forceinline const char* DefaultPrefix() {
    return "";
}

static bool IsEmpty(const AnimCallbackEntry* entry, const AnimCallbackEntry* stop) {
    return entry < stop && entry->next == nullptr;
}

void FUN_1412cdcf0(const ScatterTable* aTable, const OuterFunctor* aFunctor) // src: PC_PDB_2019 0x1412cdcf0
{
    AnimCallbackEntry* pTable = aTable->pTable;
    AnimCallbackEntry* end = nullptr;
    AnimCallbackEntry* entry = end;
    AnimCallbackEntry* stop = end;

    if (aTable->pTable != nullptr) {
        entry = pTable;
        unsigned int count = aTable->uiSize;
        stop = &pTable[count];
        while (IsEmpty(entry, stop))
            ++entry;
    }
    if (pTable != nullptr) {
        unsigned int count = aTable->uiSize;
        end = &pTable[count];
    }

    while (entry != end) {
        AnimationCallbacks* callbacks = entry->value;
        if (callbacks != nullptr) {
            const char* prefix = DefaultPrefix();
            const char* customPrefix = aFunctor->indentedPrefix->pString;
            if (customPrefix != nullptr)
                prefix = customPrefix;

            InnerFunctor inner;
            inner.apLinePrefix = prefix;
            inner.aObject = aFunctor->aObject;
            inner.aScriptName = aFunctor->aScriptName;
            inner.arLogger = aFunctor->arLogger;
            FUN_1412cdb50(&callbacks->kCallbackList, &inner);
        }
        do {
            ++entry;
        } while (entry < stop && entry->next == nullptr);
    }
}
}   // namespace f4m_1412cdcf0

// @f4 0x1412cddd0
namespace f4m_1412cddd0 {
// BSTScatterTableBase<...>::ForEachImpl  // src: PC_PDB_2019 0x1412cddd0
// Walks the occupied slots of the table and appends every stored animation callback pointer to a scrap
// arena in the functor, bumping each callback's reference count. Nested in
// GameScript::AnimCallbackMgr::DropAllRunningData.

// src: PDB 1.10.155
struct AnimationCallbacks
{
    char cPad[8];
    long refCount;
};

// A counted pointer to an animation callbacks object.  src: PDB 1.10.155
struct BSTSmartPointer
{
    AnimationCallbacks* pPtr;
};

// One hash slot: the value is the callback pointer, pNext links the occupied slots.  src: PDB 1.10.155
struct BSTScatterTableEntry
{
    uint32_t uiPad0;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;
};

// A page of slot pointers handed out by the scrap allocator.  src: PDB 1.10.155
struct BSTArenaPage
{
    BSTSmartPointer Slots[32];
    BSTArenaPage* pNext;
};

// src: PDB 1.10.155
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

// src: PDB 1.10.155
struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    BSTArenaPage* pHead;
    BSTArenaPage** ppTail;
    BSTArenaPage* pCurr;
    BSTArenaPage* pAvail;
    BSTSmartPointer* pCurrAddPos;
    BSTSmartPointer* pCurrHeadPos;
    uint32_t Size;
};

// The lambda that receives each callback.  src: PDB 1.10.155
struct DropAllRunningDataFunctor
{
    BSTObjectArena* objsToDestruct;
};

// The counted, tagged base of the table.  src: PDB 1.10.155
struct BSTScatterTableKernel
{
    uint32_t uiPad0;
    uint32_t uiSize;
    char cPad[0x18];
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
    BSTScatterTableKernel kernel;
    BSTScatterTableEntry* pTable;

    void ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const;
};

// Hands a fresh 0x108-byte page off the scrap heap.
void* FUN_141b138a0(BSTObjectArenaScrapAlloc* allocator, unsigned int uiPageSize);

void BSTScatterTableBase::ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const
{
    BSTScatterTableEntry* pEntry = nullptr;
    BSTScatterTableEntry* pScanEnd = nullptr;
    BSTScatterTableEntry* pEnd;
    BSTScatterTableEntry* pTable = this->pTable;

    if (pTable != nullptr)
    {
        pEntry = pTable;
        pScanEnd = &pTable[this->kernel.uiSize];
        while (pEntry < pScanEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    if (this->pTable != nullptr)
        pEnd = &this->pTable[this->kernel.uiSize];
    else
        pEnd = nullptr;

    while (pEntry != pEnd)
    {
        BSTObjectArena* objsToDestruct = aFunctor->objsToDestruct;
        BSTArenaPage* pCurr = objsToDestruct->pCurr;
        if (pCurr == nullptr || objsToDestruct->pCurrAddPos == (BSTSmartPointer*)&pCurr->pNext)
        {
            BSTArenaPage* pAvail = objsToDestruct->pAvail;
            if (pAvail != nullptr)
                objsToDestruct->pAvail = pAvail->pNext;
            else
                pAvail = (BSTArenaPage*)FUN_141b138a0(objsToDestruct, 0x108);
            if (pAvail != nullptr)
            {
                pAvail->pNext = nullptr;
                *objsToDestruct->ppTail = pAvail;
                objsToDestruct->ppTail = &pAvail->pNext;
            }
            else
            {
                pAvail = nullptr;
            }
            objsToDestruct->pCurr = pAvail;
            objsToDestruct->pCurrAddPos = (BSTSmartPointer*)pAvail;
            if (objsToDestruct->pCurrHeadPos == nullptr)
                objsToDestruct->pCurrHeadPos = (BSTSmartPointer*)pAvail;
        }

        BSTSmartPointer* pSlot = objsToDestruct->pCurrAddPos;
        ++objsToDestruct->Size;
        objsToDestruct->pCurrAddPos = pSlot + 1;
        if (pSlot != nullptr)
        {
            pSlot->pPtr = pEntry->Value.pPtr;
            if (pEntry->Value.pPtr != nullptr)
                _InterlockedIncrement(&pEntry->Value.pPtr->refCount);
        }

        do
            ++pEntry;
        while (pEntry < pScanEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace f4m_1412cddd0

// @f4 0x1412cdf10
namespace f4m_1412cdf10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
// Writes script errors to the log.  src: RTTI
class ErrorLogger;
}

namespace GameScript {
namespace Internal {
// A script callback that waits for an animation event.  src: RTTI
class AnimationEventCallback {
public:
    // GameScript::Internal::AnimationEventCallback::DumpEventInformationToLog  // src: modding community (Buffout 4 PDB)
    void FUN_1412c92d0(char* buffer, uint64_t bufferSize, BSFixedString& name, BSScript::ErrorLogger& logger);
};
}
}

// A hash table: script objects to their animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ef3d62ce8aeebf55b75de341adafabcb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412cdf10(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ef3d62ce8aeebf55b75de341adafabcb_: writes each callback's event to the log (its type has no name in C++).
struct DumpCallbacks {
    BSContainer::ForEachResult operator()(BSScript::Object*& object, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>& callback)
    {
        if (callback) {
            callback->FUN_1412c92d0(buffer, bufferSize, name, logger);
        }
        return BSContainer::kContinue;
    }

    char* buffer;
    uint64_t bufferSize;
    BSFixedString& name;
    BSScript::ErrorLogger& logger;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::FUN_1412cdf10<DumpCallbacks>(DumpCallbacks& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdf10

// @f4 0x1412cdfc0
namespace f4m_1412cdfc0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class AnimationCallbacks {
public:
    // GameScript::Internal::AnimationCallbacks::Save  // src: modding community (Buffout 4 PDB)
    bool FUN_1412caa50(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<GameScript::Internal::AnimationCallbacks> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<uint,BSTSmartPointer<GameScr  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412cdfc0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->FUN_1412caa50(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::FUN_1412cdfc0<GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >>(GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdfc0
