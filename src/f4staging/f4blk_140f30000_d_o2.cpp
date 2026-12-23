// src/f4staging/f4blk_140f30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f3d7d0
namespace f4m_140f3d7d0 {
class MovementPlannerAgentWarp;

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3d7d0(MovementPlannerAgentWarp* object)
{
}
}   // namespace f4m_140f3d7d0

// @f4 0x140f3da50
namespace f4m_140f3da50 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

// PathingRequestStopMoving::GetClassType  // src: PDB 1.10.155
extern unsigned int FUN_140798c50(void);

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void slot0() = 0;
    virtual unsigned int GetType() const = 0;
};

// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x00
};

// MovementPlannerAgentWarp  // src: PDB 1.10.155
class MovementPlannerAgentWarp
{
public:
    char pad0[0x90];
    int eState;                      // 0x90
    unsigned int uiPathFailureCount; // 0x94
    BSSpinLock Lock;                 // 0x98

    // OnNewPath  // src: PDB 1.10.155
    void OnNewPath(const PathingRequestPtr* aspRequest);
};

// Holds the warp agent's spin lock for the duration of the call.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MovementPlannerAgentWarp* self) : lock(&self->Lock) {}
};

// MovementPlannerAgentWarp::OnNewPath  // src: PDB 1.10.155
void MovementPlannerAgentWarp::OnNewPath(const PathingRequestPtr* aspRequest)
{
    LockHolder holder(this);
    FUN_1400244d0(holder.lock, nullptr);

    unsigned int requestType = aspRequest->pPtr->GetType();
    if (requestType != FUN_140798c50() && this->eState == 3)
        this->eState = 4;

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }
}
}   // namespace f4m_140f3da50

// @f4 0x140f3dae0
namespace f4m_140f3dae0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// The spin lock released by hand; the last release of the owning thread clears the owner first.
inline void ReleaseWarpLock(BSSpinLock* lock) throw()
{
    if (lock) {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// src: reasoned layout from this function: an object whose slot 1 gives a 32-bit kind
class WarpEventSource {
public:
    virtual void v00();
    virtual uint32_t GetKind();
};

// src: reasoned layout from this function: the event, its source first
struct WarpEvent {
    WarpEventSource* source;
};

uint32_t FUN_140798c50();  // the kind this agent waits for

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
class MovementPlannerAgentWarpLockView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();

    uint8_t unk08[0x90];
    BSSpinLock lock;   // 98
};

// src: reasoned (the lock held for the function, released by hand)
struct WarpLockHolder {
    BSSpinLock* lock;
};

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. Under the lock at
// +0x98, calls slot 6 when the event's source kind differs from FUN_140798c50's.
void FUN_140f3dae0(MovementPlannerAgentWarpLockView* agent, WarpEvent* event)
{
    WarpLockHolder holder;
    holder.lock = &agent->lock;
    FUN_1400244d0(holder.lock, 0);
    if (event->source->GetKind() != FUN_140798c50()) {
        agent->v06();
    }
    ReleaseWarpLock(holder.lock);
}
}   // namespace f4m_140f3dae0

// @f4 0x140f3db70
namespace f4m_140f3db70 {
void FUN_140f3db70(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x94) = 0;
}
}   // namespace f4m_140f3db70

// @f4 0x140f3db90
namespace f4m_140f3db90 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 and 11 a 32-bit value)
class WarpSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void WriteID(uint32_t value);
};

// src: reasoned layout from this function: the warp target, its ID at +0x14
struct WarpTarget {
    uint8_t unk00[0x14];
    uint32_t id;   // 14
};

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
struct MovementPlannerAgentWarpView {
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];    // 28 (a saved location)
    uint8_t unk58[0x30];    // 58 (a saved location)
    float unk88;            // 88
    uint32_t unk8C;
    WarpTarget* target;     // 90
    uint8_t unk98[0x18];
    uint32_t unkB0;         // B0
    uint32_t unkB4;         // B4
};

void FUN_14248b260(void* location, WarpSaveStream* stream);  // saves a location

// src: RTTI (slot 11 of MovementPlannerAgentWarp's vtable); the function's name is not known. Saves the locations at
// +0x28 and +0x58, the float at +0x88, the target's ID (0 without one) and the values at +0xB0 and +0xB4.
void FUN_140f3db90(MovementPlannerAgentWarpView* agent, WarpSaveStream* stream)
{
    FUN_14248b260(agent->unk28, stream);
    FUN_14248b260(agent->unk58, stream);
    stream->WriteFloat(agent->unk88);
    stream->WriteID(agent->target ? agent->target->id : 0);
    stream->WriteUInt32(agent->unkB0);
    stream->WriteUInt32(agent->unkB4);
}
}   // namespace f4m_140f3db90

// @f4 0x140f3dc20
namespace f4m_140f3dc20 {
struct EffectTransform;

struct LoadBuffer
{
    const void* const* dispatch;

    void ReadFloat(float& value)
    {
        typedef void (*Read)(LoadBuffer*, float*);
        reinterpret_cast<Read>(dispatch[1])(this, &value);
    }

    void ReadWord(uint32_t& value)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[4])(this, &value);
    }

    void ReadFormId(uint32_t& id)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[12])(this, &id);
    }
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

Form* FUN_140152c90(uint32_t id);
bool FUN_140d72760(Form* actor);
void FUN_14248b130(EffectTransform* transform, LoadBuffer* buffer);

struct EffectState
{
    template <class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }

    void LoadBase(LoadBuffer* buffer)
    {
        struct BaseState
        {
            const void* const* dispatch;
        };
        BaseState& base = FieldAt<BaseState>(0x20);
        typedef void (*Load)(BaseState*, LoadBuffer*);
        reinterpret_cast<Load>(base.dispatch[6])(&base, buffer);
    }
};

void FUN_140f3dc20(EffectState* state, LoadBuffer* buffer)
{
    state->LoadBase(buffer);
    FUN_14248b130(&state->FieldAt<EffectTransform>(0x28), buffer);
    FUN_14248b130(&state->FieldAt<EffectTransform>(0x58), buffer);
    buffer->ReadFloat(state->FieldAt<float>(0x88));

    uint32_t actorId;
    buffer->ReadFormId(actorId);
    Form* actor = FUN_140152c90(actorId);
    state->FieldAt<Form*>(0x90) = actor ? (actor->type == 0x41 ? actor : 0) : 0;

    uint32_t mode;
    buffer->ReadWord(mode);
    state->FieldAt<uint32_t>(0xb0) = mode;
    buffer->ReadWord(state->FieldAt<uint32_t>(0xb4));

    Form* owner = state->FieldAt<Form*>(0x90);
    if (owner)
        state->FieldAt<bool>(0xc1) = !FUN_140d72760(owner);
    if (state->FieldAt<uint32_t>(0xb0) == 2)
        state->FieldAt<uint32_t>(0xb0) = 1;
}
}   // namespace f4m_140f3dc20
