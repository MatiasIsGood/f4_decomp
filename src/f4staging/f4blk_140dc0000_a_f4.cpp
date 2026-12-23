// src/f4staging/f4blk_140dc0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140dca5c0
namespace f4m_140dca5c0 {
// Per-object visitor used when a limb is dismembered: for each piece of geometry skinned to the limb,
// either hides it in place or clones it onto the dismembered skeleton.

// src: RTTI
class NiObject;
// src: RTTI
class NiObjectNET;
// src: RTTI
class NiAVObject;
// src: RTTI
class NiNode;
class NiCloningProcess;
// src: RTTI
class bhkWorld;

// Virtual function table of the scene-graph objects, as far as this visitor uses it.
struct SceneVtbl_140dca5c0 {
    void* slots00[2];
    // src: PC_PDB_2019 0x140398650
    const void* (*GetRTTI)(const NiObject* self);                        // slot 2
    void* slots03[42];
    // src: PC_PDB_2019 0x141ba3d30
    void (*SetAppCulled)(NiAVObject* self, bool culled);                 // slot 45
    void* slots2E[12];
    // src: PC_PDB_2019 0x141b98a10
    void (*AttachChild)(NiNode* self, NiAVObject* child, bool firstFree) throw(); // slot 58
};

// src: PC_PDB_2019 0x141b94be0
class NiObject {
public:
    SceneVtbl_140dca5c0* vtbl;

    NiObject* Clone(NiCloningProcess& process) throw();  // src: PC_PDB_2019 0x141b94be0
};

class NiObjectNET : public NiObject {
};

// src: RTTI
class NiAVObject : public NiObjectNET {
};

// src: RTTI
class NiNode : public NiAVObject {
};

// src: PC_PDB_2019 0x141c0f840
class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);  // src: PC_PDB_2019 0x141c0f840
};

// src: RTTI
class TESObjectCELL {
public:
    // src: symbol map 0x1403b49a0
    bhkWorld* GetHavokWorld() throw();
};

// src: PC_PDB_2019 0x140d9cc00
class Actor {
public:
    char pad00[0xb8];
    TESObjectCELL* parentCell;  // 0xb8

    bool IsSkinnedToLimb(NiAVObject* object, unsigned char partType);  // src: PC_PDB_2019 0x140d9cc00
};

// src: PC_PDB_2019 BGSBodyPart
class BGSBodyPart {
public:
    static void HideShowMeatcap(NiAVObject* object, unsigned int partType, unsigned int meatcapType, bool show, bool force) throw();  // src: PC_PDB_2019 0x14055d120
    static void ShowLimb(unsigned char partType, NiAVObject* object) throw();  // src: PC_PDB_2019 0x14055d0e0
};

// src: PC_PDB_2019 BipedAnim
class BipedAnim {
public:
    static void AddMissingBones(NiNode* skeleton, NiAVObject* object, NiNode* source) throw();  // src: PC_PDB_2019 0x1401c1d50
    static void AttachToSkeleton(NiNode* skeleton, NiAVObject* object, NiNode* root, bool flag) throw();  // src: PC_PDB_2019 0x1401c19e0
};

namespace BSClothUtils {
    // src: PC_PDB_2019 0x141daaf90
    bool RemoveClothFromWorld(NiAVObject& object) throw();
}

// src: symbol map
struct BSTScatterTableDefaultKVStorage;
// src: symbol map
template <class K> struct BSTScatterTableDefaultHashPolicy;
// src: symbol map
template <class K, class V, class S> struct BSTScatterTableEntry;
// src: symbol map
template <class E> struct BSTScatterTableHeapAllocator;
// src: symbol map
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits;

// src: symbol map
template <class Traits>
class BSTScatterTableBase {
public:
    explicit BSTScatterTableBase(void* eol) : capacity(0), free(0), good(0), sentinel(eol), entries(0) {}

protected:
    // src: PC_PDB_2019 0x140195230
    ~BSTScatterTableBase() throw();

public:
    uint32_t pad00;
    uint32_t capacity;  // 0x04
    uint32_t free;      // 0x08
    uint32_t good;      // 0x0c
    void* sentinel;     // 0x10
    uint64_t pad18;
    void* entries;      // 0x20
};

struct HashMapHead_140dca5c0 {
    uint64_t pad00;
};

template <class K, class V>
class HashMap_140dca5c0
    : public HashMapHead_140dca5c0,
      public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 256> > {
public:
    explicit HashMap_140dca5c0(void* eol)
        : BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
              BSTScatterTableDefaultHashPolicy<K>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 256> >(eol) {}
};

extern uint32_t DAT_1436d8ca8;   // end-of-list sentinel of the object map
extern uint32_t DAT_1436d8cac;   // end-of-list sentinel of the processed set
extern uint32_t DAT_145c08ea0;   // default copy type
extern char DAT_1438488fc;       // default append character
extern char DAT_145c08f18;       // RTTI of the objects this visitor skips

// The state of one clone operation.
// src: PC_PDB_2019 NiCloningProcess
class NiCloningProcess {
public:
    NiCloningProcess()
        : cloneMap(&DAT_1436d8ca8), processMap(&DAT_1436d8cac), copyType(DAT_145c08ea0), appendChar(DAT_1438488fc)
    {
        scaleZ = 1.0f;
        scaleY = 1.0f;
        scaleX = 1.0f;
    }

    HashMap_140dca5c0<NiObject*, NiObject*> cloneMap;  // 0x00
    HashMap_140dca5c0<NiObject*, bool> processMap;     // 0x30
    uint32_t copyType;                                 // 0x60
    char appendChar;                                   // 0x64
    float scaleX;                                      // 0x68
    float scaleY;                                      // 0x6c
    float scaleZ;                                      // 0x70
};

// Captures of the visitor that moves each cloned piece into the havok world of the new skeleton.
struct GeometryVisitor_140dca5c0 {
    bhkWorld* world;
    NiNode* sourceRoot;
    NiNode* skeleton;
    NiCloningProcess* cloneProcess;
    void* extra;
};

void FUN_140dddf00(NiAVObject* root, GeometryVisitor_140dca5c0& visitor) throw();
void FUN_14055d060(unsigned char partType, NiAVObject* object) throw();

struct BodyPart_140dca5c0 {
    char pad00[0x120];
    unsigned char partType;  // 0x120
};

enum VisitControl_140dca5c0 {
    kVisitStop_140dca5c0 = 0,
    kVisitContinue_140dca5c0 = 1
};

// Captures of the dismemberment visitor.
struct Closure_140dca5c0 {
    NiAVObject** skipObject;      // 0x00
    Actor* actor;                 // 0x08
    BodyPart_140dca5c0** part;    // 0x10
    bool* hideOnly;               // 0x18
    bool* cripple;                // 0x20
    int* meatcap;                 // 0x28
    NiNode** sourceRoot;          // 0x30
    NiNode** skeleton;            // 0x38
    void* extra;                  // 0x40
};

// src: PC_PDB_2019 0x140dca5c0
VisitControl_140dca5c0 FUN_140dca5c0(Closure_140dca5c0* self, NiAVObject* pobj)
{
    if (pobj == *self->skipObject) {
        return kVisitContinue_140dca5c0;
    }
    if (pobj && pobj->vtbl->GetRTTI(pobj) == &DAT_145c08f18) {
        return kVisitContinue_140dca5c0;
    }
    if (!self->actor->IsSkinnedToLimb(pobj, (*self->part)->partType)) {
        return kVisitContinue_140dca5c0;
    }

    NiControllerManager* manager = NiControllerManager::GetNiControllerManager(pobj);
    if (*self->hideOnly) {
        if (*self->cripple) {
            FUN_14055d060((*self->part)->partType, pobj);
            if (*self->meatcap != 0) {
                BGSBodyPart::HideShowMeatcap(pobj, (*self->part)->partType, 0x65, false, false);
            }
        }
        if (*self->meatcap == 0) {
            pobj->vtbl->SetAppCulled(pobj, true);
        }
    } else if (*self->cripple && !manager) {
        NiCloningProcess cloneProcess;
        NiAVObject* clone = (NiAVObject*)pobj->Clone(cloneProcess);
        BSClothUtils::RemoveClothFromWorld(*pobj);

        bhkWorld* world = 0;
        TESObjectCELL* cell = self->actor->parentCell;
        if (cell) {
            world = cell->GetHavokWorld();
        }
        GeometryVisitor_140dca5c0 visitor;
        visitor.world = world;
        visitor.sourceRoot = *self->sourceRoot;
        visitor.skeleton = *self->skeleton;
        visitor.cloneProcess = &cloneProcess;
        visitor.extra = self->extra;
        FUN_140dddf00(clone, visitor);

        FUN_14055d060((*self->part)->partType, pobj);
        BGSBodyPart::ShowLimb((*self->part)->partType, clone);
        BipedAnim::AddMissingBones(*self->skeleton, clone, *self->sourceRoot);
        (*self->skeleton)->vtbl->AttachChild(*self->skeleton, clone, true);
        BipedAnim::AttachToSkeleton(*self->skeleton, clone, *self->skeleton, false);
        BGSBodyPart::HideShowMeatcap(clone, (*self->part)->partType, 0x64, false, false);
        BGSBodyPart::HideShowMeatcap(pobj, (*self->part)->partType, 0x65, false, false);
    }
    return kVisitContinue_140dca5c0;
}
}   // namespace f4m_140dca5c0

// @f4 0x140dca9d0
namespace f4m_140dca9d0 {
extern const NiPoint3 DAT_145c08da0;
extern const __m128 DAT_142c5aed0, DAT_142c5af30;
extern void FUN_14018a1b0(float *, float *, float);
struct NiPoint3A {
  __m128 point;
  float FUN_141b8f780() const;
  void set(const NiPoint3 &p) {
    point.m128_f32[0] = p.x;
    point.m128_f32[1] = p.y;
    point.m128_f32[2] = p.z;
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    NiPoint3A v = {_mm_sub_ps(point, p.point)};
    return v;
  }
};
struct RotationMatrix {
  __m128 r[4];
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sine, cosine;
    FUN_14018a1b0(&sine, &cosine, angle);
    __m128 vSin = _mm_set_ss(sine), vCos = _mm_set_ss(cosine);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    matrix.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    matrix.r[1] = _mm_mul_ps(vCos, DAT_142c5af30);
    matrix.r[2] = DAT_142c5aed0;
    matrix.r[3] = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
  void makeZRotation(float angle) {
    RotationMatrix m = RotationMatrix::aroundZ(angle);
    _mm_store_ps(rows[0], m.r[0]);
    _mm_store_ps(rows[1], m.r[1]);
    _mm_store_ps(rows[2], m.r[2]);
  }
};
struct BSHandleRefObject {
  virtual void destroy();
  virtual void deleteThis();
  volatile long count;
  void release() {
    long refs = _InterlockedDecrement(&count);
    if (!(refs & 0x3ff))
      deleteThis();
  }
};
struct Actor;
struct RefMethods {
  void *beforeHeading[199];
  float (*heading)(Actor *);
};
struct TESObjectREFR {
  RefMethods *methods;
  char formState[0x18];
  BSHandleRefObject ref;
  char objectState[0xa0];
  NiPoint3A position;
};
struct Actor : TESObjectREFR {};
struct RefPointer {
  TESObjectREFR *ptr;
  RefPointer() : ptr(0) {}
  ~RefPointer() {
    if (ptr)
      ptr->ref.release();
  }
  void set(TESObjectREFR *other) {
    if (ptr == other)
      return;
    TESObjectREFR *old = ptr;
    if (other)
      _InterlockedIncrement(&other->ref.count);
    ptr = other;
    if (old)
      old->ref.release();
  }
};
struct PlayerCamera {
  bool FUN_14124e7f0(unsigned);
  void FUN_14124bfa0(RefPointer &);
};
struct PlayerSingleton {
  char state[0x38];
  TESObjectREFR *player;
};
extern PlayerCamera *DAT_1458ceb28;
extern PlayerSingleton *DAT_1459d9850;

// src: PC_PDB_2019 0x140dca9d0
void CalcCameraShotDirection(NiPoint3A &arDirection, Actor *apFrom,
                             TESObjectREFR *apTarget, float afModAngleRad) {
  if (apFrom) {
    NiMatrix3 rot;
    RefPointer spprimaryCameraRef;
    if (DAT_1458ceb28->FUN_14124e7f0(12))
      DAT_1458ceb28->FUN_14124bfa0(spprimaryCameraRef);
    else
      spprimaryCameraRef.set(DAT_1459d9850->player);
    if (spprimaryCameraRef.ptr == apFrom && apTarget && apFrom != apTarget) {
      NiPoint3A vecFromPrimary = apTarget->position - apFrom->position;
      rot.makeZRotation(-(vecFromPrimary.FUN_141b8f780() + afModAngleRad));
    } else if (apTarget && spprimaryCameraRef.ptr == apTarget &&
               apFrom != apTarget) {
      NiPoint3A vecToPrimary = apTarget->position - apFrom->position;
      rot.makeZRotation(-(vecToPrimary.FUN_141b8f780() - afModAngleRad));
    } else {
      rot.makeZRotation(-(apFrom->methods->heading(apFrom) + afModAngleRad));
    }
    arDirection.point = _mm_load_ps(rot.rows[1]);
  } else
    arDirection.set(DAT_145c08da0);
}
}   // namespace f4m_140dca9d0
