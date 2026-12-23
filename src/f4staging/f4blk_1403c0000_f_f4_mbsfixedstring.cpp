// src/f4staging/f4blk_1403c0000_f_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <new>

// @f4 0x1403cf160
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1403cf160 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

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
class NiAlphaProperty;
class NiCollisionObject;
class NiCullingProcess;
class NiObject;
class NiTimeController;
class NiExtraDataContainer;
class NiUpdateData;
class PerformOpFunc;
class NiAVObject;
class NiCamera;
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class BSShaderProperty {
  public:
    char propertyData[0x30];
    uint64_t ulFlags;
};
class NiObject : public NiRefObject {
  public:
    virtual NiRTTI const *GetRTTI() const;
    virtual NiNode const *IsNode() const;
    virtual NiNode *IsNode();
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
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream &);
    virtual NiRTTI const *GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiObjectGroup *GetGroup() const;
    virtual NiControllerManager *IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
  public:
    BSFixedString m_kName;
    NiTimeController *m_spControllers;
    NiExtraDataContainer *pExtra;
};
class NiAVObject : public NiObjectNET {
  public:
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void PerformOp(PerformOpFunc &arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode *m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject *m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {
  public:
    NiBound kModelBound;
    BSShaderProperty *spProperties[2];
};
struct ChildArray {
    virtual ~ChildArray();
    NiAVObject **m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
  public:
    virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
    ChildArray m_kChildren;
    unsigned DirtyState;
    float fMeshLODFadeAmount;
};
class BSFadeNode : public NiNode {
  public:
    char fadeData[0x80];
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    static void operator delete(void *memory, size_t) { MemoryManager::Instance().Deallocate(memory, true); }
    BSFadeNode();
};
class BSLeafAnimNode : public BSFadeNode {
  public:
    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime, fPreviousTimer;
    char tail[12];
    BSLeafAnimNode();
};
class NiExtraData : public NiRefObject {};
class LeafAnimationData : public NiExtraData {
  public:
    char animationData[0x90];
    float amplitude;
    float frequency;
};
class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSPortalGraph;
class TESWorldSpace;
struct LOADED_CELL_DATA {
    char pad[0xc0];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;
    char pad2[0x1b8 - 0xc0 - 0x18];
    BSPortalGraph *spPortalGraph;
};
struct TESObjectCELL {
    char pad[0x14];
    unsigned iFormID;
    char pad18[0x28];
    unsigned short sCellFlags;
    char pad42[0x86];
    TESWorldSpace *pWorldSpace;
    LOADED_CELL_DATA *pLoadedData;
};

extern NiExtraData *FUN_141b97a10(const NiObjectNET *self, const BSFixedString &key);
extern int FUN_1400431d0(char *dest, unsigned long long size, const char *format, ...);
extern void FUN_141b97820(NiObjectNET *self, BSFixedString &&name);
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &data);
// The LOD multiplier is passed as a 32-bit enum with value 6.
extern void FUN_1427d1d40(BSFadeNode *self, int multType);
extern void FUN_1401cfac0(BSFadeNode &node, float width, bool maxRange);
extern BSPortalGraph *FUN_1404949c0(TESWorldSpace *self);
extern void FUN_141cbca40(BSPortalGraph *self, NiAVObject *child);
// Add receives the address of a one-pointer argument and releases it on return.
// Expose the pointer by reference because the caller takes the reference before storing the copy.
extern unsigned FUN_1403cd3c0(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> *self,
                              BSFadeNode *const &value);

extern BSFixedString DAT_146723180;
extern const float DAT_142c4cfe8;
extern unsigned DAT_1436d9b50;
extern const char DAT_142c87508[sizeof("%08X_%08X_OC_%u")];

namespace BSContainer {
enum ForEachResult : int { kStop, kContinue };
}
struct CreateFadeNode {
    TESObjectCELL **ppCell;
    unsigned *pUnique;
    unsigned *pCounter;
    NiAVObject **ppSource;
    NiNode **ppParent;
    BSContainer::ForEachResult operator()(NiAVObject *child) const;
};

static bool IsFlagSet(const NiAVObject *o) { return (o->m_uFlags >> 12) & 1; }

__forceinline BSContainer::ForEachResult CreateFadeNode::operator()(NiAVObject *child) const {
    BSGeometry *geometry = child->IsGeometry();
    BSShaderProperty *shader = geometry ? geometry->spProperties[1] : 0;
    NiPointer<BSFadeNode> pFade;
    if (shader && (shader->ulFlags & 0x2000000000000000ULL) > 0) {
        pFade = new BSLeafAnimNode();
        float range[2] = {0.0f, 0.0f};
        const LeafAnimationData *ed =
            static_cast<const LeafAnimationData *>(FUN_141b97a10(geometry, DAT_146723180));
        if (ed) {
            range[0] = ed->amplitude;
            range[1] = ed->frequency;
        }
        BSLeafAnimNode *leaf = static_cast<BSLeafAnimNode *>(&*pFade);
        leaf->fLeafAmplitudeRefr = range[0];
        leaf->fLeafFrequency = range[1];
    } else {
        pFade = new BSFadeNode();
    }
    char name[0x104];
    unsigned counter = (*pCounter)++;
    FUN_1400431d0(name, sizeof(name), DAT_142c87508, (*ppCell)->iFormID & 0xffffff, *pUnique, counter);
    FUN_141b97820(pFade, BSFixedString(name));
    pFade->AttachChild(child, true);
    if (IsFlagSet(*ppSource))
        pFade->m_uFlags |= 0x1000;
    else
        pFade->m_uFlags &= ~0x1000ULL;
    NiUpdateData kUpdate;
    FUN_141ba3be0(pFade, kUpdate);
    if (!(DAT_142c4cfe8 >= pFade->m_kWorldBound.m_fRadius))
        FUN_1427d1d40(pFade, 6);
    FUN_1401cfac0(*pFade, (float)DAT_1436d9b50, false);
    if (*ppParent) {
        (*ppParent)->AttachChild(pFade, true);
    } else {
        TESObjectCELL *cell = *ppCell;
        BSPortalGraph *graph;
        if (cell->pLoadedData && cell->pLoadedData->spPortalGraph)
            graph = cell->pLoadedData->spPortalGraph;
        else if (!(cell->sCellFlags & 1) && cell->pWorldSpace)
            graph = FUN_1404949c0(cell->pWorldSpace);
        else
            graph = 0;
        FUN_141cbca40(graph, pFade);
    }
    // Transfer one reference to Add. The local still owns its original reference.
    pFade->IncRefCount();
    TESObjectCELL *cell = *ppCell;
    FUN_1403cd3c0(&cell->pLoadedData->PreCombinedA, pFade);
    return BSContainer::kContinue;
}
// NiNode::ForEachChild returns the visitor result. The capture type represents the inlined child operation.
BSContainer::ForEachResult FUN_1403cf160(const NiNode *self, const CreateFadeNode &aFunctor) {
    unsigned i = 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (result && i < self->m_kChildren.m_usSize) {
        NiAVObject *child = self->m_kChildren.m_pBase[i];
        if (child) {
            result = aFunctor(child);
        }
        ++i;
    }
    return result;
}
}   // namespace f4m_1403cf160
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
