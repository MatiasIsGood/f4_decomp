#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include <intrin.h>

typedef int COMMAND_TYPE;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern TESPackage* DAT_1459dba98;
extern unsigned char DAT_145ad3b60[];
extern unsigned int DAT_1438cce04;
extern float DAT_142c48d60;

class TESPackage : public TESForm {
public:
    unsigned int flags20;
};

class BGSPackageDataList {};

class ActorPackageData {
public:
    virtual ~ActorPackageData();
    BGSPackageDataList dataList;
};

class ActorMover {
public:
    void ClearPath() throw();
};

class MovementData {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4() throw();
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC() throw();
    virtual void v1();
    virtual void v2();
    virtual MovementData* v3(void*) throw();
    virtual void v4();
    volatile long refCount;
    MovementControllerNPC* IncRef() throw() {
        _InterlockedIncrement(&refCount);
        return this;
    }
};

struct MemoryContext {
    unsigned int saved;
    MemoryContext(unsigned int c) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = saved; }
};

struct ActorValueSingleton {
    void* entries[0x4f];
    ActorValueInfo* commandedActor;
};

struct Handle {
    unsigned int iBits;
    Handle() throw() {}
    Handle(const Handle& rhs) throw() : iBits(rhs.iBits) {}
};

struct OwnerVtbl {
    void* pad[9];
    void (*SetActorValue)(ActorValueOwner*, const ActorValueInfo&, float) throw();
};

struct ActorVtbl {
    void* pad[250];
    void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool) throw();
};

void* FUN_140e29120(AIProcess*) throw();
void FUN_140d892e0(Actor*, bool) throw();
void FUN_140e2a670(AIProcess*, Actor&) throw();
void FUN_140e3b070(AIProcess*, TESPackage*) throw();
void* FUN_140411410(TESObjectREFR*, void*) throw();
void FUN_140e2a2a0(AIProcess*, Actor*, void*) throw();
bool FUN_140e358c0(AIProcess*, Actor&, bool, bool) throw();
void FUN_140e3b0d0(AIProcess*, COMMAND_TYPE) throw();
void FUN_140e39090(AIProcess*, bool) throw();
ActorValueSingleton& FUN_14006b1f0() throw();
extern "C" void FUN_14000a8a0(void*, TESObjectREFR*) throw();
void FUN_1406a7740(BGSPackageDataList*, int, int, void*) throw();
ActorMover* FUN_140dadfb0(const Actor*) throw();

void FUN_140d82300(Actor* self, TESObjectREFR* apRef, COMMAND_TYPE aeType) throw()
{
    MemoryContext context(0x6d);
    TESPackage* pPackage = DAT_1459dba98;
    if (pPackage != 0)
    {
        MovementControllerNPC* sp = self->spMovementController.pPtr ? self->spMovementController.pPtr->IncRef() : 0;
        if (sp != 0)
        {
            MovementData* pData = sp->v3(DAT_145ad3b60);
            if (pData != 0)
                pData->d4();
        }

        FUN_140e29120(self->pCurrentProcess);
        FUN_140d892e0(self, false);
        FUN_140e2a670(self->pCurrentProcess, *self);

        (*(ActorVtbl**)self)->PutCreatedPackage(self, pPackage, false, true, false);

        FUN_140e3b070(self->pCurrentProcess, pPackage);

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
        void* hHandle = FUN_140411410(apRef, &hTarget);
        FUN_140e2a2a0(self->pCurrentProcess, self, hHandle);

        FUN_140e358c0(self->pCurrentProcess, *self, false, true);
        FUN_140e3b0d0(self->pCurrentProcess, aeType);
        FUN_140e39090(self->pCurrentProcess, true);

        ActorValueSingleton& av = FUN_14006b1f0();
        OwnerVtbl* vtbl = *(OwnerVtbl**)(ActorValueOwner*)self;
        ActorValueInfo* pInfo = av.commandedActor;
        if (aeType == 7)
            vtbl->SetActorValue(self, *pInfo, DAT_142c48d60);
        else
            vtbl->SetActorValue(self, *pInfo, 0.0f);

        if (self->nWeaponState != 0)
            pPackage->flags20 |= 0x800000;
        else
            pPackage->flags20 &= ~0x800000;

        ActorPackageData* pDataList = self->pCurrentProcess->CurrentPackage.pData;
        if (pDataList != 0)
        {
            BGSPackageDataList* pEntry = &pDataList->dataList;
            Handle hRemap;
            if (apRef != 0 && (apRef->m_uiRefCount & 0x3ff) == 0)
                hRemap.iBits = DAT_1438cce04;
            else
                FUN_14000a8a0(&hRemap, apRef);
            FUN_1406a7740(pEntry, 5, 5, &hRemap);
        }

        {
            MemoryContext innerContext(0x4a);
            FUN_140dadfb0(self)->ClearPath();
        }
        if (sp && _InterlockedDecrement(&sp->refCount) == 0)
            delete sp;
    }
}