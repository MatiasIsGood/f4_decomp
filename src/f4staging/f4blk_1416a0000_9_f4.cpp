// src/f4staging/f4blk_1416a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>

// @f4 0x1416a9030
namespace f4m_1416a9030 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (LoadingIdleAnimData, 40 bytes)
struct LoadingIdleAnimData
{
    ~LoadingIdleAnimData();

    char cData00[0x28];
};

// The lambda (named by the pack's callee list) that handles each loading idle; its body is not inlined.
class lambda_1cc7119b1d08ea4692e995411f8301ce
{
public:
    BSContainer::ForEachResult operator()(const LoadingIdleAnimData& arData, bool& rbRemove) const { return FUN_1416a7770(arData, rbRemove); }

    // The lambda body (not inlined in the game).
    BSContainer::ForEachResult FUN_1416a7770(const LoadingIdleAnimData& arData, bool& rbRemove) const;

    char cCaptures[0x8];
};

// Removes the elements the functor marks, until the functor stops.
// src: reasoned 0x1416a9030 (the pack names its callee <lambda_1cc7119b1d08ea4692e995411f8301ce>::operator(): this is that lambda's ConditionalRemove)
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadingIdleAnimData>::ConditionalRemove<lambda_1cc7119b1d08ea4692e995411f8301ce>(
    const lambda_1cc7119b1d08ea4692e995411f8301ce& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a9030

// @f4 0x1416a91f0
namespace f4m_1416a91f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (LoadedIdleAnimData, 40 bytes: its key at 0x20; names assumed)
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    char cData00[0x18];
    unsigned __int64 uiRequestID;   // 0x18
    const void* pAnimKey;           // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the unrequested loaded idles of one animation.
class lambda_c6e46cb0d4792d75c187bf157593daf2
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        if (arData.pAnimKey == rpAnimKey && arData.uiRequestID == 0xffffffff)
            rbRemove = true;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a91f0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_c6e46cb0d4792d75c187bf157593daf2>(
    const lambda_c6e46cb0d4792d75c187bf157593daf2& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a91f0

// @f4 0x1416a9390
namespace f4m_1416a9390 {
class BSFixedString { public: const char* text; BSFixedString(); BSFixedString& operator=(const BSFixedString&); };


struct Entry;
struct Queue;
extern void FUN_140005280(Queue*,Entry*);
struct Queue { Entry* head; Entry* tail; uint64_t state; void Push(Entry* entry) { FUN_140005280(this,entry); } };
struct Database { void Push(Entry* entry) { uint32_t s = writeBucket + 31U; Buckets[static_cast<size_t>(s) & 31U].Push(entry); }
 char streamer[0x22700]; Queue Buckets[32]; volatile unsigned writeBucket; };
extern Database* DAT_1438ccfd0;
extern bool FUN_141b6e100(Entry*);
extern void FUN_140005280(Queue*,Entry*);
struct RefObject { virtual ~RefObject(); volatile long references; };
struct SmartPtr {
    SmartPtr() : pointer(0) {}
    RefObject* pointer;
    void Assign(RefObject* next) {
        RefObject* old = pointer;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->references);
            pointer = next;
            if (old && !_InterlockedDecrement(&old->references)) delete old;
        }
    }
};
struct LoadingIdleAnimData {
    BSFixedString eventName, filename;
    mutable Entry* idle;
    SmartPtr graph, manager;
    LoadingIdleAnimData(const LoadingIdleAnimData& other) : idle(0) {
        eventName = other.eventName;
        filename = other.filename;
        Entry* incoming = other.idle;
        Entry* old = idle;
        if (incoming != old) {
            other.idle = 0;
            idle = incoming;
            if (old) {
                Database* db = DAT_1438ccfd0;
                if (FUN_141b6e100(old)) {
                    db->Push(old);
                }
            }
        }
        graph.Assign(other.graph.pointer);
        manager.Assign(other.manager.pointer);
    }
};
struct IdleArray {
    LoadingIdleAnimData* data;
    void FUN_1416a9390(unsigned start, unsigned count, const LoadingIdleAnimData& source);
};
// src: PC_PDB_2019 0x1416a9390
void IdleArray::FUN_1416a9390(unsigned start, unsigned count, const LoadingIdleAnimData& source) {
    LoadingIdleAnimData* current = data + start;
    for(unsigned i = 0; i < count; ++i, ++current)
        new(current) LoadingIdleAnimData(source);
}
}   // namespace f4m_1416a9390

// @f4 0x1416a94f0
namespace f4m_1416a94f0 {
// Constructs a run of idle animation load records in place, each from the same arguments.

// A pooled, reference-counted string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};

template <class Data, class Args>
class Entry;

// A handle to a resource entry; copying hands the entry over to the new handle.  src: PC_PDB_2019
template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(const RHandleType& other) : entry(other.Release()) {}

    EntryType* Release() const
    {
        EntryType* released = entry;
        entry = 0;
        return released;
    }

    mutable EntryType* entry;
};

}  // namespace BSResource

// The reference count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }
};

// A counted reference to an object.  src: PC_PDB_2019
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (other.object) {
            RefCountPolicy::Acquire(other.object);
        }
    }

    T* object;
};

class BShkbAnimationGraph {
public:
    uint64_t unk00;
    long refCount;
};

class BSAnimationGraphManager {
public:
    uint64_t unk00;
    long refCount;
};

typedef BSResource::RHandleType<
    BSResource::Entry<BSAnimationDBData*,
                      BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BShkbHkxDB::DBTraits> >
    AnimationDBHandle;

// An idle animation whose behavior graph is still loading.  src: PC_PDB_2019
struct LoadingIdleAnimData {
    LoadingIdleAnimData(const BSFixedString& name, const BSFixedString& path, const AnimationDBHandle& handle,
                        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph,
                        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& manager)
        : name(name), path(path), handle(handle), graph(graph), manager(manager)
    {
    }

    BSFixedString name;
    BSFixedString path;
    AnimationDBHandle handle;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> graph;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> manager;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A1, class A2, class A3, class A4, class A5>
    void ConstructItems(uint32_t index, uint32_t count, A1&& a1, A2&& a2, A3&& a3, A4&& a4, A5&& a5);
};

// src: PC_PDB_2019 0x1416a94f0
template <class T, class Allocator>
template <class A1, class A2, class A3, class A4, class A5>
void BSTArray<T, Allocator>::ConstructItems(uint32_t index, uint32_t count, A1&& a1, A2&& a2, A3&& a3, A4&& a4,
                                            A5&& a5)
{
    T* item = static_cast<T*>(this->data) + index;
    for (uint32_t i = 0; i < count; ++i, ++item) {
        new (item) T(a1, a2, a3, a4, a5);
    }
}

template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&>(
    uint32_t, uint32_t, const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
}   // namespace f4m_1416a94f0

// @f4 0x1416a95d0
namespace f4m_1416a95d0 {
class BSFixedString  // src: RTTI
{
public:
	BSFixedString(const BSFixedString& a_rhs);

	const char* data;  // 00
};

struct OwnedObject;

struct OwnedPointer
{
	OwnedPointer(OwnedPointer&& a_rhs)
	{
		OwnedObject* moved = a_rhs.ptr;
		a_rhs.ptr = 0;
		ptr = moved;
	}

	OwnedObject* ptr;
};

struct NamedEntry
{
	NamedEntry(const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value) :
		name(a_name), object(static_cast<OwnedPointer&&>(a_object)), unk10(0), index(0xFFFFFFFF), value(a_value)
	{}

	BSFixedString name;    // 00
	OwnedPointer  object;  // 08
	uint64_t      unk10;   // 10
	uint64_t      index;   // 18
	uint64_t      value;   // 20
};

struct NamedEntryArray
{
	void FUN_1416a95d0(uint32_t a_start, uint32_t a_count, const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value);

	NamedEntry* data;  // 00
};

void NamedEntryArray::FUN_1416a95d0(uint32_t a_start, uint32_t a_count, const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value)
{
	NamedEntry* entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i, ++entry)
		new (entry) NamedEntry(a_name, static_cast<OwnedPointer&&>(a_object), a_value);
}
}   // namespace f4m_1416a95d0

// @f4 0x1416a96d0
namespace f4m_1416a96d0 {
// The names of the allocation contexts are unknown.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: symbol map (BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock / Unlock)
template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockWrite(); }
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace Private
{
template <class T, class Allocator>
class RemovalArray : public ::BSTArray<T, Allocator> {
public:
    // Q14: The end iterator is rebuilt after each visit. After a fast removal,
    // the item moved into the vacated slot must be visited before advancing.
    class iterator {
    public:
        iterator(RemovalArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        iterator& operator=(const iterator& other)
        {
            if (this != &other)
                ptr = other.ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };

    void DestructItems(uint32_t index, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            (static_cast<T*>(this->data) + index + i)->~T();
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        DestructItems(index, count);
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it(this, 0);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != iterator(this, size) && result == BSContainer::Continue) {
            bool bShouldDelete = false;
            result = aFunctor(*it.ptr, bShouldDelete);
            if (bShouldDelete) {
                uint32_t index;
                if (abRemoveFast) {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveFast(index, 1);
                    it = iterator(this, index);
                } else {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveAt(index, 1);
                    it = iterator(this, index);
                }
            } else {
                it.ptr++;
            }
        }
    }
};
}

class BShkbAnimationGraph;
class BSAnimationGraphChannel;
class BSAnimationGraphEvent;
class hkbVariableValue;
struct AnimVariableCacheInfo;

// src: PC_PDB_2019 BSAnimationGraphManager and bssystem/bstsmartpointer.h
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template<class T>
class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
public:
    T* pPtr;
};

// src: PC_PDB_2019 LoadedIdleAnimData (40 bytes)
struct LoadedIdleAnimData {
    ~LoadedIdleAnimData();

    BSFixedString AnimationFilename;       // +0x00
    void* IdleHandle;                      // +0x08 BSResource::RHandleType<...>
    void* spBindingWithTriggers;           // +0x10 hkRefPtr<hkbAnimationBindingWithTriggers>
    uint64_t uiTemplate;                   // +0x18
    const uint64_t uiAnimationGraph;       // +0x20
};

// src: symbol map (AnimationFileManagerSingleton::LoadedHandleAndBindingA, AnimationFileManagerSingleton::LoadedIdleLock)
extern Private::RemovalArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;

// The closure of the lambda that removes the loaded idles bound to a graph; captures by reference.
struct lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b {
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const;
};

struct LoadedIdleGraphMatch {
    bool& rbFound;
    const BSTSmartPointer<BShkbAnimationGraph>& rGraph;
    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& abDelete) const
    {
        abDelete = arData.uiAnimationGraph == reinterpret_cast<uint64_t>(rGraph.pPtr);
        rbFound = rbFound || abDelete;
        return BSContainer::Continue;
    }
};

__forceinline BSContainer::ForEachResult lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b::operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145b02f50);
    bool& rbFound = rbRemoved;
    LoadedIdleGraphMatch kMatch = { rbFound, arGraph };
    DAT_145b02f38.ConditionalRemove(kMatch, true);
    return BSContainer::Continue;
}

typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
// src: PC_PDB_2019 BSAnimationGraphManager::spGraphA, bscore/bstsmallarray.h
template<class T, int N> class BSTSmallArray;
template<> class BSTSmallArray<GraphPointer, 1> : public BSTArray<GraphPointer, BSTSmallArrayHeapAllocator<8> >
{
};
typedef BSTSmallArray<GraphPointer, 1> GraphArray;

// BSTSmallArrayHeapAllocator<8>::ExtendedBuffer has no named record in the PDB.
// The capacity high bit selects the inline slot in the second word.
struct GraphStorage {
    uint32_t capacity;
    union { const GraphPointer* external; unsigned char local[8]; } buffer;
};
static inline const GraphPointer* GraphData(const GraphArray& graphs)
{
    const GraphStorage* s = reinterpret_cast<const GraphStorage*>(graphs.ExtendedBuffer);
    return (s->capacity & 0x80000000u)
        ? reinterpret_cast<const GraphPointer*>(&graphs.ExtendedBuffer[offsetof(GraphStorage, buffer)])
        : s->buffer.external;
}

// src: PC_PDB_2019 BSAnimationGraphVariableCache (64 bytes)
class BSAnimationGraphVariableCache {
public:
    BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCacheA;  // +0x00
    BSTArray<hkbVariableValue*, BSTArrayHeapAllocator> VariableQuickLookupA;  // +0x18
    BSSpinLock& rLock;  // +0x30
    BSTSmartPointer<BShkbAnimationGraph> spGraphToCacheFor;  // +0x38
};

// src: PC_PDB_2019 BSAnimationGraphManager (224 bytes)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    struct DependentManagerSmartPtr;
    struct EventPair;   // BSTTuple<BSFixedString, BSFixedString>

    template<class F> void ForEachAnimationGraph(const F& arFunctorC) const;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBoundChannelA;  // +0x10
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBumpedChannelA;  // +0x28
    GraphArray spGraphA;  // +0x40
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;  // +0x58
    BSTArray<EventPair, BSTArrayHeapAllocator> EventQueueA;  // +0x70
    BSAnimationGraphVariableCache VariableCache;  // +0x88
    mutable BSSpinLock slUpdateLock;  // +0xc8
    mutable BSSpinLock slDependentManagerLock;  // +0xd0
    uint32_t uiActiveGraph;  // +0xd8
    uint32_t uiGenerateDepth;  // +0xdc
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "idle array stride");
static_assert(offsetof(LoadedIdleAnimData, uiAnimationGraph) == 0x20, "graph identity");
static_assert(offsetof(GraphStorage, buffer) == 8, "local slot");
static_assert(sizeof(GraphStorage) == sizeof(BSTSmallArrayHeapAllocator<8>), "small array storage");
static_assert(sizeof(GraphArray) == 0x18, "graph array");
static_assert(offsetof(BSAnimationGraphManager, spGraphA) == 0x40, "graphs");
static_assert(offsetof(BSAnimationGraphManager, slUpdateLock) == 0xc8, "update lock");
static_assert(sizeof(BSAnimationGraphManager) == 0xe0, "manager size");

// src: PC_PDB_2019 0x1416a96d0
template<> void BSAnimationGraphManager::ForEachAnimationGraph<lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b>(const lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b& arFunctorC) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t i = 0;
    while (i < spGraphA.size && result == BSContainer::Continue)
    {
        const GraphPointer& graph = GraphData(spGraphA)[i];
        result = arFunctorC(graph);
        ++i;
    }
}
}   // namespace f4m_1416a96d0

// @f4 0x1416a9990
namespace f4m_1416a9990 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_1416a8670(void* target, uint64_t* entry);

struct Owner_140804e60_1416a9990 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804e60_1416a9990 {
    ContextScope_140804e60_1416a9990(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140804e60_1416a9990() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_140804e60_1416a9990 {
    Locker_140804e60_1416a9990(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140804e60_1416a9990()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_1416a9990(Owner_140804e60_1416a9990* self, void* target)
{
    ContextScope_140804e60_1416a9990 context(0x73);
    Locker_140804e60_1416a9990 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        FUN_1416a8670(target, &entries[index]);
    }
}
}   // namespace f4m_1416a9990
