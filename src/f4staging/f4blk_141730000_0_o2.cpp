// src/f4staging/f4blk_141730000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141730130
namespace f4m_141730130 {
// (anonymous namespace)::ApplyLoadedGamebryoSequenceGenertorData (0x141730130): hands a sequence generator the value
// loaded for it, when there is one.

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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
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
    template <class> friend class BSTScatterTableKernel;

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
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

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

class hkbContext;

class BGSGamebryoSequenceGenerator
{
public:
    virtual ~BGSGamebryoSequenceGenerator();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void VA0();
    virtual void VA8();
    virtual void VB0();
    virtual void VB8();
    virtual void VC0();
    virtual void VC8();
    virtual void SetLoadedValue(const hkbContext& arContext, float afValue);    // d0
};

namespace
{
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad);

    // src: PC_PDB_2019 0x141730130
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad)
    {
        const BSFixedString* const& rpName = &arPrependedGeneratorName;
        float fValue;
        if (arSequenceGeneratorData.GetValue(*rpName, fValue))
            arSequenceGeneratorToLoad.SetLoadedValue(arContext, fValue);
    }
}

// Keeps the anonymous-namespace function emitted.
void (*const FUN_141730130_ref)(const hkbContext&, const BSFixedString&, const BSTScrapHashMap<BSFixedString, float>&,
                                BGSGamebryoSequenceGenerator&) = ApplyLoadedGamebryoSequenceGenertorData;
}   // namespace f4m_141730130

// @f4 0x1417301f0
namespace f4m_1417301f0 {
extern "C" const float DAT_142c48d60;             // 1.0f // src: PDB 1.10.155
extern "C" int FUN_141730a00(void* layers, int index, const void* name); // FindAppropriateLayerIndex // src: PDB 1.10.155

struct SavedLayerGeneratorData
{
    int m_layerStartIndex;          // 0x00
    unsigned int m_numberOfLayers;  // 0x04
};

struct SavedLayerData
{
    char pad0[8];
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct SavedLayerDataArray
{
    char pad0[8];
    SavedLayerData* pBuffer;    // 0x08
};

struct hkbLayer
{
    char pad0[0x48];
    float m_fadeInDuration;     // 0x48
    float m_fadeOutDuration;    // 0x4c
};

struct LayerInternalState
{
    float m_weight;             // 0x00
    float m_timeElapsed;        // 0x04
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct LayerArray
{
    hkbLayer** m_data;          // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct InternalStateArray
{
    LayerInternalState* m_data; // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkbContext;

struct hkbLayerGenerator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual void vf7() {}
    virtual int update(const hkbContext* arContext, float arDeltaTime) { return 0; }   // slot 8 // src: PDB 1.10.155

    char pad8[0x80];                            // 0x08
    LayerArray m_layers;                        // 0x88
    short m_indexOfSyncMasterChild;             // 0x98
    unsigned short m_flags;                     // 0x9a
    int m_numActiveLayers;                      // 0x9c
    InternalStateArray m_layerInternalStates;   // 0xa0
};

// ApplyLoadedLayerGeneratorData // src: PDB 1.10.155
void FUN_1417301f0(const hkbContext* arContext, hkbLayerGenerator* arLayerGenerator,
                   const SavedLayerGeneratorData* arLayerGeneratorData,
                   const SavedLayerDataArray* arLayerData)
{
    unsigned int i = 0;
    if (i < arLayerGeneratorData->m_numberOfLayers)
    {
        const float one = DAT_142c48d60;
        do
        {
            const SavedLayerData* layerData =
                &arLayerData->pBuffer[arLayerGeneratorData->m_layerStartIndex + i];

            const int index = FUN_141730a00(&arLayerGenerator->m_layers, i, layerData);

            hkbLayer* layer;
            if (index != -1)
                layer = arLayerGenerator->m_layers.m_data[index];
            else
                layer = nullptr;

            std::atomic_signal_fence(std::memory_order_seq_cst);

            LayerInternalState* state;
            if (index == -1)
                state = nullptr;
            else if (index < 0 || index >= arLayerGenerator->m_layerInternalStates.m_size)
                state = nullptr;
            else
                state = &arLayerGenerator->m_layerInternalStates.m_data[index];

            if (layer != nullptr && state != nullptr)
            {
                const signed char fadeState = layerData->m_fadingState;
                state->m_fadingState = fadeState;
                const float onFraction = layerData->m_onFraction;
                state->m_onFraction = onFraction;

                switch (fadeState)
                {
                case 1: // FADING_STATE_IN // src: PDB 1.10.155
                    state->m_timeElapsed = onFraction * layer->m_fadeInDuration;
                    break;
                case 2: // FADING_STATE_OUT // src: PDB 1.10.155
                    state->m_timeElapsed = (one - onFraction) * layer->m_fadeOutDuration;
                    break;
                }
            }
            ++i;
        } while (i < arLayerGeneratorData->m_numberOfLayers);
    }

    if (arLayerGeneratorData->m_numberOfLayers > 0)
        arLayerGenerator->update(arContext, 0.0f);
}
}   // namespace f4m_1417301f0

// @f4 0x141730330
namespace f4m_141730330 {
class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbTransitionEffect;

struct hkbCharacter {
    hkUint8 m_pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;

    __forceinline hkbBehaviorGraph* getBehavior() const {
        return m_behavior ? m_behavior : m_character->m_behaviorGraph;
    }
};

class hkbBehaviorGraph {
public:
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& ctx, hkbNode* node, bool force);
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual hkbTransitionEffect* clone(hkbBehaviorGraph* behavior);

    hkUint8 m_pad8[0x38];
    hkUint16 m_id;
    hkUint8 m_pad42[0x56];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        struct NestedInfo {
            hkInt16 m_a;
            hkInt16 m_b;
            hkInt16 m_c;
            NestedInfo() : m_a(-2), m_b(-1), m_c(-1) {}
        };
        hkbTransitionEffect* m_transitionEffect;
        void* m_transitionEffectInternalStateInfo;
        NestedInfo m_n1;
        NestedInfo m_n2;
        int m_fromStateIndex;
        int m_toStateIndex;
        int m_pad24;

        ActiveTransitionInfo()
            : m_transitionEffectInternalStateInfo(0)
        {}

        ~ActiveTransitionInfo();
    };

    hkUint8 m_pad0[0x88];
    hkArray<hkbGenerator*> m_states;
    hkUint8 m_pad98[0x10];
    hkBool m_echoNextUpdate;
    hkUint8 m_padA9[7];
    hkbTransitionEffect* m_wildcardTransition;
    hkInt16 m_currentStateIndex;
    hkInt16 m_previousStateIndex;
    hkUint8 m_padBC[4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

struct StateSnapshot {
    hkUint8 m_pad0[8];
    hkInt16 m_currentStateId;
    hkUint16 m_startTransitionIndex;
    hkUint16 m_numTransitions;
};

struct TransitionEntry {
    hkUint8 m_pad0[8];
    hkUint8 m_fromStateInfo[0x10];
    hkUint8 m_toStateInfo[0x20];
    int m_toStateId;
    hkUint8 m_pad3C[8];
    hkInt16 m_fromStateId;
    hkUint8 m_pad46[2];
};

struct TransitionStorage {
    hkUint8 m_pad0[8];
    TransitionEntry* m_data;
    hkUint8 m_pad10[8];
    hkUint32 m_size;
};

extern "C" int FUN_141730ac0(hkbStateMachine* sm, int stateId, const void* info);

void restoreStateMachineTransitions(
    const hkbContext& ctx,
    hkbStateMachine* sm,
    const StateSnapshot* snapshot,
    const TransitionStorage* storage)
{
    hkUint32 endIdx = (hkUint32)snapshot->m_startTransitionIndex + (hkUint32)snapshot->m_numTransitions;
    hkUint32 maxEnd = storage->m_size;
    if (endIdx < maxEnd) {
        maxEnd = endIdx;
    }

    hkArray<hkbStateMachine::ActiveTransitionInfo>& activeTransitions = sm->m_activeTransitions;
    bool changed = false;
    if (activeTransitions.getSize() > 0) {
        activeTransitions.clear();
        changed = true;
    }

    int stateIdx = FUN_141730ac0(sm, (int)snapshot->m_currentStateId, snapshot);
    if ((hkUint32)stateIdx <= (hkUint32)sm->m_states.getSize()) {
        changed = (sm->m_currentStateIndex != (hkInt16)stateIdx) || changed;
        sm->m_currentStateIndex = (hkInt16)stateIdx;
        if (!sm->m_echoNextUpdate) {
            sm->m_previousStateIndex = (hkInt16)stateIdx;
        }
    }

    for (hkUint32 i = snapshot->m_startTransitionIndex; sm->m_wildcardTransition && ctx.getBehavior() && i < maxEnd; ++i) {
        const TransitionEntry& entry = storage->m_data[i];
        int toIdx = FUN_141730ac0(sm, entry.m_toStateId, &entry.m_toStateInfo);
        int fromIdx = (entry.m_fromStateId >= 0)
            ? FUN_141730ac0(sm, entry.m_fromStateId, &entry.m_fromStateInfo)
            : (int)entry.m_fromStateId;

        hkbGenerator* fromGen;
        if (fromIdx >= 0) {
            fromGen = sm->m_states[fromIdx];
        } else if (activeTransitions.getSize() > 0) {
            fromGen = (hkbGenerator*)activeTransitions.back().m_transitionEffect;
        } else {
            fromGen = 0;
        }

        hkbGenerator* toGen = ((hkUint32)toIdx < (hkUint32)sm->m_states.getSize()) ? sm->m_states[toIdx] : 0;
        if (fromGen && toGen) {
            hkbTransitionEffect* te = sm->m_wildcardTransition->clone(ctx.getBehavior());
            te->m_fromGenerator = fromGen;
            te->m_toGenerator = toGen;
            te->m_id = ctx.getBehavior()->getUniqueIdForTransitionEffect();
            hkbStateMachine::ActiveTransitionInfo& info = activeTransitions.expandOne();
            info.m_fromStateIndex = fromIdx;
            info.m_toStateIndex = toIdx;
            info.m_transitionEffect = te;
        }
    }

    if ((changed || snapshot->m_numTransitions > 0) && ctx.getBehavior()) {
        ctx.getBehavior()->requestUpdateActiveNodes(ctx, (hkbNode*)sm, true);
    }
}
}   // namespace f4m_141730330

// @f4 0x141730650
namespace f4m_141730650 {
// Sixteen and forty-eight bytes of floats, copied whole.
struct FloatBlock16
{
	float m_f00, m_f04, m_f08, m_f0C;
};

struct FloatBlock48
{
	float m_f00, m_f04, m_f08, m_f0C, m_f10, m_f14, m_f18, m_f1C, m_f20, m_f24, m_f28, m_f2C;
};

// The destination: the parts written by FUN_141730650 at their offsets.
struct StateTarget
{
	uint64_t     unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t     unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t     unk080, unk088;                                                  // 080-08F
	FloatBlock16 m_block090;  // 090
	FloatBlock16 m_block0A0;  // 0A0
	uint32_t     m_value0B0;  // 0B0
	uint32_t     unk0B4;      // 0B4
	uint64_t     unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0B8-0F7
	uint64_t     unk0F8, unk100, unk108, unk110, unk118;                          // 0F8-11F
	uint32_t     m_value120;  // 120
	uint32_t     m_value124;  // 124
	uint64_t     unk128;      // 128
	FloatBlock48 m_block130;  // 130
	FloatBlock48 m_block160;  // 160
	uint32_t     m_value190;  // 190
	uint32_t     m_value194;  // 194
	uint64_t     unk198;      // 198
	FloatBlock48 m_block1A0;  // 1A0
	FloatBlock48 m_block1D0;  // 1D0
	uint32_t     m_value200;  // 200
	uint32_t     m_value204;  // 204
};

// The packed source state.
struct PackedState
{
	FloatBlock16 m_block00;  // 00
	FloatBlock16 m_block10;  // 10
	uint32_t     m_value20;  // 20
	uint32_t     m_value24;  // 24
	uint32_t     m_value28;  // 28
	FloatBlock48 m_block2C;  // 2C
	FloatBlock48 m_block5C;  // 5C
	uint32_t     m_value8C;  // 8C
	uint32_t     m_value90;  // 90
	FloatBlock48 m_block94;  // 94
	FloatBlock48 m_blockC4;  // C4
	uint32_t     m_valueF4;  // F4
	uint32_t     m_valueF8;  // F8

	void FUN_141730650(StateTarget* a_target);
};

void PackedState::FUN_141730650(StateTarget* a_target)
{
	memcpy_s(&a_target->m_block090, sizeof(FloatBlock16), &m_block00, sizeof(FloatBlock16));
	memcpy_s(&a_target->m_block0A0, sizeof(FloatBlock16), &m_block10, sizeof(FloatBlock16));
	a_target->m_value0B0 = m_value20;
	a_target->m_value120 = m_value24;
	a_target->m_value124 = m_value28;
	memcpy_s(&a_target->m_block130, sizeof(FloatBlock48), &m_block2C, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block160, sizeof(FloatBlock48), &m_block5C, sizeof(FloatBlock48));
	a_target->m_value190 = m_value8C;
	a_target->m_value194 = m_value90;
	memcpy_s(&a_target->m_block1A0, sizeof(FloatBlock48), &m_block94, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block1D0, sizeof(FloatBlock48), &m_blockC4, sizeof(FloatBlock48));
	a_target->m_value200 = m_valueF4;
	a_target->m_value204 = m_valueF8;
}
}   // namespace f4m_141730650

// @f4 0x141730760
namespace f4m_141730760 {
struct Inner_141730760 {
    char pad0[0x30];
    void* field30;
    char pad38[0x0b];
    uint8_t kind;
};

struct Entry_141730760 {
    char pad[0x58];
    Inner_141730760* inner;
};

struct Owner_141730760 {
    char pad[0xd0];
    Entry_141730760** entries;
    int count;
};

extern void* DAT_145a58600;
void* FUN_141627dd0(void* self);
bool FUN_1416f4160(void* a, void* b, void* c, void* d);

static Inner_141730760* GetInner(Owner_141730760* o, int i)
{
    Inner_141730760* p = o->entries[i]->inner;
    return p && p->kind == 1 ? p : 0;
}
bool FUN_141730760(void* self, Owner_141730760* owner, int index, void* arg)
{
    bool result = false;
    if (index > 0 && index < owner->count) {
        void* target = FUN_141627dd0(self);
        Inner_141730760* inner = GetInner(owner, index);
        if (target && inner)
            result = FUN_1416f4160(DAT_145a58600, target, inner->field30, arg);
    }
    return result;
}
}   // namespace f4m_141730760

// @f4 0x1417307f0
namespace f4m_1417307f0 {
extern "C" uint32_t FUN_14189bb90(void* self, uint32_t value);
extern "C" void FUN_141730760(void* self, void* ptr, uint32_t value, void* arg);

extern "C" void FUN_1417307f0(void* self, void* ptr, uint32_t value, void* arg)
{
    uint32_t result = FUN_14189bb90(ptr, value);
    FUN_141730760(self, ptr, result, arg);
}
}   // namespace f4m_1417307f0

// @f4 0x141730840
namespace f4m_141730840 {
// CreateIntervalSaveInformationHelper  // src: PC_PDB_2019 0x141730840

// A string handle whose storage is interned. // src: PDB 1.10.155
struct BSFixedString
{
    const char* m_handle;
};

extern "C" void FUN_141b41ca0(BSFixedString* self); // BSFixedString::BSFixedString
extern "C" void FUN_141b41d70(BSFixedString* self, const BSFixedString* source); // copy ctor
extern "C" BSFixedString* FUN_141b41e70(BSFixedString* self, const char* text); // operator<<
extern "C" void FUN_141b41e60(BSFixedString* self); // BSFixedString::~BSFixedString
extern "C" int FUN_14189bb90(const void* stateMachine, int stateId); // hkbStateMachine::getStateIndex
extern "C" void* FUN_141734530(void* arena); // BSTObjectArena::Reserve

// src: PDB 1.10.155
struct hkbStateMachine
{
    struct TransitionInfo
    {
        char pad0[0x30];
        int m_eventId;      // 0x30
        int m_toStateId;    // 0x34
        char pad38[0x0a];
        unsigned short m_flagsStorage; // 0x42
        char pad44[0x04];
    };

    struct StateInfo
    {
        char pad0[0x60];
        hkStringPtr m_name; // 0x60
    };

    char pad0[0xd0];
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states; // 0xd0
};

// src: PDB 1.10.155
struct hkbBehaviorGraphStringData
{
    char pad0[0x10];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames; // 0x10
};

// src: PDB 1.10.155
struct BSTObjectArenaStub
{
    char pad[0x40];
};

namespace BShkbUtils
{
// src: PDB 1.10.155
struct SavedIntervalTransitionInfo
{
    BSFixedString ToStateName;    // 0x00
    BSFixedString EventName;      // 0x08
    bool bWildcardTransition;     // 0x10
    bool bInsideInitiateInterval; // 0x11
    bool bInsideTriggerInterval;  // 0x12
};
} // namespace BShkbUtils

unsigned int FUN_141730840(
    const hkbBehaviorGraphStringData& arStringData,
    const hkbStateMachine& arStateMachine,
    const hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>& arTransitionA,
    const hkArray<unsigned char, hkContainerHeapAllocator>& arTransitionFlagA,
    bool abForWildcardC,
    BSTObjectArenaStub& arIntervalDataA)
{
    unsigned int savedCount = 0;

    for (int i = 0; i < arTransitionA.getSize(); ++i)
    {
        const hkbStateMachine::TransitionInfo& transition = arTransitionA[i];
        unsigned short flags = transition.m_flagsStorage;
        if ((flags & 0x20) == 0 && ((flags & 1) != 0 || (flags & 2) != 0))
        {
            int stateIndex = FUN_14189bb90(&arStateMachine, transition.m_toStateId);
            if (stateIndex >= 0 && stateIndex < arStateMachine.m_states.getSize())
            {
                if (transition.m_eventId >= 0 &&
                    transition.m_eventId <= arStringData.m_eventNames.getSize())
                {
                    BShkbUtils::SavedIntervalTransitionInfo info;
                    FUN_141b41ca0(&info.ToStateName);
                    FUN_141b41ca0(&info.EventName);
                    FUN_141b41e70(&info.ToStateName,
                                  arStateMachine.m_states[stateIndex]->m_name.cString());
                    FUN_141b41e70(&info.EventName,
                                  arStringData.m_eventNames[transition.m_eventId].cString());
                    info.bWildcardTransition = abForWildcardC;
                    info.bInsideInitiateInterval = (arTransitionFlagA[i] & 2) != 0;
                    info.bInsideTriggerInterval = (arTransitionFlagA[i] & 1) != 0;

                    void* storage = FUN_141734530(&arIntervalDataA);
                    if (storage != nullptr)
                    {
                        BShkbUtils::SavedIntervalTransitionInfo* saved =
                            static_cast<BShkbUtils::SavedIntervalTransitionInfo*>(storage);
                        FUN_141b41d70(&saved->ToStateName, &info.ToStateName);
                        FUN_141b41d70(&saved->EventName, &info.EventName);
                        saved->bWildcardTransition = info.bWildcardTransition;
                        saved->bInsideInitiateInterval = info.bInsideInitiateInterval;
                        saved->bInsideTriggerInterval = info.bInsideTriggerInterval;
                    }
                    ++savedCount;
                    FUN_141b41e60(&info.EventName);
                    FUN_141b41e60(&info.ToStateName);
                }
            }
        }
    }
    return savedCount;
}
}   // namespace f4m_141730840

// @f4 0x141730b90
namespace f4m_141730b90 {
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
bool FUN_141730b90(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141730b90

// @f4 0x141730c20
namespace f4m_141730c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141730c20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141730c20

// @f4 0x141730c70
namespace f4m_141730c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141730c70(ManagedObject* const& object)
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
}   // namespace f4m_141730c70

// @f4 0x141730cd0
namespace f4m_141730cd0 {
extern "C" void* FUN_1417340b0(void* self);
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_141730cd0 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_141730cd0(Cls_141730cd0* self, void* src, void** value)
{
    void* obj = FUN_1417340b0(self);
    if (obj != nullptr) {
        FUN_141b41d70(obj, src);
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 8) = *value;
    }
    return self->count - 1;
}
}   // namespace f4m_141730cd0

// @f4 0x141730d30
namespace f4m_141730d30 {
extern "C" void* FUN_141733f00(void* self);
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_141730d30 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_141730d30(Cls_141730d30* self, void* src, uint16_t value)
{
    void* node = FUN_141733f00(self);
    if (node != nullptr) {
        FUN_141b41d70(node, src);
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(node) + 8) = value;
    }
    return self->count - 1;
}
}   // namespace f4m_141730d30

// @f4 0x141730d90
namespace f4m_141730d90 {
extern uint64_t FUN_1417341d0(void);
extern void FUN_141b41d70(uint64_t, uint64_t);
extern void FUN_141b41e60(uint64_t);

static inline void CopyWords(uint16_t *dst, const uint16_t *src)
{
  uint16_t *d = dst;
  const uint16_t *s = src;
  *d++ = *s++;
  *d++ = *s++;
  *d = *s;
}

int FUN_141730d90(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  int value1;
  uint64_t value2;

  value2 = FUN_1417341d0();
  if (value2 != 0) {
    FUN_141b41d70((uint64_t)(value2), (uint64_t)(argument2));
    FUN_141b41d70((uint64_t)(value2 + 8), (uint64_t)(argument3));
    CopyWords((uint16_t *)(value2 + 0x10), (const uint16_t *)(argument3 + 8));
  }
  value1 = *(int *)(argument1 + 0x38);
  FUN_141b41e60((uint64_t)(argument3));
  return value1 + -1;
}
}   // namespace f4m_141730d90

// @f4 0x141730e10
namespace f4m_141730e10 {
extern "C" void* FUN_1417345c0(void* self, void* a, float b);
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_141b41e60(void* self);

struct Cls_141730e10 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Node_141730e10 {
    uint8_t unk00[8];
    float unk08;
    uint8_t unk0c;
};

extern "C" uint32_t FUN_141730e10(Cls_141730e10* self, void* str, float f, uint8_t flag)
{
    void* node = FUN_1417345c0(self, str, f);
    if (node != nullptr) {
        FUN_141b41d70(node, str);
        static_cast<Node_141730e10*>(node)->unk0c = flag;
        static_cast<Node_141730e10*>(node)->unk08 = f;
    }
    uint32_t count = self->unk38;
    FUN_141b41e60(str);
    return count - 1;
}
}   // namespace f4m_141730e10

// @f4 0x141730e80
namespace f4m_141730e80 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    const Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const void* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            const size_t index = size_t(capacity - 1) & size_t(hash);
            Entry* entry = buckets + index;
            if (entry && entry->next)
            {
                const void* searchKey = key;
                do
                {
                    if (entry->key == searchKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }

    bool FUN_141730e80(Entry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool LookupTable::FUN_141730e80(Entry* buckets, uint32_t hash, const void* const& key, void*& value) const
{
    Entry* entry = Find(buckets, hash, key);
    const bool found = entry ? true : false;
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_141730e80

// @f4 0x141730ef0
namespace f4m_141730ef0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    const void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;            // 0x00
    short CurrentGeneratorIndex;                   // 0x08
    unsigned short ActiveTransitionInfoArrayIndex; // 0x0a
    unsigned short NumActiveTransitions;           // 0x0c
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;                                         // 0x00
    V value;                                       // 0x08
    BSTScatterTableEntry* pNext;                   // 0x18
};
template <class E> class BSTScatterTableScrapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class T>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, T& aValue) const;

    unsigned int pad00;
    unsigned int uiSize;                           // 0x04
    unsigned int uiFree;                           // 0x08
    unsigned int uiLastFree;                       // 0x0c
    entry_type* pTerminator;                       // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> >, 8> SelectorTraits;

// src: PC_PDB_2019 0x141730ef0
template <>
template <>
bool BSTScatterTableKernel<SelectorTraits>::GetAt<BShkbUtils::SavedManualSelectorGeneratorData>(const entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey, BShkbUtils::SavedManualSelectorGeneratorData& aValue) const
{
    const entry_type* found = 0;
    if (apTable)
    {
        const entry_type* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
    {
        aValue.CurrentGeneratorName = found->value.CurrentGeneratorName;
        aValue.CurrentGeneratorIndex = found->value.CurrentGeneratorIndex;
        aValue.ActiveTransitionInfoArrayIndex = found->value.ActiveTransitionInfoArrayIndex;
        aValue.NumActiveTransitions = found->value.NumActiveTransitions;
    }
    return result;
}
}   // namespace f4m_141730ef0

// @f4 0x141730fe0
namespace f4m_141730fe0 {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ActiveTransitionInfo {
    public:
        // hkbStateMachine::ActiveTransitionInfo::~ActiveTransitionInfo  // src: modding community (Buffout 4 PDB)
        void FUN_14189a230();
    
        uint8_t data[0x28];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].FUN_14189a230();
    }
}
}   // namespace f4m_141730fe0
