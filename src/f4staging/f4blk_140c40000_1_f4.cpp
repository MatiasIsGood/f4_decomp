// src/f4staging/f4blk_140c40000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140c41220
namespace f4m_140c41220 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

// The player: only its actor value owner, which sits 0x58 bytes into the object.
class PlayerCharacterBase {
public:
    virtual ~PlayerCharacterBase();

    uint64_t uiData[10];
};

class PlayerCharacter : public PlayerCharacterBase, public ActorValueOwner {};

extern PlayerCharacter* DAT_145aa4388;

class PipboyThrottleManager;

class PipboyValue {
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~PipboyValue();

    uint64_t uiValueData[3];
};

class PipboyObject : public PipboyValue {
    friend class PipboyStatsData;

    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

template <class T>
struct PipboyThrottleSettings {
    float DelayMs;
    uint64_t Predicate[4];
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyValue {
public:
    PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent,
                                  const PipboyThrottleSettings<T>& arSettings);

    uint64_t uiThrottleData[10];
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t uiGroupData[16];
    PipboyThrottleManager& rThrottleManager;
    uint64_t uiGroupData90;
};

class PipboyStatsData : public PipboyDataGroup {
    void CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings);
    const BSFixedString& GetKeyByActorValue(const ActorValueInfo& arActorValue);

    void* pEventSinks[6];
    PipboyObject& rPlayerStatsObject;
};

// Adds a throttled member for one of the player's actor values to the stats object.
// src: PC_PDB_2019 0x140c41220
void PipboyStatsData::CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings) {
    float fValue = DAT_145aa4388->GetActorValue(arActorValue);
    PipboyThrottleManager& rManager = rThrottleManager;
    const BSFixedString& rKey = GetKeyByActorValue(arActorValue);
    PipboyObject& rObject = rPlayerStatsObject;
    rObject.AddMember(rKey, new PipboyPrimitiveThrottledValue<float>(rManager, fValue, &rObject, arThrottleSettings));
}
}   // namespace f4m_140c41220
