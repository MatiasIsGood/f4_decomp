// src/f4staging/f4blk_1416a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416a80e0
namespace f4m_1416a80e0 {
// src: PC_PDB_2019 0x1416a80e0

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    void* pData;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& lock) : m_lock(lock) { m_lock.LockForRead(); }
    ~BSAutoReadLock() { m_lock.UnlockRead(); }
private:
    BSReadWriteLock& m_lock;
    BSAutoReadLock& operator=(const BSAutoReadLock&);
};

namespace BSResource {
struct RHandleTypeDummy {
    void* handle;
};
}

struct LoadedIdleAnimData {
    BSFixedString filename;
    BSResource::RHandleTypeDummy handle;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct LoadedIdleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    const LoadedIdleAnimData& operator[](unsigned int index) const {
        return static_cast<const LoadedIdleAnimData*>(data)[index];
    }
};

extern "C" LoadedIdleArray DAT_145b02f38;
extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" BSResource::RHandleTypeDummy DAT_145b02f88;
extern "C" unsigned int DAT_145b02f90;
extern "C" void FUN_142bfc610();
extern "C" int atexit(void (*func)(void));

namespace {

const BSResource::RHandleTypeDummy& FUN_1416a80e0(unsigned int auiIndex, BSFixedString& arAnimationFilename) {
    if ((DAT_145b02f90 & 1) == 0) {
        DAT_145b02f90 |= 1;
        DAT_145b02f88.handle = 0;
        atexit(FUN_142bfc610);
    }

    BSAutoReadLock lock(DAT_145b02f50);
    bool valid = auiIndex < DAT_145b02f38.size;
    if (valid) {
        arAnimationFilename = DAT_145b02f38[auiIndex].filename;
    }
    if (valid) return DAT_145b02f38[auiIndex].handle;
    return DAT_145b02f88;
}

}
}   // namespace f4m_1416a80e0

// @f4 0x1416a8670
namespace f4m_1416a8670 {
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
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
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
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;   // the loaded idles
extern BSReadWriteLock DAT_145b02f50;                // guards the idle arrays

class BSAnimationGraphManager;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, Policy>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x0
};

// The lambda in AnimationFileManagerSingleton.cpp that drops, under the idle lock, every loaded idle the animation
// graph manager still holds without a request.
class lambda_577a9ac94a1d5a35b485a81cc94a044f
{
public:
    void operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const;
};

// src: PC_PDB_2019 0x1416a8670
void lambda_577a9ac94a1d5a35b485a81cc94a044f::operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const
{
    BSAutoWriteLock lock(DAT_145b02f50);
    DAT_145b02f38.ConditionalRemove([&](LoadedIdleAnimData& arData, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arData.pOwner == aspAnimationGraphC.pPtr && arData.uiRequestID == 0xffffffff;
        return BSContainer::Continue;
    }, true);
}
}   // namespace f4m_1416a8670

// @f4 0x1416a8a60
namespace f4m_1416a8a60 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416a8a60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1416a8a60Entry;
class hkbAnimationBindingWithTriggers;

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

// A handle to a loaded animation resource; copying it hands the entry over and empties the source.
// src: PC_PDB_2019 (BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,...>,BSResource::EntryDB<BShkbHkxDB::DBTraits> >)
class Unknown1416a8a60Handle {
public:
    Unknown1416a8a60Handle(const Unknown1416a8a60Handle& aRHS)
    {
        Unknown1416a8a60Entry* pOther = aRHS.pEntry;
        aRHS.pEntry = nullptr;
        pEntry = pOther;
    }

    mutable Unknown1416a8a60Entry* pEntry;
};

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<hkbAnimationBindingWithTriggers>
class Unknown1416a8a60BindingPtr {
public:
    Unknown1416a8a60BindingPtr() : pObject(nullptr) {}

    hkbAnimationBindingWithTriggers* pObject;
};

// An idle animation loaded for a graph.  src: PC_PDB_2019 LoadedIdleAnimData
class LoadedIdleAnimData {
public:
    LoadedIdleAnimData(const BSFixedString& aFilename, const Unknown1416a8a60Handle& aHandle, uint64_t auiAnimationGraph)
        : AnimationFilename(aFilename), IdleHandle(aHandle), uiTemplate(0xffffffff), uiAnimationGraph(auiAnimationGraph)
    {
    }

    BSFixedString AnimationFilename;
    Unknown1416a8a60Handle IdleHandle;
    Unknown1416a8a60BindingPtr spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "LoadedIdleAnimData");

// A BSTArray<LoadedIdleAnimData> on the heap allocator.
template <class T>
class Unknown1416a8a60Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1416a8a60 (BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Add)
    template <class A0, class A1, class A2>
    uint32_t FUN_1416a8a60(A0 aP0, A1 aP1, A2 aP2)
    {
        Unknown1416a8a60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2);
        }
        return index;
    }
};

template uint32_t Unknown1416a8a60Array<LoadedIdleAnimData>::FUN_1416a8a60<const BSFixedString&, const Unknown1416a8a60Handle&, uint64_t>(
    const BSFixedString& aP0, const Unknown1416a8a60Handle& aP1, uint64_t aP2);
}   // namespace f4m_1416a8a60

// @f4 0x1416a8b20
namespace f4m_1416a8b20 {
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

    char cData00[0x20];
    const void* pAnimKey;   // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the loaded idles of one animation and records a hit.
class lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = arData.pAnimKey == rpAnimKey;
        rbFound = rbFound || bMatch;
        rbRemove = bMatch;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
    bool& rbFound;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8b20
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

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc>(
    const lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a8b20

// @f4 0x1416a8cc0
namespace f4m_1416a8cc0 {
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
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};

// The idle request the lambda looks for (field names assumed).
struct IdleAnimRequest
{
    void* pVtbl;
    BSFixedString sAnimFile;          // 0x08
    void* pData10;
    const void* pOwner;               // 0x18
};

// The lambda in AnimationFileManagerSingleton.cpp that finds the first unrequested entry of an animation and owner
// and drops it.
class lambda_4c0aa971614721513b997af605a0fbb9
{
public:
    bool IsMatch(const LoadedIdleAnimData& arData) const
    {
        return arData.pOwner == rRequest.pOwner && arData.uiRequestID == 0xffffffff && arData.sAnimFile == rRequest.sAnimFile;
    }

    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = IsMatch(arData);
        rbRemove = bMatch;
        return bMatch ? BSContainer::Stop : BSContainer::Continue;
    }

    const IdleAnimRequest& rRequest;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8cc0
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

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_4c0aa971614721513b997af605a0fbb9>(
    const lambda_4c0aa971614721513b997af605a0fbb9& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a8cc0
