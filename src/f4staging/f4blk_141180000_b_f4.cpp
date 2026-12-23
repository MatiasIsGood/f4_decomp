// src/f4staging/f4blk_141180000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14118b1d0
namespace f4m_14118b1d0 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatController;

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimer {
public:
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }

    float fStartTime;
    float fDuration;
};

class CombatObject : public NiRefObject {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
};

class CombatAimController : public CombatObject {
public:
    enum PRIORITY {
        PRIORITY_0,
        PRIORITY_1,
        PRIORITY_2
    };

    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool CheckAim(float afTime);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void Update();

    bool QFlag1Clear() const { return ((uiFlags >> 1) & 1) == 0; }

    void Start() {
        if (Timer.IsExpired() && QFlag1Clear()) {
            Update();
        }
    }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    uint32_t uiUnknown30;
    uint32_t uiFlags;    // +0x34
    AITimer Timer;       // +0x38
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(CombatController* apController, CombatAimController::PRIORITY aePriority, float afValue,
                                   bool abFlag);

    void* pUnknown40;
};

template <class T>
class CombatBehaviorContext {
};

class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement> {
public:
    void Enter();

    NiPointer<CombatTrackTargetAimController> spAimController;    // +0x00
};

// src: PC_PDB_2019 0x14118b1d0
void CombatBehaviorContextRangedMovement::Enter()
{
    spAimController = new CombatTrackTargetAimController(CombatBehaviorController::GetCurrentCombatController(),
                                                         CombatAimController::PRIORITY_2, FLT_MAX, true);
    spAimController->Start();
}
}   // namespace f4m_14118b1d0
