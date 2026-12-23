// src/f4staging/f4blk_140c90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140c90be0
namespace f4m_140c90be0 {
// src: PC_PDB_2019 0x140c90be0

class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
    operator unsigned int() const { return handle; }

    unsigned int handle;
};

extern unsigned int DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

extern char DAT_143784f0c[];
extern BSSpinLock DAT_145a6b3b8;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

struct BSTSetKeyValuePolicy {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel() {}
    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140c95bf0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class T>
class BSTSet;

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_143784f0c)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    friend class BSTSet<typename Kernel::Key>;
    ~BSTScatterTableBase();
    bool SetAtImpl(const typename Kernel::Key& key, const typename Kernel::Value& value);

private:
    void Rehash();
};

template <class T>
class BSTSet {
public:
    bool Insert(const T& key) { return table.SetAtImpl(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<T>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace {

class ChildMarkerSet : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSet<BSPointerHandle<TESObjectREFR> > markers;
};

}  // namespace

typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> > AcousticChildMapTable;

extern AcousticChildMapTable DAT_143787fb8;

namespace {

void RegisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
{
    BSTSmartPointer<ChildMarkerSet> spset;
    if (aSpaceRef == DAT_1438cce04 || aMarkerRef == DAT_1438cce04)
        return;

    {
        BSAutoLock<BSSpinLock> lock(DAT_145a6b3b8);
        if (!DAT_143787fb8.GetAtImpl(aSpaceRef, spset)) {
            spset = new ChildMarkerSet();
            DAT_143787fb8.SetAt(aSpaceRef, spset);
        }
        spset->markers.Insert(aMarkerRef);
    }
}

}  // namespace
}   // namespace f4m_140c90be0

// @f4 0x140c90e40
namespace f4m_140c90e40 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

struct AlwaysMatchFunctor
{
};

namespace
{
    // src: PC_PDB_2019 (BSTSet<BSPointerHandle<TESObjectREFR>>: its capacity at 0x4, the free count at 0x8, the entries at 0x20)
    class ChildMarkerHandleSet
    {
    public:
        struct Entry;

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return FUN_140c933b0(pEntries, uiHash, akKey, kFunctor);
        }

        unsigned int size() const { return uiCapacity - uiFree; }

        bool FUN_140c933b0(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

        unsigned int uiPad00;      // 0x00
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiGood;       // 0x0c
        const void* pSentinel;     // 0x10
        unsigned __int64 uiPad18;  // 0x18
        Entry* pEntries;           // 0x20
    };

    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { FUN_140c2c9e0(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void FUN_140c2c9e0(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        ChildMarkerHandleSet kChildren;   // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return kTable.FUN_140c93470(kTable.pEntries, uiHash, akKey, kFunctor);
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (kTable.pEntries)
            {
                const Entry* pEntry = &kTable.pEntries[auiHash & (kTable.uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != kTable.pEndMarker);
                }
            }
            return pFound;
        }

        // src: PC_PDB_2019 (BSTScatterTableKernel: its capacity at 0x4, the end marker at 0x10, the entries at 0x20)
        class Kernel
        {
        public:
            bool FUN_140c93470(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

            unsigned int uiPad00;      // 0x00
            unsigned int uiCapacity;   // 0x04
            unsigned int uiFree;       // 0x08
            unsigned int uiGood;       // 0x0c
            Entry* pEndMarker;         // 0x10
            unsigned __int64 uiPad18;  // 0x18
            Entry* pEntries;           // 0x20
        };

        void* pUnknown00;
        Kernel kTable;   // 0x08
    };
}

extern BSSpinLock DAT_145a6b3b8;        // AcousticChildLock
extern ChildMarkerMap DAT_143787fb0;    // the child markers of each acoustic parent marker

namespace
{
    // Unregisters a child marker from its acoustic parent marker, and forgets the parent once it has none left.
    // src: PC_PDB_2019 0x140c90e40
    void UnregisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b8);
        if (DAT_143787fb0.GetAt(aSpaceRef, spChildren))
        {
            spChildren.pObject->kChildren.Remove(aMarkerRef);
            if (spChildren.pObject->kChildren.size() == 0)
                DAT_143787fb0.Remove(aSpaceRef);
        }
    }
}
}   // namespace f4m_140c90e40

// @f4 0x140c90ff0
namespace f4m_140c90ff0 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

namespace
{
    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { FUN_140c2c9e0(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void FUN_140c2c9e0(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        char kChildren[0x30];      // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // The lambda that turns each child marker on or off: it captures the flag by reference.
    struct ActivateChildMarker
    {
        bool* pbActivate;
    };

    // src: PC_PDB_2019 (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: holds the lambda by pointer)
    struct SetForEachConstShimFunctor
    {
        ActivateChildMarker* pFunctor;
    };

    // BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>> traits>::ForEachImpl<SetForEachConstShimFunctor<lambda>>
    void FUN_140c94340(void* apSet, const SetForEachConstShimFunctor& arFunctor) throw();

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
                }
            }
            return pFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };
}

extern BSSpinLock DAT_145a6b3b8;        // AcousticChildLock
extern ChildMarkerMap DAT_143787fb0;    // the child markers of each acoustic parent marker

namespace
{
    // Turns the child markers of an acoustic parent marker on or off.
    // src: PC_PDB_2019 0x140c90ff0
    void UpdateAcousticChildMarkers(BSPointerHandle<TESObjectREFR> aSpaceRef, bool aActivate)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b8);
        if (DAT_143787fb0.GetAt(aSpaceRef, spChildren))
        {
            ActivateChildMarker kActivate = { &aActivate };
            SetForEachConstShimFunctor kShim = { &kActivate };
            FUN_140c94340(spChildren.pObject->kChildren, kShim);
        }
    }
}
}   // namespace f4m_140c90ff0
