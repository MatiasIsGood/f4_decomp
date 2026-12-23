// src/f4staging/f4blk_140010000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140019f20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140019f20 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            T* incoming = object;
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }

    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    void clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator erase(const iterator& arIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(arIt.pEntry - static_cast<T*>(this->data));
        if (this->size == 1)
            clear();
        else {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        if (!this->size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, K& aKey, V& aValue) const
    {
        if (aIter.entry) {
            aKey = aIter.entry->first;
            aValue = aIter.entry->second;
        }
    }

    __forceinline void RemoveAt(iterator& it)
    {
        Entry* entry = it.entry;
        Entry* next = entry;
        if (entry) {
            Entry* victim = entry->next;
            if (victim) {
                if (victim == sentinel) {
                    Entry* home = entries + (Hash(entry->first) & (size - 1));
                    if (home != entry) {
                        while (home->next != entry)
                            home = home->next;
                        home->next = sentinel;
                    }
                    victim = entry;
                    next = entry + 1;
                } else {
                    entry->first = victim->first;
                    entry->second = victim->second;
                    entry->next = victim->next;
                    if (victim < entry)
                        next = entry + 1;
                }
                victim->next = 0;
                ++free;
            }
            while (!IsValidEntry(next, it.last))
                ++next;
        }
        it.entry = next;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

extern float DAT_145ac7a08;   // the AI clock's current time

class AITimeStamp {
public:
    float GetTimeLeft() const { return fTime - DAT_145ac7a08; }

    float fTime;
};

class RangeFollowerInfo;

class RangeLeaderInfo {
public:
    friend class BGSRangeFormationsSingleton;

public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

private:
    void Regroup(BSPointerHandle<Actor> ahLeader);

public:
    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BGSRangeFormationsSingleton;

struct UpdateFollowersFunctor {
    BGSRangeFormationsSingleton* pthis;
    bool& bremoveLeader;
    bool& bremovedAny;

    BSContainer::ForEachResult FUN_14001bab0(BSPointerHandle<Actor>& ahFollower, bool& abRemove) const;
};

class BGSRangeFormationsSingleton {
public:
    void Update();

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*> LeaderInfoMap;
};

// src: PC_PDB_2019 0x140019f20
void BGSRangeFormationsSingleton::Update()
{
    BSAutoWriteLock lock(MapsLock);

    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator itL = LeaderInfoMap.begin();
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator& iter = itL;   // Q14: the walk goes through a reference
    while (iter != LeaderInfoMap.end()) {
        BSPointerHandle<Actor> hleader;
        RangeLeaderInfo* pleader = 0;
        LeaderInfoMap.GetAt(iter, hleader, pleader);
        bool bremoveLeader = false;
        bool bremovedAny = false;
        if (pleader) {
            {
                NiPointer<Actor> spleader;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hleader, spleader);
                bremoveLeader = !spleader || spleader->IsDisabled() || spleader->IsDeleted() || !(pleader->fExpiration.GetTimeLeft() > 0.0f);

                BSTArray<BSPointerHandle<Actor> >& rfollowers = pleader->FollowersA;
                UpdateFollowersFunctor functor = { this, bremoveLeader, bremovedAny };
                BSTArray<BSPointerHandle<Actor> >::iterator it = rfollowers.begin();
                BSContainer::ForEachResult result = BSContainer::kContinue;
                BSTArray<BSPointerHandle<Actor> >::iterator& iterF = it;   // Q14: the walk goes through a reference
                while (iterF != rfollowers.end() && result == BSContainer::kContinue) {
                    bool bremove = false;
                    result = functor.FUN_14001bab0(*iterF, bremove);
                    if (bremove)
                        iterF = rfollowers.erase(iterF);
                    else
                        ++iterF;
                }
            }
            if (bremoveLeader) {
                delete pleader;
                LeaderInfoMap.RemoveAt(iter);
                continue;
            }
            if (bremovedAny)
                pleader->Regroup(hleader);
        }
        ++iter;
    }
}
}   // namespace f4m_140019f20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
