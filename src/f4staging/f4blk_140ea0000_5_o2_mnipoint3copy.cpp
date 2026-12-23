// src/f4staging/f4blk_140ea0000_5_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x140ea5cc0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140ea5cc0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class PlayerCamera;
// The camera call passes the offset by reference immediately after the camera pointer.
extern void FUN_14124a6f0(PlayerCamera *self, NiPoint3 &arOffset);
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData(float time) : fTime(time), pCamera(0), Flags(0x101), RenderObjects(0), FadeNodeDepth(0) {}
};

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  char objectData[0x28 - 8];
  NiNode *m_pkParent;
  NiTransform m_kLocal;
  void SetLocalTransform(const NiTransform &transform) {
    copyRotation(m_kLocal.m_Rotate, transform.m_Rotate);
    m_kLocal.m_Translate = transform.m_Translate;
    m_kLocal.m_fScale = transform.m_fScale;
  }
  void Update(NiUpdateData &arData);
  char worldState[0xb0];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
template <class T> struct NiTObjectArray {
  virtual ~NiTObjectArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_children;
  NiAVObject *GetAt(unsigned i) const {
    return m_children.m_usSize > i ? m_children.m_pBase[i].m_pObject : 0;
  }
};

class BSSceneGraph : public NiNode {
public:
  NiPointer<NiCamera> spCamera;
};
extern NiPointer<BSSceneGraph> DAT_145aa4358;
extern float DAT_1458d08b4, DAT_145b5b6d0;
extern bool FUN_140d8a160(const Actor *self);
namespace FootIKUtils {
bool ApplyFootIKErrorFeedback(Actor &arActor);
}
extern NiCamera *FUN_142857750();
class BSAudioManager {
public:
  void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};
extern BSAudio &FUN_141ac9a70();

static __forceinline void UpdateRoot(NiAVObject *root, NiCamera *camera) {
  unsigned previous = DAT_146a8c9c0;
  DAT_146a8c9c0 = 102;
  NiUpdateData update(DAT_1458d08b4);
  update.pCamera = camera;
  root->Update(update);
  DAT_146a8c9c0 = previous;
}

class PlayerCharacter;
struct PlayerMethods {
  void *beforeUpdate[108];
  void (*updateAnimation)(PlayerCharacter *, float);
  void *referenceMethods[30];
  NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  void *actorMethods[158];
  void (*updateRoot)(PlayerCharacter *);
};
// The movement query returns a full integer at slot 36.
struct StateMethods {
  void *movementMethods[36];
  unsigned (*GetSitSleepState)(const ActorState &);
};
// The state call adjusts the player address unconditionally across the first two bases.
struct ActorBases {
  TESObjectREFR reference;
  MagicTarget magic;
  ActorState state;
};
class PlayerCharacter : public Actor {
public:
  const PlayerMethods *methods() const { return *reinterpret_cast<const PlayerMethods *const *>(this); }
  void UpdateScenegraph();
};

// src: PC_PDB_2019 0x140ea5cc0
void PlayerCharacter::UpdateScenegraph() {
  const ActorState &state = reinterpret_cast<const ActorBases *>(this)->state;
  const StateMethods *movement = *reinterpret_cast<const StateMethods *const *>(&state);
  if (movement->GetSitSleepState(state) == 0 && !FUN_140d8a160(this))
    FootIKUtils::ApplyFootIKErrorFeedback(*this);
  methods()->updateRoot(this);
  NiAVObject *root = methods()->Get3D(this, false);
  if (root) {
    NiPoint3 rootOffset;
    FUN_14124a6f0(DAT_1458ceb28, rootOffset);
    NiTransform localTrans;
    struct PackedTransform {
      __m128 row[4];
    } rows;
    rows.row[0] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[0].m_pt);
    rows.row[1] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[1].m_pt);
    rows.row[2] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[2].m_pt);
    // Q14: Initialize scale between the basis and translation loads.
    localTrans.m_fScale = 1.0f;
    rows.row[3] = _mm_load_ps(&root->m_kLocal.m_Translate.x);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[0].m_pt, rows.row[0]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[1].m_pt, rows.row[1]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[2].m_pt, rows.row[2]);
    _mm_store_ps(&localTrans.m_Translate.x, rows.row[3]);
    rootOffset = localTrans.m_Rotate * rootOffset;
    localTrans.m_Translate.x += rootOffset.x;
    localTrans.m_Translate.y += rootOffset.y;
    localTrans.m_Translate.z += rootOffset.z;
    root->SetLocalTransform(localTrans);
    UpdateRoot(root, DAT_145aa4358->spCamera);
    localTrans.m_Translate.x -= rootOffset.x;
    localTrans.m_Translate.y -= rootOffset.y;
    localTrans.m_Translate.z -= rootOffset.z;
    root->SetLocalTransform(localTrans);
  }
  root = methods()->Get3D(this, true);
  if (root)
    UpdateRoot(root, FUN_142857750());
  methods()->updateAnimation(this, DAT_145b5b6d0);
  if (root) {
    NiAVObject *child = 0;
    NiNode *node = root->IsNode();
    if (node)
      child = node->GetAt(0);
    FUN_141ac9a70().SetLocationOverride(root, data.Location);
    FUN_141ac9a70().SetLocationOverride(child ? child : root, data.Location);
  }
}
}   // namespace f4m_140ea5cc0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
