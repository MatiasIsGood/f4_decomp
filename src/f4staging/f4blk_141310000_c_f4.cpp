// src/f4staging/f4blk_141310000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x14131c0c0
namespace f4m_14131c0c0 {
// src: PC_PDB_2019 0x14131c0c0

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

template <class T>
class BSTSmallSharedArray
{
public:
    T* QData() { return uiSize > 1 ? pHeap : reinterpret_cast<T*>(&pHeap); }

    unsigned int uiSize;
    unsigned int uiPad04;
    union {
        T* pHeap;
        char cLocal[sizeof(T)];
    };
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    struct iterator
    {
        iterator(entry_type* apEntries, unsigned int auiCapacity) : pCurrent(0), pLimit(0)
        {
            if (apEntries) {
                pLimit = apEntries + auiCapacity;
                pCurrent = apEntries;
                bool bDone = false;
                do {
                    if (pCurrent < pLimit && !pCurrent->pNext)
                        ++pCurrent;
                    else
                        bDone = true;
                } while (!bDone);
            }
        }
        iterator(entry_type* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pLimit && !pCurrent->pNext);
            return *this;
        }
        entry_type& operator*() const { return *pCurrent; }
        entry_type* pCurrent;
        entry_type* pLimit;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class F>
    void Clear(F& arFunctor) { KillTable(arFunctor, true); }

private:
    template <class F>
    void KillTable(F& arFunctor, bool abDeallocate);

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;      // +0x04
    unsigned int uiFree;          // +0x08
    unsigned int uiLastFree;      // +0x0c
    entry_type* pSentinel;        // +0x10
    void* pAllocPad;              // +0x18
    entry_type* pEntries;         // +0x20
};

namespace BSScript
{
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void InitializeProperties(unsigned __int64 auiHandle, void* const& arpObject, const void* apScript,
            bool abQueue);

        char pad08[0x48];
    };
}

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            struct ScriptData
            {
                bool IsSet() const { return pScript || pData; }
                void* pScript;
                void* pData;
            };
            void* pObject;
            ScriptData kScript;
        };
        struct ClearQueuedObjects {};

        typedef BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<unsigned __int64>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
            8> QueuedTraits;

        struct AliasArray
        {
            struct iterator
            {
                iterator(unsigned __int64* apItem) : pItem(apItem) {}
                bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
                iterator& operator++() { ++pItem; return *this; }
                unsigned __int64& operator*() const { return *pItem; }
                unsigned __int64* pItem;
            };
            iterator begin() const { unsigned __int64* p = 0; if (uiSize) p = static_cast<unsigned __int64*>(kAlloc.data); return iterator(p); }
            iterator end() const { return iterator(!uiSize ? 0 : static_cast<unsigned __int64*>(kAlloc.data) + uiSize); }

            void clear()
            {
                if (kAlloc.data) {
                    kAlloc.Deallocate();
                    uiSize = 0;
                }
            }

            BSTArrayHeapAllocator kAlloc;
            unsigned int uiSize;
        };

        void InitScripts(unsigned __int64 auiHandle);
        void ResolveScriptProperties();

        BSSpinLock kQueueLock;                         // +0x50
        bool bResolveCalled;                           // +0x58
        bool bIgnoringClear;                           // +0x59
        bool bInitialLoadDone;                         // +0x5a
        char pad5b[0x68 - 0x5b];
        BSTScatterTableBase<QueuedTraits> kQueuedObjects;   // +0x68
        AliasArray kQueuedAliases;                     // +0x90
    };
}

namespace GameScript {
struct InitFunctor
{
    __forceinline InitFunctor(ObjectBindPolicy::AliasArray::iterator& arIter) : rIter(arIter) {}
    __forceinline void operator()(ObjectBindPolicy* apThis) const { apThis->InitScripts(*rIter); }
    ObjectBindPolicy::AliasArray::iterator& rIter;
};
}

void GameScript::ObjectBindPolicy::ResolveScriptProperties()
{
    MemoryContextScope kContext(0x14);
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    bResolveCalled = true;
    bInitialLoadDone = true;

    for (AliasArray::iterator it = kQueuedAliases.begin(), itEnd = kQueuedAliases.end(); it != itEnd; ++it) {
        InitFunctor kInit(it);
        kInit(this);
    }
    kQueuedAliases.clear();

    for (BSTScatterTableBase<QueuedTraits>::entry_type& kEntry : kQueuedObjects) {
        const unsigned __int64 uiHandle = kEntry.key;
        BSTSmallSharedArray<QueuedObject>& kArray = kEntry.value;
        QueuedObject* pObjects = kArray.QData();
        for (unsigned int i = 0; i < kArray.uiSize; ++i) {
            QueuedObject& kObject = pObjects[i];
            if (kObject.pObject && kObject.kScript.IsSet())
                InitializeProperties(uiHandle, kObject.pObject, &kObject.kScript, false);
        }
    }

    {
        ClearQueuedObjects kclearFunctor;
        kQueuedObjects.Clear(kclearFunctor);
    }
}
}   // namespace f4m_14131c0c0

// @f4 0x14131c4c0
namespace f4m_14131c4c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_14131c4c0 {
    explicit MemoryContextScope_14131c4c0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_14131c4c0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

template <class T> class BSTSmallSharedArray {};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
    friend class GameScript::ObjectBindPolicy;

    template <class F>
    void KillTable(F& a_functor, bool a_freeMemory);

public:
    uint8_t unk00[0x28];
};

struct PendingArray_14131c4c0 {
    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace GameScript {
class ObjectBindPolicy {
public:
    struct QueuedObject;
    struct ClearQueuedObjects {};

    typedef BSTScatterTableBase<BSTScatterTableTraits<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >, 8> > QueueTable;

    void DropAllRunningData();

    uint8_t unk00[0x50];
    BSSpinLock queueLock;           // +0x50
    uint8_t unk58[0x10];
    QueueTable queuedObjects;       // +0x68
    PendingArray_14131c4c0 pending; // +0x90
};
}

// src: PC_PDB_2019 0x14131c4c0
// Empties the queued-object table and frees the pending array, under the queue lock, with memory context 0x16.
void GameScript::ObjectBindPolicy::DropAllRunningData()
{
    MemoryContextScope_14131c4c0 context(0x16);
    BSAutoLock<BSSpinLock> guard(queueLock);
    ClearQueuedObjects clear;
    queuedObjects.KillTable(clear, true);
    pending.Free();
}
}   // namespace f4m_14131c4c0

// @f4 0x14131c6f0
namespace f4m_14131c6f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct VObj14131c6f0 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
};

struct Entry14131c6f0 {
    void* key;
    Entry14131c6f0* next;
};

struct Self14131c6f0 {
    uint8_t unk0[0x10];
    VObj14131c6f0* p10;
    uint8_t unk18[0x50 - 0x18];
    BSSpinLock lock;
    uint8_t unk58[0xb4 - 0x58];
    uint32_t capacity;
    uint64_t unkB8;
    Entry14131c6f0* sentinel;
    uint64_t unkC8;
    Entry14131c6f0* entries;
};

extern void FUN_141b10830(uint32_t* out, void* key, uint32_t seed);
extern void FUN_1426e3670(Self14131c6f0* self, void* key);

void FUN_14131c6f0(Self14131c6f0* self, void* key) {
    self->p10->vf38();
    LockGuard guard(&self->lock);
    uint32_t h;
    FUN_141b10830(&h, key, 0);
    if (self->entries) {
        Entry14131c6f0* e = &self->entries[h & (self->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    return;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    FUN_1426e3670(self, key);
}
}   // namespace f4m_14131c6f0

// @f4 0x14131cbc0
namespace f4m_14131cbc0 {
// src: PC_PDB_2019 0x14131cbc0

// Forgets everything queued for an object handle that is being cleared: its queued objects and its alias entry.

// The current thread's memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = uiSaved; }
    uint32_t uiSaved;
};

struct MemoryContextScope {
    void Enter(uint32_t auiContext)
    {
        uiSaved = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    void Leave() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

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

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    uint8_t unk10[0x40];
};
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            reinterpret_cast<T*>(&kLocal)->~T();
        }
    }

    void Clear();

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal[2];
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

    // Moves the removed entry's value out.
    struct AlwaysMatchExtractValueFunctor {
        mapped_type* pValue;
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, F& aFunctor);

    void* unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    uint32_t unk14;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;

    bool RemoveAndExtract(const typename kernel_type::key_type& aKey, typename kernel_type::mapped_type& aValue)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename kernel_type::AlwaysMatchExtractValueFunctor kFunctor = { &aValue };
        return this->ConditionalRemoveAt(pEntries, uiHash, aKey, kFunctor);
    }

    typename kernel_type::entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8>
        traits_type;

};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    uint32_t Find(const T& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace GameScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    struct QueuedObject {
        ~QueuedObject();

        void* unk00;
        void* unk08;
    };

    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);

    BSSpinLock kQueueLock;  // +0x50
    bool bResolveCalled;    // +0x58
    bool bIgnoringClear;    // +0x59
    bool bInitialLoadDone;  // +0x5a
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject> > QueuedObjectMap;
    QueuedObjectMap kQueuedObjects;  // +0x60
    BSTArray<unsigned __int64> kQueuedAliases;                                        // +0x90
};

// src: PC_PDB_2019 0x14131cbc0
void ObjectBindPolicy::ClearBoundInfoImpl(unsigned __int64 auiCObjHandle)
{
    const unsigned __int64 uiHandle = auiCObjHandle;
    MemoryContextGuard kContext(0x16);
    BSScript::IObjectHandlePolicy& kHandlePolicy = pVM->GetObjectHandlePolicy();
    {
        BSAutoLock<BSSpinLock> kLock(kQueueLock);
        if (uiHandle != kHandlePolicy.EmptyHandle() && !kHandlePolicy.HasParent(uiHandle)) {
            BSTSmallSharedArray<QueuedObject> queuedArray;
            if (kQueuedObjects.RemoveAndExtract(auiCObjHandle, queuedArray)) {
                queuedArray.Clear();
            }
        }
        const uint32_t uiIndex = kQueuedAliases.Find(uiHandle);
        if (uiIndex != 0xFFFFFFFF) {
            kQueuedAliases.RemoveAt(uiIndex);
        }
    }
}
}
}   // namespace f4m_14131cbc0

// @f4 0x14131cd70
namespace f4m_14131cd70 {
// src: PC_PDB_2019 0x14131cd70

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BGSBaseAlias;

class TESQuest
{
public:
    virtual ~TESQuest();
    char pad08[0x70 - 0x08];
    BSTArrayHeapAllocator kAliasAlloc;   // +0x70
    BSTArrayBase kAliasBase;             // +0x80

    struct AliasIterator
    {
        AliasIterator(BGSBaseAlias** apItem) : pItem(apItem) {}
        bool operator!=(const AliasIterator& arOther) const { return pItem != arOther.pItem; }
        AliasIterator& operator++() { ++pItem; return *this; }
        BGSBaseAlias*& operator*() const { return *pItem; }
        BGSBaseAlias** pItem;
    };
    AliasIterator AliasBegin() { BGSBaseAlias** p = 0; if (kAliasBase.size) p = static_cast<BGSBaseAlias**>(kAliasAlloc.data); return AliasIterator(p); }
    AliasIterator AliasEnd() { return AliasIterator(!kAliasBase.size ? 0 : static_cast<BGSBaseAlias**>(kAliasAlloc.data) + kAliasBase.size); }
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual void Unk10();
        virtual void Unk18();
        virtual void Unk20();
        virtual void Unk28();
        virtual unsigned __int64 EmptyHandle() const;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;
        virtual bool HasParent(unsigned __int64 auiHandle) const;
        virtual void Unk48();
        virtual void Unk50();
        virtual void Unk58();
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual IObjectHandlePolicy* GetObjectHandlePolicy();
    };

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);

        void ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle);

        IVirtualMachine* pVM;    // +0x08
        char pad10[0x50 - 0x10];
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void ClearFragments(unsigned int auiFormID);
    };
}

class GameVM
{
public:
    char pad00[0x368];
    GameScript::FragmentSystem kFragments;   // +0x368
};
extern "C" GameVM* DAT_1458d3308;

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(value_type& arValue) : pValue(&arValue) {}
        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, F& arFunctor);

    bool Extract(const key_type& arKey, key_type aKey, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        AlwaysMatchExtractValueFunctor kFunctor(arValue);
        return ConditionalRemoveAt(pEntries, uiHash, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;      // +0x04
    unsigned int uiFree;          // +0x08
    unsigned int uiLastFree;      // +0x0c
    entry_type* pSentinel;        // +0x10
    void* pAllocPad;              // +0x18
    entry_type* pEntries;         // +0x20
};

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&pHeap)->~T();
    }
    void Clear();

    unsigned int uiSize;
    unsigned int uiPad04;
    union {
        T* pHeap;
        char cLocal[sizeof(T)];
    };
};

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            ~QueuedObject();
            void* pObject;
            void* pScript;
            void* pData;
        };

        typedef BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<unsigned __int64>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
            8> QueuedTraits;
        typedef BSTScatterTableKernel<QueuedTraits> QueuedKernel;

        struct QueuedMap
        {
            bool RemoveAt(const unsigned __int64& arKey, unsigned __int64 auiKey, BSTSmallSharedArray<QueuedObject>& arValue)
            {
                return kKernel.Extract(arKey, auiKey, arValue);
            }
            void* pHashPad;           // +0x00
            QueuedKernel kKernel;     // +0x08
        };

        struct AliasArray
        {
            int Find(const unsigned __int64& arItem) const
            {
                int iIndex = -1;
                for (int i = 0; static_cast<unsigned int>(i) < kBase.size && iIndex == -1; ++i) {
                    if (static_cast<unsigned __int64*>(kAlloc.data)[i] == arItem)
                        iIndex = i;
                }
                return iIndex;
            }
            void RemoveAt(unsigned int auiIndex)
            {
                if (kBase.size == 1) {
                    if (kAlloc.data)
                        kBase.size = 0;
                } else {
                    kBase.MoveItems(kAlloc.data, auiIndex, auiIndex + 1, kBase.size - auiIndex - 1, 8);
                    --kBase.size;
                }
            }
            void Remove(const unsigned __int64& arItem)
            {
                int iIndex = Find(arItem);
                if (iIndex != -1)
                    RemoveAt(iIndex);
            }
            BSTArrayHeapAllocator kAlloc;
            BSTArrayBase kBase;
        };

    protected:
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);

    public:
        BSSpinLock kQueueLock;                         // +0x50
        bool bResolveCalled;                           // +0x58
        bool bIgnoringClear;                           // +0x59
        bool bInitialLoadDone;                         // +0x5a
        char pad5b[0x60 - 0x5b];
        QueuedMap kQueuedObjects;                      // +0x60
        AliasArray kQueuedAliases;                     // +0x90
    };

    struct ClearAliasFunctor
    {
        __forceinline ClearAliasFunctor(TESQuest::AliasIterator& arIter) : rIter(arIter) {}
        __forceinline void operator()(ObjectBindPolicy* apThis, BSScript::IObjectHandlePolicy* apPolicy) const
        {
            if (*rIter)
                apThis->ClearDiskLoadedBoundInfo(apPolicy->GetHandleForObject(0xa0, *rIter));
        }
        TESQuest::AliasIterator& rIter;
    };
}

void GameScript::ObjectBindPolicy::ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle)
{
    const unsigned __int64 uiHandle = auiCObjHandle;
    BSScript::IObjectHandlePolicy* pPolicy = pVM->GetObjectHandlePolicy();
    if (pPolicy->HandleIsType(0, uiHandle)) {
        TESForm* pForm = static_cast<TESForm*>(pPolicy->GetObjectForHandle(0, uiHandle));
        if (pForm)
            DAT_1458d3308->kFragments.ClearFragments(pForm->iFormID);
    }
    if (pPolicy->HandleIsType(0x50, uiHandle)) {
        TESQuest* pQuest = static_cast<TESQuest*>(pPolicy->GetObjectForHandle(0x50, uiHandle));
        if (pQuest) {
            for (TESQuest::AliasIterator it = pQuest->AliasBegin(), itEnd = pQuest->AliasEnd(); it != itEnd; ++it) {
                ClearAliasFunctor kClear(it);
                kClear(this, pPolicy);
            }
        }
    }

    MemoryContextScope kContext(0x16);
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    if (uiHandle != pPolicy->EmptyHandle() && !pPolicy->HasParent(uiHandle)) {
        BSTSmallSharedArray<QueuedObject> queuedArray;
        if (kQueuedObjects.RemoveAt(auiCObjHandle, uiHandle, queuedArray))
            queuedArray.Clear();
    }
    kQueuedAliases.Remove(uiHandle);
}
}   // namespace f4m_14131cd70

// @f4 0x14131cff0
namespace f4m_14131cff0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_14131cff0 {
    explicit MemoryContextScope_14131cff0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_14131cff0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

template <class T> class BSTSmallSharedArray {};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
    friend class GameScript::ObjectBindPolicy;

    template <class F>
    void KillTable(F& a_functor, bool a_freeMemory);

public:
    uint8_t unk00[0x28];
};

struct PendingArray_14131cff0 {
    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace GameScript {
class ObjectBindPolicy {
public:
    struct QueuedObject;
    struct ClearQueuedObjects {};

    typedef BSTScatterTableBase<BSTScatterTableTraits<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >, 8> > QueueTable;


protected:
    virtual void ClearAllBoundInfoImpl();

public:
    uint8_t unk08[0x48];
    BSSpinLock queueLock;           // +0x50
    uint8_t unk58[0x10];
    QueueTable queuedObjects;       // +0x68
    PendingArray_14131cff0 pending; // +0x90
};
}

// src: PC_PDB_2019 0x14131cff0
// Empties the queued-object table and frees the pending array, under the queue lock, with memory context 0x16.
void GameScript::ObjectBindPolicy::ClearAllBoundInfoImpl()
{
    MemoryContextScope_14131cff0 context(0x16);
    BSAutoLock<BSSpinLock> guard(queueLock);
    ClearQueuedObjects clear;
    queuedObjects.KillTable(clear, true);
    pending.Free();
}
}   // namespace f4m_14131cff0
