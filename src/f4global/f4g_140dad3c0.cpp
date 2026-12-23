#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

inline void* __cdecl operator new(size_t, void* p) { return p; }
inline void __cdecl operator delete(void*, void*) {}

class TES;
class TESObjectCELL;
class TESPackage;
class AIProcess;
class ActorMover;
class bhkWorld;
class NiAVObject;
class bhkCharacterController;
class BSPathingRequest;

struct Pathing {};
struct TESObjectCELL_Access {
    uint8_t pad00[0x10];
    uint32_t flags;
};
struct bhkWorld_Access {
    uint8_t pad00[0x60];
    bhkCharacterController* character;
};
struct AIProcess_Access {
    uint8_t pad00[0xdf];
    uint8_t processLevel;
};
struct TESPackage_Access {
    uint8_t pad00[0x20];
    uint32_t flags1;
    uint8_t pad24[6];
    struct { uint16_t f2_0:11; uint16_t f2_11:3; uint16_t f2_14:1; uint16_t f2_15:1; };
    uint8_t pad2C[0x94];
    uint32_t unkC0;
};
struct PathContext_Access {
    uint8_t pad00[0x2a];
    uint16_t flags;
};

class MovementParameters {
public:
    virtual ~MovementParameters() {}
    long refCount; // 0x08
    uint32_t pad0C;
    NiPoint3 rotSpeed; // 0x10..0x18
    float unk1C; // 0x1C = 2.0f
    float unk20; // 0x20
    float unk24; // 0x24
    float unk28; // 0x28

    __forceinline MovementParameters(const NiPoint3& rot, float f1C, float f20, float f24, float f28)
        : refCount(0), rotSpeed(rot), unk1C(f1C), unk20(f20), unk24(f24), unk28(f28) {}
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

template <class T>
struct SmartPtrRef {
    T* pPtr;
    __forceinline SmartPtrRef() : pPtr(0) {}
    __forceinline SmartPtrRef(T* p) : pPtr(p) { if (pPtr) pPtr->IncRef(); }
    __forceinline SmartPtrRef(const SmartPtrRef& o) : pPtr(o.pPtr) { if (pPtr) pPtr->IncRef(); }
    __forceinline ~SmartPtrRef() { if (pPtr) pPtr->DecRef(); }
    __forceinline SmartPtrRef& operator=(T* p) {
        T* cur = pPtr;
        if (p != cur) {
            if (p) p->IncRef();
            pPtr = p;
            if (cur) cur->DecRef();
        }
        return *this;
    }
    __forceinline SmartPtrRef& operator=(const SmartPtrRef& o) {
        return (*this = o.pPtr);
    }
};

class BSPathingRequest {
public:
    virtual void Release(int flags);
    virtual uint32_t GetKind();
    long refCount; // 0x08
    uint32_t pad0C;
    BSPathingLocation locStart; // 0x10..0x40
    uint8_t unk40[0x18];
    BSPathingLocation locDest; // 0x58..0x88
    uint8_t unk88[4];
    float fSpeed; // 0x8C
    float fUnk90; // 0x90
    uint8_t unk94[0x2c];
    float fFlightRadius; // 0xC0
    float fHeight; // 0xC4
    uint8_t unkC8[0x38];
    SmartPtrRef<MovementParameters> spMovementParams; // 0x100

    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        if (_InterlockedExchangeAdd(&refCount, -1) - 1 == 0)
            Release(1);
    }
    __forceinline void SetMovementParameters(SmartPtrRef<MovementParameters> sp) {
        spMovementParams = sp;
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<class BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > virtualNodes; // 0x08..0x88
    uint8_t padNodes[8]; // aligns nodes to 0x90
    BSTArray<class BSPathingNode, BSTArrayHeapAllocator> nodes; // 0x90..0xA8
    uint8_t padA8[8];

    __forceinline void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    __forceinline void DecRef();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) uint8_t DAT_146a8d539;

struct TLSBlock {
    uint8_t unk00[0x9c0];
    uint32_t allocationContext;
    uint8_t unk9C4[0xb75];
    uint8_t crashFlag;
};

struct ScopedMemContext {
    uint32_t saved;
    __forceinline ScopedMemContext(uint32_t ctx) : saved(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    __forceinline ~ScopedMemContext() {
        DAT_146a8c9c0 = saved;
    }
};

struct EventBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Dispatch(void* first, void* second);
};
struct EventSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual EventBase* GetEvent(const BSFixedString* name);
};

struct PlayerCharacterAccess {
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

extern PlayerCharacterAccess* DAT_145aa4388; // ?pPlayer@@3V?$NiPointer@VPlayerCharacter@@@@A
extern TES* DAT_145aa4288; // ?tes@@3PEAVTES@@EA
extern int DAT_14372bb98;
extern Pathing* DAT_1458cd038; // ?pinstanceS@
extern BSFixedString DAT_146594830; // ?TypeString@IMovementSetGoal@@2VBSFixedString@@B
extern NiPoint3 DAT_143792600; // DefaultRotationSpeedMultS
// tls via __declspec(thread)

PathContext_Access* FUN_140e2a710(AIProcess_Access* process);
TESObjectCELL_Access* FUN_1400f5320(TES* tes);
void FUN_1403b10f0(TESObjectCELL_Access* cell, float& worldX, float& worldY);
bool FUN_1400f9fe0(TES* tes, const NiPoint3& point, float& height);
void FUN_140e29f80(AIProcess_Access* process, bool ignoring);
TESPackage_Access* FUN_140717660(int type);
void FUN_140718fd0(TESPackage_Access* package, int value);
void FUN_140e29120(AIProcess_Access* process);
ActorMover* FUN_140dadfb0(const Actor* actor);
bool FUN_140f21130(ActorMover* mover, SmartPtrRef<BSPathingRequest>* request);
uint32_t FUN_140795140();
void FUN_140daeec0(Actor* actor);
void FUN_140dac8e0(Actor* actor, bool value);
void FUN_140768570(Pathing* manager, BSPathingLocation* dest, const Actor* actor);
void FUN_140768690(Pathing* manager, BSPathingLocation* dest, const NiPoint3& start, TESObjectCELL* cell);
float FUN_140d875d0(const Actor* actor);
float FUN_140d875a0(const Actor* actor);
float FUN_140d87570(const Actor* actor);
BSPathingRequest* FUN_1424c1f50(BSPathingRequest* params);
BSPathingLocation& FUN_1424891f0(BSPathingLocation* dst, const BSPathingLocation& src);
void FUN_1424891c0(BSPathingLocation* loc);
BSPathingLocation* FUN_142488de0(BSPathingLocation* dst, const BSPathingLocation& src);
uint32_t FUN_140288d40(void* array, BSPathingLocation* point);
uint32_t FUN_1407990d0(void* array, BSPathingLocation* point, NiPoint3 offset);
float FUN_140d86550(const Actor* actor);
float FUN_140d866a0(const Actor* actor);
float FUN_140d864d0(const Actor* actor);
BSPathingSolution* FUN_14249c410(void* memory);
void FUN_14249c4f0(BSPathingSolution* sol);
void FUN_14249cb80(BSPathingSolution* sol, int first, int second);
void FUN_141d6d890(bhkCharacterController* character);
void FUN_141d6d8f0(bhkCharacterController* character);
void FUN_141d6d8b0(bhkCharacterController* character);
NiAVObject* FUN_140d6fd00(Actor* actor);
void FUN_141d8da30(NiAVObject* obj, int layer);
bhkWorld_Access* FUN_1403b49a0(TESObjectCELL* cell);

struct AutoPathingLocation : BSPathingLocation {
    __forceinline ~AutoPathingLocation() { FUN_1424891c0(this); }
};

__forceinline void BSPathingSolution::DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1 == 0) {
        FUN_14249c4f0(this);
        MemoryManager::Instance().Deallocate(this, false);
    }
}

__forceinline bool TestFlagBit(uint16_t flags, int bit) {
    return ((flags >> bit) & 1) != 0;
}
__forceinline bool TestFlagBit32(uint32_t flags, int bit) {
    return ((flags >> bit) & 1) != 0;
}

// src: PC_PDB_2019 0x140dad3c0
bool FUN_140dad3c0(Actor* self)
{
    bool result = false;
    AIProcess_Access* process = reinterpret_cast<AIProcess_Access*>(self->pCurrentProcess);
    if (process) {
        PathContext_Access* context = FUN_140e2a710(process);
        if (process->processLevel <= 1 && context && !TestFlagBit(context->flags, 13)) {
            result = true;

    NiPoint3 dest = DAT_145aa4388->pos;
    TESObjectCELL_Access* currentCell = FUN_1400f5320(DAT_145aa4288);
    if (currentCell)
        FUN_1403b10f0(currentCell, dest.x, dest.y);
    FUN_1400f9fe0(DAT_145aa4288, dest, dest.z);

    typedef void (*ActorV800Fn)(Actor*);
    typedef void (*ActorV7D0Fn)(Actor*, TESPackage_Access*, bool, bool, bool);
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<ActorV800Fn>(vtbl[0x800 / 8])(self);
    FUN_140e29f80(process, true);

    
    ScopedMemContext memCtx(0x6d);

    AutoPathingLocation locStart;
    AutoPathingLocation locDest;
    TESObjectCELL_Access* cell = reinterpret_cast<TESObjectCELL_Access*>(self->pParentCell);
    if (cell && TestFlagBit32(cell->flags, 13)) {
        AIProcess_Access* p = reinterpret_cast<AIProcess_Access*>(self->pCurrentProcess);
        if (p) {
            if (p->processLevel <= 1) {
                TESPackage_Access* package = FUN_140717660(0x27);
                package->f2_11 = 4; package->f2_15 = 0;
                package->flags1 |= 0x102004; package->flags1 &= 0xfffffffd;
                FUN_140718fd0(package, DAT_14372bb98);
                package->unkC0 = 0x2f;
                FUN_140e29120(reinterpret_cast<AIProcess_Access*>(self->pCurrentProcess));
                reinterpret_cast<ActorV7D0Fn>((*reinterpret_cast<void***>(self))[0x7d0 / 8])(self, package, true, true, false);
                SmartPtrRef<BSPathingRequest> currReq;
                FUN_140f21130(FUN_140dadfb0(self), &currReq);
                if (currReq.pPtr && currReq.pPtr->GetKind() == FUN_140795140())
                    FUN_140daeec0(self);
            } else {
                FUN_140dac8e0(self, true);
            }
        }
    }

    DAT_146a8c9c0 = 0x6d;
    FUN_140768570(DAT_1458cd038, &locStart, self);
    FUN_140768690(DAT_1458cd038, &locDest, dest, self->pParentCell);

    void* mpMem = ::operator new(sizeof(MovementParameters));
    MovementParameters* mpRaw;
    if (mpMem) {
        float f28 = FUN_140d875d0(self);
        float f24 = FUN_140d875a0(self);
        float f20 = FUN_140d87570(self);
        mpRaw = new (mpMem) MovementParameters(DAT_143792600, 2.0f, f20, f24, f28);
    } else {
        mpRaw = 0;
    }
    SmartPtrRef<MovementParameters> spMoveParams(mpRaw);

    BSPathingRequest* reqMem = static_cast<BSPathingRequest*>(::operator new(0x140));
    BSPathingRequest* reqRaw = reqMem ? FUN_1424c1f50(reqMem) : 0;
    SmartPtrRef<BSPathingRequest> sprequest(reqRaw);

    {
        BSPathingLocation* pLoc = &sprequest.pPtr->locStart;
        uint8_t savedClient = pLoc->uiClientData;
        FUN_1424891f0(pLoc, locStart);
        pLoc->uiClientData = savedClient;
    }
    {
        BSPathingLocation* pLoc = &sprequest.pPtr->locDest;
        uint8_t savedClient = pLoc->uiClientData;
        FUN_1424891f0(pLoc, locDest);
        pLoc->uiClientData = savedClient;
    }

    {
        BSPathingRequest* pReq = sprequest.pPtr;
        pReq->fFlightRadius = FUN_140d86550(self);
    }
    {
        BSPathingRequest* pReq = sprequest.pPtr;
        pReq->fHeight = FUN_140d866a0(self);
    }
    {
        BSPathingRequest* pReq = sprequest.pPtr;
        float radius = FUN_140d864d0(self);
        if (radius <= 0.0f)
            radius = FLT_MAX;
        pReq->fSpeed = radius;
    }
    sprequest.pPtr->fUnk90 = 1.0f;

    sprequest.pPtr->SetMovementParameters(spMoveParams);

    BSPathingSolution* solMem = static_cast<BSPathingSolution*>(::operator new(0xb0));
    BSPathingSolution* solRaw = solMem ? FUN_14249c410(solMem) : 0;
    SmartPtrRef<BSPathingSolution> sppath(solRaw);

    BSPathingLocation tmpLoc1, tmpLoc2, tmpLoc3, tmpLoc4;
    BSPathingSolution* pSol;
    pSol = sppath.pPtr; FUN_140288d40(&pSol->virtualNodes, FUN_142488de0(&tmpLoc1, locStart));
    pSol = sppath.pPtr; FUN_140288d40(&pSol->virtualNodes, FUN_142488de0(&tmpLoc2, locDest));
    FUN_14249cb80(sppath.pPtr, 0, 1);
    pSol = sppath.pPtr; FUN_1407990d0(&pSol->nodes, FUN_142488de0(&tmpLoc3, locStart), NiPoint3::ZERO);
    pSol = sppath.pPtr; FUN_1407990d0(&pSol->nodes, FUN_142488de0(&tmpLoc4, locDest), NiPoint3::ZERO);

    EventSource* evSrc = reinterpret_cast<EventSource*>(self->spMovementController.pPtr);
    EventBase* ev = evSrc->GetEvent(&DAT_146594830);
    if (ev)
        ev->Dispatch(&sppath, &sprequest);

    bhkWorld_Access* world = self->pParentCell ? FUN_1403b49a0(self->pParentCell) : 0;
    bhkCharacterController* character = 0;
    uint32_t mode = 1;
    if (DAT_146a8d539 == 0) {
        if (world) {
            character = world->character;
            if (character)
                FUN_141d6d890(character);
        }
    } else {
        mode = 2;
    }
    FUN_141d8da30(FUN_140d6fd00(self), 8);
    if (character) {
        if (mode == 0)
            FUN_141d6d8f0(character);
        else
            FUN_141d6d8b0(character);
    }

        }
    }
    return result;
}
