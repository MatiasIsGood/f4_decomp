// src/f4staging/f4blk_140d80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140d8bdc0
namespace f4m_140d8bdc0 {
class ActorValueInfo;
class TESForm {
public:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class ActorValue {
public:
    uint8_t unknownValues[0x158];
    ActorValueInfo* morality;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    unsigned short GetLevel() const;
};

class TESBoundAnimObject : public TESForm {
private:
    uint8_t boundObjectData[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent {
    struct Event;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    uint8_t referenceData[0x80];
    TESBoundAnimObject* objectReference;
};

class Actor : public TESObjectREFR {
public:
    unsigned int CalculateBribeAmount();
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object) {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

private:
    T* pointer;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);

private:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModBribeAmount = 46 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern SettingT<GameSettingCollection> fBribeMoralityMult;
extern SettingT<GameSettingCollection> fBribeNPCLevelMult;
extern SettingT<GameSettingCollection> fBribeCostCurve;
extern SettingT<GameSettingCollection> fBribeScale;

// src: PC_PDB_2019 0x140d8bdc0
unsigned int Actor::CalculateBribeAmount() {
    const ActorValueInfo& morality = *BSTSingletonImplicit<ActorValue>::QInstance().morality;
    const float moralityMult = fBribeMoralityMult.uValue.f;
    const float moralityMultiplier = GetActorValue(morality) * moralityMult + 1.0f;
    const unsigned short playerLevel = static_cast<TESActorBase*>(DAT_145aa4388->objectReference)->GetLevel();
    const float npcLevelMult = fBribeNPCLevelMult.uValue.f;
    const unsigned short npcLevel = static_cast<TESActorBase*>(objectReference)->GetLevel();
    const float level = npcLevel * npcLevelMult + playerLevel;
    float amount = powf(level, fBribeCostCurve.uValue.f) * (fBribeScale.uValue.f * moralityMultiplier);
    BGSObjectInstance instance(this, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModBribeAmount, DAT_145aa4388, &instance, &amount);
    return static_cast<unsigned int>(amount);
}
}   // namespace f4m_140d8bdc0
