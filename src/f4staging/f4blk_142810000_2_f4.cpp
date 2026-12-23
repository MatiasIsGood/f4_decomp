// src/f4staging/f4blk_142810000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x1428128e0
namespace f4m_1428128e0 {
// src: PC_PDB_2019 0x1428128e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, slots, layouts)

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
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (virtual slots 0 to 39, the reference count)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39

protected:
    unsigned int m_uiRefCount;
};

class NiTransform
{
public:
    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiFrustum
{
public:
    uint8_t unknown000[0x1C];
};

// src: PDB 1.10.155 (members, the default constructor, out of line in the game)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, the default constructor); the constructor marks all six planes active and all six base
// plane states set (0x3F), as the game's own copy of it (0x1401d11f0) stores them
class NiFrustumPlanes
{
public:
    NiFrustumPlanes()
    {
        m_uiActivePlanes = 0x3F;
        m_uiBasePlaneStates = 0x3F;
    }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (members, GetWorldTranslate)
class NiAVObject : public NiObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

private:
    uint8_t unknown010[0x60];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (base, member, GetViewFrustum)
class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

private:
    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (members, constructor, virtual destructor, SetCamera and its parameter, GetCamera, SetFrustum)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();

    const NiCamera* GetCamera() const { return m_pkCamera; }
    void SetCamera(const NiCamera* apCamera) { m_pkCamera = apCamera; }
    void SetFrustum(const NiFrustum&);

private:
    uint8_t unknown008[0x10];
    const NiCamera* m_pkCamera;
    uint8_t unknown020[0x100];
};

// src: PDB 1.10.155 (list item members; the list base's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (slot 40 GetIsPlane, member, SetCullResult and its parameter)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40

    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }

private:
    uint8_t unknown010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;
};

// src: PDB 1.10.155 (WithinAdjustedFrustum, ViewerOnCorrectSide)
class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3&);
    bool ViewerOnCorrectSide(const NiPoint3&);
};

// src: PDB 1.10.155 (member)
class BSPortalGraph
{
public:
    uint8_t unknown000[0x10];
    NiTPointerList<BSOcclusionShape*> lOccluderList;
};

// src: PDB 1.10.155 (member, UpdateOcclusionPlaneVisibility)
class ShadowSceneNode
{
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);

private:
    uint8_t unknown000[0x238];
    BSPortalGraph* pBSPortalGraph;
};

// Marks each occlusion plane of the portal graph visible when the culling camera is within its adjusted frustum and
// the viewer is on its correct side, otherwise culled.
void ShadowSceneNode::UpdateOcclusionPlaneVisibility(NiCamera* apCamera)
{
    if (!pBSPortalGraph)
        return;

    NiCullingProcess kcullproc(0);
    kcullproc.SetCamera(apCamera);
    kcullproc.SetFrustum(apCamera->GetViewFrustum());

    NiTPointerList<BSOcclusionShape*>& occluders = pBSPortalGraph->lOccluderList;
    void* position = occluders.GetHeadPos();
    NiFrustumPlanes kPlanes;  // declared but never used, as the PDB and the game's code show
    while (position)
    {
        BSOcclusionShape* shape = occluders.GetNext(position);
        if (shape && shape->GetIsPlane())
        {
            BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
            bool within = plane->WithinAdjustedFrustum(kcullproc.GetCamera()->GetWorldTranslate());
            bool correctSide = plane->ViewerOnCorrectSide(apCamera->GetWorldTranslate());
            plane->SetCullResult((within & correctSide) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                        : BSMultiBoundShape::BS_CULL_CULLED);
        }
    }
}
}   // namespace f4m_1428128e0

// @f4 0x142812b50
namespace f4m_142812b50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

  uint32_t saved;
};

extern const float DAT_142c4b1a0;

template <class T>
class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }

  T *m_pObject;
};

struct FogColor {
  float r, g, b;
};

class BSFogProperty : public NiRefObject {
public:
  BSFogProperty() throw();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }

  unsigned char pad10[0x20];
  FogColor kNearColor;     // 0x30
  FogColor kFarColor;      // 0x3c
  float fNearDistance;     // 0x48
  float fNearFarDistance;  // 0x4c
  float fFarNearDistance;  // 0x50
  float fFarDistance;      // 0x54
  unsigned char pad58[0x18];
  FogColor kAmbient;       // 0x70
  float fNearScale;        // 0x7c
  float fFarScale;         // 0x80
  unsigned char pad84[4];

  void SetDistances(float afNear, float afNearFar, float afNearScale, float afFarScale, float afFarNear,
                    float afFar) throw() {
    fNearDistance = afNear;
    fNearFarDistance = afNearFar;
    fNearScale = afNearScale;
    fFarScale = afFarScale;
    fFarNearDistance = afFarNear;
    fFarDistance = afFar;
  }
};

class ShadowSceneNode {
public:
  void SetFogProperty(BSFogProperty *apFog);

  unsigned char pad00[0x230];
  NiPointer<BSFogProperty> spFog;   // 0x230
};

// src: PC_PDB_2019 0x142812b50
void ShadowSceneNode::SetFogProperty(BSFogProperty *apFog) {
  ScopedMemoryContext scope(0x18);
  if (!apFog) {
    spFog = new BSFogProperty;
    float fColor = DAT_142c4b1a0;
    FogColor kColor = { fColor, fColor, fColor };
    spFog->SetDistances(500000.0f, 500000.0f, 1.0f, 1.0f, 500000.0f, 500000.0f);
    spFog->kNearColor = kColor;
    spFog->kFarColor = kColor;
    spFog->kAmbient = kColor;
  } else {
    spFog = apFog;
  }
}
}   // namespace f4m_142812b50
