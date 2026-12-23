// src/f4staging/f4blk_141280000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x14128d6b0
namespace f4m_14128d6b0 {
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

class NiObject : public NiRefObject
{
public:
    NiObject *Clone();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiUpdateData; class PerformOpFunc; class NiAlphaProperty;
class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) {
        T* value = other.m_pObject;
        if (value) value->IncRefCount();
        m_pObject = value;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* value) {
        T* old = m_pObject;
        if (old != value) {
            if (value) value->IncRefCount();
            m_pObject = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class TESBoundObject {
public:
    struct Methods { void *objectMethods[94]; void (*Clone3D)(TESBoundObject*, TESObjectREFR*, NiPointer<NiAVObject>&); } *methods;
};
class TESObjectLIGH : public TESBoundObject {
public:
    char formComponents[0x140];
    struct { int time; unsigned radius, color, flags; } data;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap {
public:
    char modelData[0x30];
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
};
class TESModel {
public:
    struct Methods { void *modelMethods[9]; BGSModelMaterialSwap *(*GetAsModelMaterialSwap)(TESModel*); } *methods;
};
class TESObjectREFR {
public:
    struct Methods {
        void *referenceMethods[134];
        NiAVObject *(*Load3D)(TESObjectREFR*, bool);
        void *modelQueries[9];
        TESModel *(*GetTESModel)(TESObjectREFR*);
    } *methods;
};
class TaskQueueInterface {
public:
    void QueueApplyMaterialSwap(NiAVObject*, BGSMaterialSwap*, float, bool, bool);
};
extern TaskQueueInterface *DAT_145ac64f0;
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();
    char taskState[0x28]; long refCount;
    char queueState[0x54];
    struct ModelEntry { char resourceData[0x20]; NiPointer<NiAVObject> model; };
    struct HandleEntry { ModelEntry *handle; char requestData[16]; };
    struct {
        unsigned capacity;
        union { HandleEntry local[1]; HandleEntry* heap; };
        unsigned size;
        HandleEntry *buffer() { return capacity & 0x80000000 ? local : heap; }
    } HandlesA;
    unsigned BusyList;
    unsigned __int64 ItemHash;
    void *spMaterialSwapMaterialTask, *spMaterialSwapTextureTask;
    TESForm *pFormToLoad;
    TESBoundObject *pBound;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&refCount)) delete this; }
};
}
class Inventory3DManager {
    char modelDisplayState[0xa8];
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR* pTempRef;
protected:
    void FinishItemLoadTask();
    void AddLoadedModel(TESForm*, TESBoundObject*, NiPointer<NiAVObject>, unsigned __int64);
    void SetupItemForDisplay(TESForm*);
};
enum { MagicEffect = 0x15, Spell = 0x19, Book = 0x1e, Light = 0x22, Shout = 0x7b };
// src: PC_PDB_2019 0x14128d6b0
void Inventory3DManager::FinishItemLoadTask() {
    NiPointer<NiAVObject> spnewModel;
    TESForm* form = spLoadTask->pFormToLoad;
    TESBoundObject* bound = spLoadTask->pBound;
    if (bound) {
        unsigned type = form->cFormType;
        if (type == Spell || type == Shout || type == MagicEffect) {
            bound->methods->Clone3D(bound, 0, spnewModel);
        } else if (type == Book) {
            if (spLoadTask->HandlesA.size)
                spnewModel = static_cast<NiAVObject*>(spLoadTask->HandlesA.buffer()->handle->model->Clone());
        } else if (pTempRef) {
            bool wasSet = false;
            TESObjectLIGH *light = static_cast<TESObjectLIGH*>(bound);
            if (type == Light) {
                wasSet = ((light->data.flags >> 5) & 1) != 0;
                light->data.flags |= 0x20;
            }
            spnewModel = pTempRef->methods->Load3D(pTempRef, false);
            if (type == Light) {
                if (wasSet) light->data.flags |= 0x20;
                else light->data.flags &= ~0x20u;
            }
        }
        TESModel *model = pTempRef ? pTempRef->methods->GetTESModel(pTempRef) : 0;
        if (spnewModel) {
            if (model) {
                BGSModelMaterialSwap *swap = model->methods->GetAsModelMaterialSwap(model);
                if (swap && (swap->pSwapForm || swap->fColorRemappingIndex != FLT_MAX)) {
                    spnewModel->SetAppCulled(true);
                    DAT_145ac64f0->QueueApplyMaterialSwap(spnewModel, swap->pSwapForm, swap->fColorRemappingIndex, true, true);
                }
            }
            const unsigned __int64& itemHash = spLoadTask->ItemHash;
            AddLoadedModel(form, bound, spnewModel, itemHash);
            SetupItemForDisplay(form);
        }
    }
    spLoadTask = 0;
}
}   // namespace f4m_14128d6b0
