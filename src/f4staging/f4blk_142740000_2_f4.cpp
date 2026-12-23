// src/f4staging/f4blk_142740000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"

// @f4 0x142742070
namespace f4m_142742070 {
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBasePart {
public:
    BSTArray() {}
    template <class T2, class A2>
    BSTArray(const BSTArray<T2, A2>& arOther);
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            const uint32_t count = size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }
    const char* pData;
};

int FormatTextBuffer(char* apBuffer, size_t aiBufferSize, const char* apFormat, ...);

class MemoryManager {
public:
    void* Allocate(size_t aSize, uint32_t aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }

};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { T* p = pObject; if (p) RefManager::Release(p); }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pObject) {
            T* pOld = pObject;
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* apObject = arOther.pObject;
        if (apObject != pObject) {
            T* pOld = pObject;
            pObject = apObject;
            if (apObject)
                RefManager::Acquire(apObject);
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != nullptr; }
    T* pObject;
};

namespace BSScript {

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

class IFunction {
public:
    virtual ~IFunction();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool GetIsNative() const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    bool GetStateFunction(const BSFixedString& arState, const BSFixedString& arName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arspFunction, bool abSearchParents) const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParent;
};

class Object {
public:
    ~Object();
    uint32_t DecRef();
    void IncRef();
    void ReleaseRef() { if (DecRef() == 0) { this->~Object(); MemoryManager::GetSingleton().Deallocate(this, false); } }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    uint32_t uiFlags;
    uint32_t unk04;
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState;
};

class Stack {
public:
    enum StackType {
        ST_REGULAR = 0,
        ST_EVENT = 2
    };
    ~Stack();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) { this->~Stack(); MemoryManager::GetSingleton().Deallocate(this, false); } }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    long uiRefCount;
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
};

class TypeInfo {
public:
    TypeInfo() { uiRawType = 0; eRawType = 0; }
    union {
        uint64_t uiRawType;
        uint32_t eRawType;
    };
};

class Variable {
public:
    Variable() : uiValue(0) {}
    Variable(const Variable& arOther) : uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }
private:
    void Assign(const Variable& arOther);
    void Cleanup();
    TypeInfo kType;
    uint64_t uiValue;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits {
};

template <>
struct TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> > {
    static Variable CreateVarFromValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arValue, IVirtualMachine& arVM);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
    T Message;
    BSFixedString sCachedMessage;
};

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    IFuncCallQuery() : eCallType(0) {}
    virtual ~IFuncCallQuery();
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    uint32_t uiPad0C;
    uint32_t eCallType;
};

class RawFuncCallQuery : public IFuncCallQuery {
public:
    RawFuncCallQuery(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjType, const BSFixedString& arFunction, const Variable& arSelf, const BSScrapArray<Variable>& arArgs)
        : spObjType(arspObjType), sFunction(arFunction), kSelf(arSelf), kArgs(arArgs) {}
    virtual ~RawFuncCallQuery();
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spObjType;
    BSFixedString sFunction;
    Variable kSelf;
    BSTArray<Variable, BSTArrayHeapAllocator> kArgs;
};

}

class ErrorLogger {
public:
    enum Severity {
        SEVERITY_INFO = 0,
        SEVERITY_WARNING = 1,
        SEVERITY_ERROR = 2
    };
    template <class T>
    void PostError(T aMessage, Severity aeSeverity)
    {
        Internal::CachedErrorMessageImpl<T> kMessage(aMessage);
        PostCachedError(kMessage, aeSeverity);
    }
private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiStart);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static unsigned int Hash(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pResult = 0;
        if (apTable) {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetValue(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = GetAt(pEntries, Hash(arKey), arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    void* pad00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    void* pAllocatorPad;
    Entry* pEntries;
};

extern "C" const char DAT_14307eb68[];

namespace BSScript {
namespace Internal {

class VirtualMachine : public IVirtualMachine {
private:
    void CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack);
    void CreateStack(unsigned int auiStackID, Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack);

    uint64_t unk08[15];
    ErrorLogger& rkErrorLogger;                 // 80
    uint64_t unk88[(0xbd58 - 0x88) / 8];
    BSSpinLock kRunningStacksLock;              // bd58
    BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > kAllRunningStacks;  // bd60
    uint64_t unkbd90[6];
    unsigned int uiNextStackID;                 // bdc0
};

}
}

using namespace BSScript;

// src: PC_PDB_2019 0x142742070
void BSScript::Internal::VirtualMachine::CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack)
{
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    CreateStack(uiNextStackID, aeType, akCallback, akObjToUnbind, arNewStack);
    ++uiNextStackID;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spstack;
    while (kAllRunningStacks.GetValue(uiNextStackID, spstack) && spstack) {
        char swarningString[1024];
        FormatTextBuffer(swarningString, 1024, DAT_14307eb68, uiNextStackID);
        rkErrorLogger.PostError(swarningString, ErrorLogger::SEVERITY_WARNING);
        ++uiNextStackID;
    }
}
}   // namespace f4m_142742070

// @f4 0x1427422c0
namespace f4m_1427422c0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct MemoryContext {
    unsigned saved;
    MemoryContext(unsigned id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer(T *p = 0) : pPtr(p) {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
        if (other.pPtr)
            other.pPtr->IncRef();
    }
    __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &other) {
        T *next = other.pPtr;
        T *old = pPtr;
        if (next != old) {
            if (next)
                next->IncRef();
            pPtr = next;
            if (old) {
                long count = old->ReleaseRef();
                if (!count)
                    delete old;
            }
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && !object->ReleaseRef())
            delete object;
    }
    BSTSmartPointer &operator=(BSTSmartPointer &&other) {
        if (pPtr != other.pPtr) {
            T *old = pPtr;
            pPtr = other.pPtr;
            other.pPtr = old;
        }
        return *this;
    }
};
namespace BSScript {
struct IMemoryPagePolicy;
class IProfilePolicy;
class IStackCallbackFunctor;
class Object;
class Stack : public BSIntrusiveRefCounted {
    char stackState[0xa4];

  public:
    enum StackType : int;
    Stack(IMemoryPagePolicy &, IProfilePolicy *, unsigned, StackType,
          const BSTSmartPointer<IStackCallbackFunctor> &, const BSTSmartPointer<Object> &);
    ~Stack();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    long ReleaseRef() { return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)); }
    // Allocation can return null. Only a nonnull result reaches the constructor.
    static void *operator new(size_t n) throw() {
        return MemoryManager::Instance().Allocate(n, 0, false);
    }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
namespace Internal {
struct StackMap {
    struct Entry {
        unsigned key;
        BSTSmartPointer<Stack> value;
        Entry *next;
        Entry(Entry *link, const unsigned &id, const BSTSmartPointer<Stack> &stack)
            : key(id), value(stack), next(link) {}
    };
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    struct Iterator {
        Entry *entry;
        Iterator(Entry *p = 0) : entry(p) {}
        bool operator!=(const Iterator &other) const { return entry != other.entry; }
    };
    Iterator end() const { return Iterator(); }
    __forceinline Iterator Find(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        Entry *match = 0;
        if (entries) {
            Entry *e = entries + (crc & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return Iterator(match);
    }
    void Insert(const unsigned &, const BSTSmartPointer<Stack> &);
};
struct NoOpPreviousValueFunctor {};
typedef StackMap::Entry StackEntry;
// GetNewEntry and Rehash receive the table kernel in the first argument.
extern StackEntry *FUN_142766e70(StackMap *self, StackEntry *apTable);
extern void FUN_142768c20(StackMap *self);

// SetAt takes the table kernel as its first argument and a previous value handler last.
// @f4-second-body 0x1427562d0
bool FUN_1427562d0(StackMap *self, StackEntry *apTable, unsigned auiHashValue, const unsigned &aKey,
                   const BSTSmartPointer<Stack> &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        StackEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) StackEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            StackEntry *it = target;
            do {
                if (it->key == aKey) {
                    it->value = aValue;
                    inserted = true;
                    break;
                }
                it = it->next;
            } while (it != self->sentinel);
            if (!inserted) {
                StackEntry *fresh = FUN_142766e70(self, apTable);
                if (fresh) {
                    unsigned crc;
                    BSCRC32::GenerateCRC(crc, target->key, 0);
                    StackEntry *home = &apTable[crc & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) StackEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        // Relocate the displaced entry and repair its chain before reusing this
                        // bucket.
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) StackEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline void StackMap::Insert(const unsigned &id, const BSTSmartPointer<Stack> &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!FUN_1427562d0(this, entries, hash, id, value, handler))
        FUN_142768c20(this);
}

class VirtualMachine {
    char vmInterfaces[0x88];
    IMemoryPagePolicy &rkMemoryPagePolicy;
    char profileState[0x20];
    IProfilePolicy *pProfilePolicy;
    char runtime[0xbd58 - 0xb8];
    BSSpinLock kRunningStacksLock;
    struct {
        size_t policy;
        StackMap table;
    } kAllRunningStacks;
    void CreateStack(unsigned, Stack::StackType, const BSTSmartPointer<IStackCallbackFunctor> &,
                     const BSTSmartPointer<Object> &, BSTSmartPointer<Stack> &);
};

// src: PC_PDB_2019 0x1427422c0
void VirtualMachine::CreateStack(unsigned auiStackID, Stack::StackType aeType,
                                 const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                                 const BSTSmartPointer<Object> &akObjToUnbind,
                                 BSTSmartPointer<Stack> &arNewStack) {
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    StackMap::Iterator found = kAllRunningStacks.table.Find(auiStackID);
    const bool exists = found != kAllRunningStacks.table.end();
    {
        BSTSmartPointer<Stack> stack;
        if (exists) {
            stack = found.entry->value;
        }
        if (exists && stack.pPtr)
            return;
    }

    MemoryContext context(0x12);
    arNewStack = BSTSmartPointer<Stack>(new Stack(rkMemoryPagePolicy, pProfilePolicy, auiStackID,
                                                  aeType, akCallback, akObjToUnbind));
    kAllRunningStacks.table.Insert(auiStackID, arNewStack);
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427422c0

// @f4 0x142742db0
namespace f4m_142742db0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope
{
    int32_t previous;

    MemoryContextScope(int32_t aiContext)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = previous;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObj)
    {
        if (apObj && apObj->DecRef() == 0)
            delete apObj;
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        Policy<T>::Release(pPtr);
    }

    const BSTSmartPointer& operator=(T* apObj);

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            Policy<T>::Release(pOld);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
};

namespace BSScript
{
struct IObjectHandlePolicy;

namespace Internal
{
class VirtualMachine;
}

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    unsigned int GetVariableCount() const;
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

class Object
{
    friend class Internal::VirtualMachine;

public:
    ~Object();
    unsigned int DecRef();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    static void* operator new(size_t aSize, unsigned int auiVarCount)
    {
        return MemoryManager::Instance().Allocate(aSize + static_cast<size_t>(auiVarCount) * 16, 0, false);
    }

    static void operator delete(void* apMem, unsigned int)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

private:
    Object(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arType,
           IObjectHandlePolicy& arPolicy, unsigned int auiInitialState);
    void Construct();

    unsigned char pad00[0x30];
};

namespace Internal
{
class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool GetScriptObjectType(const BSFixedString& arName,
                                     BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arOut);

    bool CreateDetachedObject(const BSFixedString& asObjectTypeName,
                              BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arNewObj);

private:
    unsigned char pad08[0x88];
    IObjectHandlePolicy& rkHandlePolicy;
    unsigned char pad98[0xBE40 - 0x98];
    BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedObjects;
};
}
}

// src: PC_PDB_2019 0x142742db0
bool BSScript::Internal::VirtualMachine::CreateDetachedObject(
    const BSFixedString& asObjectTypeName,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arNewObj)
{
    MemoryContextScope context(0x14);

    arNewObj.Reset();

    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    bool bResult = GetScriptObjectType(asObjectTypeName, pobjType);
    if (bResult)
    {
        unsigned int uiVarCount = pobjType->GetVariableCount();
        arNewObj = new (uiVarCount) Object(pobjType, rkHandlePolicy, 0);
        if (arNewObj)
        {
            kDetachedObjects.Add(arNewObj);
            arNewObj->Construct();
        }
        else
        {
            bResult = false;
        }
    }

    return bResult;
}
}   // namespace f4m_142742db0
