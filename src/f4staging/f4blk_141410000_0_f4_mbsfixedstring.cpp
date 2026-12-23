// src/f4staging/f4blk_141410000_0_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include "NiTransform.h"
#include "NiPointer.h"

// @f4 0x1414101d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1414101d0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const char DAT_142da96e0[];
extern const char DAT_142da9728[33];
// PostErrorToLogger receives the message by array reference and the VM in the first argument.
extern void FUN_141394440(const BSScript::IVirtualMachine *self, const char (&aMessage)[33],
                          unsigned aStackID, BSScript::ErrorLogger::Severity aSeverity);

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The rotation and translation come from the same world transform.
class NiAVObject : public NiRefObject {
public:
  char sceneState[0x60];
  NiTransform m_world;
};

// Get3D occupies slot 140 in the reference's primary table.
struct RefMethods {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};

static inline NiAVObject *Get3D(TESObjectREFR *ref) {
  return (*reinterpret_cast<const RefMethods *const *>(ref))->Get3D(ref);
}

extern void *FUN_1400030d0(unsigned __int64 aSize);  // operator new
class ExtraRefrPath : public BSExtraData {
public:
  ExtraRefrPath();
  void SetupSpline(const NiPoint3 &arStartPos, const NiPoint3 &arStartEuler, const NiPoint3 &arGoalPos,
                   const NiPoint3 &arGoalEuler, float afTangentMagnitude, float afSpeed, float afMaxRotSpeed);
  static void *operator new(size_t size) { return FUN_1400030d0(size); }
  char pathState[0x58];
};

// GetHandle returns a handle by value. Its hidden result pointer follows the receiver in RDX.
extern void FUN_140411410(TESObjectREFR *self, ObjectRefHandle *out);
extern bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
// These member calls pass the receiver first. The shared layouts omit their declarations.
extern BSExtraData *FUN_140045ee0(const TESObjectREFR *self, unsigned char aType);  // TESObjectREFR::GetExtraData
extern BSExtraData *FUN_140042fa0(ExtraDataList *self, BSExtraData *apExtra);       // ExtraDataList::AddExtra
extern bool FUN_140043ea0(ExtraDataList *self, unsigned char acType);               // ExtraDataList::RemoveExtra
extern NiAVObject *FUN_141c93980(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer);
extern void FUN_1403e14d0(TESObjectREFR *apRef, bool abAdd);  // TESObjectCELL::QueueMovingRefOperation
// SendTranslationEvent takes the translation event enum as a 32-bit second argument.
extern void FUN_140437a20(const NiPointer<TESObjectREFR> &aspRef, int aeType);  // SendTranslationEvent
// The angular speed conversion reads the global radians per degree.
extern float DAT_14381d0f8;

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1414101d0
void mem_ObjectReference_SplineTranslateToRefNode(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                                                  TESObjectREFR *apSelf, TESObjectREFR *arg1,
                                                  const BSFixedString &arg2, float arg3, float arg4,
                                                  float arg5) {
  TESObjectCELL *pCell = apSelf->pParentCell;
  NiPointer<NiAVObject> spself3D(Get3D(apSelf));
  ObjectRefHandle hself;
  FUN_140411410(apSelf, &hself);
  NiPointer<TESObjectREFR> spself;
  FUN_14000ab60(hself, spself);

  if (pCell && spself3D && arg1 && Get3D(arg1)) {
    ExtraRefrPath *pPath = static_cast<ExtraRefrPath *>(FUN_140045ee0(apSelf, 0xa1));
    if (!pPath) {
      pPath = new ExtraRefrPath;
      FUN_140042fa0(apSelf->spExtraList.pPtr, pPath);
      apSelf->AddChange(0x80000000);
    }

    NiPointer<NiAVObject> sptarget3D(Get3D(arg1));
    NiPointer<NiAVObject> spnode(FUN_141c93980(sptarget3D, arg2, true, true));
    const bool found = spnode != 0;
    if (found) {
      NiPoint3 eulerAngles;
      const NiTransform &world = spnode->m_world;
      world.m_Rotate.ToEulerAnglesXYZ(eulerAngles.x, eulerAngles.y, eulerAngles.z);
      pPath->SetupSpline(apSelf->data.Location, apSelf->data.Angle, world.m_Translate, eulerAngles, arg3,
                         arg4, DAT_14381d0f8 * arg5);
      FUN_1403e14d0(apSelf, true);
    }
    if (!found) {
      FUN_141394440(apVM, DAT_142da9728, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
      FUN_140437a20(spself, 0);
      FUN_140043ea0(apSelf->spExtraList.pPtr, 0xa1);
    }
  } else {
    {
      BSScript::Internal::CachedErrorMessageImpl<const char *> error(DAT_142da96e0);
      apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    FUN_140437a20(spself, 0);
  }
}
}
}
}   // namespace f4m_1414101d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
