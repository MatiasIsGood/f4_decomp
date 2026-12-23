// src/f4staging/f4blk_1416f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1416f6170
namespace f4m_1416f6170 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0xc0];
	unsigned __int64 uc0;
};



unsigned char FUN_1416f6170(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (v0->uc0 == auiArg1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1416f6170

// @f4 0x1416f6190
namespace f4m_1416f6190 {
void* FUN_1416f6190(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1416f6190

// @f4 0x1416f61a0
namespace f4m_1416f61a0 {
extern "C" {
void* FUN_1416269a0(void* aObject);
void* FUN_1416fbff0(void* aOwner);
extern void* DAT_145b02e50;
}

int FUN_1416f61a0(void** aOwner, void** aObject)
{
    void* object = *aObject;
    if (object) {
        void* found = FUN_1416269a0(object);
        if (*(void**)found == DAT_145b02e50) {
            void* value = *aObject;
            void* slot = FUN_1416fbff0(*aOwner);
            if (slot) {
                *(void**)slot = value;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1416f61a0

// @f4 0x1416f6200
namespace f4m_1416f6200 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    int md8;
};

struct Object2
{
    uint8_t pad0[0x68];
    int32_t m68;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0xc0];
    void* mc0;
};

Object3* FUN_1416fbf60(void*) throw();
void FUN_1416f6200(Object4* apArg1, Object* __restrict apArg2, void* apArg3)
{
    if (apArg2)
    {
        int cur = 1;
        if (apArg2->md8 > cur)
        {
            __int64 cur2 = 8;
            int value6;
            do
            {
                Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg2->md0 + cur2));
                value6 = sub->m68;
                if (value6 > 0)
                {
                    int value4 = value6;
                    Object3* result = (Object3*)FUN_1416fbf60(apArg3);
                    if (result)
                    {
                        result->m0 = value4 - 1;
                    }
                    value6 = value4;
                }
                cur2 = cur2 + 8;
                cur = cur + 1;
            } while ((cur) < apArg2->md8);
        }
    }
    else
    {
        unsigned int cur3 = 0;
        if (apArg1->m10 > cur3)
        {
            do
            {
                Object5* sub2 = (Object5*)(((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]);
                if ((((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]) != 0 && sub2->mc0)
                {
                    Object3* result2 = (Object3*)FUN_1416fbf60(apArg3);
                    if (result2 != 0)
                    {
                        result2->m0 = cur3;
                    }
                }
                cur3 = cur3 + 1;
            } while (((unsigned int)(cur3)) < apArg1->m10);
        }
    }
}
}   // namespace f4m_1416f6200

// @f4 0x1416f6c40
namespace f4m_1416f6c40 {
class hkbStateMachine;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

struct BSTDefaultScatterTable;

// `anonymous namespace'::AddStateMachineTemplateToMap (the anonymous namespace cannot be named in a matching symbol).
// src: PC_PDB_2019 0x1416f6c40
void FUN_1416f6c40(const BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arStoredMap,
                   hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& arIdToStateMachineTemplateMap)
{
    AddToIdMapFunctor kFunctor = {arIdToStateMachineTemplateMap};
    arStoredMap.ForEachImpl(kFunctor);
}
}   // namespace f4m_1416f6c40

// @f4 0x1416f6d00
namespace f4m_1416f6d00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned int, unsigned __int64);

unsigned int FUN_1416f6d00(Object* apThis, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	FUN_1416dca50(apThis->u0, DAT_14382a4d0, (unsigned short)auiArg1, auiArg2);
	return 1;
}
}   // namespace f4m_1416f6d00

// @f4 0x1416f6d40
namespace f4m_1416f6d40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1416f6d40(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416f6d40

// @f4 0x1416f6dd0
namespace f4m_1416f6dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416f6dd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416f6dd0

// @f4 0x1416f6e20
namespace f4m_1416f6e20 {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* DAT_1438ccfd0;
void FUN_1400041b0(ObjectRegistry* registry, Object* object);

bool FUN_1416f6e20(Object* const& entry)
{
    RegistryOwner* owner = DAT_1438ccfd0;
    Object* object = entry;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1416f6e20

// @f4 0x1416f6e80
namespace f4m_1416f6e80 {
struct Result0;
struct Object;

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* FUN_1416fbf60();

unsigned int FUN_1416f6e80(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = FUN_1416fbf60();
	Result0* v0 = r0;
	if (v0)
	{
	v0->u0 = (unsigned int)auiArg1;
	}
	return apThis->u38 - 1;
}
}   // namespace f4m_1416f6e80

// @f4 0x1416f6eb0
namespace f4m_1416f6eb0 {
uint64_t FUN_1416fbff0();

uint32_t FUN_1416f6eb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1416fbff0();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_1416f6eb0

// @f4 0x1416f6ee0
namespace f4m_1416f6ee0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416f6ee0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTSmallArray with 32 bytes of local storage.
struct Unknown1416f6ee0SmallArray {
    Unknown1416f6ee0SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint64_t local[4];
    };
    BSTArrayBase base;
};

// Identifies a loaded behavior subgraph.  src: PC_PDB_2019 SubgraphHandle
struct SubgraphHandle {
    uint64_t ulHandle;
};

namespace {

// A behavior graph waiting to be swapped in.  src: PC_PDB_2019 (anonymous namespace)::BehaviorGraphSwapData (name)
struct BehaviorGraphSwapData {
    BehaviorGraphSwapData(SubgraphHandle aHandle) : Handle(aHandle), unk08(nullptr), unk40(false), unk41(false) {}

    SubgraphHandle Handle;
    void* unk08;
    Unknown1416f6ee0SmallArray unk10;
    bool unk40;
    bool unk41;
};

} // namespace

// BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1416f6ee0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>::Add<SubgraphHandle>.
    // src: PC_PDB_2019 0x1416f6ee0
    uint32_t FUN_1416f6ee0(SubgraphHandle aP0);
};

uint32_t Unknown1416f6ee0Array::FUN_1416f6ee0(SubgraphHandle aP0)
{
    Unknown1416f6ee0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BehaviorGraphSwapData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BehaviorGraphSwapData*>(data) + index) BehaviorGraphSwapData(aP0);
    }
    return index;
}
}   // namespace f4m_1416f6ee0

// @f4 0x1416f6f80
namespace f4m_1416f6f80 {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1416fba60(void*, unsigned __int64);
void FUN_1416fa2a0(Arg2*, unsigned __int64);

void FUN_1416f6f80(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x73;
	FUN_1416fba60(&apArg2->k80, auiArg1);
	DAT_146a8c9c0 = v0;
	return;
	}
	FUN_1416fa2a0(apArg2, auiArg1);
}
}   // namespace f4m_1416f6f80
