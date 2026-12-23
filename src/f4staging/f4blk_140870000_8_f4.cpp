// src/f4staging/f4blk_140870000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140878840
namespace f4m_140878840 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatSharedObject;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};
class CombatMovementRequest : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class AITimer {
public:
  float fStart;
  float fEnd;
};
template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void FUN_1408abd00(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *FUN_14108b720(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int FUN_140d06dc0(BGSLoadGameBuffer *self) throw();
extern bool FUN_1400265b0(void *self, unsigned int aiNewSize) throw();
extern bool FUN_14001de60(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void FUN_140d06e20(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void FUN_1408ab020(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void FUN_140e8f110(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();

class CombatCoveredPath {
public:
  virtual ~CombatCoveredPath();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 8];
};

struct ActorHandle {
  unsigned int uiHandle;
};
template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878840
template <>
void CombatSharedPathT<CombatCoveredPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  FUN_1408abd00(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(FUN_14108b720(apLoadGameBuffer));
  unsigned int uiCount = FUN_140d06dc0(apLoadGameBuffer);
  FUN_1400265b0(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    FUN_14001de60(apLoadGameBuffer, &PartnerArray[i]);
  FUN_140d06e20(apLoadGameBuffer, &eInternalState, 4, 4);
  FUN_1408ab020(&InternalFlags, apLoadGameBuffer);
  FUN_140e8f110(&UpdateTimer, apLoadGameBuffer);
  FUN_140d06e20(apLoadGameBuffer, &fPathLength, 4, 4);
  FUN_140d06e20(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace f4m_140878840

// @f4 0x140878a10
namespace f4m_140878a10 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatSharedObject;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pathData[0x40 - 0x10];
};
class CombatMovementRequest : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class AITimer {
public:
  float fStart;
  float fEnd;
};
template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void FUN_1411dae90(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *FUN_14108b720(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int FUN_140d06dc0(BGSLoadGameBuffer *self) throw();
extern bool FUN_1400265b0(void *self, unsigned int aiNewSize) throw();
extern bool FUN_14001de60(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void FUN_140d06e20(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void FUN_1408ab020(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void FUN_140e8f110(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();


struct ActorHandle {
  unsigned int uiHandle;
};
template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878a10
template <>
void CombatSharedPathT<CombatPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  FUN_1411dae90(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(FUN_14108b190(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(FUN_14108b720(apLoadGameBuffer));
  unsigned int uiCount = FUN_140d06dc0(apLoadGameBuffer);
  FUN_1400265b0(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    FUN_14001de60(apLoadGameBuffer, &PartnerArray[i]);
  FUN_140d06e20(apLoadGameBuffer, &eInternalState, 4, 4);
  FUN_1408ab020(&InternalFlags, apLoadGameBuffer);
  FUN_140e8f110(&UpdateTimer, apLoadGameBuffer);
  FUN_140d06e20(apLoadGameBuffer, &fPathLength, 4, 4);
  FUN_140d06e20(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace f4m_140878a10
