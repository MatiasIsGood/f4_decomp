// src/f4staging/f4blk_141150000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141151200
namespace f4m_141151200 {
extern "C" void FUN_14108bbf0(void* self, void* value);
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Writer_14113c3f0 {
    void* unk00;
    void* unk08;
    float unk10;
};

struct Buffer_14113c3f0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_141151200(Writer_14113c3f0* self, Buffer_14113c3f0* buffer)
{
    FUN_14108bbf0(buffer, self->unk00);
    FUN_14108bbf0(buffer, self->unk08);
    float value = self->unk10;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buffer->data) + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_141151200

// @f4 0x141151270
namespace f4m_141151270 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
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

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
};

// Lands a flying actor.  src: PC_PDB_2019 CombatBehaviorLand
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    float fDistance;
};

// Reads the path, the disable-action controller and the distance from a save game.  src: PC_PDB_2019 0x141151270
void CombatBehaviorLand::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
}
}   // namespace f4m_141151270

// @f4 0x141151310
namespace f4m_141151310 {
struct Cls_141151310 {
    uint8_t unk00[0x10];
    float f10;
    uint8_t unk14[0xbc];
    __m128 v0d0;
};

extern "C" bool FUN_141151310(Cls_141151310* self, Cls_141151310* other, float* pos)
{
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    __m128 p;
    p.m128_f32[0] = x;
    p.m128_f32[1] = y;
    p.m128_f32[2] = z;
    __m128 diff = _mm_sub_ps(other->v0d0, p);
    p.m128_f32[3] = 0.0f;
    float r2 = self->f10 * self->f10;
    float dx = diff.m128_f32[0];
    float dy = diff.m128_f32[1];
    float sum = dx * dx + dy * dy;
    return r2 > sum;
}
}   // namespace f4m_141151310

// @f4 0x141151e90
namespace f4m_141151e90 {
struct SaveWriter;
struct ExtraData;

struct DeferredState
{
    ExtraData* originalExtraData;
    ExtraData* updatedExtraData;
    void* originalTransform;
    void* updatedTransform;
};

void FUN_14108bbf0(SaveWriter* writer, ExtraData* extraData);
void FUN_140e8f060(void** transform, SaveWriter* writer);

void FUN_141151e90(DeferredState* state, SaveWriter* writer)
{
    FUN_14108bbf0(writer, state->originalExtraData);
    FUN_14108bbf0(writer, state->updatedExtraData);
    FUN_140e8f060(&state->originalTransform, writer);
    return FUN_140e8f060(&state->updatedTransform, writer);
}
}   // namespace f4m_141151e90

// @f4 0x141151ee0
namespace f4m_141151ee0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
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

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Attacks from a perch.  src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer WaitTimer;
    AITimer CheckTargetTimer;
};

// Reads the path, the disable-action controller and both timers from a save game.  src: PC_PDB_2019 0x141151ee0
void CombatBehaviorPerchAttack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    WaitTimer.LoadGame(apLoadGameBuffer);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141151ee0

// @f4 0x141151f80
namespace f4m_141151f80 {
// FUN_141151f80: is the target within the allowed heading cone of the actor.

struct Vec3_141151f80
{
    float x, y, z;
};

struct Actor_141151f80
{
    char pad00[0xc8];
    float heading;          // 0xc8
    char pad0cc[4];
    __m128 position;        // 0xd0
};

float FUN_141b8f780(Vec3_141151f80* v);
float FUN_1406c7d90(float a, float b);

extern float DAT_143721c38;
extern float DAT_145ad9718;

bool FUN_141151f80(void* context, Actor_141151f80* actor, Actor_141151f80* target)
{
    __m128 d = _mm_sub_ps(target->position, actor->position);
    Vec3_141151f80 delta;
    delta.x = _mm_cvtss_f32(d);
    delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
    delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
    float diff = FUN_1406c7d90(actor->heading, FUN_141b8f780(&delta));
    return (diff < 0.0f ? -diff : diff) < DAT_145ad9718 * DAT_143721c38;
}
}   // namespace f4m_141151f80
