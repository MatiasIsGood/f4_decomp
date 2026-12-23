// src/f4staging/f4blk_141c10000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c157b0
namespace f4m_141c157b0 {
// src: RTTI (.?AVNiControllerSequence@@); fields from this function, state values and the frequency, offset and partner names from the modding community (Gamebryo), the rest reasoned
struct ControllerSequenceView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t unk40;
    float frequency;                     // 44
    void* unk48;
    float lastTime;                      // 50
    float weightedLastTime;              // 54
    void* unk58;
    ControllerSequenceView* partnerSequence;  // 60
    int state;                           // 68 0 inactive, 3 ease out, 4 transition destination, 5 morph source
    float offset;                        // 6C
    float easeStartTime;                 // 70 (reset to -FLT_MAX)
    float easeOutTime;                   // 74
    float activationTime;                // 78 (reset to -FLT_MAX)
    uint32_t unk7C;
    void* unk80;                         // 80
};

void FUN_141c0f730(ControllerSequenceView* sequence, float time);  // the partner sequence's matching step
void FUN_141c17730(ControllerSequenceView* sequence);              // detaches the sequence's interpolators

// src: modding community (NiControllerSequence::Deactivate(easeOutTime, transition), slot 40) and RTTI. With an ease
// time it starts easing out (or a transition); otherwise it stops at once, keeping its time offset.
bool Deactivate(ControllerSequenceView* sequence, float easeOutTime, bool transition)
{
    if (sequence->state == 0) {
        return false;
    }
    if (easeOutTime > 0.0f) {
        sequence->easeOutTime = easeOutTime;
        sequence->easeStartTime = -FLT_MAX;
        sequence->state = transition ? 4 : 3;
        return true;
    }
    if (sequence->lastTime != -FLT_MAX) {
        sequence->offset += sequence->weightedLastTime / sequence->frequency - sequence->lastTime;
    }
    if (sequence->state == 5 && sequence->partnerSequence) {
        FUN_141c0f730(sequence->partnerSequence, 0.0f);
    }
    sequence->activationTime = -FLT_MAX;
    sequence->state = 0;
    sequence->unk80 = 0;
    FUN_141c17730(sequence);
    return true;
}
}   // namespace f4m_141c157b0

// @f4 0x141c15900
namespace f4m_141c15900 {
class NiControllerManager;
class NiControllerSequence;
extern void FUN_141c17690(NiControllerSequence *self, char cPriority);
extern void FUN_141c1a250(NiControllerManager *self, NiControllerSequence *pkSequence);
extern bool FUN_141c15670(NiControllerSequence *self, char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq, bool bTransition);

class NiControllerSequence {
public:
  struct Operations {
    void (*objectAndSequenceMethods[40])();
    bool (*Deactivate)(NiControllerSequence *, float, bool);
  } *operations;
  unsigned m_uiRefCount;
  const char *m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  void *m_pkInterpArray, *m_pkIDTagArray;
  float m_fSeqWeight;
  void *m_spTextKeys;
  int m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  NiControllerManager *m_pkOwner;
  enum AnimState { INACTIVE, ANIMATING } m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  void SetState(AnimState state) {
    bool wasInactive = m_eState == INACTIVE;
    m_eState = state;
    if (wasInactive) FUN_141c1a250(m_pkOwner, this);
  }
  bool StartBlend(NiControllerSequence *, float, float, int, float, float, NiControllerSequence *);
};

// src: PC_PDB_2019 0x141c15900
bool NiControllerSequence::StartBlend(NiControllerSequence *pkDestSequence, float fDuration, float fDestFrame,
                                      int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq) {
  operations->Deactivate(this, 0.f, true);
  if (fDuration <= 0.f)
    fDuration = 0.0001f;
  if (pkDestSequence->m_eState != INACTIVE || m_eState != INACTIVE)
    return false;
  m_fSeqWeight = fSourceWeight;
  m_pkPartnerSequence = 0;
  FUN_141c17690(this, static_cast<char>(iPriority));
  SetState(ANIMATING);
  m_fStartTime = 0.f;
  m_fLastTime = -FLT_MAX;
  m_fLastScaledTime = 0.f;
  if (!FUN_141c15670(pkDestSequence, static_cast<char>(iPriority), false, fDestWeight, fDuration, pkTimeSyncSeq, true))
    return false;
  operations->Deactivate(this, fDuration, true);
  m_fDestFrame = m_fLastScaledTime / m_fFrequency;
  pkDestSequence->m_fDestFrame = fDestFrame / pkDestSequence->m_fFrequency;
  return true;
}
}   // namespace f4m_141c15900
