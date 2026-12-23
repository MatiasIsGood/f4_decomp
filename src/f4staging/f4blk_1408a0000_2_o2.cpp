// src/f4staging/f4blk_1408a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"

// @f4 0x1408a2120
namespace f4m_1408a2120 {
// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: modding community
struct TESObjectREFR
{
    uintptr_t formVtable;
    uintptr_t formData;
    uintptr_t formFlagsAndID;
    uintptr_t formType;
    BSHandleRefObject handleRef;
    uintptr_t unknownReference30;
    uintptr_t unknownReference38;
    uintptr_t unknownReference40;
    uintptr_t unknownReference48;
    uintptr_t unknownReference50;
    uintptr_t unknownReference58;
    uintptr_t unknownReference60;
    uintptr_t unknownReference68;
    uintptr_t unknownReference70;
    uintptr_t unknownReference78;
    uintptr_t unknownReference80;
    uintptr_t unknownReference88;
    uintptr_t unknownReference90;
    uintptr_t unknownReference98;
    uintptr_t unknownReferenceA0;
    uintptr_t unknownReferenceA8;
    uintptr_t unknownReferenceB0;
    uintptr_t unknownReferenceB8;
    uintptr_t unknownReferenceC0;
    uintptr_t unknownReferenceC8;

    __m128 position;
};

// src: reasoned name
struct ReferenceHandle
{
    uint32_t value;
};

// src: reasoned name
struct ReferenceCandidate
{
    TESObjectREFR* reference;
    ReferenceHandle handle;

    ReferenceCandidate(TESObjectREFR* ref, const ReferenceHandle& refHandle)
        : reference(ref), handle(refHandle)
    {}
};

// src: reasoned name
struct ReferencePointer
{
    TESObjectREFR* reference;
};

// src: reasoned name
struct ResolvedTarget
{
    ReferencePointer owned;
    ReferencePointer selected;
};

// src: reasoned name
struct ReferencePosition
{
    uintptr_t unknownPosition0;
    uintptr_t unknownPosition8;
    uintptr_t unknownPosition10;
    uintptr_t unknownPosition18;
    uintptr_t unknownPosition20;
    uintptr_t unknownPosition28;
    uintptr_t unknownPosition30;
    uintptr_t unknownPosition38;
    uintptr_t unknownPosition40;
    uintptr_t unknownPosition48;
    uintptr_t unknownPosition50;
    uintptr_t unknownPosition58;
    uintptr_t unknownPosition60;
    uintptr_t unknownPosition68;

    NiPoint3 position;
};

// src: reasoned name
struct DirectionQuery
{
    uintptr_t unknownQuery0;
    uintptr_t unknownQuery8;
    uintptr_t unknownQuery10;
    uintptr_t unknownQuery18;
    uintptr_t unknownQuery20;
    uintptr_t unknownQuery28;
    uintptr_t unknownQuery30;
    uintptr_t unknownQuery38;

    void* context;
    uintptr_t unknownQuery48;
    uintptr_t unknownQuery50;
    uintptr_t unknownQuery58;
    uintptr_t unknownQuery60;

    ReferenceHandle handle;
    uint32_t unknownQuery6C;
    uintptr_t unknownQuery70;
    uintptr_t unknownQuery78;
    uintptr_t unknownQuery80;
    uintptr_t unknownQuery88;
    uintptr_t unknownQuery90;
    uintptr_t unknownQuery98;
    uintptr_t unknownQueryA0;
    uintptr_t unknownQueryA8;
    uintptr_t unknownQueryB0;
    uintptr_t unknownQueryB8;
    uintptr_t unknownQueryC0;
    uintptr_t unknownQueryC8;
    uintptr_t unknownQueryD0;
    uintptr_t unknownQueryD8;
    uintptr_t unknownQueryE0;
    uintptr_t unknownQueryE8;
    uintptr_t unknownQueryF0;
    uintptr_t unknownQueryF8;
    uintptr_t unknownQuery100;
    uintptr_t unknownQuery108;
    uintptr_t unknownQuery110;
    uintptr_t unknownQuery118;
    uintptr_t unknownQuery120;
    uintptr_t unknownQuery128;
    uintptr_t unknownQuery130;
    uintptr_t unknownQuery138;
    uintptr_t unknownQuery140;
    uintptr_t unknownQuery148;
    uintptr_t unknownQuery150;
    uintptr_t unknownQuery158;
    uintptr_t unknownQuery160;
    uintptr_t unknownQuery168;
    uintptr_t unknownQuery170;

    TESObjectREFR* reference;

    bool PreferSecondDirection(const NiPoint3& firstDirection, const NiPoint3& secondDirection, float threshold);
};

extern const ReferenceHandle DAT_1438cce04;
extern const float DAT_14371d270;
extern const __m128 DAT_142c48f30;
float FUN_141b12ec0(DirectionQuery* query);
bool FUN_140023870(const ReferenceHandle& handle, ReferencePointer& reference);
ReferencePosition* FUN_14102b300(void* context, ReferencePointer reference);
void FUN_141025390(const ReferencePosition* origin, NiPoint3& offset, const __m128& position);

// src: reasoned name
bool DirectionQuery::PreferSecondDirection(const NiPoint3& firstDirection,
                           const NiPoint3& secondDirection, float threshold)
{
    const float fallbackThreshold = FUN_141b12ec0(this);
    ReferenceHandle handle = this->handle;
    TESObjectREFR* reference = this->reference;
    bool preferSecond = threshold >= fallbackThreshold;
    ReferenceCandidate target(reference, reference ? DAT_1438cce04 : handle);

    ResolvedTarget resolved;
    resolved.owned.reference = nullptr;
    TESObjectREFR* owned = nullptr;
    if (target.handle.value != 0)
    {
        FUN_140023870(target.handle, resolved.owned);
        reference = resolved.owned.reference;
    }
    owned = resolved.owned.reference;

    resolved.selected.reference = reference;
    const ReferencePosition* origin = FUN_14102b300(this->context, resolved.selected);
    if (origin)
    {
        NiPoint3 offset;
        FUN_141025390(origin, offset, reference->position);
        const float absY = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&offset.y), DAT_142c48f30));
        const float absX = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&offset.x), DAT_142c48f30));
        if ((absX > absY ? absX : absY) > DAT_14371d270)
        {
            __m128 originPosition;
            originPosition.m128_f32[0] = origin->position.x;
            originPosition.m128_f32[1] = origin->position.y;
            originPosition.m128_f32[2] = origin->position.z;
            const __m128 displacement = _mm_sub_ps(reference->position, originPosition);

            const float firstProjection = firstDirection.x * displacement.m128_f32[0] +
                                          firstDirection.y * displacement.m128_f32[1] +
                                          firstDirection.z * displacement.m128_f32[2];
            const float secondProjection = secondDirection.x * displacement.m128_f32[0] +
                                           secondDirection.y * displacement.m128_f32[1] +
                                           secondDirection.z * displacement.m128_f32[2];
            preferSecond = firstProjection < secondProjection;
        }
    }

    if (owned)
    {
        BSHandleRefObject& handleRef = owned->handleRef;
        if (((_InterlockedExchangeAdd(&handleRef.refCount, -1) - 1) & 0x3FF) == 0)
            handleRef.DeleteThis();
    }
    return preferSecond;
}
}   // namespace f4m_1408a2120

// @f4 0x1408a22e0
namespace f4m_1408a22e0 {
uint64_t FUN_140023740(uint64_t, uint64_t);

void FUN_1408a22e0(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x170);
    if (!(value61 != 0)) {
        FUN_140023740((arg1 + 0x68), arg1 + 0x178);
        FUN_140023740(arg1 + 0x6c, arg1 + 0x180);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x170) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x170) + 1);
}
}   // namespace f4m_1408a22e0

// @f4 0x1408a2330
namespace f4m_1408a2330 {
template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class CombatController
{
public:
    void UnCacheActorHandles();

    char pad000[0x170];
    unsigned int uiCacheCount;              // 0x170
    NiPointer<Actor> spCachedAttacker;      // 0x178
    NiPointer<Actor> spCachedTarget;        // 0x180
};

// src: PC_PDB_2019 0x1408a2330
void CombatController::UnCacheActorHandles()
{
    if (--uiCacheCount == 0)
    {
        spCachedAttacker = 0;
        spCachedTarget = 0;
    }
}
}   // namespace f4m_1408a2330

// @f4 0x1408a2410
namespace f4m_1408a2410 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, uint64_t aullData, unsigned int auiSize);
}

class BSFixedString {
public:
    const void* pData;

    bool operator==(const BSFixedString& arOther) const {
        return pData == arOther.pData;
    }
};

class CombatBehaviorTree;

class CombatBehaviorTreeManager {
public:
    const CombatBehaviorTree* FindTree(const BSFixedString& arTreeName) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};
template <class TKey, class TValue>
class BSTScatterTable {
public:
    struct Entry { TKey key; TValue value; Entry* pNext; };
    const Entry* GetEntry(uint32_t i) const { return pEntries ? &pEntries[i] : 0; }
    bool GetAt(const TKey& arKey, TValue& arValue) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) { pFound = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound) arValue = pFound->value;
        return bFound;
    }
    uint64_t unk00; uint32_t unk08; uint32_t uiSize; uint64_t unk10; const Entry* pSentinel; uint64_t unk20; const Entry* pEntries;
};
class CombatController {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    BSTScatterTable<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;

    const CombatBehaviorTree* GetBehaviorTree(const BSFixedString& arTreeName) const;
};
// src: PC_PDB_2019 0x1408a2410
const CombatBehaviorTree* CombatController::GetBehaviorTree(const BSFixedString& arTreeName) const {
    const CombatBehaviorTree* pTree;
    if (BehaviorTreeMap.GetAt(arTreeName, pTree)) return pTree;
    return BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(arTreeName);
}
}   // namespace f4m_1408a2410

// @f4 0x1408a24c0
namespace f4m_1408a24c0 {
// One 0x18-byte entry of the table's bucket chains: the key, the value it maps
// to and the next entry of the same chain.  src: reasoned name
struct HashEntry {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
    HashEntry* next;  // 0x10
};

// The table walked by the lookup and the insert: the bucket count, the end of
// every chain and the bucket array.  src: reasoned name
struct HashTable {
    uint32_t unknown00;   // 0x00
    uint32_t bucketCount; // 0x04
    uint64_t unknown08;   // 0x08
    HashEntry* chainEnd;  // 0x10
    uint64_t unknown18;   // 0x18
    HashEntry* buckets;   // 0x20
};

// The object that owns the table; only the field the function touches is
// modelled.  src: reasoned name
struct TableOwner {
    unsigned char unknown00[0x60];  // 0x00
    void* list;                     // 0x60
    unsigned char unknown68[0xe0];  // 0x68
    HashTable table;                // 0x148
};

// The value stored under the key; only the pointer the function hands to the
// owner is modelled.  src: reasoned name
struct TableItem {
    unsigned char unknown00[0x10];  // 0x00
    void* linked;                   // 0x10
};

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern "C" void* FUN_1408a95c0();
extern "C" uint64_t FUN_1410ca080(HashTable* table, const uint64_t* key);
extern "C" void FUN_1410bfbb0(void* list, void* linked);
extern "C" bool FUN_1408a6850(HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t* key,
                              uint64_t* value, uint32_t* foundHash);
extern "C" void FUN_1408a9980(HashTable* table);

// Reads the value stored under the key from the bucket the hash selects.
// src: reasoned name
static inline bool HashTable_FindValue(HashTable* table, HashEntry* data, uint32_t hash, const uint64_t* lookupKey,
                                uint64_t* value)
{
    HashEntry* result = 0;
    if (data != 0) {
        HashEntry* entry = &data[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint64_t key = *lookupKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}

// Adds the value under the key, growing the table until the insert succeeds.
// src: reasoned name
static inline void HashTable_Insert(HashTable* table, uint32_t hash, const uint64_t* key, uint64_t* value, uint32_t* outHash)
{
    while (!FUN_1408a6850(table, table->buckets, hash, key, value, outHash))
        FUN_1408a9980(table);
}

// Registers the item under the key, notifying the owner first when the key was
// already taken by another item.  src: reasoned name
void HashTable_SetValue(TableOwner* owner, const uint64_t* key, uint64_t value)
{
    uint64_t item = value;
    HashTable* table = &owner->table;

    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    uint64_t existing;
    if (!HashTable_FindValue(table, table->buckets, hash, key, &existing))
        existing = FUN_1410ca080((HashTable*)FUN_1408a95c0(), key);

    if (existing != item) {
        if (existing != 0)
            FUN_1410bfbb0(owner->list, ((TableItem*)existing)->linked);

        uint32_t insertHash;
        FUN_141b10830(&insertHash, *key, 0);
        HashTable_Insert(table, insertHash, key, &value, &hash);
    }
}
}   // namespace f4m_1408a24c0

// @f4 0x1408a2600
namespace f4m_1408a2600 {
// src: PC_PDB_2019 0x1408a2600
// Game/AI/Combat/CombatController.cpp

class CombatBehaviorTreeNode;
class CombatBehaviorController;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;
class Actor;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// intrusive reference-counted pointer (one pointer)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // takes the value of every matching entry and keeps the last one
    struct AlwaysMatchExtractValueFunctor
    {
        typedef typename Traits::value_type value_type;
        AlwaysMatchExtractValueFunctor(value_type& arValue) : m_arValue(arValue) {}

        value_type& m_arValue;
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class ExtractValueFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             ExtractValueFunctor& arFunctor);

    // removes every entry that matches, handing its value to the functor
    bool Remove(const typename Traits::key_type& arKey, typename Traits::value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
        AlwaysMatchExtractValueFunctor extractValue(arValue);
        return ConditionalRemoveAt(pEntries, uiHash, arKey, extractValue);
    }
};

struct BSTDefaultScatterTable;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

class CombatBehaviorTree
{
public:
    virtual ~CombatBehaviorTree();

    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pRoot;         // 0x10
};

class CombatBehaviorController
{
public:
    void AbortThreads(const CombatBehaviorTreeNode* apNode);
};

class CombatEventSource
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class CombatController : public CombatEventSource
{
public:
    void ClearBehaviorTree(const BSFixedString& arTreeName);

    CombatGroup* pCombatGroup;                                       // 0x40
    CombatState* pCombatState;                                       // 0x48
    CombatInventory* pCombatInventory;                               // 0x50
    CombatBlackboard* pCombatBlackboard;                             // 0x58
    CombatBehaviorController* pBehaviorController;                   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;     // 0x6c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;   // 0x70
    int eCurrentStance;   // 0x74, COMBAT_STANCE
    int eDesiredStance;   // 0x78, COMBAT_STANCE
    TESCombatStyle* pCurrentCombatStyle;                             // 0x80
    AITimer UpdateTimer;                                             // 0x88
    float fLowMovementDelta;                                         // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;   // 0x98
    CombatAimController* pActiveAimController;                       // 0xb0
    CombatAimController* pCurrentAimController;                      // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // 0xc0
    CombatViewController* pActiveViewController;                     // 0xd8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;   // 0xe0
    CombatArea* pActiveCombatArea;                                   // 0xf8
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;   // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;         // 0x118
    CombatTargetSelector* pActiveTargetSelector;                     // 0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;   // 0x128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;   // 0x140
    unsigned int uiCacheCount;                                       // 0x170
    NiPointer<Actor> spCachedAttacker;                               // 0x178
    NiPointer<Actor> spCachedTarget;                                 // 0x180
    bool bFirstUpdate;                                               // 0x188
    bool bStopCombat;                                                // 0x189
    bool bStoppingCombat;                                            // 0x18a
    bool bPaused;                                                    // 0x18b
    bool bInactive;                                                  // 0x18c
};

void CombatController::ClearBehaviorTree(const BSFixedString& arTreeName)
{
    const CombatBehaviorTree* pPreviousTree = 0;
    if (BehaviorTreeMap.mTable.Remove(arTreeName, pPreviousTree))
    {
        pBehaviorController->AbortThreads(pPreviousTree->pRoot);
    }
}
}   // namespace f4m_1408a2600

// @f4 0x1408a2680
namespace f4m_1408a2680 {
struct Actor;
struct CombatBehaviorController;
struct CombatBehaviorTreeNode;

struct CombatBehaviorTree
{
    uint8_t pad0[0x10];
    const CombatBehaviorTreeNode* root;
};

struct ActorReference
{
    virtual void Reserved();
    virtual void Release();
    long refs;
};

struct AttackerScratch
{
    Actor* resolved;
    Actor* attacker;
    Actor* cached;
    uint32_t handle;
    AttackerScratch(const AttackerScratch& rhs_) : resolved((&rhs_.resolved)[0]), attacker((&rhs_.attacker)[0]), cached(rhs_.cached), handle(rhs_.handle) {  }
    AttackerScratch() {}
};

struct CombatController
{
    uint8_t pad0[0x60];
    CombatBehaviorController* pBehaviorController;
    uint32_t hAttacker;
    uint8_t pad6c[0x10c];
    Actor* spCachedAttacker;
    uint8_t pad180[0xb];
    bool bPaused;

    void FUN_1408a2680();
};

extern uint32_t DAT_1438cce04;

extern "C" void* FUN_140023870(void*, void*);
extern "C" int FUN_140db8920(Actor*);
extern "C" void* FUN_1408a95c0();
extern "C" CombatBehaviorTree* FUN_1410ca080(void*, void*);
extern "C" void FUN_1410bf710(CombatBehaviorController*, const CombatBehaviorTreeNode*) throw();
extern "C" void* FUN_141b41d40(void*, const char*);
extern "C" void FUN_141b41e60(void*) throw();

void CombatController::FUN_1408a2680()
{
    Actor* __restrict spattacker;
    {
        uint32_t handle;
        AttackerScratch scratch;
        BSFixedString combat;
        BSFixedString lowCombat;

        handle = hAttacker;
        scratch.cached = spCachedAttacker;
        const uint32_t* selected = spCachedAttacker != 0 ? &DAT_1438cce04 : &handle;
        uint32_t value = *selected;
        Actor* cached = spCachedAttacker;
        (&scratch.resolved)[0] = 0;
        (&scratch.handle)[0] = value;
        spattacker = 0;
        Actor* attacker = cached;
        if (value != 0)
        {
            FUN_140023870(&scratch.handle, &scratch);
            auto t1 = scratch.resolved;
            spattacker = t1;
            attacker = t1;
        }

        (&scratch.attacker)[0] = attacker;
        if (!bPaused && attacker != 0)
        {
            int level = FUN_140db8920(attacker);
            CombatBehaviorTree* tree;
            BSFixedString* name;
            if (level == 0)
            {
                void* key = FUN_141b41d40(&combat, "Combat");
                void* manager = FUN_1408a95c0();
                tree = FUN_1410ca080(manager, key);
                name = &combat;
            }
            else
            {
                void* key = FUN_141b41d40(&lowCombat, "LowCombat");
                void* manager = FUN_1408a95c0();
                tree = FUN_1410ca080(manager, key);
                name = &lowCombat;
            }
            FUN_141b41e60(name);
            if (tree != 0)
                FUN_1410bf710(pBehaviorController, tree->root);
        }
    }

    if (spattacker != 0)
    {
        ActorReference* ref = (ActorReference*)((uint8_t*)spattacker + 0x20);
        long previous = _InterlockedExchangeAdd(&ref->refs, -1);
        if (((previous - 1) & 0x3ff) == 0)
            return ref->Release();
    }
}
}   // namespace f4m_1408a2680

// @f4 0x1408a27b0
namespace f4m_1408a27b0 {
extern float DAT_145ac7a08;

class TimedEffect {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void Expire();

    uint8_t unk08[0x2c];
    uint32_t flags;
    float startTime;
    float duration;
};

__forceinline bool IsBitClear(uint32_t value, uint32_t bit) {
    return ((~(value >> bit)) & 1) != 0;
}

struct TimedEffectList {
    void FUN_1408a2910();
    void FUN_1408a27b0();

    uint8_t unk00[0x98];
    TimedEffect** effects;
    uint64_t unka0;
    uint32_t count;
};

// Expires every effect whose time is up, then compacts the list.
void TimedEffectList::FUN_1408a27b0() {
    for (uint32_t i = 0; i < count; ++i) {
        TimedEffect* effect = effects[i];
        if (DAT_145ac7a08 - effect->startTime >= effect->duration && IsBitClear(effect->flags, 1)) {
            effect->Expire();
        }
    }
    FUN_1408a2910();
}
}   // namespace f4m_1408a27b0

// @f4 0x1408a2830
namespace f4m_1408a2830 {
class CombatAimController
{
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1 };

    uint32_t CalculatePriority(PRIORITY aePriority) const;

    char pad00[0x28];
    PRIORITY eCurrentPriority;      // 0x28
    PRIORITY eDesiredPriority;      // 0x2c
    uint32_t uiFlags;               // 0x30
    uint32_t uiFlags2;              // 0x34

    bool IsActive() const { return (uiFlags2 & 1) != 0; }
    bool IsEnabled() const { return (~(uiFlags2 >> 1)) & 1; }
    bool IsLocked() const { return (uiFlags2 >> 14) & 1; }
};

class CombatController
{
public:
    void UpdateActiveAimController();

    char pad00[0x98];
    CombatAimController** aimData;      // 0x98
    uint32_t aimCapacity;               // 0xa0
    uint32_t pad;
    uint32_t aimSize;                   // 0xa8
    CombatAimController* pActiveAimController;      // 0xb0
    CombatAimController* pCurrentAimController;     // 0xb8
};

// src: PC_PDB_2019 0x1408a2830
void CombatController::UpdateActiveAimController()
{
    CombatAimController* pActive = 0;
    uint32_t uiActivePriority = 0;
    CombatAimController* pCurrent = 0;
    uint32_t uiCurrentPriority = 0;
    for (uint32_t i = 0; i < aimSize; i++)
    {
        CombatAimController* pController = aimData[i];
        if (pController->IsEnabled() && pController->IsActive() && !pController->IsLocked())
        {
            uint32_t uiPriority = pController->CalculatePriority(pController->eDesiredPriority);
            if (uiPriority > uiCurrentPriority)
            {
                uiCurrentPriority = uiPriority;
                pCurrent = pController;
            }
            uiPriority = pController->CalculatePriority(pController->eCurrentPriority);
            if (uiPriority > uiActivePriority)
            {
                uiActivePriority = uiPriority;
                pActive = pController;
            }
        }
    }
    pActiveAimController = pActive;
    pCurrentAimController = pCurrent;
}
}   // namespace f4m_1408a2830

// @f4 0x1408a2c60
namespace f4m_1408a2c60 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: reasoned (a view controller of a combat controller: its priority at 0x28, its flags at 0x2c)
class CombatViewController
{
public:
    virtual ~CombatViewController();

    char cData[0x20];
    int iPriority;                 // 0x28
    unsigned int bEnabled : 1;     // 0x2c
    unsigned int bFinished : 1;

    bool IsRunning() const { return !bFinished; }
    bool IsEnabled() const { return bEnabled != 0; }
};

class CombatController
{
public:
    void UpdateActiveViewController();

    char cData[0xc0];
    BSTArray<CombatViewController*> ViewControllers;    // 0xc0
    CombatViewController* pActiveViewController;        // 0xd8
};

// Makes the enabled, unfinished view controller with the highest priority (above zero) the active one.
// src: PC_PDB_2019 0x1408a2c60
void CombatController::UpdateActiveViewController()
{
    CombatViewController* pBest = 0;
    int iBestPriority = 0;
    for (BSTArray<CombatViewController*>::const_iterator it = ViewControllers.begin(), itEnd = ViewControllers.end(); it != itEnd; ++it)
    {
        CombatViewController* pController = *it;
        if (pController->IsRunning() && pController->IsEnabled() && pController->iPriority > iBestPriority)
        {
            iBestPriority = pController->iPriority;
            pBest = pController;
        }
    }
    pActiveViewController = pBest;
}
}   // namespace f4m_1408a2c60

// @f4 0x1408a2cd0
namespace f4m_1408a2cd0 {
class CombatArea {
public:
    virtual ~CombatArea();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Update();

    uint8_t pad08[0x18];
    float fTimer;
    float fInterval;
    uint8_t pad28[0x4];
    bool bActive;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    operator T*() const { return ptr; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) { return ((T*)this->data)[idx]; }
    const T& operator[](uint32_t idx) const { return ((const T*)this->data)[idx]; }
};

extern float DAT_145ac7a08;

class CombatController {
protected:
    void UpdateCombatArea(); // src: PC_PDB_2019 0x1408a2cd0
    void UpdateActiveCombatArea();

    uint8_t pad00[0xe0];
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
};

// src: PC_PDB_2019 0x1408a2cd0
void CombatController::UpdateCombatArea()
{
    for (uint32_t i = 0; i < CombatAreaArray.size; ++i) {
        CombatArea* area = CombatAreaArray[i];
        if (DAT_145ac7a08 - area->fTimer >= area->fInterval && area->bActive) {
            area->Update();
        }
    }
    UpdateActiveCombatArea();
}
}   // namespace f4m_1408a2cd0

// @f4 0x1408a2d40
namespace f4m_1408a2d40 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};


extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (CombatArea: its priority at 0x28 and two flags at 0x2c; names assumed)
class CombatArea
{
public:
    char cData00[0x28];
    int iPriority;      // 0x28
    bool bEnabled;      // 0x2c
    bool bActive;       // 0x2d
};

// src: PC_PDB_2019 (CombatAreaChangedEvent: the attacker whose combat area changed)
class CombatAreaChangedEvent
{
public:
    explicit CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}

    Actor* pAttacker;
};

// src: PC_PDB_2019 (CombatEventSource)
class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, hTarget 0x6c, CombatAreaArray 0xe0,
// pActiveCombatArea 0xf8, spCachedAttacker 0x178, spCachedTarget 0x180)
class CombatController : public CombatEventSource
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    // The attacker, looked up only for the moment.
    Actor* GetAttacker() const
    {
        CombatActorPtr spAttacker(GetAttackerRef());
        return spAttacker;
    }

protected:
    void UpdateActiveCombatArea();

public:
    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    BSPointerHandle<Actor> hTarget;             // 0x6c
    char cData70[0xe0 - 0x70];
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;   // 0xe0
    CombatArea* pActiveCombatArea;              // 0xf8
    char cData100[0x178 - 0x100];
    NiPointer<Actor> spCachedAttacker;          // 0x178
    NiPointer<Actor> spCachedTarget;            // 0x180
};

// Makes the enabled, active area with the highest priority the active one, and tells the listeners when it changes.
// src: PC_PDB_2019 0x1408a2d40
void CombatController::UpdateActiveCombatArea()
{
    CombatArea* pBestArea = 0;
    int iBestPriority = 0;
    const uint32_t uiCount = CombatAreaArray.GetSize();
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        CombatArea* pArea = CombatAreaArray[i];
        if (pArea->bEnabled && pArea->bActive && pArea->iPriority > iBestPriority)
        {
            iBestPriority = pArea->iPriority;
            pBestArea = pArea;
        }
    }
    if (pActiveCombatArea != pBestArea)
    {
        pActiveCombatArea = pBestArea;
        CombatAreaChangedEvent kEvent(GetAttacker());
        NotifyInternal<const CombatAreaChangedEvent>(kEvent);
    }
}
}   // namespace f4m_1408a2d40

// @f4 0x1408a2e40
namespace f4m_1408a2e40 {
// The refcounted object being stored: a pointer plus its use count at +8.
// src: reasoned name
struct RefCounted {
    void* payload;              // +0x00
    volatile long refCount;     // +0x08
};

// The heap allocator and the shared array base holding the refcounted pointers.
// src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The object owning the array at +0xe0.  src: reasoned name
struct RefOwner {
    uint8_t pad00[0xe0];        // +0x00
    PointerArray array;         // +0xe0
};

// Appends the refcounted pointer to the owner's array, taking a reference.
// src: reasoned name
void RefOwner_AddRef(RefOwner* self, RefCounted* object)
{
    PointerArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity,
                                                  sizeof(RefCounted*));
    if (index != 0xFFFFFFFF) {
        RefCounted** element = (RefCounted**)array->allocator.data + index;
        if (element != NULL) {
            *element = object;
            if (object != NULL)
                _InterlockedIncrement(&object->refCount);
        }
    }
}
}   // namespace f4m_1408a2e40

// @f4 0x1408a2eb0
namespace f4m_1408a2eb0 {
struct Element {
    void** vtable;
    void* field08;
    void* field10;
    void* key;
};

struct Group {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    Element** items;
    void* fielde8;
    uint32_t count;
};

void FUN_1408a2f50(Group* group, int32_t index);

void FUN_1408a2eb0(Group* self, void* key, int32_t expected)
{
    int32_t found = -1;
    uint32_t i = 0;
    uint32_t count = self->count;
    if (count) {
        do {
            if (found != -1)
                break;
            Element* element = self->items[i];
            if (element->key == key) {
                if (!expected || ((int32_t (*)(Element*))element->vtable[2])(element) == expected)
                    found = i;
            }
            ++i;
        } while (i < count);
    }
    FUN_1408a2f50(self, found);
}
}   // namespace f4m_1408a2eb0

// @f4 0x1408a2f50
namespace f4m_1408a2f50 {
// src: reasoned name. An entry told through its virtual at slot 0xd (+0x68) that it is being removed.
class RemovedEntry {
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
    virtual void OnRemoved();  // slot 0xd
};

// src: reasoned name. The entry list at +0xe0 (block at +0, count at +0x10).
struct RemovedEntryList {
    RemovedEntry** entries;  // 00
    uint32_t capacity;       // 08
    uint32_t pad0c;          // 0c
    uint32_t count;          // 10

    void FUN_1408a9c10(uint32_t index, uint32_t removeCount);  // removes entries from the list
};

// src: reasoned name. An owner of the entry list with a current entry at +0xf8.
class EntryListOwner {
public:
    void FUN_1408a2d40();  // picks a new current entry
    void FUN_1408a2f50(uint32_t index);

    char unk00[0xe0];
    RemovedEntryList list;  // e0
    RemovedEntry* current;  // f8
};

// Removes the entry at index, telling it first; when it was the current entry, a new one is picked.
void EntryListOwner::FUN_1408a2f50(uint32_t index)
{
    if (index < list.count) {
        RemovedEntry* entry = list.entries[index];
        entry->OnRemoved();
        list.FUN_1408a9c10(index, 1);
        if (entry == current) {
            FUN_1408a2d40();
        }
    }
}
}   // namespace f4m_1408a2f50
