// src/f4staging/f4blk_1411c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411cbab0
namespace f4m_1411cbab0 {
class CombatBehaviorThread;
class CombatPtr { public: const void* pPointer; unsigned int uiOffset; };
CombatPtr* FUN_1409b3c00(CombatPtr*,CombatBehaviorThread*,const void*);
template<class T,class Event> struct CombatBehaviorEventSink;
class CombatEventSource {
    template<class T,class Event> friend struct CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int,const CombatPtr&);
};
class CombatController : public CombatEventSource {};
struct CombatBehaviorController {
    unsigned char state[104];
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char state[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern unsigned int DAT_145a594e4,DAT_145a5c970;
struct CombatSuppressiveFireRequest;
struct CombatActorHitEvent;
template<class Event> struct CombatEventID;
template<> struct CombatEventID<CombatSuppressiveFireRequest> { static unsigned int Get() { return DAT_145a5c970; } };
template<> struct CombatEventID<const CombatActorHitEvent> { static unsigned int Get() { return DAT_145a594e4; } };
template<class T,class Event> struct CombatBehaviorEventSink {
    __forceinline ~CombatBehaviorEventSink() {
        CombatBehaviorThread* thread=DAT_146a8c8f0;
        T* owner=static_cast<T*>(this);
        CombatEventSource* source=thread->pController->pCombatController;
        CombatPtr pointer;
        const CombatPtr& value=*FUN_1409b3c00(&pointer,thread,owner);
        source->Unregister(CombatEventID<Event>::Get(),value);
    }
};
class CombatBehaviorContextCover;
template<class Context> struct CombatBehaviorContextAction {};
class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    volatile long refCount;
};
template<class T> struct NiPointer {
    ~NiPointer() {
        T* value=pointer;
        if(value) {
            uint32_t count=_InterlockedDecrement(&value->refCount);
            if(count==0) value->DeleteThis();
        }
    }
    T* pointer;
};
struct AITimer { float fStartTime,fTargetTime; };
class CombatBehaviorAttackFromCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
    public CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>,
    public CombatBehaviorEventSink<CombatBehaviorAttackFromCover,const CombatActorHitEvent> {
public:
    ~CombatBehaviorAttackFromCover();
    AITimer WaitTimer,AttackTimer;
    NiPointer<CombatPath> spPath;
};
// src: PC_PDB_2019 0x1411cbab0
CombatBehaviorAttackFromCover::~CombatBehaviorAttackFromCover() {}



}   // namespace f4m_1411cbab0
