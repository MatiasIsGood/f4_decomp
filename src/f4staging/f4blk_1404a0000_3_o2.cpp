// src/f4staging/f4blk_1404a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1404a34c0
namespace f4m_1404a34c0 {
uint64_t FUN_141b42170(uint64_t);

extern uint64_t DAT_1436eb8d0;

bool FUN_1404a34c0(uint64_t arg1)
{
    bool result;
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    if (!(value41 != 3)) {
        result = static_cast<bool>(0);
    } else {
        const uint64_t callResult211 = FUN_141b42170((arg1 + 0x28));
        if (!(static_cast<uint32_t>(callResult211) != 0)) {
            result = static_cast<bool>(1);
        } else {
            const uint64_t value371 = DAT_1436eb8d0;
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0xf8);
            result = value441 != 0;
        }
    }
    return result;
}
}   // namespace f4m_1404a34c0

// @f4 0x1404a3510
namespace f4m_1404a3510 {
extern void* DAT_1436eb8d0;
void FUN_1404a6370(void*);

void FUN_1404a3510()
{
    FUN_1404a6370(DAT_1436eb8d0);
}
}   // namespace f4m_1404a3510

// @f4 0x1404a38a0
namespace f4m_1404a38a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0, DAT_1438487e0;
struct FixedString {
  const char *entry;
  const char *FUN_141b41fe0() const;
};
struct CameraTransform {
  char transformState[0xd0];
  NiPoint3 direction;
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  FixedString name;
  char sceneState[0xa0 - 0x18];
  NiPoint3 position;
  float scale;
  NiBound worldBound;
  CameraTransform *FUN_140408580();
  void FUN_141b97810(const FixedString &);
  CameraNode *FUN_141b98920(unsigned);
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct CameraNodeRef {
  CameraNode *node;
  void operator=(CameraNode *incoming) {
    if (node != incoming) {
      CameraNode *previous = node;
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
  }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
int FormatTextBuffer(char *, size_t, const char *, ...);
struct ShotState {
  char settings[0x44];
  NiPoint3 position, velocity;
  char motionState[0x7c - 0x5c];
  NiPoint3 direction;
  char targetState[0x98 - 0x88];
  float angles[3];
  NiPoint3 angularVelocity;
  char tracking[0xe0 - 0xb0];
  CameraNodeRef follow;
  CameraNode *target;
  char handleState[0x100 - 0xf0];
  CameraNodeRef targetNode;
  char viewSettings[0x129 - 0x108];
  bool reset;
};
extern ShotState *DAT_1436eb8d0;
struct BGSCameraShot {
  char settings[0x6c];
  unsigned flags;
  char shotSettings[0x94 - 0x70];
  float angles[3];
  bool keepTarget() const { return ((flags >> 7) & 1) != 0; }
  bool followTarget() const { return ((flags >> 1) & 1) != 0; }
  void FUN_1404a38a0(CameraNode *);
};
void BGSCameraShot::FUN_1404a38a0(CameraNode *target) {
  bool keep = keepTarget() ||
              (DAT_1436eb8d0->target == target && !DAT_1436eb8d0->reset);
  if (target && (!DAT_1436eb8d0->target || !keep)) {
    DAT_1436eb8d0->position = target->position;
    for (int i = 0; i < 3; ++i)
      DAT_1436eb8d0->angles[i] = angles[i];
    CameraTransform *transform = target->FUN_140408580();
    DAT_1436eb8d0->direction = transform ? transform->direction : DAT_1438487e0;
  }
  DAT_1436eb8d0->velocity = DAT_145c08da0;
  DAT_1436eb8d0->angularVelocity = DAT_145c08da0;
  DAT_1436eb8d0->target = target;
  if (!target) {
    DAT_1436eb8d0->follow = 0;
    DAT_1436eb8d0->targetNode = 0;
  } else {
    if (followTarget())
      DAT_1436eb8d0->follow = target;
    else {
      NiBound bound;
      char label[260];
      FormatTextBuffer(label, sizeof(label), "Don't follow target, '%s'",
                       target->name.FUN_141b41fe0()
                           ? target->name.FUN_141b41fe0()
                           : "NO NAME");
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      CameraNode *node = static_cast<CameraNode *>(
          FUN_141b0efd0(&DAT_1438cc980, 0x140, 16, true));
      DAT_1436eb8d0->follow = node ? node->FUN_141b98920(0) : 0;
      DAT_1436eb8d0->follow.node->FUN_141b97810(target->name);
      CameraNode *follow = DAT_1436eb8d0->follow.node;
      bound.center = target->position;
      follow->worldBound = bound;
      follow->position = target->position;
    }
    DAT_1436eb8d0->targetNode = target;
  }
}
}   // namespace f4m_1404a38a0

// @f4 0x1404a3c50
namespace f4m_1404a3c50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  void *pData;
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiBound {
public:
  NiBound() : m_iRadius(0) {}
  NiBound &operator=(const NiBound &kBound) {
    m_kCenter = kBound.m_kCenter;
    m_fRadius = kBound.m_fRadius;
    return *this;
  }
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadius;
  };
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DeleteThisNoThrow() throw() { DeleteThis(); }
};

template <class T> class NiPointer {
public:
  NiPointer(T *apObject) throw() : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  ~NiPointer() throw() {
    if (_InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
      m_pObject->DeleteThisNoThrow();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiObjectNET;
extern void FUN_141b97820(NiObjectNET *self, BSFixedString &&amName) throw();
class NiObjectNET : public NiRefObject {
public:
  void SetName(BSFixedString &&amName) throw() { FUN_141b97820(this, static_cast<BSFixedString &&>(amName)); }
  char netData[0x28 - 0x10];
};

class NiAVObject : public NiObjectNET {
public:
  char avData[0x70 - 0x28];
  NiTransform m_kWorld;
  NiBound m_kWorldBound;
};

class NiNode : public NiAVObject {
public:
  NiNode(unsigned int uiChildArraySize = 0) throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
  }
  char nodeData[0x140 - 0xc0];
};

class TESObjectREFR {
public:
  virtual void v0();
  virtual void v1();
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
  virtual void v18();
  virtual void v19();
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
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char *GetFormEditorID() const;
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const throw();
  const char *GetFormEditorIDNoThrow() const throw() { return GetFormEditorID(); }
  char refData[0xd0 - 8];
  NiPoint3 location;
};

class BGSCameraShot {
public:
  void SetCameraLocation(NiAVObject *apLocation) throw();
  void SetCameraLocationRef(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x1404a3c50
void BGSCameraShot::SetCameraLocationRef(TESObjectREFR *apRef) {
  NiPointer<NiNode> spNode = new NiNode;
  NiMatrix3 refRot;
  NiBound nodeBound;
  nodeBound.m_kCenter = apRef->location;
  spNode->SetName(BSFixedString(apRef->GetFormEditorIDNoThrow()));
  spNode->m_kWorld.m_Translate = nodeBound.m_kCenter;
  apRef->GetOrientation(refRot);
  spNode->m_kWorld.m_Rotate = refRot;
  spNode->m_kWorldBound = nodeBound;
  SetCameraLocation(spNode);
}
}   // namespace f4m_1404a3c50
