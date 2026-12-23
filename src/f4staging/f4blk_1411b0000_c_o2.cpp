// src/f4staging/f4blk_1411b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1411bc670
namespace f4m_1411bc670 {
extern "C" void FUN_1409b4f20(void* self);

struct RefCounted_1411bc670 {
    void* vtable;
    volatile long refCount;
};

struct Holder_1411bc670 {
    uint64_t unk00;
    RefCounted_1411bc670* ptr;
};

extern "C" void FUN_1411bc670(Holder_1411bc670* self)
{
    RefCounted_1411bc670* p = self->ptr;
    if (p != nullptr) {
        FUN_1409b4f20(p);
        RefCounted_1411bc670* q = self->ptr;
        if (q != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                typedef void (*DtorFn)(RefCounted_1411bc670*);
                DtorFn fn = reinterpret_cast<DtorFn>(vtbl[1]);
                fn(q);
            }
        }
    }
}
}   // namespace f4m_1411bc670

// @f4 0x1411bc6c0
namespace f4m_1411bc6c0 {
extern "C" void FUN_1411d5c50(void* self);
extern "C" void FUN_14108bbf0(void* self, void* value);
extern "C" void FUN_14108bd10(void* self, void* value);
extern "C" void FUN_140e8f180(void* self, void* arg);
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_1411bc6c0 {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint8_t field_20;
    uint8_t field_21;
    uint8_t field_22;
};

struct Dst_1411bc6c0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1411bc6c0(Src_1411bc6c0* src, Dst_1411bc6c0* dst)
{
    FUN_1411d5c50(src);
    FUN_14108bbf0(dst, src->field_00);
    FUN_14108bd10(dst, src->field_08);
    FUN_140e8f180(&src->field_18, dst);
    FUN_140e8f180(&src->field_1c, dst);
    FUN_140e8f060(&src->field_10, dst);

    uint32_t idx = dst->size + 1;
    uint8_t b0 = src->field_20;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b0;
    dst->size = idx;

    uint8_t b1 = src->field_21;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->field_22;
    idx += 1;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;
}
}   // namespace f4m_1411bc6c0

// @f4 0x1411bc7b0
namespace f4m_1411bc7b0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
class CombatSuppressiveFireBehavior : public CombatSharedObject {
};

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// A countdown in game time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorAccessors)
class CombatBehaviorAccessors {
};

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase : public CombatBehaviorAccessors {
};

// A context whose blackboard members follow it on the stack.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// The blackboard members of a context.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatBehaviorStaticBlackboard)
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// src: PC_PDB_2019 (CombatBehaviorContext)
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the cover behaviors.  src: PC_PDB_2019 CombatBehaviorContextCover
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// Reads the blackboard, the cover location, the suppressive fire behavior, the timers and the flags from a save game.
// src: PC_PDB_2019 0x1411bc7b0
void CombatBehaviorContextCover::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextCover>::LoadGame(apLoadGameBuffer);
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressiveFireBehavior = static_cast<CombatSuppressiveFireBehavior*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    fEnteredCoverTimeStamp.LoadGame(apLoadGameBuffer);
    fAttackedFromCoverTimeStamp.LoadGame(apLoadGameBuffer);
    UpdateTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ucAttackFromCoverFailedCount, sizeof(ucAttackFromCoverFailedCount), sizeof(ucAttackFromCoverFailedCount));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationThreatened, sizeof(bAttackLocationThreatened), sizeof(bAttackLocationThreatened));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationInvalid, sizeof(bAttackLocationInvalid), sizeof(bAttackLocationInvalid));
}
}   // namespace f4m_1411bc7b0
