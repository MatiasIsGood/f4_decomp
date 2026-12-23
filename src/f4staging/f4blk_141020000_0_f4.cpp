// src/f4staging/f4blk_141020000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141020000
namespace f4m_141020000 {
class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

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

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      FUN_14249c4f0(this);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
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

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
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
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0x80 - 0x10];
  int eState;
  char pad84[0x88 - 0x84];
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x98 - sizeof(T)];
};

class CombatPathDestinationNone {};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};
class CombatPathingGoalPolicyFindCover;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141020000
template <>
void CombatPathT<CombatSharedPathT<CombatPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141020000

// @f4 0x1410201b0
namespace f4m_1410201b0 {
class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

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

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      FUN_14249c4f0(this);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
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

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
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
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0x40 - 0x10];
  int eState;
  char pad44[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationNone {
public:
  void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};
class CombatPathingGoalPolicyFindCover;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410201b0
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationNone::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_1410201b0

// @f4 0x141020350
namespace f4m_141020350 {
class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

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

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      FUN_14249c4f0(this);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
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

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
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
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad10[0x14 - 0x10];
  int eState;
  char pad18[0x40 - 0x18];
};

class CombatPathDestinationNone {
public:
  void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};
class CombatPathingGoalPolicyFindCover;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141020350
template <>
void CombatPathT<CombatPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationNone::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141020350
