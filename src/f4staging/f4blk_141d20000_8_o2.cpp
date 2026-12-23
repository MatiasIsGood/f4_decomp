// src/f4staging/f4blk_141d20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141d28110
namespace f4m_141d28110 {
// A 16-byte record of four 32-bit values.
struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// FUN_141d28110: copies the four fields of src into dst.
void FUN_141d28110(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141d28110

// @f4 0x141d28130
namespace f4m_141d28130 {
struct Value
{
    uint32_t elements[3];
};

void FUN_141d28130(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_141d28130

// @f4 0x141d28150
namespace f4m_141d28150 {
template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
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
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiExtraData;
class NiCollisionObject : public NiObject {
public:
  NiAVObject *m_pkSceneObject;
  virtual void SetSceneGraphObject(NiAVObject *);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  void *m_spControllers, *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
  bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[16];
  NiTransform m_kPreviousWorld;
  NiPointer<NiCollisionObject> m_spCollisionObject;
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned m_lodAndType;
  void CopyTransforms(const NiAVObject *);
};
class NiExtraData : public NiObject {
  BSFixedString m_kName;
};
class NiBinaryExtraData : public NiExtraData {
public:
  char *m_pcBinaryData;
  unsigned m_uiSize;
};
class BSShaderProperty : public NiObjectNET {
public:
  float fAlpha;
  int iLastRenderPassState;
  unsigned __int64 ulFlags;
  unsigned __int64 GetFlag(unsigned n) const { return (ulFlags & (1ull << n)); }
  virtual int Type() const;
  virtual void Update(NiUpdateData &);
  virtual bool SetupGeometry(BSGeometry *);
};
class NiDefaultAVObjectPalette : public NiObject {
public:
  virtual NiAVObject *GetAVObject(const BSFixedString &);
  virtual void SetAVObject(const BSFixedString &, NiAVObject *);
};
class BSGeometrySegmentData;
namespace BSSkin {
class Instance;
}
namespace BSGraphics {
typedef unsigned __int64 VertexDesc;
class TriShape {
public:
  VertexDesc uiVertexDesc;
};
class DynamicTriShape;
class Renderer {
public:
  DynamicTriShape *ConvertTriShapeToDynamicTriShape(TriShape *, unsigned);
};
} // namespace BSGraphics
class BSGeometry : public NiAVObject {
public:
  char kModelBound[16];
  NiAlphaProperty *spAlphaProperty;
  NiPointer<BSShaderProperty> spShaderProperty;
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  BSGraphics::VertexDesc uiVertexDesc;
  unsigned char ucType;
  char registration[7];
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
  virtual void SetSegmentData(BSGeometrySegmentData *);
  BSGraphics::VertexDesc GetVertexDesc() const;
  void SetSkinInstance(BSSkin::Instance *);
  __forceinline void SetShaderProperty(BSShaderProperty *property) {
    if (property)
      property->SetupGeometry(this);
    spShaderProperty = property;
  }
  __forceinline void SetCollisionObject(NiCollisionObject *object) {
    m_spCollisionObject = object;
    if (m_spCollisionObject.m_pObject &&
        m_spCollisionObject.m_pObject->m_pkSceneObject != this)
      m_spCollisionObject.m_pObject->SetSceneGraphObject(this);
  }
};
class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
  unsigned GetVertexCount() const { return VertexCount; }
  unsigned GetTriangleCount() const { return TriangleCount; }
};
class BSDynamicTriShape : public BSTriShape {
public:
  char dynamicGeometry[64];
  BSDynamicTriShape(BSGraphics::VertexDesc, unsigned, unsigned, unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, true);
  }
  void UnlockDynamicData();
};
extern BSGraphics::Renderer DAT_1461e0900;
extern const BSFixedString DAT_145c0a390;
// The returned vertex buffer is the destination of the checked copy.
extern void *FUN_141bc3430(BSDynamicTriShape *);
// The second argument is the renderer's new shape. The callee also copies its
// descriptor.
extern void FUN_141bb15e0(BSGeometry *, BSGraphics::DynamicTriShape *);
extern void FUN_141b97810(NiObjectNET *, BSFixedString &&);
struct CopyExtraData {
  BSDynamicTriShape *&geometry;
};
extern int FUN_141d2eae0(const NiObjectNET *, const CopyExtraData &);

namespace BSGraphics {
namespace Utility {
__forceinline VertexDesc MakeDynamicVertexDesc(VertexDesc desc,
                                               bool preserveAttribute8) {
  desc &= ~(1ull << 44);
  desc |= 1ull << 54;
  if (!preserveAttribute8)
    desc |= 1ull << 62;
  unsigned stride = unsigned(desc << 2) & 60;
  desc = (desc & ~15ull) | (VertexDesc(stride - 8) >> 2);
  desc = (desc & ~0xf0ull) | (12ull << 2);
  for (unsigned attribute = 1; attribute < 10; ++attribute) {
    unsigned shift = attribute * 4 + 2;
    unsigned offset = unsigned(desc >> shift) & 60;
    if (offset >= 8)
      desc = (desc & ~(60ull << shift)) | (VertexDesc(offset - 8) << shift);
  }
  if (!preserveAttribute8)
    desc = (desc & ~(15ull << 36)) | (2ull << 36);
  return desc;
}
// src: PC_PDB_2019 0x141d28150
BSDynamicTriShape *
ConvertBSTriShapeToBSDynamicTriShape(BSTriShape *apTriShape,
                                     NiDefaultAVObjectPalette *apObjectPal) {
  BSDynamicTriShape *pgeom = 0;
  if (apTriShape->spShaderProperty.m_pObject) {
    NiBinaryExtraData *vertices = static_cast<NiBinaryExtraData *>(
        apTriShape->GetExtraData(DAT_145c0a390));
    if (vertices) {
      BSShaderProperty *shader = apTriShape->spShaderProperty.m_pObject;
      bool preserveAttribute8 = shader && shader->GetFlag(17) > 0;
      unsigned size = apTriShape->GetVertexCount() * 12;
      pgeom = new BSDynamicTriShape(apTriShape->GetVertexDesc(),
                                    apTriShape->GetVertexCount(),
                                    apTriShape->GetTriangleCount(), size);
      void *data = FUN_141bc3430(pgeom);
      memcpy_s(data, size, vertices->m_pcBinaryData, size);
      apTriShape->RemoveExtraData(DAT_145c0a390);
      pgeom->UnlockDynamicData();
      TriShape *renderer = apTriShape->pRendererData;
      VertexDesc vertexDesc = renderer->uiVertexDesc;
      if (!((static_cast<unsigned char>(vertexDesc >> 2)) & 60))
        renderer->uiVertexDesc =
            MakeDynamicVertexDesc(vertexDesc, preserveAttribute8);
      FUN_141bb15e0(pgeom, DAT_1461e0900.ConvertTriShapeToDynamicTriShape(
                               renderer, apTriShape->GetVertexCount()));
      pgeom->AttachProperty(apTriShape->spAlphaProperty);
      pgeom->SetShaderProperty(apTriShape->spShaderProperty.m_pObject);
      pgeom->SetSegmentData(apTriShape->GetSegmentData());
      pgeom->CopyTransforms(apTriShape);
      FUN_141b97810(pgeom, static_cast<BSFixedString &&>(apTriShape->m_kName));
      pgeom->SetCollisionObject(apTriShape->m_spCollisionObject.m_pObject);
      pgeom->m_uFlags = apTriShape->m_uFlags;
      pgeom->SetSkinInstance(apTriShape->spSkinInstance);
      CopyExtraData copy = {pgeom};
      FUN_141d2eae0(apTriShape, copy);
    }
  }
  if (apObjectPal) {
    apObjectPal->GetAVObject(apTriShape->m_kName);
    apObjectPal->SetAVObject(apTriShape->m_kName, pgeom);
  }
  return pgeom;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace f4m_141d28150

// @f4 0x141d28660
namespace f4m_141d28660 {
class NiNode;
struct NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSMeshLODTriShape;
class BSSubIndexTriShape;
class NiStream;
class NiCloningProcess;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiExtraData;
class NiCullingProcess;
class NiUpdateData;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsGeometryVariant();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiExtraData : public NiObject {};
struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void UpdateLocalBound();
    virtual void UpdateWorldTransform();
    virtual void OnVisible(NiCullingProcess& culling);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);
    virtual void DetachChildAt(unsigned int index);
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detachedChild);
    virtual void SetAt(unsigned int index, NiAVObject* child);
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& replacedChild);

    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
class BSDynamicTriShape : public BSTriShape {};
extern const BSFixedString DAT_146733138;

namespace BSGraphics {
namespace Utility {
BSTriShape* ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape* shape);

// src: PC_PDB_2019 0x141d28660
void ConvertBSDynamicTriShapeToBSTriShape(NiNode* node)
{
    for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
        NiAVObject* child = node->GetAt(index);
        NiNode* childNode = child->AsNode();
        BSDynamicTriShape* dynamicShape = child->AsDynamicTriShape();
        if (childNode) {
            ConvertBSDynamicTriShapeToBSTriShape(childNode);
        } else if (dynamicShape) {
            NiPointer<NiExtraData> extraData = dynamicShape->GetExtraData(DAT_146733138);
            BSTriShape* shape = ConvertBSDynamicTriShapeToBSTriShape(dynamicShape);
            if (extraData)
                shape->AddExtraData(extraData);
            node->SetAt(index, shape);
        }
    }
}
}
}
}   // namespace f4m_141d28660

// @f4 0x141d28760
namespace f4m_141d28760 {
uint32_t FUN_141d28760(uint32_t count, const uint8_t* flags, uint16_t* out)
{
    uint32_t outIndex = 0;
    uint32_t i = 0;

    if (count != 0)
    {
        do
        {
            if (*flags != 0)
            {
                out[outIndex] = (uint16_t)i;
                out[outIndex + 1] = (uint16_t)(i + 1);
                outIndex += 2;
            }
            ++i;
            ++flags;
        } while (i < count);
    }

    return outIndex;
}
}   // namespace f4m_141d28760
