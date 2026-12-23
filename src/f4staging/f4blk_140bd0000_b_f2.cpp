// src/f4staging/f4blk_140bd0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140bdb8b0
namespace f4m_140bdb8b0 {
class NiAVObject;
class NiPoint3 {
public:
  float x, y, z;
  float Length() const { return sqrtf(x * x + y * y + z * z); }
  float Unitize() {
    float length = Length();
    if (length > 1e-6f) {
      float recip = 1.0f / length;
      x *= recip;
      y *= recip;
      z *= recip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};
class NiTransform {
public:
  float rotate[12];
  NiPoint3 translate;
  float scale;
};
class NiAVObject {
public:
  char pad[0x70];
  NiTransform world;
};
class NiCamera {
public:
  bool WindowPointToRay(long lWx, long lWy, NiPoint3 &kOrigin, NiPoint3 &kDir, float afWindowWidth, float afWindowHeight) const;
  bool WorldPtToScreenPt3(const NiPoint3 &kPt, float &fBx, float &fBy, float &fBz, float fZeroTolerance) const;
};
class Projectile {
public:
  static NiAVObject *PickSceneGraph(NiAVObject *apObject, const NiPoint3 &arPickFrom, const NiPoint3 &arDirection, float &arfPickLength, bool abIgnoreHead);
};
class TESObjectREFR {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual void v109();
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void v114();
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual void v140();
  virtual void v141();
  virtual void v142();
  virtual void v143();
  virtual void v144();
  virtual void v145();
  virtual void v146();
  virtual void v147();
  virtual void v148();
  virtual void v149();
  virtual void v150();
  virtual void v151();
  virtual void v152();
  virtual void v153();
  virtual void v154();
  virtual void v155();
  virtual void v156();
  virtual void v157();
  virtual void v158();
  virtual void v159();
  virtual void v160();
  virtual void v161();
  virtual void v162();
  virtual void v163();
  virtual void v164();
  virtual void v165();
  virtual void v166();
  virtual void v167();
  virtual void v168();
  virtual void v169();
  virtual void v170();
  virtual void v171();
  virtual void v172();
  virtual void v173();
  virtual void v174();
  virtual void v175();
  virtual void v176();
  virtual void v177();
  virtual NiAVObject *GetCurrent3D() const;
};
template <class T> class NiPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
};
template <class T> class BSTArray {
public:
  T *data;
  unsigned int capacity;
  unsigned int pad;
  unsigned int size;
  unsigned int pad2;
  T &operator[](unsigned int i) { return data[i]; }
};
namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned int uiTargetIndex;
  float fHeading;
};
class VatsMenuObj {
  char pad0[0x220];
public:
  BSTArray<NiPointer<TESObjectREFR> > TargetsA;
  BSTArray<TargetHeading> TargetsByHeadingA;
  char pad1[0x1230 - 0x250];
  unsigned int uiHeadingTargetIndex;
private:
  bool MousePickTarget();
  void SelectTarget(unsigned int auiTargetIndex);
};
}
struct CursorState {
  char pad[0x24];
  int iCursorPosX, iCursorPosY;
};
struct WorldCameraState {
  char pad[0x140];
  NiCamera *pCamera;
};
extern WorldCameraState *DAT_145aa4358;
extern CursorState *DAT_145a67210;
extern unsigned int DAT_146541f68, DAT_146541f6c;
using namespace VATSMenuPrivate;
// src: PC_PDB_2019 0x140bdb8b0
bool VatsMenuObj::MousePickTarget() {
  NiCamera *camera = DAT_145aa4358->pCamera;
  NiPoint3 dir, origin;
  camera->WindowPointToRay(DAT_145a67210->iCursorPosX, DAT_145a67210->iCursorPosY, origin, dir,
                           (float)DAT_146541f68, (float)DAT_146541f6c);
  dir.Unitize();
  float bestZ = 3.402823466e+38f;
  unsigned int bestIndex = (unsigned int)-1;
  for (unsigned int i = 0; i < TargetsA.size; ++i) {
    NiAVObject *p3D = TargetsA[TargetsByHeadingA[i].uiTargetIndex]->GetCurrent3D();
    float pickLength = 10000.0f;
    if (Projectile::PickSceneGraph(p3D, origin, dir, pickLength, false)) {
      float screenZ, screenX, screenY;
      camera->WorldPtToScreenPt3(p3D->world.translate, screenX, screenY, screenZ, 1e-5f);
      if (screenZ < bestZ) {
        bestZ = screenZ;
        bestIndex = i;
      }
    }
  }
  if (bestIndex != (unsigned int)-1 && bestIndex != uiHeadingTargetIndex) {
    SelectTarget(bestIndex);
    return true;
  }
  return false;
}
}   // namespace f4m_140bdb8b0
