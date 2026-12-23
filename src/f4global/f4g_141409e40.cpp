#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>

typedef BSScript::IVirtualMachine VirtualMachine;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
namespace BSScript {
class Variable {
public:
  union {
    TypeInfo VarType;
    TypeInfo::RawType rawType;
    unsigned __int64 typeBits;
  };
  unsigned __int64 uiValue;
  Variable() {
    typeBits = 0;
    rawType = TypeInfo::RawType(0);
    uiValue = 0;
  }
};
} // namespace BSScript
class TESBoundObject : public TESForm {};
class NiNode;
class NiAVObject : public NiRefObject {
public:
  char objectNetState[0x18];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
};
struct PackedTransform {
  __m128 rows[4];
};
extern const __m128 DAT_142c48f50;
extern const __m128 DAT_142c48f60;
static __forceinline __m128 RotateVector(const NiMatrix3 &rotation, __m128 v) {
  __m128 xx = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(rotation.m_pEntry[0].m_pt));
  __m128 yy = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_load_ps(rotation.m_pEntry[1].m_pt));
  __m128 zz = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(rotation.m_pEntry[2].m_pt));
  return _mm_add_ps(_mm_add_ps(yy, xx), zz);
}
struct ReferenceMethods {
  void *base[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *actor[51];
  bool (*IsDead)(TESObjectREFR *, bool);
};
static __forceinline ReferenceMethods *Methods(TESObjectREFR *reference) {
  return *reinterpret_cast<ReferenceMethods **>(reference);
}
namespace GameScript {
class RefrOrInventoryObj {
public:
  TESObjectREFR *pRef;
  TESObjectREFR *pContainer;
  unsigned short usUniqueID;
};
} // namespace GameScript
using GameScript::RefrOrInventoryObj;
extern BSScript::Variable DAT_145a69250;
extern unsigned DAT_145a69260;
extern void DAT_142bd23c0();
// The logger receives the string address, stack ID and severity after the
// machine pointer.
extern void FUN_1413949e0(VirtualMachine *, const char *, unsigned, int);
// Both error calls pass severity as a 32-bit stack argument.
extern void FUN_141359260(const RefrOrInventoryObj &, const char *, VirtualMachine *, unsigned,
                          int);
extern void FUN_141359110(const TESForm *, const char *, VirtualMachine *, unsigned, int);
extern TESObjectREFR *DAT_1459d6fd0;
extern bool FUN_1403f8980(TESObjectREFR *);
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool, bool);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
// The point is both the receiver and the output of TransformPoint.
extern void FUN_141b8f880(const NiPoint3 *, const NiTransform &, NiPoint3 &);
extern void *FUN_1400030d0(size_t);
// The member returns the handle through the caller's storage and returns its
// address.
struct HandledReference : TESObjectREFR {
  Handle FUN_140411410();
};
static __forceinline const BSScript::Variable &NoneVariable() {
  if (!(DAT_145a69260 & 1)) {
    DAT_145a69260 |= 1;
    new (&DAT_145a69250) BSScript::Variable;
    atexit(DAT_142bd23c0);
  }
  return DAT_145a69250;
}
struct GameVM;
extern GameVM *DAT_1458d3308;
namespace GameScript {
struct FunctorReferenceCount : BSIntrusiveRefCounted {
  FunctorReferenceCount() { uiRefCount = 0; }
};
struct DelayFunctor : FunctorReferenceCount {
  virtual ~DelayFunctor();
  unsigned uiStackID;
  explicit DelayFunctor(unsigned id) : uiStackID(id) {}
};
namespace {
struct MoveToBaseFunctor : DelayFunctor {
  virtual ~MoveToBaseFunctor();
  VirtualMachine *vm;
  unsigned formID;
  unsigned short uniqueID;
  bool completed;
  MoveToBaseFunctor(VirtualMachine *machine, unsigned stack, unsigned form, unsigned short unique)
      : DelayFunctor(stack) {
    vm = machine;
    if (machine)
      _InterlockedIncrement(reinterpret_cast<long *>(&machine->uiRefCount));
    formID = form;
    uniqueID = unique;
    completed = false;
  }
};
struct RetainedObject {
  void *pPtr;
  RetainedObject() : pPtr(0) {}
  ~RetainedObject();
};
struct MoveToFunctor : MoveToBaseFunctor {
  virtual ~MoveToFunctor();
  RetainedObject retainedObject;
  unsigned destination;
  NiPoint3 offset, angle;
  bool matchRotation, useTargetCoordinates;
  MoveToFunctor(VirtualMachine *machine, unsigned stack, unsigned form, unsigned short unique,
                const Handle &dest, const NiPoint3 &position, const NiPoint3 &rotation, bool rotate)
      : MoveToBaseFunctor(machine, stack, form, unique) {
    destination = dest.iBits;
    offset = position;
    angle = rotation;
    matchRotation = rotate;
    useTargetCoordinates = true;
  }
};
struct QueuedFunctor {
  MoveToFunctor *ptr;
  explicit QueuedFunctor(MoveToFunctor *f) : ptr(f) {
    if (f)
      _InterlockedIncrement(reinterpret_cast<long *>(&f->uiRefCount));
  }
  ~QueuedFunctor() {
    MoveToFunctor *f = ptr;
    if (f && !_InterlockedDecrement(reinterpret_cast<long *>(&f->uiRefCount)))
      delete f;
  }
};
} // namespace
// The queue call takes the address of the retained functor pointer.
extern bool FUN_141373170(GameVM *, const QueuedFunctor &);
static __forceinline bool QueueMove(VirtualMachine *apVM, unsigned auiStackID,
                                    RefrOrInventoryObj *apSelf, TESObjectREFR *reference,
                                    TESObjectREFR *target, const NiPoint3 &position,
                                    const NiPoint3 &angles) {
  unsigned short unique = 0;
  unsigned form;
  if (apSelf->pContainer) {
    form = apSelf->pContainer->GetFormID();
    unique = apSelf->usUniqueID;
  } else
    form = reference->GetFormID();
  MoveToFunctor *functor = new (FUN_1400030d0(sizeof(MoveToFunctor))) MoveToFunctor(
      apVM, auiStackID, form, unique, static_cast<HandledReference *>(target)->FUN_140411410(),
      position, angles, true);
  QueuedFunctor queued(functor);
  return FUN_141373170(DAT_1458d3308, queued);
}
// src: PC_PDB_2019 0x141409e40
bool latentMem_ObjectReference_MoveToNode(VirtualMachine *apVM, unsigned auiStackID,
                                          RefrOrInventoryObj *apSelf, TESObjectREFR *target,
                                          const BSFixedString &targetName,
                                          const BSFixedString &matchingName) {
  bool result = true;
  TESObjectREFR *reference = apSelf->pRef;
  if (reference) {
    Actor *actor = reference->cFormType == 65 ? static_cast<Actor *>(reference) : 0;
    bool isPlayer = reference == DAT_1459d6fd0;
    if (FUN_1403f8980(reference) && reference->data.pObjectReference->cFormType != 90) {
      if (isPlayer && Methods(actor)->IsDead(actor, false)) {
        FUN_1413949e0(apVM, "Cannot move the player because they are dead", auiStackID, 2);
      } else if (target) {
        NiAVObject *targetRoot = Methods(target)->Get3D(target);
        if (targetRoot) {
          NiAVObject *ptemp = FUN_141c93980(targetRoot, targetName, true, true);
          if (ptemp) {
            NiAVObject *sourceNode = 0;
            NiAVObject *sourceRoot = Methods(reference)->Get3D(reference);
            if (matchingName.QLength()) {
              if (sourceRoot) {
                sourceNode = FUN_141c93980(sourceRoot, matchingName, true, true);
                if (!sourceNode) {
                  char message[260];
                  FUN_1400431d0(message, sizeof(message),
                                "cannot be moved with a matching node because "
                                "its 3D has no node named '%s'",
                                matchingName.QString());
                  FUN_141359260(*apSelf, message, apVM, auiStackID, 2);
                  // A missing named source node completes the latent call.
                  goto complete;
                }
              } else {
                FUN_141359260(*apSelf, "cannot be moved with a matching node because it has no 3D",
                              apVM, auiStackID, 2);
                // A missing source scene uses the same failure return.
                goto complete;
              }
            }
            NiTransform correctedWorldTransform = targetRoot->m_kWorld * ptemp->m_kLocal;
            NiPoint3 position = correctedWorldTransform.m_Translate;
            NiPoint3 rotate;
            correctedWorldTransform.m_Rotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
            if (sourceNode) {
              NiPoint3 matchcoord = sourceNode->m_kWorld.m_Translate;
              NiTransform selftrans;
              selftrans.m_fScale = 1.0f;
              const PackedTransform &packed =
                  *reinterpret_cast<const PackedTransform *>(&sourceRoot->m_kWorld);
              _mm_store_ps(selftrans.m_Rotate.m_pEntry[0].m_pt, packed.rows[0]);
              _mm_store_ps(selftrans.m_Rotate.m_pEntry[1].m_pt, packed.rows[1]);
              _mm_store_ps(selftrans.m_Rotate.m_pEntry[2].m_pt, packed.rows[2]);
              NiTransform inv;
              inv.m_fScale = 1.0f;
              // Transpose the rotation and invert the uniform scale.
              __m128 first = _mm_load_ps(selftrans.m_Rotate.m_pEntry[0].m_pt);
              __m128 second = _mm_load_ps(selftrans.m_Rotate.m_pEntry[1].m_pt);
              __m128 third = _mm_load_ps(selftrans.m_Rotate.m_pEntry[2].m_pt);
              __m128 fourth = DAT_142c48f50;
              _mm_store_ps(&selftrans.m_Translate.x, packed.rows[3]);
              __m128 origin = _mm_load_ps(&selftrans.m_Translate.x);
              __m128 negative = _mm_sub_ps(_mm_setzero_ps(), origin);
              __m128 low = _mm_shuffle_ps(first, second, 0x44);
              __m128 high = _mm_shuffle_ps(first, second, 0xee);
              __m128 lowZ = _mm_shuffle_ps(third, fourth, 0x44);
              __m128 highZ = _mm_shuffle_ps(third, fourth, 0xee);
              _mm_store_ps(inv.m_Rotate.m_pEntry[0].m_pt, _mm_shuffle_ps(low, lowZ, 0x88));
              _mm_store_ps(inv.m_Rotate.m_pEntry[1].m_pt, _mm_shuffle_ps(low, lowZ, 0xdd));
              _mm_store_ps(inv.m_Rotate.m_pEntry[2].m_pt, _mm_shuffle_ps(high, highZ, 0x88));
              __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(origin, origin, 0xff));
              __m128 offset = RotateVector(inv.m_Rotate, negative);
              offset = _mm_mul_ps(offset, reciprocal);
              // Swap x and w to insert the inverse scale in the fourth lane.
              offset = _mm_shuffle_ps(offset, offset, 0x27);
              offset = _mm_move_ss(offset, reciprocal);
              _mm_store_ps(&inv.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
              FUN_141b8f880(&matchcoord, inv, matchcoord);
              position -= matchcoord;
            }
            result = QueueMove(apVM, auiStackID, apSelf, reference, target, position, rotate);
            // Queuing bypasses the immediate latent return.
            goto done;
          }
          char message[260];
          FUN_1400431d0(message, sizeof(message), "does not have a node named '%s'",
                        targetName.QString());
          FUN_141359110(target, message, apVM, auiStackID, 2);
        } else
          FUN_141359110(target, "does not have any 3d and so cannot be moved to", apVM, auiStackID,
                        2);
      } else
        FUN_141359260(*apSelf, "cannot be moved to a None object's location", apVM, auiStackID, 2);
      // The accepted-reference branches have already reported their specific
      // failure.
      goto complete;
    }
  }
  FUN_141359260(*apSelf, "cannot be moved", apVM, auiStackID, 2);
complete:
  apVM->ReturnFromLatent(auiStackID, NoneVariable());
done:
  return result;
}
} // namespace GameScript
