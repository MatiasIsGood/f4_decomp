// src/f4staging/f4blk_140710000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140715270
namespace f4m_140715270 {
extern float DAT_145ac7a08;

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t refCount;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->handleRef.refCount));
        }
    }

    ~NiPointer() {
        T* obj = m_pObject;
        if (obj) {
            BSHandleRefObject* ref = &obj->handleRef;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class IAIWorldLocation {};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arRef, float afRadius);
};

struct AITimeStamp {
    float fTimeStamp;

    void SetTimeStamp() {
        fTimeStamp = DAT_145ac7a08;
    }
};

class BGSProcedureWanderExecState {
public:
    uint64_t unk00;
    const IAIWorldLocation* pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int32_t FramesWaitedForSuccess;
    uint32_t pad1C;
    void* spPathRequest;
    bool bPreferredOnly;

    void Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist);
};

// src: PC_PDB_2019 0x140715270
void BGSProcedureWanderExecState::Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist) {
    pLocation = BGSAIWorldLocationRefRadius::Allocate(NiPointer<TESObjectREFR>(apRef), afMaxDist);
    fDelayTimer.SetTimeStamp();
    fMinDist = afMinDist;
    bPreferredOnly = abPreferredOnly;
    FramesWaitedForSuccess = 0;
}
}   // namespace f4m_140715270
