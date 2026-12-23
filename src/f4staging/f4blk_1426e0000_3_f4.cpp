// src/f4staging/f4blk_1426e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1426e3670
namespace f4m_1426e3670 {
// src: PC_PDB_2019 0x14131cbc0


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

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void RemoveAllBoundObjects(unsigned __int64 auiHandle);
};
class BoundScript;
}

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
            FUN_141324470(&kLocal, 0);
        }
    }

    void Clear();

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
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer();
    T* pObject;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);

    void ClearBoundInfo(unsigned __int64 auiCObjHandle);

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    BSSpinLock kAttachedScriptsLock;            // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e3670
void ObjectBindPolicy::ClearBoundInfo(unsigned __int64 auiCObjHandle)
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        ClearBoundInfoImpl(auiCObjHandle);
        MemoryContextGuard kContext(0x16);
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        pBindInterface->RemoveAllBoundObjects(auiCObjHandle);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript> > attachedScripts;
        kAttachedScripts.RemoveAndExtract(auiCObjHandle, attachedScripts);
        attachedScripts.Clear();
    }
}
}
}   // namespace f4m_1426e3670

// @f4 0x1426e37c0
namespace f4m_1426e37c0 {
struct BSTObjectArenaScrapAllocBase {
    void* scrap;
    BSTObjectArenaScrapAllocBase();
    void DeallocateAll();
};

struct BSTObjectArenaScrapAlloc {};

template <typename T, typename Alloc, int N>
struct BSTObjectArena : public BSTObjectArenaScrapAllocBase {
    struct Chunk {
        T items[N];
        Chunk* next;
    };
    Chunk* headBlock;
    Chunk** tailPtr;
    Chunk* tailBlock;
    void* unk20;
    void* curEnd;
    T* cur;
    unsigned int count;
    unsigned int unk44;

    BSTObjectArena() {
        headBlock = 0;
        tailPtr = &headBlock;
        tailBlock = 0;
        unk20 = 0;
        curEnd = 0;
        cur = 0;
        count = 0;
    }
    ~BSTObjectArena();
};

struct CopyHandlesFunctor {
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>* arena;
    CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>& a) : arena(&a) {}
};

extern void FUN_1426e73b0(const void* map, CopyHandlesFunctor& fn);

namespace BSScript {
struct ObjectBindPolicy {
    unsigned char unk0[0x18];
    BSSpinLock lock;
    unsigned char unk20[8];
    unsigned char map[0x28];

    void ClearAllDiskLoadedBoundInfo();
    void ClearDiskLoadedBoundInfo(unsigned __int64 handle);
};
}

// src: PC_PDB_2019 0x1426e37c0
void BSScript::ObjectBindPolicy::ClearAllDiskLoadedBoundInfo() {
    BSAutoLock<BSSpinLock> guard(lock);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> arena;
    CopyHandlesFunctor fn(arena);
    FUN_1426e73b0(map, fn);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>::Chunk* blk = arena.headBlock;
    unsigned int rem = arena.count;
    unsigned __int64* p = arena.cur;
    unsigned __int64* end = (unsigned __int64*)((char*)blk + 0x100);
    while (rem != 0) {
        rem--;
        ClearDiskLoadedBoundInfo(*p);
        p++;
        if (p >= end) {
            blk = blk->next;
            if (blk) {
                p = blk->items;
                end = (unsigned __int64*)((char*)blk + 0x100);
            }
        }
    }
}
}   // namespace f4m_1426e37c0

// @f4 0x1426e38d0
namespace f4m_1426e38d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1426e38d0
{
    explicit ScopedMemoryContext_1426e38d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1426e38d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSAutoLock_1426e38d0
{
    explicit BSAutoLock_1426e38d0(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~BSAutoLock_1426e38d0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Obj
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void* Get30();
};

struct Holder
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual Obj* Get198();
};

struct Pair_1426e38d0
{
    void* first;
    void* second;
};

struct Table_1426e38d0
{
    void FUN_1426e7a30(Pair_1426e38d0* pair, int zero) throw();
};

struct Self_1426e38d0
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Get30();
    Holder* holder;         // 0x08
    void* field10;          // 0x10
    BSSpinLock lock;        // 0x18
    char pad20[8];
    Table_1426e38d0 table;  // 0x28

    void FUN_1426e38d0();
};

void Self_1426e38d0::FUN_1426e38d0()
{
    ScopedMemoryContext_1426e38d0 memoryContext(0x16);
    Get30();
    BSAutoLock_1426e38d0 guard(&lock);
    void* result = holder->Get198()->Get30();
    Pair_1426e38d0 pair;
    pair.first = field10;
    pair.second = result;
    table.FUN_1426e7a30(&pair, 0);
}
}   // namespace f4m_1426e38d0

// @f4 0x1426e39a0
namespace f4m_1426e39a0 {
// src: PC_PDB_2019 0x1426e39a0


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

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void RemoveAllBoundObjects(unsigned __int64 auiHandle);
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64 auiHandle);
};
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* FUN_141324470(void* apThis, unsigned int auiFlags);


// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a) : pObject(a.pObject)
    {
        if (a.pObject) _InterlockedIncrement((long*)a.pObject);
    }
    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& a);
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
            FUN_141324470(&kLocal, 0);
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

    void Clear();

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

    struct AlwaysMatchFunctor {
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, F& aFunctor);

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

    bool Remove(const key_type& aKey)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename kernel_type::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(pEntries, uiHash, aKey, kFunctor);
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
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual bool IsIgnoringClear(unsigned __int64 auiCObjHandle);

    void ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle);

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    BSSpinLock kAttachedScriptsLock;            // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e39a0
void ObjectBindPolicy::ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle)
{
    if (!IsIgnoringClear(auiCObjHandle) && auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        MemoryContextGuard kContext(0x16);
        ClearDiskLoadedBoundInfoImpl(auiCObjHandle);
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        pBindInterface->RemoveAllDiskLoadedBoundObjects(auiCObjHandle);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript> > boundArray;
        if (kAttachedScripts.GetAt(auiCObjHandle, boundArray)) {
            kAttachedScripts.Remove(auiCObjHandle);
            boundArray.Clear();
        }
    }
}
}
}   // namespace f4m_1426e39a0

// @f4 0x1426e3c40
namespace f4m_1426e3c40 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
class BSFixedString;

enum MEM_CONTEXT { kScriptContext = 22 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSScript {
class Object;
class IVirtualMachine;
typedef BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface();
    virtual uint64_t GetObjectHandle(const ObjectPtr& object) = 0;
    virtual bool TypeCanBeBound(const BSFixedString& typeName, uint64_t handle) = 0;
    virtual void BindObject(const ObjectPtr& object, uint64_t handle, bool attached) = 0;
    virtual void HandleLoadedBinding(const ObjectPtr& object, uint64_t handle, bool attached) = 0;
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    void HandleLoadedBinding(const ObjectPtr& object, uint64_t handle, bool attached);

private:
    IVirtualMachine* vm;
    IVMObjectBindInterface* bindInterface;
};

// src: PC_PDB_2019 0x1426e3c40
void ObjectBindPolicy::HandleLoadedBinding(const ObjectPtr& object, uint64_t handle, bool attached)
{
    AutoMemContext context(kScriptContext);
    if (bindInterface)
        bindInterface->HandleLoadedBinding(object, handle, attached);
}
}
}   // namespace f4m_1426e3c40

// @f4 0x1426e3d10
namespace f4m_1426e3d10 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
 static MemoryManager& GetInstance(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
 void Deallocate(void*,bool);
protected:static void UpdateInitState(char*,unsigned*);
};
class BSFixedString {public:const char* pData;~BSFixedString();};
class BSIntrusiveRefCounted {public:unsigned uiRefCount;};
namespace BSScript {
// src: PC_PDB_2019 bsscript/bsscriptboundscript.h:31
class BoundScript : public BSIntrusiveRefCounted {
public:
 BSFixedString sType;
 enum DiffType {None};
 DiffType eDiffType:3;
 unsigned uiPropertyCount:29;
 void ClearProperties();
 ~BoundScript(){ClearProperties();}
 static void operator delete(void* object){MemoryManager::GetInstance().Deallocate(object,false);}
};
}
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
public:T* pObject;
 ~BSTSmartPointer(){T* object=pObject;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 T* get()const{return pObject;}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:ScrapHeap* pScrapHeap;void* pBuffer;unsigned uiAllocSize;
 BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0){}
 void Deallocate();
};
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
template<class T>class BSTArrayConstIterator {
protected:const T* pCurrent;
public:
 BSTArrayConstIterator(const T* current):pCurrent(current){}
 BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
 ~BSTArrayConstIterator(){}
};
template<class T>class BSTArrayIterator:public BSTArrayConstIterator<T> {
public:
 BSTArrayIterator(T* current):BSTArrayConstIterator<T>(current){}
 BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
 T& operator*()const{return *const_cast<T*>(this->pCurrent);}
 BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
 bool operator!=(const BSTArrayIterator& other)const{return this->pCurrent!=other.pCurrent;}
 ~BSTArrayIterator(){}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:
 BSTArray(){FUN_141b10d00(this);}
 ~BSTArray(){
  T* current=static_cast<T*>(this->pBuffer);
  if(current){if(this->size){size_t remaining=this->size;do{current->~T();++current;}while(--remaining);}this->Deallocate();this->size=0;}
  FUN_141b10fc0(this);
 }
 BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(this->size==0?0:static_cast<T*>(this->pBuffer));}
 BSTArrayIterator<T> end(){return BSTArrayIterator<T>(this->size==0?0:static_cast<T*>(this->pBuffer)+this->size);}
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator>{};
namespace BSScript {
// ABI views of the existing interface slots.
class IObjectHandlePolicy {
public:const void* const* pVtable;
 unsigned __int64 GetEmptyHandle(){typedef unsigned __int64(*Method)(IObjectHandlePolicy*);return reinterpret_cast<Method>(const_cast<void*>(pVtable[6]))(this);}
};
class IVirtualMachine {
public:const void* const* pVtable;
 IObjectHandlePolicy* GetObjectHandlePolicy(){typedef IObjectHandlePolicy*(*Method)(IVirtualMachine*);return reinterpret_cast<Method>(const_cast<void*>(pVtable[51]))(this);}
};
class ObjectBindPolicy {
public:
 const void* const* pVtable;IVirtualMachine* pVM;
 unsigned GetBoundInfoSize(unsigned __int64)const;
 void GetBoundInfoDiff(unsigned __int64,BSScrapArray<BSTSmartPointer<BoundScript> >&)const;
protected:
 static unsigned GetBoundInfoSaveSize(const BoundScript*);
 unsigned GetExtraInfoSize(unsigned __int64 handle)const{typedef unsigned(*Method)(const ObjectBindPolicy*,unsigned __int64);return reinterpret_cast<Method>(const_cast<void*>(pVtable[8]))(this,handle);}
};
// src: PC_PDB_2019 0x1426e3d10
unsigned ObjectBindPolicy::GetBoundInfoSize(unsigned __int64 auiCObjHandle)const {
 unsigned size=0;
 if(auiCObjHandle!=pVM->GetObjectHandlePolicy()->GetEmptyHandle()){
  BSScrapArray<BSTSmartPointer<BoundScript> > kboundScripts;
  GetBoundInfoDiff(auiCObjHandle,kboundScripts);
  unsigned scriptSize=0;
  for(auto& script:kboundScripts)scriptSize+=GetBoundInfoSaveSize(script.get());
  unsigned extraSize=GetExtraInfoSize(auiCObjHandle);
  if(scriptSize||extraSize)size=scriptSize+extraSize+6;
 }
 return size;
}
}
}   // namespace f4m_1426e3d10
