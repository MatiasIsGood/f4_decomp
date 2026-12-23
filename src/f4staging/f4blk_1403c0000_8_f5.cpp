// src/f4staging/f4blk_1403c0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1403c8e70
namespace f4m_1403c8e70 {
class BSReadWriteLock;
class BaseExtraList;
class TESObjectLAND;
class TESObjectREFR;

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    float x, y, z;
};

class TESObjectCELL;
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_140080710(BaseExtraList const *self, unsigned char acType);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern void FUN_14040c060(TESObjectREFR *self, NiPoint3 const &arPoint);
extern TESObjectLAND *FUN_1403b1530(TESObjectCELL *self);
extern bool FUN_1403a3930(TESObjectLAND *self, NiPoint3 const &coord, float &height);
extern void FUN_1403bb0b0(TESObjectCELL *self, NiPoint3 &aOutPos, NiPoint3 &aOutRot);

extern float DAT_1459d6d0c;
extern bool DAT_1436e9cf0;
extern const float DAT_142c4cfe8;

class BSReadWriteLock {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
    BSReadWriteLock *lock;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char acType) const { return FUN_140080710(this, acType); }
};

class ExtraDataList {
public:
    void *vtable;
    BaseExtraList extra;
    char pad[0x20 - 0x8 - sizeof(BaseExtraList)];
    BSReadWriteLock lock;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad[0x1a - 8];
    unsigned char formType;
    char pad2[5];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0a();
    virtual void vfunc0b();
    virtual void vfunc0c();
    virtual void vfunc0d();
    virtual void vfunc0e();
    virtual void vfunc0f();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc1a();
    virtual void vfunc1b();
    virtual void vfunc1c();
    virtual void vfunc1d();
    virtual void vfunc1e();
    virtual void vfunc1f();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc2a();
    virtual void vfunc2b();
    virtual void vfunc2c();
    virtual void vfunc2d();
    virtual void vfunc2e();
    virtual void vfunc2f();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc3a();
    virtual void vfunc3b();
    virtual void vfunc3c();
    virtual void vfunc3d();
    virtual void vfunc3e();
    virtual void vfunc3f();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc4a();
    virtual void vfunc4b();
    virtual void vfunc4c();
    virtual void vfunc4d();
    virtual void vfunc4e();
    virtual void vfunc4f();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc5a();
    virtual void vfunc5b();
    virtual void vfunc5c();
    virtual void vfunc5d();
    virtual void vfunc5e();
    virtual void vfunc5f();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual NiPoint3 GetStartingLocation();

    void SetLocationOnReference(const NiPoint3 &arPoint) { FUN_14040c060(this, arPoint); }

    char pad3[0xd0 - 0x30];
    NiPoint3 location;
    char pad4[0xe0 - 0xdc];
    TESForm *baseForm;
    char pad5[0x100 - 0xe8];
    ExtraDataList *extraList;
};

class CellData {
public:
    char pad[0x1c];
    float x;
    float y;
};

class TESObjectCELL {
public:
    TESObjectLAND *GetLand() { return FUN_1403b1530(this); }
    void DetermineCOCPlacement(NiPoint3 &aOutPos, NiPoint3 &aOutRot) { FUN_1403bb0b0(this, aOutPos, aOutRot); }

    char pad0[0x40];
    unsigned short cellFlags;
    char pad1[0x50 - 0x42];
    CellData *data;
    char pad2[0x70 - 0x58];
    TESObjectREFR **objectData;
    unsigned capacity;
    char pad3[4];
    unsigned objectCount;
};

// src: PC_PDB_2019 0x1403c8e70
class lambda_0bbbdb01fe527af4f8a3021ca0316068 {
public:
    TESObjectCELL *cell;
    unsigned &count;
    NiPoint3 &minExtent;
    NiPoint3 &maxExtent;
    void operator()(bool aOnlyCheckStatic) const;
};

void lambda_0bbbdb01fe527af4f8a3021ca0316068::operator()(bool aOnlyCheckStatic) const {
    for (int i = cell->objectCount - 1; i >= 0; --i) {
        TESObjectREFR *ref = cell->objectData[i];
        if (!ref)
            continue;
        ref->IncRefCount();
        TESForm *base = ref->baseForm;
        if (base) {
        unsigned type = base->formType;
        if (type != 0x22 && type != 0x2d && type != 0x2e && (!aOnlyCheckStatic || base->formType == 0x24)) {
        bool outside = false;
        if (count > 0) {
            NiPoint3 &mn = minExtent;
            NiPoint3 &mx = maxExtent;
            NiPoint3 d = (mx + mn) * 0.5f - ref->location;
            if (fabsf(d.x) > DAT_1459d6d0c || fabsf(d.y) > DAT_1459d6d0c || fabsf(d.z) > DAT_1459d6d0c)
                outside = true;
        }
        bool good = true;
        if (fabsf(ref->location.x) > 30000.0f || fabsf(ref->location.y) > 30000.0f || outside) {
            good = false;
            bool hasExtra;
            {
                ExtraDataList *list = ref->extraList;
                BSAutoReadLock guard(&list->lock);
                hasExtra = list->extra.HasExtra(0xe);
            }
            if (hasExtra) {
                ref->SetLocationOnReference(ref->GetStartingLocation());
                if (outside) {
                    NiPoint3 &mn = minExtent;
                    NiPoint3 &mx = maxExtent;
                    NiPoint3 &p = ref->location;
                    NiPoint3 d = (mx + mn) * 0.5f - p;
                    outside = fabsf(d.x) > DAT_1459d6d0c || fabsf(d.y) > DAT_1459d6d0c || fabsf(d.z) > DAT_1459d6d0c;
                }
                good = !(fabsf(ref->location.x) >= 30000.0f) && !(fabsf(ref->location.y) >= 30000.0f) && !outside;
            }
        }
        if (good) {
            minExtent.x = minExtent.x < ref->location.x ? minExtent.x : ref->location.x;
            minExtent.y = minExtent.y < ref->location.y ? minExtent.y : ref->location.y;
            minExtent.z = minExtent.z < ref->location.z ? minExtent.z : ref->location.z;
            maxExtent.x = maxExtent.x > ref->location.x ? maxExtent.x : ref->location.x;
            maxExtent.y = maxExtent.y > ref->location.y ? maxExtent.y : ref->location.y;
            maxExtent.z = maxExtent.z > ref->location.z ? maxExtent.z : ref->location.z;
            ++count;
        } else {
            TESObjectCELL *c = cell;
            float cx;
            float cy;
            if (!(c->cellFlags & 1) && c->data) {
                cx = c->data->x;
                cy = c->data->y;
            } else {
                cx = 0.0f;
                cy = 0.0f;
            }
            NiPoint3 pos;
            pos.x = cx + DAT_142c4cfe8;
            pos.y = cy + DAT_142c4cfe8;
            pos.z = 0.0f;
            NiPoint3 rot;
            if (!(c->cellFlags & 1))
                FUN_1403a3930(c->GetLand(), pos, pos.z);
            if (!DAT_1436e9cf0 || (c->cellFlags & 1))
                c->DetermineCOCPlacement(pos, rot);
            ref->SetLocationOnReference(pos);
        }
        }
        }
        ref->DecRefCount();
    }
}
}   // namespace f4m_1403c8e70
