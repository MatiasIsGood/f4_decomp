// src/f4staging/f4blk_1426e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1426e2200
namespace f4m_1426e2200 {
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, unsigned __int64 auiData, uint32_t auiStart);
}

class MemoryManager {
public:
    static MemoryManager& Instance();
    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString {
public:
    ~BSFixedString();
    const void* data;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr) {
            RefManager::Acquire(arPtr.pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }
    // Class-level heap operators: the game's deleting destructor frees through the memory manager.
    static void operator delete(void* apBlock) { MemoryManager::Instance().Deallocate(apBlock, false); }
    static void* operator new(size_t, void* apPlace) { return apPlace; }
    static void operator delete(void*, void*) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr);

    T* pPtr;
};

// An array that keeps a single item in place and shares a heap block for more.
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            Local()->~T();
        }
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arRhs)
    {
        if (arRhs.uiSize == 1) {
            if (uiSize == 1) {
                *Local() = *arRhs.Local();
            } else {
                new (Local()) T(*arRhs.Local());
            }
        } else {
            if (uiSize == 1) {
                Local()->~T();
            }
            kData.pHeap = arRhs.kData.pHeap;
        }
        uiSize = arRhs.uiSize;
        return *this;
    }

    template <class Allocator>
    void CopyTo(BSTArray<T, Allocator>& arArray) const;

    T* Local() { return reinterpret_cast<T*>(&kData.pLocal); }
    const T* Local() const { return reinterpret_cast<const T*>(&kData.pLocal); }

    uint32_t uiSize;
    union {
        void* pHeap;
        void* pLocal;
    } kData;
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTDefaultScatterTable;

// Stand-in for BSTHashMap<Key, Value, BSTDefaultScatterTable>; layout from the engine's scatter table.
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    Entry* GetEntry(const Key& akKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetValue(const Key& akKey, Value& arValue) const
    {
        Entry* pEntry = GetEntry(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

namespace BSScript {
    class BoundScript {
    public:
        ~BoundScript() { ClearProperties(); }
        static void operator delete(void* apBlock) { MemoryManager::Instance().Deallocate(apBlock, false); }
        void ClearProperties();

        volatile long uiRefCount;
        BSFixedString kName;
    };

    class IObjectHandlePolicy {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    class IVirtualMachine {
    public:
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void vf20();
        virtual void vf21();
        virtual void vf22();
        virtual void vf23();
        virtual void vf24();
        virtual void vf25();
        virtual void vf26();
        virtual void vf27();
        virtual void vf28();
        virtual void vf29();
        virtual void vf30();
        virtual void vf31();
        virtual void vf32();
        virtual void vf33();
        virtual void vf34();
        virtual void vf35();
        virtual void vf36();
        virtual void vf37();
        virtual void vf38();
        virtual void vf39();
        virtual void vf40();
        virtual void vf41();
        virtual void vf42();
        virtual void vf43();
        virtual void vf44();
        virtual void vf45();
        virtual void vf46();
        virtual void vf47();
        virtual void vf48();
        virtual void vf49();
        virtual void vf50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() const;
    };

    class IVMObjectBindInterface;

    class ObjectBindPolicy {
    public:
        virtual ~ObjectBindPolicy();

        void GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const;

        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
        mutable BSSpinLock kAttachedScriptsLock;
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;
    };
}

// The thread's memory-context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory-context id for the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1426e2200
void BSScript::ObjectBindPolicy::GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const
{
    MemoryContextScope kScope(0x16);
    arBoundScripts.Clear(true);
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > attachedScripts;
        if (kAttachedScripts.GetValue(auiCObjHandle, attachedScripts)) {
            attachedScripts.CopyTo(arBoundScripts);
        }
    }
}
}   // namespace f4m_1426e2200

// @f4 0x1426e23b0
namespace f4m_1426e23b0 {
// src: PC_PDB_2019 0x1426e23b0

// The current thread's memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = uiSaved; }
    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& a) const { return pData == a.pData; }
    void* pData;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(uint32_t auiType, const void* apObject) const = 0;
    virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle) const = 0;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
};

}

namespace BSScript {
// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    ~BoundScript() { ClearProperties(); }
    void ClearProperties();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    uint32_t uiRefCount;        // +0x00
    BSFixedString kObjName;     // +0x08
    uint32_t uiFlags;           // +0x10
};
}

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) { _InterlockedIncrement((long*)&p->uiRefCount); }
    template <class T>
    static __forceinline void Release(T* p)
    {
        if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) {
            p->~T();
            T::operator delete(p);
        }
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& a) : pObject(a.pObject)
    {
        if (a.pObject) RefManager::Acquire(a.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject) RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& a);
    BSTSmartPointer& operator=(T* a)
    {
        if (pObject != a) {
            T* pOld = pObject;
            pObject = a;
            if (a) RefManager::Acquire(a);
            if (pOld) RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* FUN_141324470(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            Local().~T();
        }
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& a)
    {
        if (a.uiSize == 1) {
            if (uiSize == 1) {
                Local() = a.Local();
            } else {
                new (&kLocal) T(a.Local());
            }
        } else {
            if (uiSize == 1) {
                FUN_141324470(&kLocal, 0);
            }
            pHeap = a.pHeap;
        }
        uiSize = a.uiSize;
        return *this;
    }
    T& Local() { return *reinterpret_cast<T*>(&kLocal); }
    const T& Local() const { return *reinterpret_cast<const T*>(&kLocal); }
    T* data() { return uiSize > 1 ? pHeap : &Local(); }
    T& operator[](uint32_t i) { return data()[i]; }
    uint32_t size() const { return uiSize; }

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal;
    };
};

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename kernel_type::entry_type entry_type;
    typedef typename kernel_type::key_type key_type;
    typedef typename kernel_type::mapped_type mapped_type;

    entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pResult = 0;
        if (pEntries) {
            entry_type* p = &pEntries[uiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->key == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const key_type& aKey, mapped_type& aValue) const
    {
        entry_type* p = Find(aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    void* pAllocator;
    entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

namespace BSScript {
class IVMObjectBindInterface;

// src: PC_PDB_2019 (class name)
class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript>& apChild, const BSTSmartPointer<BoundScript>& apParent)
        : pkChildScript(apChild), pkParentScript(apParent) {}
    BSTSmartPointer<BoundScript> pkChildScript;
    BSTSmartPointer<BoundScript> pkParentScript;
};

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    MergedBoundScript GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const;

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    mutable BSSpinLock kAttachedScriptsLock;    // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e23b0
MergedBoundScript ObjectBindPolicy::GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const
{
    MemoryContextGuard kContext(0x16);
    const unsigned __int64 uiEmptyHandle = pVM->GetObjectHandlePolicy().EmptyHandle();
    BSTSmartPointer<BoundScript> spChild;
    BSTSmartPointer<BoundScript> spParent;
    if (auiCObjHandle != uiEmptyHandle) {
        {
            BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
            BSTSmallSharedArray<BSTSmartPointer<BoundScript> > boundArray;
            if (kAttachedScripts.GetAt(auiCObjHandle, boundArray)) {
                for (uint32_t i = 0; i < boundArray.size() && !spChild; ++i) {
                    if (boundArray[i]->kObjName == asObjName) {
                        spChild = boundArray[i].get();
                    }
                }
            }
            if (!spChild || (spChild->uiFlags & 7) == 1) {
                const unsigned __int64 uiParent = pVM->GetObjectHandlePolicy().GetParentHandle(auiCObjHandle);
                if (uiParent != uiEmptyHandle && kAttachedScripts.GetAt(uiParent, boundArray)) {
                    for (uint32_t i = 0; i < boundArray.size() && !spParent; ++i) {
                        if (boundArray[i]->kObjName == asObjName) {
                            spParent = boundArray[i].get();
                        }
                    }
                }
            }
        }
        if (spChild && (spChild->uiFlags & 7) == 3) {
            spChild = 0;
        }
    }
    return MergedBoundScript(spChild, spParent);
}
}
}   // namespace f4m_1426e23b0

// @f4 0x1426e2870
namespace f4m_1426e2870 {
// The memory contexts the game files allocations under; their names are not known here.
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

class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript
{
    class BoundScript;
    class Object;

    class TypeInfo
    {
    public:
        uint64_t uiRawType;   // guessed name
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Cleanup();
    };

    // The scripts bound to one object, merged with their parent scripts.
    class MergedBoundScript
    {
    public:
        ~MergedBoundScript();

        BSTSmartPointer<BoundScript> spChildScript;    // guessed name
        BSTSmartPointer<BoundScript> spParentScript;   // guessed name
    };
}

// ---- Scrap hash map: only what the function uses --------------------------------------------------------------

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(Entry* apMemory) { pHeap->Deallocate(apMemory); }

    ScrapHeap* pHeap;   // guessed name
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:   // private in the game (pdb AEAA); public here so the caller can reach it
    // Destroys every used entry and, when asked, frees the table.
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::entry_type Entry;
        Entry* entry = pTable;
        if (entry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++entry)
            {
                if (entry->pNext)
                {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->~Entry();
                }
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
            this->uiSize = 0;
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    typename Traits::entry_type* pTable;
};

// The table's NoOpFunctor for this map; the symbol map does not bind it (a shared empty function).
void FUN_141325b60(const BSFixedString&, const BSScript::Variable&);

template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableScrapAllocator<Entry>, 8> > Table;

    uint64_t uiUnknown00;   // meaning unknown
    Table kTable;
};

// ---- Script policies ------------------------------------------------------------------------------------------

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;   // guessed name
        virtual unsigned __int64 EmptyHandle() const = 0;                              // guessed name
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 0x08 to 0x190 are not used here.
        virtual void UnknownVirtual08(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18(); virtual void UnknownVirtual20();
        virtual void UnknownVirtual28(); virtual void UnknownVirtual30(); virtual void UnknownVirtual38(); virtual void UnknownVirtual40();
        virtual void UnknownVirtual48(); virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
        virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78(); virtual void UnknownVirtual80();
        virtual void UnknownVirtual88(); virtual void UnknownVirtual90(); virtual void UnknownVirtual98(); virtual void UnknownVirtualA0();
        virtual void UnknownVirtualA8(); virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
        virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8(); virtual void UnknownVirtualE0();
        virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0(); virtual void UnknownVirtualF8(); virtual void UnknownVirtual100();
        virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
        virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
        virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
        virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
        virtual void UnknownVirtual188(); virtual void UnknownVirtual190();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;   // guessed name
    };

    class IVMObjectBindInterface;

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();

        void GetInitialPropertyValues(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName,
                                      BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                      unsigned int& aruiFailedConversionCount) const;
        MergedBoundScript GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const;

    protected:
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64 auiCObjHandle) = 0;
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearAllBoundInfoImpl() = 0;
        virtual void UnknownVirtual38();   // not used here
        virtual void UnknownVirtual40();   // not used here
        virtual void UnknownVirtual48();   // not used here
        virtual void UnknownVirtual50();   // not used here
        virtual void UnknownVirtual58();   // not used here
        virtual void UnknownVirtual60();   // not used here
        virtual void ResolveProperties(unsigned __int64 auiCObjHandle, const BSTSmartPointer<Object>& arObject,
                                       const BSTSmartPointer<BoundScript>& arBoundScript, bool abUnknown) = 0;
        virtual void ConvertProperties(unsigned __int64 auiCObjHandle, const BSTSmartPointer<BoundScript>& arBoundScript,
                                       bool abUnknown, BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                       unsigned int& aruiFailedConversionCount) const = 0;
        virtual void ConvertProperties(unsigned __int64 auiCObjHandle, const MergedBoundScript& arMergedScript,
                                       bool abUnknown, BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                       unsigned int& aruiFailedConversionCount) const = 0;

    public:
        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
    };
}

// src: PC_PDB_2019 0x1426e2870
void BSScript::ObjectBindPolicy::GetInitialPropertyValues(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName,
                                                          BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                                          unsigned int& aruiFailedConversionCount) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(22), false, 0, 0);
    arkPropertyValues.kTable.KillTable(FUN_141325b60, true);
    aruiFailedConversionCount = 0;
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
    {
        MergedBoundScript kmergedScript = GetSingleBoundInfo(auiCObjHandle, asObjName);
        if (kmergedScript.spChildScript.pPtr || kmergedScript.spParentScript.pPtr)
            ConvertProperties(auiCObjHandle, kmergedScript, false, arkPropertyValues, aruiFailedConversionCount);
    }
}
}   // namespace f4m_1426e2870
