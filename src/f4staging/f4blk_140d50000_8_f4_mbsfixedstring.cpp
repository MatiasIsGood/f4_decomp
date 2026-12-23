// src/f4staging/f4blk_140d50000_8_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140d586f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140d586f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140d586f0
// src: PDB 1.10.155 (class layouts, members and template arguments; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT)
enum MEM_CONTEXT
{
    MC_GAME_SYSTEM = 0x56
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = (uint32_t)memContext;
    }

    void Leave() { DAT_146a8c9c0 = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class template NiPointer: the constructors, the destructor, the assignments, the conversions and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) { m_pObject = Acquire(arOther.m_pObject); }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject);
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

    bool operator==(const NiPointer& arOther) const { return m_pObject == arOther.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& arOther) const { return m_pObject != arOther.m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

    T* getPtr() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (class NiObject, the base class)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (class NiObjectNET: the name and the size)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    uint8_t unknown018[0x10];
};

class NiNode;

// src: PDB 1.10.155 (class NiAVObject: the parent and the size)
class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;   // 0x28
    uint8_t unknown030[0xf0];
};

// src: PDB 1.10.155 (class NiNode: the size)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

namespace
{
    // src: PDB 1.10.155 (class template NiNodeSetHashPolicy: Hash)
    template <class T>
    struct NiNodeSetHashPolicy
    {
        static unsigned int Hash(const T& arKey)
        {
            return (unsigned int)((uintptr_t)arKey.getPtr() >> 4);
        }
    };
}

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, QKey, QValue, SetValue and Set)
template <class StoredKey, class StoredValue>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const StoredKey& arKey, const StoredValue& arValue) : Item(arKey) {}

    const StoredKey& QKey() const { return Item; }
    const StoredValue& QValue() const { return Item; }
    void SetValue(const StoredValue& arValue) { Item = arValue; }
    void Set(const StoredKey& arKey, const StoredValue& arValue) { Item = arKey; }

    StoredKey Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the constructor and pNext)
template <class StoredKey, class StoredValue, template <class, class> class Storage>
struct BSTScatterTableEntry : protected Storage<StoredKey, StoredValue>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const StoredKey& aKey, const StoredValue& aValue)
        : Storage<StoredKey, StoredValue>(aKey, aValue), pNext(apNext)
    {
    }

    using Storage<StoredKey, StoredValue>::QKey;
    using Storage<StoredKey, StoredValue>::QValue;

    void Set(const StoredKey& aKey, const StoredValue& aValue, BSTScatterTableEntry* apNext);

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
template <class StoredKey, class StoredValue, template <class, class> class Storage, class HashPolicy, class StoredAlloc, int BucketCount>
struct BSTScatterTableTraits
{
    typedef StoredKey KeyT;
    typedef StoredValue ValueT;
    typedef BSTScatterTableEntry<StoredKey, StoredValue, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef StoredAlloc AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the fields, HashToIndex, HashToEntry, GetAt, SetAt, GetNewEntry and ConstructEntry)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType& arPreviousValue, const ValueType& arValue) const {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        new (apEntry) Entry(apNext, aKey, aValue);
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    Entry* HashToEntry(Entry* apTable, unsigned int auiHashValue)
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const Entry* result = 0;
        if (apTable)
        {
            const Entry* entry = HashToEntry(apTable, auiHashValue);
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->QKey() == aKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    template <class T>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, T& aValue) const
    {
        const Entry* entry = GetAt(apTable, auiHashValue, aKey);
        bool result = entry != 0;
        if (result)
            aValue = entry->QValue();
        return result;
    }

    Entry* GetNewEntry(Entry* apTable)
    {
        Entry* result = 0;
        if (uiFree)
        {
            unsigned int uiMask = uiSize - 1; // Q14: the bucket mask, kept for the bytes (the PDB lists no such local); 77 B either way, but without it this member's own copy differs by register allocation
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                Entry* candidate = &apTable[uiLastFree];
                if (!candidate->pNext)
                    result = candidate;
            } while (!result);
            --uiFree;
        }
        return result;
    }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* entry = HashToEntry(apTable, auiHashValue);
            if (!entry->pNext)
            {
                ConstructEntry(entry, pTerminator, aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* iter = entry;
                do
                {
                    if (iter->QKey() == aKey)
                    {
                        arPreviousValueHandler(iter->QValue(), aValue);
                        bResult = true;
                        break;
                    }
                    iter = iter->pNext;
                } while (iter != pTerminator);
                if (!bResult)
                {
                    Entry* newEntry = GetNewEntry(apTable);
                    if (newEntry)
                    {
                        Entry* home = HashToEntry(apTable, typename Traits::HashPolicyType::Hash(entry->QKey()));
                        if (entry == home)
                        {
                            Entry* next = entry->pNext;
                            ConstructEntry(newEntry, next, aKey, aValue);
                            entry->pNext = newEntry;
                        }
                        else
                        {
                            Entry* prev = home;
                            while (prev->pNext != entry)
                                prev = prev->pNext;
                            memcpy_s(newEntry, sizeof(Entry), entry, sizeof(Entry));
                            prev->pNext = newEntry;
                            ConstructEntry(entry, pTerminator, aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the fields, Rehash, GetAtImpl and SetAtIfNotPresentImpl)
template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

private:
    void Rehash();

public:
    bool SetAtImpl(const KeyType& arKey, const ValueType& arValue);

protected:
    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        return Kernel::GetAt(pTable, typename Traits::HashPolicyType::Hash(arKey), arKey, arValue);
    }

public:
    // __forceinline: measured need; without it the insert stays a call and the function is 389 B instead of 747 B
    __forceinline bool SetAtIfNotPresentImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = typename Traits::HashPolicyType::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    Entry* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
public:
    bool GetAt(const typename Traits::KeyT& arKey, typename Traits::ValueT& arValue) const
    {
        return BSTScatterTableBase<Traits>::GetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (struct template BSTSetTraits)
template <class T, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef T ElementType;
    typedef BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, HashPolicy<T>,
                                  Allocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8>
        TableTraits;
    typedef BSTScatterTable<TableTraits> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: GetIsElement and AddElementUnique)
template <class Traits>
class BSTSetBase : public Traits, protected Traits::TableType
{
public:
    typedef typename Traits::ElementType ElementType;

    bool AddElement(const ElementType& arElem);

    bool GetIsElement(const ElementType& arElem) const
    {
        ElementType element;
        return this->GetAt(arElem, element);
    }

    bool AddElementUnique(const ElementType& arElem)
    {
        return this->SetAtIfNotPresentImpl(arElem, arElem);
    }
};

// src: PDB 1.10.155 (class template BSTSet)
template <class T, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

typedef BSTSet<NiPointer<NiNode>, NiNodeSetHashPolicy> DeferredNodeSet;

// The deferred cell nodes awaiting a forced transform (the game's own name for this set is in the comment).
extern DeferredNodeSet DAT_143790640;   // ForcedDeferredCellNodes

// The lock serialising the deferred cell nodes (the game's own name for this lock is in the comment).
extern BSSpinLock DAT_145ac6520;   // DeferredCellNodeLock

// src: PDB 1.10.155 (class TaskQueueInterface: the queues and the size)
class TaskQueueInterface
{
public:
    void QueueCellTransformChildTask(NiNode* apNode);

    void* pQueue;            // 0x0
    void* pSecondaryQueue;   // 0x8
    void* pActiveQueue;      // 0x10
};

// The function-local static name checked below and its init guard (DynamicNodeName).
extern BSFixedString DAT_145ac6550;
extern unsigned int DAT_145ac6558;
extern char DAT_142bdc7d0;

// atexit, called by its address (the shared map names it atexit).
void FUN_142936bcc(void* apFunc);

// src: PC_PDB_2019 0x140d586f0
void TaskQueueInterface::QueueCellTransformChildTask(NiNode* apNode)
{
    AutoMemContext memContext(MC_GAME_SYSTEM, true, 0, 0);
    BSAutoLock<BSSpinLock> lock(DAT_145ac6520);

    if ((DAT_145ac6558 & 1) == 0)
    {
        DAT_145ac6558 |= 1;
        new (&DAT_145ac6550) BSFixedString("DynamicNode");
        FUN_142936bcc(&DAT_142bdc7d0);
    }

    NiPointer<NiNode> spNode(apNode);
    NiNode* pkParent = spNode ? spNode->GetParent() : nullptr; // Q14: the node's parent, kept for the bytes (the PDB lists no such local); 747 B with it (exact), 747 B without but 283 bytes differ
    if (pkParent && pkParent->m_kName.pData == DAT_145ac6550.pData)
        return;

    if (!DAT_143790640.GetIsElement(spNode))
        DAT_143790640.AddElementUnique(spNode);
}
}   // namespace f4m_140d586f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
