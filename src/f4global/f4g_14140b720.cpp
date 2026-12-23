#include "BSFixedString.h"
#include "TESObjectREFR.h"

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
}
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
struct ErrorText : BSFixedString {
  ErrorText() { FUN_141b41ca0(this); }
  ~ErrorText() { FUN_141b41e60(this); }
};
namespace BSScript {
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T text;
  ErrorText cache;

public:
  CachedErrorMessageImpl(T s) : text(s) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
}
class IVirtualMachine {
public:
  struct Methods {
    void *scriptMethods[60];
    void (*PostErrorToLogger)(IVirtualMachine *, const ICachedErrorMessage &, unsigned, int);
  } *methods;
  __forceinline void PostError(const char *text, unsigned stackID) {
    Internal::CachedErrorMessageImpl<const char *> error(text);
    methods->PostErrorToLogger(this, error, stackID, 2);
  }
};
}
class BSFixedString;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
extern class NiAVObject *FUN_141c93980(class NiAVObject *apScene, class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern bool FUN_141b906a0(NiMatrix3 const *self, float &rfXAngle, float &rfYAngle, float &rfZAngle);
extern short FUN_1403fdc40(TESObjectREFR const *self);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern class TESObjectREFR *FUN_14140a820(class NiPoint3 const &aPos, class NiPoint3 const &aRot,
                                          class TESObjectCELL *apCell, class TESWorldSpace *apWorld,
                                          class TESForm &arObject, unsigned int auiCount,
                                          unsigned short ausCalcLevel, bool abForcePersist,
                                          bool abInitiallyDisable, bool abTransient,
                                          class TESObjectREFR *apAttachParent);
extern char const *FUN_141b41fe0(BSFixedString const *self);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern void FUN_141359110(class TESForm const *apObj, char const *apError, void *apVM,
                          unsigned int aStackID, int aSeverity);

#include <xmmintrin.h>
class NiMatrix3 {
public:
  __m128 rows[3];
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform(const NiTransform &rhs) : m_Rotate(rhs.m_Rotate), m_fScale(1.0f) {
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&rhs.m_Translate.x));
  }
};
class NiAVObject {
public:
  char localData[0x70];
  NiTransform m_world;
};
struct SceneMethods {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
  static NiAVObject *get3D(const TESObjectREFR *ref) {
    return (*reinterpret_cast<SceneMethods *const *>(ref))->Get3D(ref);
  }
};
namespace GameScript {
// src: PC_PDB_2019 0x14140b720
TESObjectREFR *mem_ObjectReference_PlaceAtNode(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                                               TESObjectREFR *apSelf, const BSFixedString &nodeName,
                                               TESForm *object, unsigned count, bool forcePersist,
                                               bool initiallyDisable, bool transient,
                                               bool attachParent) throw() {
  TESObjectREFR *result = 0;
  if (!object) {
    apVM->PostError("Cannot place a None object", auiStackID);
  } else {
    NiAVObject *root = SceneMethods::get3D(apSelf);
    if (root) {
      NiAVObject *ptemp = FUN_141c93980(root, nodeName, true, true);
      if (ptemp) {
        NiPoint3 placepos, placerot;
        NiTransform trans(ptemp->m_world);
        placepos.x = trans.m_Translate.x;
        placepos.y = trans.m_Translate.y;
        placepos.z = trans.m_Translate.z;
        FUN_141b906a0(&trans.m_Rotate, placerot.x, placerot.y, placerot.z);
        if (count) {
          TESObjectCELL *cell = apSelf->pParentCell;
          result = FUN_14140a820(placepos, placerot, cell, FUN_14040f290(apSelf), *object, count,
                                 FUN_1403fdc40(apSelf), forcePersist, initiallyDisable, transient,
                                 attachParent ? apSelf : 0);
        }
      } else {
        char message[260];
        const char *name = FUN_141b41fe0(&nodeName);
        FUN_1400431d0(message, sizeof(message), "does not have a node named '%s'",
                      name ? name : "<UNKNOWN>");
        FUN_141359110(apSelf, message, apVM, auiStackID, 2);
      }
    } else
      FUN_141359110(apSelf, "does not have any 3d and so cannot be placed at", apVM, auiStackID, 2);
  }
  return result;
}
}
