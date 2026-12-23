// src/f4staging/f4blk_140010000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14001bab0
namespace f4m_14001bab0 {
class HandleManager;
class RangeFollowerInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy is written out, so the handle passed by value to QFollowerInfo goes through a stack copy;
    // the implicit copy passes it differently and the function comes out 11 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    // src: modding-community name (bit 11 of the form flags marks a disabled reference)
    // Q14: the bit is shifted down and tested in a byte; testing the mask in place gives one test instruction.
    bool IsDisabled() const { return (uint8_t)(formFlags >> 11) & 1; }
    // src: modding-community name (bit 5 of the form flags marks a deleted form)
    bool IsDeleted() const { return (uint8_t)(formFlags >> 5) & 1; }

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor; none of its own members is used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aStart);
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSPointerHandle<Actor>,RangeFollowerInfo*,BSTScatterTableDefaultKVStorage>)
template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<...>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class Key, class T, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
// src: reasoned layout (the counts first, the entry array at 20, where the removal reads it)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 0x14001ca10
    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, Functor& arFunctor);

    // src: reasoned name (removes the entry of a key, whatever its value)
    bool Remove(const key_type& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.m_handle.m_handle, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt(pEntries, uiHash, arKey, functor);
    }

    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiCapacity;        // 0c
    void* pEntriesEnd;          // 10
    uint64_t unk18;             // 18
    entry_type* pEntries;       // 20
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage> >, 8> > FollowerInfoKernel;

// src: PC_PDB_2019 (RangeFollowerInfo)
// src: reasoned name (the member: the time until which the follower is kept)
class RangeFollowerInfo
{
public:
    float fExpireTime;          // 00
};

// src: PC_PDB_2019 (BGSRangeFormationsSingleton)
// src: reasoned layout (the follower table at 18; the members before it are not used here)
class BGSRangeFormationsSingleton
{
public:
    // src: PC_PDB_2019 0x14001a300
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahfollower);

    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    FollowerInfoKernel followerInfoMap;     // 18
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up
extern "C" float DAT_145ac7a08;             // the time the follower times are compared with

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/AI/BGSProcedureRange.cpp)
// src: reasoned name (the captures: the singleton, a flag that drops every follower, a flag set once one is dropped)
struct lambda_53988c36a183fc66f0cb842d2b07498d
{
    BGSRangeFormationsSingleton* pThis;     // 00
    bool& bClearAll;                        // 08
    bool& bRemovedAny;                      // 10

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const;
};

// src: PC_PDB_2019 0x14001bab0
BSContainer::ForEachResult lambda_53988c36a183fc66f0cb842d2b07498d::operator()(
    BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const
{
    // Look the follower up; the reference is dropped at the end.
    // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here and
    // handing it to the holder loads the pointer right after the lookup instead of after QFollowerInfo.
    BSScopedHandleRef<Actor> spfollower(LookupActorByHandle(ahfollower));
    RangeFollowerInfo* pInfo = pThis->QFollowerInfo(ahfollower);

    // A follower leaves when all are dropped, when it or its info is gone, when it is disabled or deleted, or
    // when its time is up.
    abremoveFollower = bClearAll || !spfollower || !pInfo || spfollower->IsDisabled() || spfollower->IsDeleted()
        || pInfo->fExpireTime - DAT_145ac7a08 <= 0.0f;

    if (abremoveFollower)
    {
        // Free its info and take it out of the table.
        GetHeapManager().Deallocate(pInfo, false);
        pThis->followerInfoMap.Remove(ahfollower);
        bRemovedAny = true;
    }
    // Go on with the next follower.
    return BSContainer::kContinue;
}
}   // namespace f4m_14001bab0
