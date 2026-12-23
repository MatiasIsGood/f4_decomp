// src/f4staging/f4blk_141290000_c_f4_mbsfixedstring-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x14129ccc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129ccc0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiColor {
  public:
    float r, g, b;
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor(const NiColor &c) : r(c.r), g(c.g), b(c.b) {}
};

struct NiUpdateData {
    float fTime;
    void *pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

struct NiNode {
    struct Dispatch {
        void *inherited[58];
        void (*AttachChild)(NiNode *, NiNode *, bool);
    } *methods;
    char objectState[0x28];
    NiTransform local;
    void SetTranslate(const NiPoint3 &p) {
        local.m_Translate.x = p.x;
        local.m_Translate.y = p.y;
        local.m_Translate.z = p.z;
    }
};

struct ModelEntry {
    char entryState[0x20];
    NiNode *pRoot;
};

struct NiControllerSequence {
    struct Dispatch {
        void *inherited[40];
        void (*Deactivate)(NiControllerSequence *, float, bool);
    } *methods;
    char sequenceState[0x38];
    unsigned m_eCycleType;
};

class NiControllerManager {
  public:
    char controllerState[0x60];
    struct ActiveSequences {
        NiControllerSequence **array;
        unsigned capacity, size;
    } m_kActiveSequences;
    void DeactivateAll(float easeOutTime) {
        for (unsigned i = 0; i < m_kActiveSequences.size; ++i) {
            NiControllerSequence *seq = m_kActiveSequences.array[i];
            seq->methods->Deactivate(seq, easeOutTime, false);
        }
    }
};

// Both load settings are cleared together before the six option bits are set.
struct ModelArgs {
    int iLODFadeMult;
    struct LoadLevel {
        unsigned value;
    } loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
        createFadeNode : 1, loadTextures : 1;
    ModelArgs()
        : iLODFadeMult(0), loadLevel(), prepareAfterLoad(1), faceGenModel(0), useErrorMarker(1),
          performProcess(1), createFadeNode(1), loadTextures(1) {}
};

struct ModelHandle {
    ModelEntry *pEntry;
    NiNode *Get() const { return pEntry->pRoot; }
};

class TESBoundObject;
class TESObjectREFR;
struct BGSDefaultObjectManager {
    char precedingObjects[0x48];
    TESBoundObject *skeletonKey;
};

class GameMenuBase {
  public:
    virtual ~GameMenuBase();

  private:
    char menuState[0xe0 - 8];
};

extern float DAT_143808820, DAT_143808808, DAT_1438087d8, DAT_1438087f0, DAT_143808838, DAT_143808730,
    DAT_143808850;

class LockpickingMenu : public GameMenuBase {
    NiMatrix3 OrigPickRotate;
    NiPoint3 OrigPickTranslate;
    NiControllerManager *pLockAnimManager;
    NiControllerSequence *pLockIntroAnim;
    NiControllerSequence *pLockRotateAnim;
    NiControllerManager *pPickAnimManager;
    NiControllerSequence *pPickIntroAnim;
    NiControllerSequence *pPickBendAnim;
    NiControllerSequence *pPickBreakAnim;
    NiControllerSequence *pCurrPickAnim;
    NiControllerSequence *pCurrLockAnim;
    // Each resource handle supplies an entry pointer. The root follows its entry header.
    ModelHandle hLockModel;
    ModelHandle hPickModel;
    // Both attachments borrow the root without changing its reference count.
    NiNode *spLockRoot;
    float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle, fLockAngle;
    char lockAndPickState[0x20];
    bool bModelsInit;

  protected:
    NiPoint3 GetLockCenterOffset() {
        float radians = (DAT_1438087d8 - fLockAngle) * DAT_143808730;
        NiPoint3 direction(cosf(radians), 0.0f, sinf(radians));
        return direction * DAT_143808850;
    }

    void Init3DElements();
};
extern BGSDefaultObjectManager &FUN_14006b2a0();
extern TESObjectREFR *DAT_145aa4388;
extern unsigned FUN_1403fb480(const TESObjectREFR *, const TESBoundObject *);
// Demand takes the handle and the options by address. Its error code is unused.
extern int FUN_141c8df60(const char *, ModelHandle &, const ModelArgs &);
extern void FUN_140d0cdc0();
extern unsigned DAT_146541f68, DAT_146541f6c;
extern float DAT_1438088b0, DAT_1438088c8, DAT_1438088e0, DAT_1438088f8, DAT_143808910, DAT_143808928,
    DAT_143808940, DAT_143808958;
// Update receives the model root directly as its scene object.
extern void FUN_141ba3be0(NiNode *, NiUpdateData &);
struct NiRTTI;
extern NiRTTI DAT_145c0a7c8;
// The root supplies the object base and the type filter selects a controller manager.
extern NiControllerManager *FUN_141b97e00(const NiNode *, const NiRTTI *);
extern NiControllerSequence *FUN_14013ec10(NiControllerManager *, const BSFixedString &);
// StartAnimations receives the same root without a base adjustment.
extern void FUN_141ba6b50(NiNode *);
extern const BSFixedString &FUN_14204b850();
// Create returns the same renderer pointer passed to all four methods.
namespace Interface3D {
class Renderer;
}
extern Interface3D::Renderer *FUN_140ae59b0(const BSFixedString &, int, float, bool);
extern void FUN_140ae5bc0(Interface3D::Renderer *, bool);
extern void FUN_140ae5eb0(Interface3D::Renderer *, int);
// The attached scene object is the root used for both child calls.
extern void FUN_140ae5ec0(Interface3D::Renderer *, NiNode *);
extern void FUN_140ae5f80(Interface3D::Renderer *, NiPoint3, NiColor, float, float);

// src: PC_PDB_2019 0x14129ccc0
void LockpickingMenu::Init3DElements() {
    if (bModelsInit)
        return;
    TESBoundObject *key = FUN_14006b2a0().skeletonKey;
    ModelArgs dbArgs;
    const char *path = key && FUN_1403fb480(DAT_145aa4388, key)
                           ? "Interface/Lockpicking/LockPickSkeletonKey01.nif"
                           : "Interface/Lockpicking/LockPick01.nif";
    FUN_141c8df60(path, hPickModel, dbArgs);
    FUN_141c8df60("Interface/Lockpicking/LockPickLock01.nif", hLockModel, dbArgs);
    FUN_140d0cdc0();

    const float screenY =
        float(DAT_146541f68) / float(DAT_146541f6c) > 4.0f / 3.0f ? DAT_143808820 : DAT_143808808;
    const NiPoint3 origin(DAT_1438087f0, screenY, DAT_143808838);
    NiUpdateData UpdateData1;
    const NiPoint3 &center = GetLockCenterOffset();
    const NiPoint3 &xAdjusted = NiPoint3(origin.x - center.x, origin.y, origin.z);
    const float depth = xAdjusted.y - center.y;
    const NiPoint3 &pivot = NiPoint3(xAdjusted.x, depth, xAdjusted.z - center.z);
    OrigPickTranslate.x = pivot.x;
    OrigPickTranslate.y = pivot.y;
    OrigPickTranslate.z = pivot.z;

    const NiPoint3 delta = GetLockCenterOffset();
    NiPoint3 position;
    position.x = pivot.x + delta.x;
    position.z = pivot.z + delta.z;
    position.y = depth + delta.y;

    hPickModel.Get()->SetTranslate(position);
    FUN_141ba3be0(hPickModel.Get(), UpdateData1);
    hLockModel.Get()->SetTranslate(origin);
    NiUpdateData UpdateData2;
    FUN_141ba3be0(hLockModel.Get(), UpdateData2);

    NiControllerManager *manager = FUN_141b97e00(hLockModel.Get(), &DAT_145c0a7c8);
    if (manager) {
        pLockAnimManager = manager;
        pLockIntroAnim = FUN_14013ec10(pLockAnimManager, BSFixedString("Intro"));
        pLockRotateAnim = FUN_14013ec10(pLockAnimManager, BSFixedString("Rotate"));
        if (pLockRotateAnim)
            pLockRotateAnim->m_eCycleType = 2;
        pLockAnimManager->DeactivateAll(0.0f);
        FUN_141ba6b50(hLockModel.Get());
    }

    manager = FUN_141b97e00(hPickModel.Get(), &DAT_145c0a7c8);
    if (manager) {
        pPickAnimManager = manager;
        pPickIntroAnim = FUN_14013ec10(pPickAnimManager, BSFixedString("Intro"));
        pPickBendAnim = FUN_14013ec10(pPickAnimManager, BSFixedString("PickDamage"));
        pPickBreakAnim = FUN_14013ec10(pPickAnimManager, BSFixedString("PickBreak"));
        if (pPickBreakAnim)
            pPickBreakAnim->m_eCycleType = 2;
        pPickAnimManager->DeactivateAll(0.0f);
        FUN_141ba6b50(hPickModel.Get());
    }

    Interface3D::Renderer *renderer = FUN_140ae59b0(FUN_14204b850(), 6, 0.0f, false);
    if (renderer) {
        FUN_140ae5bc0(renderer, false);
        FUN_140ae5eb0(renderer, 1);
        spLockRoot->methods->AttachChild(spLockRoot, hPickModel.Get(), true);
        spLockRoot->methods->AttachChild(spLockRoot, hLockModel.Get(), true);
        FUN_140ae5ec0(renderer, spLockRoot);
        const NiPoint3 translation(DAT_1438088b0, DAT_1438088c8, DAT_1438088e0);
        const NiColor diffuse(DAT_1438088f8, DAT_143808910, DAT_143808928);
        FUN_140ae5f80(renderer, translation, diffuse, DAT_143808940, DAT_143808958);
    }
    bModelsInit = true;
}
}   // namespace f4m_14129ccc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
