// src/f4staging/f4blk_141470000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14147a800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14147a800 {
#define BSTARRAY_SPECIAL_MEMBERS

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject)
            _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement((long*)&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int AddUninitializedItem() {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, uiCapacity, sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        unsigned int uiIndex = AddUninitializedItem();
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer;
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const = 0;

    template <class T>
    BSStorageDefs::ErrorCode LoadData(T& arData) const {
        T kData;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&kData));
        if (eResult == BSStorageDefs::kSuccess)
            arData = kData;
        return eResult;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
// src: map names (BSScript::Object: DecRef 0x1426ed210 and ~Object 0x1426ebfa0 are out of line; freed through the memory manager, as the kept 0x14147e820 shows)
class Object {
public:
    ~Object();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
}

// The script object's smart pointer: the count is dropped out of line, the object is deleted when it reaches zero.
template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        BSScript::Object* pObj = pObject;
        if (pObj && pObj->DecRef() == 0)
            delete pObj;
    }
    BSScript::Object* pObject;
};

namespace GameScript {
namespace Internal {
// src: map names (GameScript::Internal::DistanceEventData: the count at +0, the script object at +8; its destructor
// is inline and its scalar deleting destructor 0x14147e820 is not virtual)
class DistanceEventData {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    // Q14: noalias on LoadAndCreate keeps spdata in a register through the array add (no reload, no null test), as in the verified sibling LOSEventHandler::LoadGame 0x141330490.
    __declspec(noalias) static bool LoadAndCreate(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSScript::IVirtualMachine& arVM, BSTSmartPointer<DistanceEventData>& arspData);
    unsigned int uiRefCount;     // 0x00
    BSTSmartPointer<BSScript::Object> spObject;   // 0x08
};
}

// src: PC_PDB_2019 (GameScript::DistanceEventHandler, 56 bytes)
class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
};
}

// src: PC_PDB_2019 0x14147a800
bool GameScript::DistanceEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid) {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    uint32_t uiNumEvents = 0;
    bool bResult = aStorage.LoadData(uiNumEvents) == BSStorageDefs::kSuccess;
    for (uint32_t i = 0; i < uiNumEvents && bResult; ++i) {
        BSTSmartPointer<Internal::DistanceEventData> spdata;
        bResult = Internal::DistanceEventData::LoadAndCreate(aStorage, aSaveLoadInterface, aHandleReaderWriter, *pVM, spdata);
        if (spdata)
            DistanceEventA.Add(spdata);
        else
            arDataValid = false;
    }
    return bResult;
}
}   // namespace f4m_14147a800
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14147ad70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14147ad70 {
// DistanceEventHandler::ForceReleaseObject: drops every distance event that involves the object (an inlined ConditionalRemove with a lambda).
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace Internal
    {
        class DistanceEventData
        {
        public:
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiObjectA;     // 10
            uint64_t uiObjectB;     // 18
        };
    }

    // The closure of the release lambda (captures the object by value).
    struct ReleaseObjectFunctor
    {
        uint64_t uiObject;

        BSContainer::ForEachResult operator()(BSTSmartPointer<Internal::DistanceEventData>& aspData, bool& abShouldDelete) const
        {
            if (aspData && (aspData->uiObjectA == uiObject || aspData->uiObjectB == uiObject))
                abShouldDelete = true;
            return BSContainer::kContinue;
        }
    };

    // src: PC_PDB_2019 (class GameScript::DistanceEventHandler, 0x38 bytes)
    class DistanceEventHandler
    {
    public:
        virtual ~DistanceEventHandler();

        void ForceReleaseObject(uint64_t aObject);

        char cSingletonBase;                                                        // 08 BSTSingletonSDM
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                             // 10
        BSSpinLock DistanceLock;                                                    // 18
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator> DistanceEventA;   // 20
    };

    // src: PC_PDB_2019 0x14147ad70
    void DistanceEventHandler::ForceReleaseObject(uint64_t aObject)
    {
        BSAutoLock<BSSpinLock> kLock(DistanceLock);
        ReleaseObjectFunctor kFunctor = { aObject };
        DistanceEventA.ConditionalRemove(kFunctor, false);
    }
}
}   // namespace f4m_14147ad70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
