// src/f4staging/f4blk_140ec0000_4_f4_mbstarray-bsuntypedpointerhandle-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140ec4430
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ec4430 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class NiAlphaProperty;
class NiNode;
class NiAVObject;
class TESEffectShader;
class ShaderReferenceEffect : public NiRefObject {};
class BSShaderProperty : public NiRefObject {};
class BSLightingShaderProperty : public BSShaderProperty {};

// Only the primary virtual slots used by this scene are known.
struct ReferenceMethods {
    void* formMethods[80];
    void (*UpdateTransform)(TESObjectREFR*, bool);
    void* referenceMethods[59];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
struct SceneMethods {
    void* objectMethods[4];
    NiNode* (*AsNode)(NiAVObject*);
    void* netMethods[37];
    void (*AttachProperty)(NiAVObject*, NiAlphaProperty*);
    void* propertyMethods[2];
    void (*SetAppCulled)(NiAVObject*, bool);
    void* updateMethods[12];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
    void* childMethods[2];
    void (*DetachChild)(NiNode*, NiAVObject*);
};
struct EffectMethods {
    void* referenceEffectMethods[61];
    void (*Refresh)(ShaderReferenceEffect*);
};
template <class Methods, class Object>
static inline const Methods& MethodsOf(Object* object) {
    return **reinterpret_cast<const Methods* const*>(object);
}

class NiObjectNET : public NiRefObject {
public:
    char objectData[0x20];
};
class NiAVObject : public NiObjectNET {
public:
    static void *operator new(size_t);
    NiNode* AsNode() { return MethodsOf<SceneMethods>(this).AsNode(this); }
    void SetAppCulled(bool hidden) { MethodsOf<SceneMethods>(this).SetAppCulled(this, hidden); }
    void AttachProperty(NiAlphaProperty* property) { MethodsOf<SceneMethods>(this).AttachProperty(this, property); }
    NiTransform local;
    char sceneData[0xb0];
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned);
    void AttachChild(NiAVObject* child, bool first) { MethodsOf<SceneMethods>(this).AttachChild(this, child, first); }
    void DetachChild(NiAVObject* child) { MethodsOf<SceneMethods>(this).DetachChild(this, child); }
    struct ChildArray {
        void *vtable;
        NiPointer<NiAVObject>* data;
        unsigned short capacity, size, used, growBy;
    } m_kChildren;
    unsigned DirtyState;
    float fMeshLODFadeAmount;
    bool GetChild(unsigned index, NiAVObject*& child) const {
        if (index >= m_kChildren.size)
            return false;
        child = m_kChildren.data[index];
        return true;
    }
};
static inline NiAVObject* Get3D(TESObjectREFR* ref) {
    return MethodsOf<ReferenceMethods>(ref).Get3D(ref);
}

const float initialTime = 0.0f;
class NiUpdateData {
public:
    float fTime;
    class NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData(float delta = initialTime) : fTime(delta), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSTextureSet;

template <class T> class CurveArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    ~CurveArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSBezierCurve {
public:
    BSBezierCurve();
    struct Sample {
        NiPoint3 Position;
        float fApproximateDistance;
    };
    CurveArray<NiPoint3> PointsA;
    CurveArray<Sample> SamplesA;
};

void *AllocateDefaultAlignedBytes(size_t);
class NiAlphaProperty : public NiRefObject {
public:
    NiAlphaProperty();
    static void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    char propertyData[0x18];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

extern float DAT_145c08da8, DAT_145c08da4, DAT_145c08da0;
extern float DAT_142c5b73c, DAT_142c4b1f0, DAT_142c52e94, DAT_142c48d60;
class NiColor {
public:
    float r, g, b;
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
namespace BSProceduralGeometry { namespace BendableSpline {
struct GenerationParams {
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult, fSlack, fFlexibility, fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
    GenerationParams()
        : StartPos(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8),
          EndPos(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8),
          fThickness(DAT_142c52e94), fSegmentLength(0.0f),
          fSegmentLengthMult(1.0f), fSlack(0.0f), fFlexibility(0.0f), fWindSensibility(0.0f),
          bEndDetached(false), fNumTiles(DAT_142c48d60), Color(0.1f, 0.1f, 0.1f), usNumSlices(4),
          ucBendAxis(255), bScaleTextureCoords(true) {}
};

} }
using BSProceduralGeometry::BendableSpline::GenerationParams;

extern void FUN_14040c060(TESObjectREFR*, const NiPoint3&);
extern void FUN_140408700(TESObjectREFR*, const NiMatrix3&);
extern void FUN_141b97810(NiObjectNET *, BSFixedString &&);
extern void FUN_141cd94a0(NiNode *, const GenerationParams &, const BSBezierCurve &, BSTextureSet *, bool, bool);
extern BSLightingShaderProperty *FUN_1427cd220(NiNode *);
extern void FUN_1427bc3e0(BSShaderProperty *, unsigned, bool);
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool, bool);
extern ShaderReferenceEffect *FUN_140422180(TESObjectREFR *, TESEffectShader *, float, TESObjectREFR *, bool, bool, NiAVObject *, bool);
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern RefHandle DAT_145ac7c1c;
extern BSFixedString DAT_145ac7c50;
extern NiPointer<ShaderReferenceEffect> DAT_145ac7c40;
extern TESEffectShader *DAT_145a015a0;
extern unsigned short DAT_1437291f8;
extern unsigned DAT_1437291e0;
extern float DAT_143729240, DAT_143729210, DAT_143729228;

namespace PerkUtilities {
bool CanShowTrajectory();
bool CalculateGrenadeTrajectory(NiPoint3 &, NiPoint3 &, NiMatrix3 &, BSBezierCurve &);

// src: PC_PDB_2019 0x140ec4430
void UpdateGrenadeTrajectory() {
    NiPointer<TESObjectREFR> spgrenadeTrajectory;
    FUN_14000ab60(DAT_145ac7c1c, spgrenadeTrajectory);
    if (!spgrenadeTrajectory)
        return;
    if (Get3D(spgrenadeTrajectory)) {
        NiPoint3A trajectoryStartLocation, trajectoryEndLocation;
        NiMatrix3 trajectoryOrientation;
        BSBezierCurve trajectory;
        if (CanShowTrajectory() &&
            CalculateGrenadeTrajectory(trajectoryStartLocation, trajectoryEndLocation,
                                       trajectoryOrientation, trajectory)) {
            FUN_14040c060(spgrenadeTrajectory, trajectoryStartLocation);
            FUN_140408700(spgrenadeTrajectory, trajectoryOrientation);
            MethodsOf<ReferenceMethods>(&*spgrenadeTrajectory).UpdateTransform(spgrenadeTrajectory, true);
            NiPointer<NiNode> node = new NiNode(0);
            FUN_141b97810(node, (BSFixedString &&)DAT_145ac7c50);
            GenerationParams params;
            const BSBezierCurve::Sample* samples = static_cast<const BSBezierCurve::Sample*>(trajectory.SamplesA.data);
            params.StartPos = samples[0].Position;
            params.EndPos = samples[trajectory.SamplesA.size - 1].Position;
            params.fThickness = DAT_143729240;
            params.fSegmentLength = DAT_143729210;
            params.fSegmentLengthMult = DAT_143729228;
            params.usNumSlices = DAT_1437291f8;
            params.ucBendAxis = 1;
            params.bScaleTextureCoords = false;
            params.fWindSensibility = 0.0f;
            params.Color.r = (DAT_1437291e0 & 0xffu) * DAT_142c5b73c;
            params.Color.g = ((DAT_1437291e0 >> 8) & 0xff) * DAT_142c5b73c;
            params.Color.b = (static_cast<unsigned short>(DAT_1437291e0 >> 16) & 0xff) * DAT_142c5b73c;
            FUN_141cd94a0(node, params, trajectory, 0, true, false);
            NiAlphaProperty *alpha = new NiAlphaProperty;
            alpha->m_uFlags |= 0x200;
            (&alpha->m_ucAlphaTestRef)[0] = 0xff;
            node->AttachProperty(alpha);
            BSLightingShaderProperty *lighting = FUN_1427cd220(node);
            if (lighting)
                FUN_1427bc3e0(lighting, 9, false);
            NiPointer<NiNode> parent = Get3D(spgrenadeTrajectory)->AsNode();
            parent->SetAppCulled(false);
            NiAVObject *named = FUN_141c93980(parent, DAT_145ac7c50, true, true);
            parent->DetachChild(named);
            NiAVObject *child;
            for (unsigned i = 0; parent->GetChild(i, child); ++i) {
                if (child) {
                    child->local.m_Translate = params.EndPos;
                }
            }
            parent->AttachChild(node, true);
            if (!DAT_145ac7c40) {
                if (DAT_145a015a0)
                    DAT_145ac7c40 = FUN_140422180(spgrenadeTrajectory, DAT_145a015a0, DAT_142c4b1f0, 0, false, false, 0, false);
            } else {
                MethodsOf<EffectMethods>(&*DAT_145ac7c40).Refresh(DAT_145ac7c40);
            }
            NiUpdateData updateData;
            FUN_141ba3be0(parent, updateData);
        } else {
            Get3D(spgrenadeTrajectory)->SetAppCulled(true);
        }
    }
}
}
}   // namespace f4m_140ec4430
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
