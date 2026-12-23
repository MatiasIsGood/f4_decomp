// src/f4staging/f4blk_140d70000_9_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140d79810
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d79810 {
#define NIPOINT3_SPECIAL_MEMBERS
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
namespace DirectX {
void XMScalarSinCos(float *, float *, float) throw();
}
struct RotationMatrix {
    __m128 m_pEntry[4];
    static __forceinline RotationMatrix MakeZRotation(float angle) {
        RotationMatrix matrix;
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, -angle);
        __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        matrix.m_pEntry[0] = cs;
        matrix.m_pEntry[1] = _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DAT_142c5af30);
        matrix.m_pEntry[2] = DAT_142c5aed0;
        matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
};
class NiMatrix3 {
  public:
    struct Row {
        __m128 v;
        Row &operator=(__m128 rhs) {
            v = rhs;
            return *this;
        }
        Row &operator=(const Row &rhs) {
            v = rhs.v;
            return *this;
        }
    };
    Row m_pEntry[3];
    bool ToEulerAnglesZXY(float &, float &, float &) const throw();
    void Set(const RotationMatrix &r) {
        m_pEntry[0] = r.m_pEntry[0];
        m_pEntry[1] = r.m_pEntry[1];
        m_pEntry[2] = r.m_pEntry[2];
    }
};
class NiTransform {
  public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
    NiTransform(const NiPoint3 &offset, float heading) {
        translate = offset;
        rotate.Set(RotationMatrix::MakeZRotation(heading));
        scale = 1.0f;
    }
    NiTransform operator*(const NiTransform &) const throw();
};
class BSFurnitureMarker {
  public:
    NiPoint3 offset;
    char markerData[12];
    float heading;
};
class TESFurniture {
  public:
    const BSFurnitureMarker *GetMarker(unsigned) throw();
};
class TESObjectCELL : public TESForm {
  public:
    char cellData[0x24];
    unsigned char cCellState;
};
class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    struct Methods {
        void *baseMethods[140];
        void *(*Get3D)(TESObjectREFR *);
    };
    char referenceState[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    char placement[0x20];
    TESFurniture *pObjectReference;
    void *Get3D() { return (*reinterpret_cast<Methods **>(this))->Get3D(this); }
    bool IsPerch() const throw();
    void GetTransform(NiTransform &) const throw();
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &) throw();
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) throw() : p(0) {
        ResolveHandle_14000ac90(ahHandle, *this);
    }
    ~SmartPtr_14000ac90() throw() {
        if (p)
            p->DecRefCount();
    }
    void Set(TESObjectREFR *value) throw() {
        TESObjectREFR *old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle_14000ac90(const unsigned *ahHandle, SmartPtr_14000ac90 &out) throw() {
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out.Set(static_cast<TESObjectREFR *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.p->m_uiRefCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

struct ObjectRefHandle {
    unsigned handle;
    const unsigned *Raw() const { return &handle; }
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle &rhs) : handle(rhs.handle) {}
};
class AIProcess {
  public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
    ObjectRefHandle FUN_140e753a0() const throw();
};

extern unsigned FUN_140e75330(AIProcess const *) throw();
enum QUICK_FURN_INIT { PositionFailed, PositionSucceeded, AwaitingFurniture };
class ActorState {
  public:
    struct Methods {
        void *stateMethods[36];
        unsigned (*DoGetSitSleepState)(ActorState *);
    };
    Methods *methods;
};
class Actor : public TESObjectREFR {
  public:
    char magicTarget[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
    char actorData[0x300 - 0x130];
    AIProcess *pCurrentProcess;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }
    void StopInteractingQuick(bool, bool, bool) throw();
    bool CanFly() const throw();
    void ClearPath() throw();
    QUICK_FURN_INIT InitializeChairBedQuickPosition() throw();
};
class TaskQueueInterface {
  public:
    void QueueActorSetPosition(Actor *, TESObjectCELL *, const NiPoint3 &, float, bool, bool) throw();
    void QueueActorSetRotation(Actor &, const NiPoint3 &) throw();
};
extern TaskQueueInterface *DAT_145ac64f0;

// src: PC_PDB_2019 0x140d79810
QUICK_FURN_INIT Actor::InitializeChairBedQuickPosition() throw() {
    QUICK_FURN_INIT result = PositionFailed;
    if (GetProcessLevel() <= 1 && pCurrentProcess) {
        unsigned state = actorState.methods->DoGetSitSleepState(&actorState);
        if ((state >= 1 && state <= 3) || (state >= 5 && state <= 7)) {
            SmartPtr_14000ac90 spfurniture(pCurrentProcess->FUN_140e753a0().Raw());
            unsigned markerID = FUN_140e75330(pCurrentProcess);
            TESObjectREFR *furniture = spfurniture.p;
            if (furniture) {
                TESFurniture *base = furniture->pObjectReference;
                if (furniture->Get3D()) {
                    if (base) {
                        const BSFurnitureMarker *marker = base->GetMarker(markerID);
                        if (marker) {
                            ClearPath();
                            NiTransform furnXForm;
                            furniture->GetTransform(furnXForm);
                            NiTransform markerXForm(marker->offset, marker->heading);
                            NiTransform startPointXForm = furnXForm * markerXForm;
                            float fangleX, fangleY, fangleZ;
                            startPointXForm.rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                            DAT_145ac64f0->QueueActorSetPosition(this, pParentCell, startPointXForm.translate,
                                                                 fangleZ, false, true);
                            if (CanFly()) {
                                NiPoint3 rotation(fangleX, fangleY, fangleZ);
                                DAT_145ac64f0->QueueActorSetRotation(*this, rotation);
                            }
                            result = PositionSucceeded;
                        }
                    }
                } else if (furniture->IsPerch())
                    result = PositionSucceeded;
                else if (furniture->pParentCell && furniture->pParentCell->cCellState >= 2)
                    result = AwaitingFurniture;
            }
        } else
            StopInteractingQuick(true, true, true);
    }
    return result;
}
}   // namespace f4m_140d79810
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
