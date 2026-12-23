// src/f4staging/f4blk_140470000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14047bbd0
namespace f4m_14047bbd0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj47bbd0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* FUN_140080680(void* sub, uint8_t key);
extern bool FUN_1400b9160(void* e);

// src: PC_PDB_2019 0x14047bbd0
bool fn_14047bbd0(Obj47bbd0* self) {
    ScopedReadLock outerGuard(&self->inner100->lock20);
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock innerGuard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x12);
    }
    return e && FUN_1400b9160(e);
}
}   // namespace f4m_14047bbd0

// @f4 0x14047bc70
namespace f4m_14047bc70 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct SubE0 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Obj47bc70 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner100* inner100;
};

extern void* FUN_140080680(void* sub, uint8_t key);
extern bool FUN_1400b9170(void* e1, uint32_t val);
extern bool FUN_1400b9400(void* e2, uint32_t val);

// src: PC_PDB_2019 0x14047bc70
bool fn_14047bc70(Obj47bc70* self, uint32_t val, uint8_t flag) {
    ScopedReadLock outerGuard(&self->inner100->lock20);
    bool ok = false;
    Inner100* i1 = self->inner100;
    void* e1;
    {
        ScopedReadLock g1(&i1->lock20);
        e1 = FUN_140080680(i1->sub8, 0x12);
    }
    Inner100* i2 = self->inner100;
    void* e2;
    {
        ScopedReadLock g2(&i2->lock20);
        e2 = FUN_140080680(i2->sub8, 0x7e);
    }
    if (e1) {
        SubE0* sub = self->subE0;
        if (sub && (sub->b1a == 0x2a || sub->b1a == 0x37)) {
            ok = FUN_1400b9170(e1, val);
        }
    }
    if (e2 && !ok && !flag) {
        ok = FUN_1400b9400(e2, val);
    }
    return ok;
}
}   // namespace f4m_14047bc70

// @f4 0x14047bd90
namespace f4m_14047bd90 {
struct BSReadWriteLock {
    uint8_t unk[8];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* lock;
    ScopedReadLock(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ScopedReadLock() { if (lock) FUN_141b10bf0(lock); }
};

struct SubE0 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Inner47bd90 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj47bd90 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner47bd90* inner100;
};

extern uint32_t DAT_1438cce04;
extern void* FUN_140080680(void* sub, uint8_t key);
extern uint32_t* FUN_1400b9330(void* e, uint32_t* tmp, uint32_t arg3);
extern uint32_t* FUN_1400b96a0(void* e, uint32_t* tmp, uint32_t arg3);

// src: PC_PDB_2019 0x14047bd90
uint32_t* fn_14047bd90(Obj47bd90* self, uint32_t* pOut, uint32_t arg3, uint8_t arg4) {
    ScopedReadLock guard(&self->inner100->lock20);
    void* e1;
    {
        Inner47bd90* in1 = self->inner100;
        *pOut = 0;
        ScopedReadLock g1(&in1->lock20);
        e1 = FUN_140080680(in1->sub8, 0x12);
    }
    void* e2;
    {
        Inner47bd90* in2 = self->inner100;
        ScopedReadLock g2(&in2->lock20);
        e2 = FUN_140080680(in2->sub8, 0x7e);
    }
    if (e1 && self->subE0 && (self->subE0->b1a == 0x2a || self->subE0->b1a == 0x37)) {
        uint32_t tmp;
        *pOut = *FUN_1400b9330(e1, &tmp, arg3);
    }
    if (e2 && *pOut == DAT_1438cce04 && !arg4) {
        uint32_t tmp;
        *pOut = *FUN_1400b96a0(e2, &tmp, arg3);
    }
    return pOut;
}
}   // namespace f4m_14047bd90

// @f4 0x14047bec0
namespace f4m_14047bec0 {
class BSExtraData;
class Actor;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVTable;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddExtraLocked(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        ExtraData.AddExtra(apExtra);
    }
    // ExtraDataList::GetExtraData.
    BSExtraData* FUN_1400436a0(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (ExtraUsedMarkers)
class ExtraUsedMarkers : public BSExtraData
{
public:
    ExtraUsedMarkers();
    bool GetMarkerUsed(unsigned int auiIndex) const;
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex) const;
    void SetMarkerUsed(unsigned int auiIndex, Actor& arActor, bool abVal);

    char pad008[0x28];
};

// src: PC_PDB_2019 (ExtraReservedMarkers)
class ExtraReservedMarkers : public BSExtraData
{
public:
    ExtraReservedMarkers();
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiIndex) const;
    void SetMarkerReserved(unsigned int auiIndex, Actor* apActor, bool abVal);

    char pad008[0x28];
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations);

    char pad008[0x18];
    void* pHandleVTable;
    unsigned int uiRefCount;
    char pad02C[0xd4];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// The form part of an actor that precedes its handle object.
class ActorFormPart
{
public:
    virtual ~ActorFormPart();

    char pad008[0x18];
};

// src: PC_PDB_2019 (Actor)
class Actor : public ActorFormPart, public BSHandleRefObject
{
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// The player.
extern Actor* DAT_1459d6fd0;

// Resolves an actor handle into a smart pointer.
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& aHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x14047bec0
bool TESObjectREFR::SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations)
{
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    bool bResult = true;
    AddChange(0x80000000);
    ExtraUsedMarkers* pUsed = static_cast<ExtraUsedMarkers*>(spExtraList->GetByType(0x12));
    bool bWasUsed = pUsed && pUsed->GetMarkerUsed(aiMarkerIndex);
    if (abVal && !pUsed)
    {
        pUsed = new ExtraUsedMarkers;
        spExtraList->AddExtraLocked(pUsed);
    }
    if (pUsed)
    {
        if (!abIgnoreReservations)
        {
            ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->GetByType(0x7e));
            NiPointer<Actor> spreserver = LookupActorByHandle(pReserved->GetMarkerReserver(aiMarkerIndex));
            bResult = !(spreserver && spreserver != &arActor);
        }
        if (bResult)
        {
            NiPointer<Actor> spuser = LookupActorByHandle(pUsed->GetMarkerUser(aiMarkerIndex));
            if (spuser && spuser != &arActor)
            {
                bResult = false;
            }
            else
            {
                bResult = true;
                pUsed->SetMarkerUsed(aiMarkerIndex, arActor, abVal);
            }
        }
    }
    if (bResult && &arActor != DAT_1459d6fd0 && !abVal && bWasUsed)
    {
        ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->FUN_1400436a0(0x7e));
        if (pReserved)
            pReserved->SetMarkerReserved(aiMarkerIndex, &arActor, false);
    }
    return bResult;
}
}   // namespace f4m_14047bec0
