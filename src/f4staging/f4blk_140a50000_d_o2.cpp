// src/f4staging/f4blk_140a50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a5d010
namespace f4m_140a5d010 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent* g_145a64370;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSingleton::KillSDM()
{
    if (g_145a64370) {
        g_145a64370->~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
        g_145a64370 = nullptr;
    }
}
}   // namespace f4m_140a5d010

// @f4 0x140a5d040
namespace f4m_140a5d040 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState* g_145a64358;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSingleton::KillSDM()
{
    if (g_145a64358) {
        g_145a64358->~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
        g_145a64358 = nullptr;
    }
}
}   // namespace f4m_140a5d040

// @f4 0x140a5d070
namespace f4m_140a5d070 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent* g_145a64340;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSingleton::KillSDM()
{
    if (g_145a64340) {
        g_145a64340->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
        g_145a64340 = nullptr;
    }
}
}   // namespace f4m_140a5d070

// @f4 0x140a5d0a0
namespace f4m_140a5d0a0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent* g_145a64318;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSingleton::KillSDM()
{
    if (g_145a64318) {
        g_145a64318->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
        g_145a64318 = nullptr;
    }
}
}   // namespace f4m_140a5d0a0

// @f4 0x140a5d0d0
namespace f4m_140a5d0d0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent* g_145a64360;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSingleton::KillSDM()
{
    if (g_145a64360) {
        g_145a64360->~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
        g_145a64360 = nullptr;
    }
}
}   // namespace f4m_140a5d0d0

// @f4 0x140a5d100
namespace f4m_140a5d100 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent* g_145a64328;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSingleton::KillSDM()
{
    if (g_145a64328) {
        g_145a64328->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
        g_145a64328 = nullptr;
    }
}
}   // namespace f4m_140a5d100

// @f4 0x140a5d130
namespace f4m_140a5d130 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent* g_145a64350;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSingleton::KillSDM()
{
    if (g_145a64350) {
        g_145a64350->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
        g_145a64350 = nullptr;
    }
}
}   // namespace f4m_140a5d130

// @f4 0x140a5d160
namespace f4m_140a5d160 {
// BSTGlobalEvent::EventSource<ConditionBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceConditionBoyEvent* g_145a64378;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ConditionBoyEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceConditionBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceConditionBoyEventSingleton::KillSDM()
{
    if (g_145a64378) {
        g_145a64378->~BSTGlobalEvent_EventSourceConditionBoyEvent();
        g_145a64378 = nullptr;
    }
}
}   // namespace f4m_140a5d160

// @f4 0x140a5d190
namespace f4m_140a5d190 {
// BSTGlobalEvent::EventSource<FaderMenuDisplayState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceFaderMenuDisplayState* g_145a64368;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<FaderMenuDisplayState>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceFaderMenuDisplayStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceFaderMenuDisplayStateSingleton::KillSDM()
{
    if (g_145a64368) {
        g_145a64368->~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
        g_145a64368 = nullptr;
    }
}
}   // namespace f4m_140a5d190

// @f4 0x140a5d1c0
namespace f4m_140a5d1c0 {
// BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent* g_145a64338;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSingleton::KillSDM()
{
    if (g_145a64338) {
        g_145a64338->~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
        g_145a64338 = nullptr;
    }
}
}   // namespace f4m_140a5d1c0

// @f4 0x140a5d1f0
namespace f4m_140a5d1f0 {
// BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent* g_145a64330;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSingleton::KillSDM()
{
    if (g_145a64330) {
        g_145a64330->~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
        g_145a64330 = nullptr;
    }
}
}   // namespace f4m_140a5d1f0

// @f4 0x140a5d220
namespace f4m_140a5d220 {
// BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent* g_145a64380;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSingleton::KillSDM()
{
    if (g_145a64380) {
        g_145a64380->~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
        g_145a64380 = nullptr;
    }
}
}   // namespace f4m_140a5d220

// @f4 0x140a5d250
namespace f4m_140a5d250 {
// BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent* g_145a642f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSingleton::KillSDM()
{
    if (g_145a642f0) {
        g_145a642f0->~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
        g_145a642f0 = nullptr;
    }
}
}   // namespace f4m_140a5d250

// @f4 0x140a5d280
namespace f4m_140a5d280 {
// BSTGlobalEvent::EventSource<VATSCommandTargetEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceVATSCommandTargetEvent* g_145a64320;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceVATSCommandTargetEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSCommandTargetEventSingleton::KillSDM()
{
    if (g_145a64320) {
        g_145a64320->~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
        g_145a64320 = nullptr;
    }
}
}   // namespace f4m_140a5d280

// @f4 0x140a5d2b0
namespace f4m_140a5d2b0 {
// BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent* g_145a64348;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSingleton::KillSDM()
{
    if (g_145a64348) {
        g_145a64348->~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
        g_145a64348 = nullptr;
    }
}
}   // namespace f4m_140a5d2b0

// @f4 0x140a5d2e0
namespace f4m_140a5d2e0 {
// src: reasoned name. A cached object released through its virtual at slot 1 (+8) with false.
class CachedObject {
public:
    virtual void Unk00();
    virtual void Release(bool freeMemory);  // slot 1
};

extern CachedObject* DAT_145a60a30;  // the cached object

// src: reasoned name. Releases the cached object, if any, and forgets it.
void FUN_140a5d2e0()
{
    if (DAT_145a60a30) {
        DAT_145a60a30->Release(false);
        DAT_145a60a30 = 0;
    }
}
}   // namespace f4m_140a5d2e0

// @f4 0x140a5d310
namespace f4m_140a5d310 {
// BSTGlobalEvent::EventSource<ColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceColorUpdateEvent* g_145a64308;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceColorUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceColorUpdateEventSDMBase::KillSDM()
{
    if (g_145a64308) {
        g_145a64308->~BSTGlobalEvent_EventSourceColorUpdateEvent();
        g_145a64308 = nullptr;
    }
}
}   // namespace f4m_140a5d310

// @f4 0x140a5d340
namespace f4m_140a5d340 {
// BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent();
};

extern BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent* g_145a642f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>>>>
struct BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEventSingleton::KillSDM()
{
    if (g_145a642f8) {
        g_145a642f8->~BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent();
        g_145a642f8 = nullptr;
    }
}
}   // namespace f4m_140a5d340

// @f4 0x140a5d370
namespace f4m_140a5d370 {
// BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
};

extern BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage* g_145a64310;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>>>>
struct BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSDMBase::KillSDM()
{
    if (g_145a64310) {
        g_145a64310->~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
        g_145a64310 = nullptr;
    }
}
}   // namespace f4m_140a5d370

// @f4 0x140a5d3a0
namespace f4m_140a5d3a0 {
// BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
};

extern BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent* g_145a64300;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>>>>
struct BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSDMBase::KillSDM()
{
    if (g_145a64300) {
        g_145a64300->~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
        g_145a64300 = nullptr;
    }
}
}   // namespace f4m_140a5d3a0

// @f4 0x140a5d3d0
namespace f4m_140a5d3d0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent* g_145a64370;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSDMBase::KillSDM()
{
    if (g_145a64370) {
        g_145a64370->~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
        g_145a64370 = nullptr;
    }
}
}   // namespace f4m_140a5d3d0

// @f4 0x140a5d400
namespace f4m_140a5d400 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState* g_145a64358;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSDMBase::KillSDM()
{
    if (g_145a64358) {
        g_145a64358->~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
        g_145a64358 = nullptr;
    }
}
}   // namespace f4m_140a5d400

// @f4 0x140a5d430
namespace f4m_140a5d430 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent* g_145a64340;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSDMBase::KillSDM()
{
    if (g_145a64340) {
        g_145a64340->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
        g_145a64340 = nullptr;
    }
}
}   // namespace f4m_140a5d430

// @f4 0x140a5d460
namespace f4m_140a5d460 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent* g_145a64318;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSDMBase::KillSDM()
{
    if (g_145a64318) {
        g_145a64318->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
        g_145a64318 = nullptr;
    }
}
}   // namespace f4m_140a5d460

// @f4 0x140a5d490
namespace f4m_140a5d490 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent* g_145a64360;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSDMBase::KillSDM()
{
    if (g_145a64360) {
        g_145a64360->~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
        g_145a64360 = nullptr;
    }
}
}   // namespace f4m_140a5d490

// @f4 0x140a5d4c0
namespace f4m_140a5d4c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent* g_145a64328;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSDMBase::KillSDM()
{
    if (g_145a64328) {
        g_145a64328->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
        g_145a64328 = nullptr;
    }
}
}   // namespace f4m_140a5d4c0

// @f4 0x140a5d4f0
namespace f4m_140a5d4f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent* g_145a64350;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSDMBase::KillSDM()
{
    if (g_145a64350) {
        g_145a64350->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
        g_145a64350 = nullptr;
    }
}
}   // namespace f4m_140a5d4f0

// @f4 0x140a5d520
namespace f4m_140a5d520 {
// BSTGlobalEvent::EventSource<ConditionBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceConditionBoyEvent* g_145a64378;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ConditionBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ConditionBoyEvent>>>>
struct BSTGlobalEvent_EventSourceConditionBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceConditionBoyEventSDMBase::KillSDM()
{
    if (g_145a64378) {
        g_145a64378->~BSTGlobalEvent_EventSourceConditionBoyEvent();
        g_145a64378 = nullptr;
    }
}
}   // namespace f4m_140a5d520

// @f4 0x140a5d550
namespace f4m_140a5d550 {
// BSTGlobalEvent::EventSource<FaderMenuDisplayState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceFaderMenuDisplayState* g_145a64368;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<FaderMenuDisplayState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<FaderMenuDisplayState>>>>
struct BSTGlobalEvent_EventSourceFaderMenuDisplayStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceFaderMenuDisplayStateSDMBase::KillSDM()
{
    if (g_145a64368) {
        g_145a64368->~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
        g_145a64368 = nullptr;
    }
}
}   // namespace f4m_140a5d550

// @f4 0x140a5d580
namespace f4m_140a5d580 {
// BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent* g_145a64338;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSDMBase::KillSDM()
{
    if (g_145a64338) {
        g_145a64338->~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
        g_145a64338 = nullptr;
    }
}
}   // namespace f4m_140a5d580

// @f4 0x140a5d5b0
namespace f4m_140a5d5b0 {
// BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent* g_145a64330;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSDMBase::KillSDM()
{
    if (g_145a64330) {
        g_145a64330->~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
        g_145a64330 = nullptr;
    }
}
}   // namespace f4m_140a5d5b0

// @f4 0x140a5d5e0
namespace f4m_140a5d5e0 {
// BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent* g_145a64380;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>>>>
struct BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSDMBase::KillSDM()
{
    if (g_145a64380) {
        g_145a64380->~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
        g_145a64380 = nullptr;
    }
}
}   // namespace f4m_140a5d5e0

// @f4 0x140a5d610
namespace f4m_140a5d610 {
// BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent* g_145a642f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>>>>
struct BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSDMBase::KillSDM()
{
    if (g_145a642f0) {
        g_145a642f0->~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
        g_145a642f0 = nullptr;
    }
}
}   // namespace f4m_140a5d610

// @f4 0x140a5d640
namespace f4m_140a5d640 {
// BSTGlobalEvent::EventSource<VATSCommandTargetEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceVATSCommandTargetEvent* g_145a64320;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>>>>
struct BSTGlobalEvent_EventSourceVATSCommandTargetEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSCommandTargetEventSDMBase::KillSDM()
{
    if (g_145a64320) {
        g_145a64320->~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
        g_145a64320 = nullptr;
    }
}
}   // namespace f4m_140a5d640

// @f4 0x140a5d670
namespace f4m_140a5d670 {
// BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent* g_145a64348;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>>>>
struct BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSDMBase::KillSDM()
{
    if (g_145a64348) {
        g_145a64348->~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
        g_145a64348 = nullptr;
    }
}
}   // namespace f4m_140a5d670

// @f4 0x140a5d6a0
namespace f4m_140a5d6a0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(bool value);
};

extern Object* DAT_145a60a30;

void FUN_140a5d6a0()
{
    Object* object = DAT_145a60a30;
    if (object != NULL)
    {
        object->unknown008(false);
        DAT_145a60a30 = NULL;
    }
}
}   // namespace f4m_140a5d6a0

// @f4 0x140a5d6d0
namespace f4m_140a5d6d0 {
struct BSTEventSinkColorUpdateEvent;  // BSTEventSink<ColorUpdateEvent>

// BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkColorUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkColorUpdateEvent*));
}
}   // namespace f4m_140a5d6d0

// @f4 0x140a5d700
namespace f4m_140a5d700 {
struct BSTEventSinkDoBeforeNewOrLoadCompletedEvent;  // BSTEventSink<DoBeforeNewOrLoadCompletedEvent>

// BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDoBeforeNewOrLoadCompletedEvent*));
}
}   // namespace f4m_140a5d700

// @f4 0x140a5d730
namespace f4m_140a5d730 {
struct BSTEventSinkQueueSurvivalBumpDownMessage;  // BSTEventSink<QueueSurvivalBumpDownMessage>

// BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkQueueSurvivalBumpDownMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQueueSurvivalBumpDownMessagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQueueSurvivalBumpDownMessage*));
}
}   // namespace f4m_140a5d730

// @f4 0x140a5d760
namespace f4m_140a5d760 {
struct BSTEventSinkRevertPlayerCharacterEvent;  // BSTEventSink<RevertPlayerCharacterEvent>

// BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRevertPlayerCharacterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRevertPlayerCharacterEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRevertPlayerCharacterEvent*));
}
}   // namespace f4m_140a5d760

// @f4 0x140a5d790
namespace f4m_140a5d790 {
struct BSTEventSinkBSTValueRequestEventConditionBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventConditionBoyEvent*));
}
}   // namespace f4m_140a5d790

// @f4 0x140a5d7c0
namespace f4m_140a5d7c0 {
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayState;  // BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventFaderMenuDisplayState*));
}
}   // namespace f4m_140a5d7c0

// @f4 0x140a5d7f0
namespace f4m_140a5d7f0 {
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent*));
}
}   // namespace f4m_140a5d7f0

// @f4 0x140a5d820
namespace f4m_140a5d820 {
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent*));
}
}   // namespace f4m_140a5d820

// @f4 0x140a5d850
namespace f4m_140a5d850 {
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent;  // BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent*));
}
}   // namespace f4m_140a5d850

// @f4 0x140a5d880
namespace f4m_140a5d880 {
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent;  // BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent*));
}
}   // namespace f4m_140a5d880

// @f4 0x140a5d8b0
namespace f4m_140a5d8b0 {
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent*));
}
}   // namespace f4m_140a5d8b0

// @f4 0x140a5d8e0
namespace f4m_140a5d8e0 {
struct BSTEventSinkConditionBoyEvent;  // BSTEventSink<ConditionBoyEvent>

// BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkConditionBoyEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkConditionBoyEvent*));
}
}   // namespace f4m_140a5d8e0

// @f4 0x140a5d910
namespace f4m_140a5d910 {
struct BSTEventSinkFaderMenuDisplayState;  // BSTEventSink<FaderMenuDisplayState>

// BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>
struct BSTEventSinkFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFaderMenuDisplayStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFaderMenuDisplayState*));
}
}   // namespace f4m_140a5d910

// @f4 0x140a5d940
namespace f4m_140a5d940 {
struct BSTEventSinkPlayerActivatePickRefEvent;  // BSTEventSink<PlayerActivatePickRefEvent>

// BSTArray<BSTEventSink<PlayerActivatePickRefEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerActivatePickRefEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerActivatePickRefEvent*));
}
}   // namespace f4m_140a5d940

// @f4 0x140a5d970
namespace f4m_140a5d970 {
struct BSTEventSinkPlayerAutoAimActorEvent;  // BSTEventSink<PlayerAutoAimActorEvent>

// BSTArray<BSTEventSink<PlayerAutoAimActorEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerAutoAimActorEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerAutoAimActorEvent*));
}
}   // namespace f4m_140a5d970

// @f4 0x140a5d9a0
namespace f4m_140a5d9a0 {
struct BSTEventSinkSaveLoadMessageStringEvent;  // BSTEventSink<SaveLoadMessageStringEvent>

// BSTArray<BSTEventSink<SaveLoadMessageStringEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSaveLoadMessageStringEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSaveLoadMessageStringEvent*));
}
}   // namespace f4m_140a5d9a0

// @f4 0x140a5d9d0
namespace f4m_140a5d9d0 {
struct BSTEventSinkSaveLoadMessageTypeEvent;  // BSTEventSink<SaveLoadMessageTypeEvent>

// BSTArray<BSTEventSink<SaveLoadMessageTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSaveLoadMessageTypeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSaveLoadMessageTypeEvent*));
}
}   // namespace f4m_140a5d9d0

// @f4 0x140a5da00
namespace f4m_140a5da00 {
struct BSTEventSinkVATSCommandTargetEvent;  // BSTEventSink<VATSCommandTargetEvent>

// BSTArray<BSTEventSink<VATSCommandTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSCommandTargetEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSCommandTargetEvent*));
}
}   // namespace f4m_140a5da00

// @f4 0x140a5da30
namespace f4m_140a5da30 {
struct BSTEventSinkVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<VATSForcedEnemyHealthPercentEvent>

// BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSForcedEnemyHealthPercentEvent*));
}
}   // namespace f4m_140a5da30

// @f4 0x140a5da60
namespace f4m_140a5da60 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a5da60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a5da60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a5da60;
class Unknown140a5da60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a5da60 {
public:
    virtual ~UnknownSink140a5da60();
    virtual int ProcessEvent(const UnknownEvent140a5da60* event, Unknown140a5da60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a5da60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a5da60*> sinks;
    BSTArray<UnknownSink140a5da60*> pendingRegisters;
    BSTArray<UnknownSink140a5da60*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a5da60(const UnknownEvent140a5da60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a5da60::FUN_140a5da60(const UnknownEvent140a5da60* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a5da60

// @f4 0x140a5dd60
namespace f4m_140a5dd60 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a5dd60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a5dd60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a5dd60;
class Unknown140a5dd60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a5dd60 {
public:
    virtual ~UnknownSink140a5dd60();
    virtual int ProcessEvent(const UnknownEvent140a5dd60* event, Unknown140a5dd60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a5dd60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a5dd60*> sinks;
    BSTArray<UnknownSink140a5dd60*> pendingRegisters;
    BSTArray<UnknownSink140a5dd60*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a5dd60(const UnknownEvent140a5dd60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a5dd60::FUN_140a5dd60(const UnknownEvent140a5dd60* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a5dd60
