// src/f4staging/f4blk_140010000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14001a710
namespace f4m_14001a710 {
class TESForm;
class Actor;
class RangeFollowerInfo;
class RangeLeaderInfo;
class HandleManager;
class BSTSingletonSDMOpStaticBuffer;
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int auiFormID);
    template <class T, class Handle> void SaveFormID(BSPointerHandle<T, Handle> a_handle, unsigned int auiFormID);
    void SaveVariableSizedValue(unsigned int auiValue);
};

// A reference-counted object as NiPointer sees it: the low ten bits of the count record changes since the last one
class BSRefObject
{
public:
    virtual ~BSRefObject();
    virtual void OnRefCountChanged();   // slot 1

    void Release()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            OnRefCountChanged();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESForm {};

class Actor : public TESForm
{
public:
    void Release() { refCounted.Release(); }

    unsigned char unused000[0x20];
    BSRefObject refCounted;   // 0x20
};

// A handle to an actor, and the smart pointer the handle manager resolves it into
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// The part of the engine's smart pointer that the handle manager fills (the release is written out below)
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// The engine's hash table (BSTScatterTable). The shared headers do not carry it yet, so this is the part
// SaveGame uses; the constructor, the destructor, Kernel::SetAt and Rehash are the game's own functions.
struct BSTScatterTableDefaultKVStorage {};

// A slot of the table: the key, the value and the chain pointer (null while the slot is empty)
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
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
    typedef typename Traits::entry_type Entry;

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct ConstIterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        ConstIterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        ConstIterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        const Entry& operator*() const { return *m_entry; }
        const Entry* operator->() const { return m_entry; }
        bool operator!=(const ConstIterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    ConstIterator begin() const
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return ConstIterator(pEntry, pBufferEnd);
    }

    ConstIterator end() const
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return ConstIterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::ConstIterator ConstIterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    ConstIterator begin() const { return Base::begin(); }
    ConstIterator end() const { return Base::end(); }
    unsigned int size() const { return Base::size(); }
};

class RangeFollowerInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The lock the game holds while it uses the two maps
struct BSReadWriteLock
{
    unsigned int owningThread;
    unsigned int readCount;
    unsigned int writeCount;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int unused000;
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTHashMap<ActorHandle, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
typedef BSTHashMap<ActorHandle, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSReadWriteLock MapsLock;       // 0x4
    FollowerInfoMap FollowerInfo;   // 0x10
    LeaderInfoMap LeaderInfo;       // 0x40
};

// src: PC_PDB_2019 0x14001a710
void BGSRangeFormationsSingleton::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveVariableSizedValue(FollowerInfo.size());
    for (auto iter = FollowerInfo.begin(); iter != FollowerInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeFollowerInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->SaveVariableSizedValue(LeaderInfo.size());
    for (auto iter = LeaderInfo.begin(); iter != LeaderInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeLeaderInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_14001a710

// @f4 0x14001ae50
namespace f4m_14001ae50 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_14001dcd0(__int64, __int64, int);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

void FUN_14001ae50(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    unsigned int v1045;
    unsigned int v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    {
        __int64 v_lh0;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
    v1008 = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 28));
        if (v1009 == (unsigned int)0) goto L14001aed2;
        v1010 = (__int64)(v1007 + (__int64)16);
        v1011 = (unsigned int)((unsigned int)0);
        do {
            v1009 = (unsigned int)(v1009 - (unsigned int)1);
            if ((__int64)*(__int64*)((char*)(v1010)) != v1011) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) - 8));
                if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                    v1013 = (__int64)((__int64)DAT_1438cce00);
                    v1014 = (__int64)((__int64)DAT_1438cc980);
                    FUN_141b0f450((__int64)(v1014), (__int64)(v1013));
                }
                v1028 = (__int64)((__int64)DAT_1438cc980);
                v1029 = (unsigned int)((unsigned int)0);
                v1030 = (__int64)(v1012);
                FUN_141b0f2e0((__int64)(v1028), (__int64)(v1030), (int)((int)(v1029)));
                *(__int64*)((char*)(v1010)) = (__int64)(v1011);
            }
            v1010 = (__int64)(v1010 + (__int64)24);
        } while (v1009 != (unsigned int)0);
        goto L14001aed2;
    }
    v1045 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)(a0)) + 28) = (int)(v1045);
    L14001aed2:;
    v1046 = (unsigned int)(*(int*)((char*)(v1008) + 28));
    v1047 = (__int64)(v1008 + (__int64)72);
    v1048 = (__int64)((__int64)&v_lh0);
    v1049 = (unsigned int)((unsigned int)0);
    *(int*)((char*)(v1008) + 32) = (int)(v1046);
    *(int*)((char*)(v1008) + 36) = (int)(v1046);
    }
    FUN_14001dcd0((__int64)(v1047), (__int64)(v1048), (int)((int)(v1049)));
    return;
}
}   // namespace f4m_14001ae50
