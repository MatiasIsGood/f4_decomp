// src/f4staging/f4blk_140c40000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x140c40690
namespace f4m_140c40690 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void* apManager, int32_t* apInitState);
void* FUN_141b0efd0(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

// Allocates from the engine's memory manager.
inline void* HeapAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, auiSize, 0, false);
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
class ConditionBoyEvent;
namespace ActorItemEquipped
{
    struct Event;
}
namespace BGSInventoryItemEvent
{
    struct Event;
}

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock Lock;            // 00
    void* pSinks;               // 08
    uint32_t uiSinksCapacity;   // 10
    uint32_t uiSinksSize;       // 14
    void* pPendingRegisters;    // 18
    uint32_t uiRegCapacity;     // 20
    uint32_t uiRegSize;         // 24
    void* pPendingUnregisters;  // 28
    uint32_t uiUnregCapacity;   // 30
    uint32_t uiUnregSize;       // 34
    bool bNotifying;            // 38
};

void FUN_140c1ae50(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* apSource,
                   BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* apSink);
void FUN_140b37720(BSTEventSource<ConditionBoyEvent>* apSource, BSTEventSink<ConditionBoyEvent>* apSink);
void FUN_140e96ec0(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);
void FUN_140d6d9d0(BSTEventSink<ActorItemEquipped::Event>* apSink);
void FUN_1401a8a00(BSTEventSink<BGSInventoryItemEvent::Event>* apSink);

class TESBoundObject;

// The player reference, as far as this needs it.
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();

    void* pSourceFiles;                    // 08
    uint32_t uiFormFlags;                  // 10
    uint32_t uiFormID;                     // 14
    uint16_t sInGameFormFlags;             // 18
    uint8_t cFormType;                     // 1a
    void* pHandleRefObjectVtable;          // 20
    uint32_t uiHandleRefCount;             // 28
    void* pAnimationEventSinkVtable;       // 30
    void* pGraphManagerHolderVtable;       // 38
    void* pKeywordFormBaseVtable;          // 40
    void* pActorValueOwnerVtable;          // 48
    void* pActorValueStorage;              // 50
    void* pActorValueInfoTable;            // 58
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;  // 60
};

extern PlayerCharacter* DAT_145aa4388;
void FUN_1403fb380(PlayerCharacter* apRef, BSTEventSink<BGSInventoryListEvent::Event>* apSink);
uint32_t FUN_1403fb480(const PlayerCharacter* apRef, const TESBoundObject* apObject);
extern TESBoundObject* DAT_1459dcbb0;
extern TESBoundObject* DAT_1459dcc20;

// The global source of condition-boy events, created on first use.
struct ConditionBoyEventSource
{
    void* pVtable;                                 // 00
    void* pGlobalEventList;                        // 08
    BSTEventSource<ConditionBoyEvent> Source;      // 10
};

struct GlobalEventManager
{
    void* pVtable;            // 00
    void* pReserved;          // 08
    void* pEventSourceList;   // 10
};

extern ConditionBoyEventSource* DAT_145a64378;
extern ConditionBoyEventSource DAT_145a64b00;
extern GlobalEventManager* DAT_1458cec18;
ConditionBoyEventSource* FUN_140a574e0(ConditionBoyEventSource* apStorage, void* apEventSourceList);

inline ConditionBoyEventSource* GetConditionBoyEventSource()
{
    if (!DAT_145a64378)
    {
        DAT_145a64378 = FUN_140a574e0(&DAT_145a64b00, &DAT_1458cec18->pEventSourceList);
    }
    return DAT_145a64378;
}

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 auiParent);
    virtual ~PipboyValue();

    static void* operator new(size_t auiSize) { return HeapAllocate(auiSize); }
    static void operator delete(void* apMemory);

    uint32_t uiSerializationID;   // 08
    bool bNew;                    // 0c
    PipboyValue* pParentValue;    // 10
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent)
        : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
    {
    }
    virtual ~PipboyPrimitiveValue();

    T Value;   // 18
};

class PipboyObject : public PipboyValue
{
    friend class PipboyStatsData;

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

extern BSFixedString DAT_145a69c20;
extern BSFixedString DAT_145a69c28;
extern BSFixedString DAT_145a69c30;
extern BSFixedString DAT_145a69c38;

class ActorValueInfo;

struct ActorValue
{
    ActorValueInfo* pIndexedAVs[78];   // 000
};

ActorValue& FUN_14006b1f0();

template <class T>
struct PipboyThrottleSettings
{
    PipboyThrottleSettings(T aThreshold) : Threshold(aThreshold) {}

    T Threshold;                                         // 00
    std::function<bool(const T&, const T&)> Compare;     // 08
};

namespace nsStatsMenuUtils
{
    class ConditionBoyFunctor
    {
    public:
        ConditionBoyFunctor();

        uint32_t uiHeadCondition;   // 00
        uint32_t uiBodyCondition;   // 04
    };
}

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool abUpdateUI);

    BSTEventSource<void> ValueChangedSource;   // 08
    void* pThrottleManager;                    // 48
    PipboyValue* pRootValue;                   // 50
    BSSpinLock DataLock;                       // 58
    void* pRebuildCallbacks;                   // 60
    uint32_t uiCallbacksCapacity;              // 68
    uint32_t uiCallbacksSize;                  // 6c
    void* pThrottledValues;                    // 70
    uint32_t uiThrottledCapacity;              // 78
    uint32_t uiThrottledSize;                  // 7c
    float fLastUpdate;                         // 80
    bool bPopulated;                           // 84
    void* pUserData;                           // 88
    void* pReserved;                           // 90
};

class PipboyStatsData : public PipboyDataGroup,
                        public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                        public BSTEventSink<BGSInventoryListEvent::Event>,
                        public BSTEventSink<PlayerActiveEffectChanged::Event>,
                        public BSTEventSink<ConditionBoyEvent>,
                        public BSTEventSink<ActorItemEquipped::Event>,
                        public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    virtual void Populate(bool abUpdateUI);

private:
    void CreateEntry(const ActorValueInfo& arInfo, PipboyThrottleSettings<float>& arThrottleSettings);
    void PopulateActiveEffects();

public:
    PipboyObject& rPlayerStatsObject;   // c8
    void* pActiveEffectsArray;          // d0
};

// src: PC_PDB_2019 0x140c40690
void PipboyStatsData::Populate(bool abUpdateUI)
{
    FUN_140c1ae50(&DAT_145aa4388->ActorValueChangedSource, this);
    FUN_1403fb380(DAT_145aa4388, this);
    FUN_140e96ec0(this);
    BSTEventSink<ConditionBoyEvent>* pConditionBoySink = this;
    FUN_140b37720(&GetConditionBoyEventSource()->Source, pConditionBoySink);
    FUN_140d6d9d0(this);
    FUN_1401a8a00(this);

    PipboyThrottleSettings<float> conditionThrottleSettings(500.0f);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0x178 / 8], conditionThrottleSettings);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0xc8 / 8], conditionThrottleSettings);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0x118 / 8], conditionThrottleSettings);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0x1f8 / 8], conditionThrottleSettings);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0x128 / 8], conditionThrottleSettings);
    CreateEntry(*FUN_14006b1f0().pIndexedAVs[0x208 / 8], conditionThrottleSettings);

    nsStatsMenuUtils::ConditionBoyFunctor conditionBoy;
    {
        const uint32_t uiValue = conditionBoy.uiHeadCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(DAT_145a69c20, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = conditionBoy.uiBodyCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(DAT_145a69c28, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = FUN_1403fb480(DAT_145aa4388, DAT_1459dcbb0);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(DAT_145a69c30, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = FUN_1403fb480(DAT_145aa4388, DAT_1459dcc20);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(DAT_145a69c38, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    PopulateActiveEffects();
}
}   // namespace f4m_140c40690
