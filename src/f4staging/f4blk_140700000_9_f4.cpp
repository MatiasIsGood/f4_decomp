// src/f4staging/f4blk_140700000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140709830
namespace f4m_140709830 {
extern unsigned int DAT_1438cce04;
class IProcedureTreeExecState { public: virtual ~IProcedureTreeExecState(); };
template<class Derived, class Base> class BGSTypedItem : public Base {};
struct TESPickNewIdleEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
void FUN_140438340(BSTEventSink<TESPickNewIdleEvent>*);
struct RefHandle {
    unsigned int value;
    RefHandle() : value(DAT_1438cce04) {}
    RefHandle(unsigned int handle) : value(handle) {}
};
struct PathRequestPointer {
    void* pointer;
    PathRequestPointer() : pointer(0) {}
};
struct AITimeStamp {
    float time;
    AITimeStamp() : time(-FLT_MAX) {}
};
class TESIdleForm;
class BGSProcedureUseIdleMarkerExecState : public BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent> {
public:
    bool bNewPackage;
    RefHandle hActorRef, hTarget;
    TESIdleForm* pCurrentIdle;
    int iPackageIdleNumber;
    PathRequestPointer spPathRequest;
    AITimeStamp AllowIdleTimer;
    int PathingFailedCounter;
    bool bSkipMovement;
    BGSProcedureUseIdleMarkerExecState();
};
// src: PC_PDB_2019 0x140709830
BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState()
    : bNewPackage(true), hActorRef(0), pCurrentIdle(0), iPackageIdleNumber(-1), PathingFailedCounter(0), bSkipMovement(false) {
    FUN_140438340(this);
}
}   // namespace f4m_140709830
