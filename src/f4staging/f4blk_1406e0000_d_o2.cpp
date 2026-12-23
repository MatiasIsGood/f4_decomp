// src/f4staging/f4blk_1406e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406edda0
namespace f4m_1406edda0 {
extern __declspec(thread) int DAT_146a8c9c0;   // thread-local memory context tag
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const float DAT_142c48d68;

struct Actor;
struct TESObjectREFR;

// src: PDB 1.10.155
struct BGSProcessParams { Actor* rProcessingActor; };
// src: PDB 1.10.155
struct BGSProcessContext { BGSProcessParams* rParams; };

// src: PDB 1.10.155
struct Actor {
    void** vtable;                  // 0x00
    char pad0[0x130 - 8];
    uint32_t nFlyState;             // 0x130
};

// src: PDB 1.10.155
struct TESObjectREFR {
    void** vtable;                  // 0x00
    char pad0[0xb8 - 8];
    void* pParentCell;              // 0xb8
    char pad1[0xd0 - 0xc0];
    struct NiPoint3 { float x, y, z; } Location;  // 0xd0
};

// src: PDB 1.10.155
struct PathingRequest {
    void** vtable;                  // 0x00
    volatile long refCount;         // 0x08
    char pad0[0x83 - 0xc];
    uint8_t goalFlags;              // 0x83
};
// src: PDB 1.10.155
struct PathingRequestFly {
    void** vtable;                  // 0x00
    volatile long refCount;         // 0x08
    char pad0[0x140 - 0xc];
    uint32_t hRef;                  // 0x140
};

// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr { PathingRequest* pPtr; };

// The vtable tail holding the DoesFloat virtual.  // src: reasoned
struct ActorVTable {
    char pad0[0x2d0];
    bool (*DoesFloat)(void*);
};

typedef void (__fastcall* RequestDtor)(PathingRequest*, int);



extern void FUN_141b0f450(void* pool, void* fence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* pool, uint64_t size, unsigned align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_140792510(void* mem);                       // PathingRequestFly::PathingRequestFly  // src: PDB 1.10.155
extern void* FUN_14077b570(void* mem);                       // PathingRequest::PathingRequest  // src: PDB 1.10.155
extern void* FUN_140411410(void* actor, void* out);          // TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern void* FUN_14040f290(TESObjectREFR* refr);             // TESObjectREFR::GetWorldspace  // src: PDB 1.10.155
extern void FUN_140daf050(Actor* actor, PathingRequestPtr* request, void* location,
                          void* cell, void* world, float radius, void* avoid, bool flag);  // Actor::BuildRequest  // src: PDB 1.10.155
extern bool FUN_14040ee40(TESObjectREFR* refr);              // TESObjectREFR::IsMarker  // src: PDB 1.10.155

void FUN_1406edda0(void* self, BGSProcessContext* context, TESObjectREFR* refr,
                   float patrolRadius, PathingRequestPtr* spRequest)
{
    struct TagSave { int value; } savedTag;
    savedTag.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;
    float radius = patrolRadius;
    Actor* actor = context->rParams->rProcessingActor;
    PathingRequestPtr* sp = spRequest;

    unsigned flyState = (actor->nFlyState >> 14) & 7;
    if (flyState != 0 && flyState != 5)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x160, 0, false);
        PathingRequestFly* fly;
        if (mem != nullptr)
        {
            fly = (PathingRequestFly*)FUN_140792510(mem);
            if (fly != nullptr)
                _InterlockedIncrement(&fly->refCount);
        }
        else
            fly = nullptr;

        uint32_t handleBits;
        uint32_t* handle = (uint32_t*)FUN_140411410(actor, &handleBits);
        fly->hRef = *handle;

        PathingRequest* previous = sp->pPtr;
        _InterlockedIncrement(&fly->refCount);
        sp->pPtr = (PathingRequest*)fly;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((RequestDtor)previous->vtable[0])(previous, 1);

        int remaining = _InterlockedDecrement(&fly->refCount);
        radius = DAT_142c48d68;
        if (remaining == 0)
            ((RequestDtor)fly->vtable[0])((PathingRequest*)fly, 1);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x140, 0, false);
        PathingRequest* request;
        if (mem != nullptr)
            request = (PathingRequest*)FUN_14077b570(mem);
        else
            request = nullptr;

        PathingRequest* previous = sp->pPtr;
        if (request != previous)
        {
            if (request != nullptr)
                _InterlockedIncrement(&request->refCount);
            sp->pPtr = request;
            if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                ((RequestDtor)previous->vtable[0])(previous, 1);
        }
    }

    PathingRequestPtr local;
    local.pPtr = sp->pPtr;
    if (local.pPtr != nullptr)
        _InterlockedIncrement(&local.pPtr->refCount);

    void* parentCell = refr->pParentCell;
    void* worldSpace = FUN_14040f290(refr);
    FUN_140daf050(actor, &local, &refr->Location, parentCell, worldSpace, radius, nullptr, false);

    PathingRequest* localRequest = local.pPtr;
    if (localRequest != nullptr && _InterlockedDecrement(&localRequest->refCount) == 0)
        ((RequestDtor)localRequest->vtable[0])(localRequest, 1);

    PathingRequest* finalRequest = sp->pPtr;
    bool isMarker = FUN_14040ee40(refr);
    finalRequest->goalFlags &= 0xfc;
    finalRequest->goalFlags |= isMarker ? 1 : 2;

    ActorVTable* actorVt = *(ActorVTable**)actor;
    if (actorVt->DoesFloat(actor))
    {
        ActorVTable* refrVt = *(ActorVTable**)refr;
        if (refrVt->DoesFloat(refr))
            sp->pPtr->goalFlags |= 0x10;
    }

    DAT_146a8c9c0 = savedTag.value;
}
}   // namespace f4m_1406edda0
