// src/f4staging/f4blk_141c10000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141c12f40
namespace f4m_141c12f40 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
struct NiMemObject {
  static void operator delete[](void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern long DAT_145c08e70;
class NiRefObject {
public:
  virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
};
class NiObject : public NiRefObject {};
template <class T> struct NiPointer : NiMemObject {
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
};
class NiControllerManager;
extern bool FUN_141c0f730(NiControllerManager *, float);
class NiControllerSequence;
extern void FUN_141c17730(NiControllerSequence *);
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
  };
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;

  float m_fSeqWeight;
  NiPointer<NiObject> m_spTextKeys;
  unsigned m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  class NiControllerManager *m_pkOwner;
  unsigned m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  BSFixedString m_kAccumRootName;
  class NiAVObject *m_pkAccumRoot;
  NiPointer<NiObject> m_spDeprecatedStringPalette;
  short ssCurAnimNIdx;
  NiPointer<NiObject> *spAnimNotesA;
  unsigned short usNumNotes;
  bool bRemovableObjects;
  virtual ~NiControllerSequence();
};
// src: PC_PDB_2019 0x141c12f40
NiControllerSequence::~NiControllerSequence() {
  if (m_eState) {
    if (m_fLastTime != -FLT_MAX)
      m_fOffset += m_fWeightedLastTime / m_fFrequency - m_fLastTime;
    if (m_eState == 5 && m_pkOwner)
      FUN_141c0f730(m_pkOwner, 0.0f);
    m_fDestFrame = -FLT_MAX;
    m_eState = 0;
    m_pkPartnerSequence = 0;
    FUN_141c17730(this);
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  if (usNumNotes > 0)
    delete[] spAnimNotesA;
}
}   // namespace f4m_141c12f40
