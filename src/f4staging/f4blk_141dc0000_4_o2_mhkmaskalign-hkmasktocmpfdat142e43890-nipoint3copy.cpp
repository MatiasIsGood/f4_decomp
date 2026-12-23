// src/f4staging/f4blk_141dc0000_4_o2_mhkmaskalign-hkmasktocmpfdat142e43890-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e43890
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"

// @f4 0x141dc4ae0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141dc4ae0 {
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e43890

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const float DAT_143854ff0;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* commandAndMonitor;
        unsigned time0, time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(m_end);
            entry->commandAndMonitor = name;
            entry->time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(entry + 1);
        }
    }
};

static __forceinline float ToGameUnits(float component) {
    return component * DAT_143854ff0;
}

class bhkCharacterMoveFinishEvent {
public:
    NiPoint3 Position;

    explicit bhkCharacterMoveFinishEvent(const NiPoint3& pos) : Position(pos) {}
};

static inline void ConvertPosition(NiPoint3& Position, const hkVector4f& posHK) {
    Position.x = ToGameUnits(posHK.getComponent(0).getReal());
    Position.y = ToGameUnits(posHK.getComponent(1).getReal());
    Position.z = ToGameUnits(posHK.getComponent(2).getReal());
}

class bhkCharacterController;
class hknpCharacterProxyInternals {
public:
    void updatePhantom();
};
class hknpCharacterProxyListener : public hkReferencedObject {};
class hknpCharacterProxy {
public:
    char contactsAndListeners[0x38];
    class hknpWorld* m_world;
    hkTransformf m_transform;

    void setTransform(const hkTransformf& transform) {
        m_transform = transform;
        if (m_world)
            getInternals(this)->updatePhantom();
    }
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
};
class bhkCharacterProxy {
public:
    char niObject[0x10];
    hknpCharacterProxy* spProxyNP;
};

class bhkNPCollisionObject {
public:
    struct Methods {
        void (*collisionMethods[51])();
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void (*SetPositionImpl)(bhkCharacterController*, const hkVector4f&, bool, bool);
        void (*GetPredictedPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void (*motionMethods[16])();
        bool (*HasPhysicsStepSubscriptionsImpl)(const bhkCharacterController*);
    }* methods;
    char collisionState[0x30 - 8];
    bool GetTransform(hkTransformf& arTransf) const;
};
class bhkCharacterController : public bhkNPCollisionObject, public BSTEventSource<bhkCharacterMoveFinishEvent> {
public:
    char eventsAndMotion[0x300 - 0x88];
    unsigned iFlags;
    char controllerState[0x450 - 0x304];
    bool HasPhysicsStepSubscriptionsImpl() const {
        return methods->HasPhysicsStepSubscriptionsImpl(this);
    }
    void GetPositionImpl(hkVector4f& pos, bool center) const {
        methods->GetPositionImpl(this, pos, center);
    }
    void GetPredictedPositionImpl(hkVector4f& pos, bool center) const {
        methods->GetPredictedPositionImpl(this, pos, center);
    }
    bool CalculatePitchAndRoll();
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    void AfterWholePhysicsUpdate();
};

// The event source receives the move notification through its concrete specialization.
extern void FUN_141dc7d70(BSTEventSource<bhkCharacterMoveFinishEvent>* self, const bhkCharacterMoveFinishEvent& arEvent);

// src: PC_PDB_2019 0x141dc4ae0
void bhkCharProxyController::AfterWholePhysicsUpdate() {
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    stream->timer("TtProxy-AfterWholePhysicsUpdate");

    NiPoint3 position;
    if (HasPhysicsStepSubscriptionsImpl()) {
        hkVector4f posHK;
        GetPredictedPositionImpl(posHK, true);
        ConvertPosition(position, posHK);
        if (!HasFlag(22))
            CalculatePitchAndRoll();
    } else {
        hkTransformf bodyTransf;
        GetTransform(bodyTransf);
        Proxy.spProxyNP->setTransform(bodyTransf);

        hkVector4f posHK;
        GetPositionImpl(posHK, true);
        ConvertPosition(position, posHK);
    }
    FUN_141dc7d70(this, bhkCharacterMoveFinishEvent(position));
    stream->timer("Et");
}
}   // namespace f4m_141dc4ae0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
