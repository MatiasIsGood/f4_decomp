// src/f4staging/f4blk_141d70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d71c50
namespace f4m_141d71c50 {
extern __declspec(thread) bool DAT_146a8d539;  // set while this thread already holds the physics world
extern bool DAT_143851ef4;

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockRead();
  void UnlockWrite();
  unsigned int uiWriterThread;
  volatile long iLock;
};

class CFilter {
public:
  ~CFilter() {}
  unsigned int GetSystemGroup() const { return filter >> 16; }
  unsigned int GetLayer() const { return filter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) { filter = (auiGroup << 16) | (filter & 0xffff); }
  unsigned int filter;
};

class bhkCollisionFilter {
public:
  char pad00[0x1c];
  unsigned int uiNextFreeSystemGroup;
  char pad20[0xa0 - 0x20];
  unsigned int LayerSystemGroupA[128];
  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (uiNextFreeSystemGroup == 0)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};
extern bhkCollisionFilter *DAT_1458e0ad8;

class hknpBSWorld {
public:
  char pad[0x6d8];
  BSReadWriteLock WorldLock;
};

class bhkWorld;
class bhkNPCollisionObject;

namespace bhkWorldNS {
class IObjectFilter {
public:
  virtual bool Accept(bhkNPCollisionObject *apCollision);
};
struct ObjectRecData {
  bhkWorld *pWorld;
  void *pUnk08;
  unsigned int bAdded : 1;
  unsigned int uiPad14;
  unsigned int uiSystemGroup;
  unsigned int uiPad1c;
  int iCount;
  unsigned int uiPad24;
  void *pUnk28;
  IObjectFilter *pFilter;
};
}

class NiObject {
public:
  virtual ~NiObject();
  unsigned int uiRefCount;
};

class bhkWorld : public NiObject {
public:
  char pad10[0x60 - 0x10];
  hknpBSWorld *spWorldNP;
  char pad68[0x180 - 0x68];
  static void AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
};

class bhkWorldLock {
public:
  enum { READ, WRITE, NONE };
  bhkWorldLock(bhkWorld *apWorld) : pWorld(0), eType(WRITE) {
    if (!DAT_146a8d539) {
      if (apWorld) {
        pWorld = apWorld->spWorldNP;
        if (pWorld)
          pWorld->WorldLock.LockForWrite();
      }
    } else {
      eType = NONE;
    }
  }
  ~bhkWorldLock() {
    if (pWorld) {
      if (eType == READ)
        pWorld->WorldLock.UnlockRead();
      else
        pWorld->WorldLock.UnlockWrite();
    }
  }
  hknpBSWorld *pWorld;
  int eType;
};

template <class T, class Owner> class NiTFlags {
public:
  void SetBit(T aMask, bool abVal) {
    if (abVal)
      uFlags |= aMask;
    else
      uFlags &= ~aMask;
  }
  T uFlags;
};

class bhkNPCollisionObject {
public:
  virtual ~bhkNPCollisionObject();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void LockMotionImpl();
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter aFilterInfo);
  CFilter GetCollisionFilterInfo() const;
  unsigned int uiRefCount;
  char pad0c[0x18 - 0x0c];
  NiTFlags<unsigned short, bhkNPCollisionObject> flags;
  void SetKeyframed(bool abKeyframed) {
    flags.SetBit(4, abKeyframed);
    if (abKeyframed)
      flags.SetBit(8, true);
  }
};

// src: PC_PDB_2019 0x141d71c50
void bhkWorld::AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
  apCollision->SetKeyframed(arData.bAdded);
  bool bnotify = !arData.pFilter || arData.pFilter->Accept(apCollision);
  if (bnotify) {
    hknpBSWorld *pworldNP = arData.pWorld ? arData.pWorld->spWorldNP : 0;
    bhkWorldLock lock(arData.pWorld);
    if (pworldNP) {
      apCollision->CreateInstance(*arData.pWorld);
      apCollision->AddToWorld(*arData.pWorld);
      if (DAT_143851ef4) {
        CFilter ifilter = apCollision->GetCollisionFilterInfo();
        unsigned int uiGroup = ifilter.GetSystemGroup();
        if (!arData.uiSystemGroup) {
          if (!uiGroup) {
            uiGroup = DAT_1458e0ad8->LayerSystemGroupA[ifilter.GetLayer()];
            if (!uiGroup)
              uiGroup = DAT_1458e0ad8->GetNewSystemGroup();
          }
          arData.uiSystemGroup = uiGroup;
        }
        ifilter.SetSystemGroup(arData.uiSystemGroup);
        apCollision->SetCollisionFilterInfo(ifilter);
      }
    }
  }
  arData.bAdded = 0;
  ++arData.iCount;
}
}   // namespace f4m_141d71c50
