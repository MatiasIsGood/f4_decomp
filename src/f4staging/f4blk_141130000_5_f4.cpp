// src/f4staging/f4blk_141130000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141135080
namespace f4m_141135080 {
class BGSLoadGameBuffer;
class CombatPathManager;
class MemoryManager;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};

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

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void FUN_14249c4f0(void *self);

class BSPathingSolution {
public:
  volatile long refCount;
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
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

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      FUN_14249c4f0(p);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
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
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *DAT_145a5c770;

extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatCoveredPath : public CombatPath {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 0x10];
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char sharedData[0xb8 - 0x78];
  int eInternalState;
  char sharedTail[0xd0 - 0xbc];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = FUN_14108b190(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135080
template <>
void CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatCoveredPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135080

// @f4 0x141135570
namespace f4m_141135570 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class BGSLoadGameBuffer;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};
class CombatObject : public NiRefObject {};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;
};

extern void FUN_14249c4f0(void* self);
class BSPathingSolution {
public:
    volatile long uiRefCount;
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0) pOld->DeleteThis();
        }
        return *this;
    }
};

class BSTSmartPointerRequest {
public:
    BSPathingRequest* m_pObject;
    BSTSmartPointerRequest(BSPathingRequest* p) : m_pObject(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointerRequest() {
        BSPathingRequest* p = m_pObject;
        if (p) { unsigned n = _InterlockedDecrement(&p->uiRefCount); if (n == 0) delete p; }
    }
};

class BSTSmartPointerSolution {
public:
    BSPathingSolution* m_pObject;
    BSTSmartPointerSolution() : m_pObject(0) {}
    ~BSTSmartPointerSolution() {
        BSPathingSolution* p = m_pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68();
    virtual void ReadSolution(BSTSmartPointerSolution* aspSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();
    BGSLoadGameBuffer* pBuffer;
    void* pad10;
};

class CombatPath;
class CombatPathManager;
extern CombatPathManager* DAT_145a5c770;
extern bool FUN_1411debe0(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest, const BSTSmartPointerSolution& arspPath);
extern bool FUN_1411de9e0(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest);
extern void FUN_140878a10(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void FUN_141134d60(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern CombatObject* FUN_14108b190(BGSLoadGameBuffer* apLoadGameBuffer);
extern void FUN_14111c7b0(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void FUN_1411de390(void* self, BGSLoadGameBuffer* apLoadGameBuffer);

struct RequestGeneric {
    char pad[0x30];
    NiPointer<CombatObject> spTarget; // +0x30
    char SearchPolicy[0x90 - 0x38];  // +0x38
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
        FUN_141134d60(this, apLoadGameBuffer);
        spTarget = FUN_14108b190(apLoadGameBuffer);
        FUN_14111c7b0(SearchPolicy, apLoadGameBuffer);
    }
};
class CombatPathT {
public:
    virtual ~CombatPathT();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88();
    virtual BSPathingRequest* GetPathingRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad08[0x80 - 0x08];
    int eState;                 // +0x80
    char pad84[0x98 - 0x84];
    char Destination[0xd8 - 0x98];   // +0x98
    RequestGeneric Request;      // +0xd8
};

// src: PC_PDB_2019 0x141135570
void CombatPathT::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    FUN_140878a10(this, apLoadGameBuffer);
    Request.LoadGame(apLoadGameBuffer);
    FUN_1411de390(Destination, apLoadGameBuffer);
    if (eState == 8) {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSTSmartPointerSolution sppath;
        static_cast<BSPathingStreamRead&>(stream).ReadSolution(&sppath);
        FUN_1411debe0(DAT_145a5c770, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()), sppath);
    } else if (eState == 7) {
        FUN_1411de9e0(DAT_145a5c770, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()));
    }
}
}   // namespace f4m_141135570

// @f4 0x141135a60
namespace f4m_141135a60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
  char cPathData[0x40 - 0x10];
  int eState;
  char cStateData[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout1[0x40];
};

class CombatPathingSearchPolicyDistract {
public:
  // CombatPathingSearchPolicyDistract::LoadGame (folded with CombatPathingSearchPolicyFlank::LoadGame in the game)
  void FUN_14111c7b0(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout2[0x18];
};
class CombatPathingGoalPolicyDistract;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout3[0x30];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.FUN_14111c7b0(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135a60
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135a60

// @f4 0x141135f40
namespace f4m_141135f40 {
class BGSLoadGameBuffer;
class CombatPathManager;
class CombatPath;
class MemoryManager;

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

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void FUN_14249c4f0(void *self);

class BSPathingSolution {
public:
  volatile long refCount;
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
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

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      FUN_14249c4f0(p);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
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
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *DAT_145a5c770;

extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatPath : public CombatObject {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  unsigned int uiPathFlags;
  int eInternalState;
  char pathData[0x40 - 0x18];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = FUN_14108b190(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135f40
template <>
void CombatPathT<CombatPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135f40
