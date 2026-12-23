// src/f4staging/f4blk_140640000_c_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x14064c710
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14064c710 {
#define BSTARRAY_SPECIAL_MEMBERS

template<class T> class NiPointer;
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
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode * IsNode();
    virtual NiNode const * IsNode() const;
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
    virtual NiObject * CreateClone(NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream &);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
    char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void PerformOp(PerformOpFunc & arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject * GetObjectByName(BSFixedString const & kName);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void PreAttachUpdate(NiNode * pEventualParent, NiUpdateData & arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode* pParent;
};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject * pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
};
class BSMultiBoundNode : public NiNode {};
class ReferenceEffect : public NiRefObject {};
class NiTexture;
template<class T> class NiPointer {
public:
    T* ptr;
    void Clear() {
        T* previous = ptr;
        if (previous) {
            ptr = 0;
            previous->DecRefCount();
        }
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};
namespace BSResource { struct EntryBase; }
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_14000e6f0(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x88700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            FUN_14000e6f0(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1458cd0a0;
bool FUN_141b6e100(BSResource::EntryBase* entry);

struct ModelHandle {
    BSResource::EntryBase* entry;
    ~ModelHandle() {
        if (entry) {
            BSResource::EntryBase* released = entry;
            ReleaseState* db = DAT_1458cd0a0;
            if (FUN_141b6e100(released))
                db->ReleaseQueueData.Push(released, 511);
        }
    }
};
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};
class __declspec(novtable) SkyEffectController : public ReferenceEffectController {};
template<class T, class A = BSTArrayHeapAllocator>
struct BSTArray : A, BSTArrayBase {
    ~BSTArray();
};

class Atmosphere { public: virtual ~Atmosphere(); };
class Stars { public: virtual ~Stars(); };
class Sun { public: virtual ~Sun(); };
class Clouds { public: virtual ~Clouds(); };
class Moon { public: virtual ~Moon(); };
class Precipitation { public: virtual ~Precipitation(); };

class Sky {
    virtual ~Sky() throw();
public:
    struct SkyStaticRefData;
private:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot, spAuroraRoot;
    ModelHandle hAurora3d;
    char weatherState[0x70 - 0x28];
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    char lightingState[0x420 - 0xa8];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect, spLastReferenceEffect;
    SkyEffectController EffectController;
    BSTArray<NiPointer<NiTexture> > StoredCloudTexturesA, StoredWorldMapCloudTexturesA;
    BSTArray<SkyStaticRefData> SkyStaticRefDataA;

public:
    void ClearReferenceEffects();
    void ClearSavedWeatherState();
    void ClearWorldMapSkyTextures();
    void ClearSounds(bool abDestruct);
};

template<>
inline BSTArray<Sky::SkyStaticRefData>::~BSTArray() {
    if (data) {
        Deallocate();
        size = 0;
    }
}

// src: PC_PDB_2019 0x14064c710
Sky::~Sky() throw() {
    delete pAtmosphere;
    delete pStars;
    delete pClouds;
    delete pSun;
    delete pMasser;
    delete pSecunda;
    delete pPrecip;
    spMoonsRoot.Clear();
    spAuroraRoot.Clear();
    if (spRoot.ptr && spRoot.ptr->pParent)
        spRoot.ptr->pParent->DetachChild(spRoot.ptr);
    spRoot.Clear();
    ClearReferenceEffects();
    ClearSavedWeatherState();
    ClearWorldMapSkyTextures();
    ClearSounds(true);
}
}   // namespace f4m_14064c710
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
