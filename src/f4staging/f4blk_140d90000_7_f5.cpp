// src/f4staging/f4blk_140d90000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140d97520
namespace f4m_140d97520 {
class TESObjectCELL {
public:
    char pad00[0x40];
    unsigned char cellFlags;
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL *parentCell;
    char padC0[0xd0 - 0xc0];
    NiPoint3A position;
};

class TESPackage;
class Actor;
class AIProcess;

struct SmartPtr_14000ac90;
__declspec(noalias) bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) : p(0) { ResolveHandle_14000ac90(ahHandle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
};

class TESPackage {
public:
    char pad00[0x24];
    unsigned char type;
    const NiPoint3 GetLocationCoord(Actor *apActor);
};

extern TESPackage *FUN_140e2a710(AIProcess *self);
extern TESObjectCELL *FUN_14071a3c0(TESPackage *self, Actor *apActor);
unsigned *FUN_140e2a230(AIProcess *self, unsigned *out);
extern TESObjectREFR *DAT_145aa4388;

class Actor : public TESObjectREFR {
public:
    char pad_d0[0x300 - 0xe0];
    AIProcess *pCurrentProcess;
    bool IsEscorterBehind();
};

// src: PC_PDB_2019 0x140d97520
bool Actor::IsEscorterBehind() {
    bool bResult = false;
    if (pCurrentProcess) {
        TESPackage *pPackage = FUN_140e2a710(pCurrentProcess);
        unsigned hTarget;
        SmartPtr_14000ac90 sptarget(FUN_140e2a230(pCurrentProcess, &hTarget));
        if (pPackage && pPackage->type == 2 && sptarget.p == DAT_145aa4388 && sptarget.p) {
            NiPoint3A toMe = position - NiPoint3A(pPackage->GetLocationCoord(this));
            NiPoint3A toTarget = sptarget.p->position - NiPoint3A(pPackage->GetLocationCoord(this));
            TESObjectCELL *pCell = DAT_145aa4388->parentCell;
            TESObjectCELL *pPlayerCell;
            if (!(pCell && (pCell->cellFlags & 1) && FUN_14071a3c0(pPackage, this) &&
                  (FUN_14071a3c0(pPackage, this)->cellFlags & 1) &&
                  FUN_14071a3c0(pPackage, this) != (pPlayerCell = DAT_145aa4388->parentCell))) {
                if (toMe.Length() > toTarget.Length())
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140d97520
