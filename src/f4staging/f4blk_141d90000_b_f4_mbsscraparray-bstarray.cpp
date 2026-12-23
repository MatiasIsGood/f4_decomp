// src/f4staging/f4blk_141d90000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141d9b8d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d9b8d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *object = 0) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  bool operator!=(const NiPointer &rhs) const {
    return m_pObject != rhs.m_pObject;
  }
  operator T *() const { return m_pObject; }
  void reset() {
    T *old = m_pObject;
    if (old) {
      m_pObject = 0;
      old->DecRefCount();
    }
  }
};
class NiNode;
class NiAVObject;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject {
public:
  virtual ~NiObject();
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &__formal);
  virtual void LinkObject(NiStream &__formal);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &__formal);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &__formal);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *__formal);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiExtraData;
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  void *m_spControllers;
  void *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
};
class NiCollisionObject : public NiObject {
public:
  virtual void SetSceneGraphObject(NiAVObject *apSceneObject);
  NiAVObject *m_pkSceneObject;
};
class NiAVObject : public NiObjectNET {
public:
  NiNode *m_pkParent;
  char m_kLocal[0x40], m_kWorld[0x40], m_kWorldBound[0x10],
      m_kPreviousWorld[0x40];
  NiPointer<NiCollisionObject> m_spCollisionObject;
  void DetachFromScenegraph();
};
template <class T> class NiTNewInterface {};
template <class T, class Policy = NiTNewInterface<T>> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
  NiTArray<NiPointer<NiAVObject>> m_kChildren;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> AllocatorFunctor;
  BSScrapArray() {}
  explicit BSScrapArray(unsigned count) {
    InitialReserve(AllocatorFunctor(this), count, sizeof(T));
  }
  ~BSScrapArray() {
    T *first = static_cast<T *>(data);
    if (first) {
      if (size) {
        size_t count = size;
        do {
          first->~T();
          ++first;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  template <class U> void append(U *object) {
    unsigned index;
    {
      AllocatorFunctor allocator(this);
      index = AddUninitialized(allocator, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(object);
  }
};
struct FindCharacterWorldObjFunctor {
  BSScrapArray<NiPointer<NiCollisionObject>> worldObjects;
  NiPointer<NiCollisionObject> character;
  bool foundCharacter, foundWorld;
  FindCharacterWorldObjFunctor() : foundCharacter(false), foundWorld(false) {
    worldObjects.SetAllocSize(
        BSScrapArray<NiPointer<NiCollisionObject>>::AllocatorFunctor(
            &worldObjects),
        worldObjects.capacity, 15, sizeof(character));
  }
};
class NiExtraData : public NiObject {};
class BSBoneMap : public NiExtraData {
public:
  bool RemoveBone(const BSFixedString &);
};
class BSFlattenedBoneTree {
public:
  static bool RemoveAVObjectFromScenegraph(NiNode *, NiAVObject *);
};
extern int FUN_141da0c40(NiAVObject *, FindCharacterWorldObjFunctor &);
extern BSFixedString DAT_14609a098;
class bhkCharacterController {
public:
  static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
};
// src: PC_PDB_2019 0x141d9b8d0
void bhkCharacterController::RemoveCharConWorldObjFrom3D(NiAVObject &ar3d) {
  FindCharacterWorldObjFunctor functor;
  FUN_141da0c40(&ar3d, functor);
  const unsigned count = functor.worldObjects.size;
  BSScrapArray<NiPointer<NiAVObject>> controllerAvObjA(count + 1);
  if (functor.character)
    controllerAvObjA.append(functor.character->m_pkSceneObject);
  for (unsigned i = 0; i < functor.worldObjects.size; ++i)
    if (functor.worldObjects[i])
      controllerAvObjA.append(functor.worldObjects[i]->m_pkSceneObject);

  NiNode *root = ar3d.IsNode();
  BSBoneMap *boneMap =
      static_cast<BSBoneMap *>(ar3d.GetExtraData(DAT_14609a098));
  for (unsigned i = 0; i < controllerAvObjA.size; ++i) {
    unsigned index = i;
    if (controllerAvObjA[index]->m_pkParent) {
      if (boneMap)
        boneMap->RemoveBone(controllerAvObjA[index]->m_kName);
      BSFlattenedBoneTree::RemoveAVObjectFromScenegraph(
          root, controllerAvObjA[index]);
      controllerAvObjA[index]->DetachFromScenegraph();
    } else {
      controllerAvObjA[index]->m_spCollisionObject->SetSceneGraphObject(0);
      NiAVObject *object = controllerAvObjA[index];
      object->m_spCollisionObject.reset();
      if (object->m_spCollisionObject &&
          object->m_spCollisionObject->m_pkSceneObject != object)
        object->m_spCollisionObject->SetSceneGraphObject(object);
    }
  }
  if (root) {
    NiTArray<NiPointer<NiAVObject>> &children = root->m_kChildren;
    children.Compact();
    while (children.m_usSize > 0) {
      if (children.m_pBase[children.m_usSize - 1] != NiPointer<NiAVObject>(0))
        break;
      --children.m_usSize;
    }
  }
}
}   // namespace f4m_141d9b8d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
