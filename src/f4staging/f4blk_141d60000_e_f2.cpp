// src/f4staging/f4blk_141d60000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d6ea00
namespace f4m_141d6ea00 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

extern bool DAT_146542c14;
extern float DAT_146542c18;
extern float DAT_146542c1c;
extern float DAT_146542c20;
extern float DAT_146542c24;
extern float DAT_146542c28;
extern float DAT_146542c2c;
extern unsigned int DAT_146542c34;
extern float DAT_143851f08;
extern float DAT_1438457d0;

struct hkMonitorStream {
    struct TimerCommand {
        const char *m_commandAndMonitor;
        unsigned int m_time0;
        __forceinline void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    __forceinline char *getEnd() { return m_end; }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }
    __forceinline void timer(const char *name) {
        if (memoryAvailable()) {
            TimerCommand *h = reinterpret_cast<TimerCommand *>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char *>(h + 1));
        }
    }
    static __forceinline hkMonitorStream *getInstancePtr() {
        return static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

struct hkTimeFunctionHelper {
    __forceinline hkTimeFunctionHelper(hkMonitorStream *ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper() { m_streamPtr->timer(DAT_142c630d0); }
    hkMonitorStream *m_streamPtr;
};

class bhkWorld {
public:
    static void SetDeltaTime(float afDeltaTime, bool abQuickSimulate, bool abSimulateEveryFrame);
};

// src: PC_PDB_2019 0x141d6ea00
void bhkWorld::SetDeltaTime(float afDeltaTime, bool abQuickSimulate, bool abSimulateEveryFrame) {
    hkMonitorStream *_timerStreamPtr1 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr1->timer("TtbhkWorld::SetDeltaTime");
    hkTimeFunctionHelper _timerHelper1(_timerStreamPtr1);
    hkMonitorStream *_timerStreamPtr2 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr2->timer("TtbhkWorld::SetDeltaTime");
    hkTimeFunctionHelper _timerHelper2(_timerStreamPtr2);
    float fRemainder = DAT_146542c24;
    float fTotal = fRemainder + afDeltaTime;
    DAT_146542c2c = fTotal;
    DAT_146542c18 = afDeltaTime;
    float fStep;
    if (DAT_146542c1c == 0.0f) {
        DAT_146542c20 = DAT_143851f08;
        fStep = DAT_146542c20;
    } else if (DAT_146542c14) {
        float fMult = DAT_1438457d0;
        float fBase = DAT_146542c20;
        if (afDeltaTime > fMult * 0.035714287f || fRemainder > fBase) {
            fBase *= 1.05f;
        } else {
            float fDecrease = fBase * 0.05f * 0.1f;
            fBase -= fDecrease;
        }
        DAT_146542c14 = false;
        DAT_146542c20 = hkMath::clamp(fBase, 0.016666668f, 0.033333335f);
        fStep = DAT_146542c20 * fMult;
    } else {
        fStep = DAT_1438457d0 * DAT_146542c20;
    }
    DAT_146542c1c = fStep;
    DAT_146542c28 = fRemainder;
    DAT_146542c24 = 0.0f;
    unsigned int uiSteps = static_cast<unsigned int>(fTotal / fStep);
    DAT_146542c34 = (uiSteps < 6) ? uiSteps : 6;
}
}   // namespace f4m_141d6ea00
