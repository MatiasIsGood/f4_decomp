// src/f4staging/f4blk_140050000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1400590e0
namespace f4m_1400590e0 {
class NiAVObject : public NiRefObject {};
class hknpLinearSurfaceVelocity : public hkReferencedObject {};

class TESObjectREFR;
struct ReferenceVTable {
    void* slotsBeforeGet3D[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};
class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
private:
    const ReferenceVTable* vtable;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : object(0), boneIndex(-1) {}
    ~BSFlattenedBoneRef() { if (object) object->DecRefCount(); }
    NiAVObject* object;
    int boneIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

namespace BGSConveyorBelt {
enum Errors { Success = 1, NoSurfaceVelocity = 5 };
class ConveyorBelt {
public:
    Errors Remove(TESObjectREFR& arReference);
private:
    unsigned char initAction[16];
    hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
    BSFixedString Target;
    hkVector4f LinVelLS;
    bool On, Reverse;
};
}

// BSVisit::TraverseScenegraphNPCollision specialized for Remove's visitor.
struct ClearSurfaceVelocity { BGSConveyorBelt::ConveyorBelt* belt; };
namespace BSVisit { enum BSVisitControl : int; }
extern "C" BSVisit::BSVisitControl FUN_140057e70(NiAVObject*, const ClearSurfaceVelocity&);

// src: PC_PDB_2019 0x1400590e0
BGSConveyorBelt::Errors BGSConveyorBelt::ConveyorBelt::Remove(TESObjectREFR& arReference)
{
    // Q14: Keep one result through the surface-velocity cleanup.
    Errors result = NoSurfaceVelocity;
    if (spSurfVel) {
        if (NiAVObject* root = arReference.Get3D()) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData)) {
                ClearSurfaceVelocity visitor = { this };
                FUN_140057e70(refData.object, visitor);
            }
        }
        spSurfVel = 0;
        result = Success;
    }
    return result;
}
}   // namespace f4m_1400590e0

// @f4 0x140059c20
namespace f4m_140059c20 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Sub20 {
    uint8_t unk00[0x20];
    __m128 vec20;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0059c20 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* FUN_140080680(void* sub, uint8_t key);
extern Sub20* FUN_140044b40(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140059c20
bool fn_140059c20(Obj0059c20* self, __m128* outVec) {
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x16);
    }
    if (e) {
        Sub20* s = FUN_140044b40(e, 1);
        if (s) {
            *outVec = s->vec20;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059c20

// @f4 0x140059df0
namespace f4m_140059df0 {
struct BSReadWriteLock_140059df0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140059df0
{
    explicit BSAutoWriteLock_140059df0(BSReadWriteLock_140059df0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140059df0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140059df0* lock;
};

struct Result_140059df0
{
    char pad00[0x30];
    uint8_t flag;               // 0x30
};

struct Table_140059df0
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_140059df0 lock;     // 0x20
};

struct Found_140059df0;
Found_140059df0* FUN_140080680(void* entries, uint8_t kind);
Result_140059df0* FUN_140044b40(Found_140059df0* found, int arg);

struct Owner_140059df0
{
    char pad00[0x100];
    Table_140059df0* table;     // 0x100

    bool FUN_140059df0();
};

bool Owner_140059df0::FUN_140059df0()
{
    Table_140059df0* t = table;
    Found_140059df0* found;
    {
        BSAutoWriteLock_140059df0 guard(&t->lock);
        found = FUN_140080680(t->entries, 0x16);
    }
    if (found)
    {
        Result_140059df0* r = FUN_140044b40(found, 1);
        if (r && r->flag)
            return true;
    }
    return false;
}
}   // namespace f4m_140059df0
