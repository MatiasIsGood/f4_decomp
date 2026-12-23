// src/f4staging/f4blk_140470000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14047c180
namespace f4m_14047c180 {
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
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex) const;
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

    bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting);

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

    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&kHandleRefObject.uiRefCount); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char pad000[0x20];
    BSHandleRefObject kHandleRefObject;
};

// Resolves an actor handle into a smart pointer.
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& aHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x14047c180
bool TESObjectREFR::SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting)
{
    bool bResult = true;
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    AddChange(0x80000000);
    if (apActor && abVal)
    {
        ExtraUsedMarkers* pUsed = static_cast<ExtraUsedMarkers*>(spExtraList->GetByType(0x12));
        if (pUsed)
        {
            NiPointer<Actor> spuser = LookupActorByHandle(pUsed->GetMarkerUser(aiMarkerIndex));
            bResult = !(spuser && spuser != apActor && !abAllowOverwriting);
        }
    }
    if (bResult)
    {
        ExtraReservedMarkers* pReserved = static_cast<ExtraReservedMarkers*>(spExtraList->GetByType(0x7e));
        if (abVal && !pReserved)
        {
            pReserved = new ExtraReservedMarkers;
            spExtraList->AddExtra(pReserved);
        }
        if (pReserved)
        {
            if (!abAllowOverwriting)
            {
                NiPointer<Actor> spprevUser = LookupActorByHandle(pReserved->GetMarkerReserver(aiMarkerIndex));
                bResult = !(spprevUser && spprevUser != apActor);
            }
            if (bResult)
                pReserved->SetMarkerReserved(aiMarkerIndex, apActor, abVal);
        }
    }
    return bResult;
}
}   // namespace f4m_14047c180

// @f4 0x14047c640
namespace f4m_14047c640 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_14047c640 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68(uint32_t flag);
    uint8_t unk08[0xf8];
    uint8_t* ptr100;
};

extern "C" {
int32_t FUN_14047c410(Obj_14047c640* self, void* arg2, bool arg3);
void FUN_14047bec0(Obj_14047c640* self, int32_t idx, void* arg2, bool arg4, bool arg5);
}

int32_t FUN_14047c640(Obj_14047c640* self, void* arg2, bool arg3) {
    AutoWriteLock guard(reinterpret_cast<BSReadWriteLock*>(self->ptr100 + 0x20));
    self->v68(0x80000000u);
    int32_t idx = FUN_14047c410(self, arg2, arg3);
    if (idx != -1) {
        FUN_14047bec0(self, idx, arg2, true, true);
    }
    return idx;
}
}   // namespace f4m_14047c640

// @f4 0x14047c6e0
namespace f4m_14047c6e0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_14047c6e0 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68(uint32_t flag);
    uint8_t unk08[0xf8];
    uint8_t* ptr100;
};

extern "C" {
int32_t FUN_14047c410(Obj_14047c6e0* self, void* arg2, bool arg3);
void FUN_14047c180(Obj_14047c6e0* self, int32_t idx, void* arg2, bool arg4, bool arg5);
}

int32_t FUN_14047c6e0(Obj_14047c6e0* self, void* arg2, bool arg3) {
    AutoWriteLock guard(reinterpret_cast<BSReadWriteLock*>(self->ptr100 + 0x20));
    self->v68(0x80000000u);
    int32_t idx = FUN_14047c410(self, arg2, arg3);
    if (idx != -1) {
        FUN_14047c180(self, idx, arg2, true, false);
    }
    return idx;
}
}   // namespace f4m_14047c6e0

// @f4 0x14047ca00
namespace f4m_14047ca00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE : uint8_t { kExtraRadioData = 0x64 };

class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    static void operator delete(void* memory) throw()
    {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE extraType) : next(nullptr), flags(0), type(extraType) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

struct RADIO_DATA {
    RADIO_DATA() : station(0.0f), radius(0.0f), staticPercentage(0.0f), flags(0) {}

    float station;
    float radius;
    float staticPercentage;
    union {
        bool useEmitterLocation;
        uint32_t flags;
    };
};

class ExtraRadioData : public BSExtraData {
public:
    ExtraRadioData() : BSExtraData(kExtraRadioData), data() {}
    virtual ~ExtraRadioData();

    RADIO_DATA data;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* AddExtra(BSExtraData* entry);
    bool RemoveExtra(uint8_t type);

private:
    char listData[0x18];
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(uint8_t type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.GetExtraData(type);
    }

    BSExtraData* AddExtra(BSExtraData* entry)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extraDataLock);
        return extraData.AddExtra(entry);
    }

    bool RemoveExtra(uint8_t type)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extraDataLock);
        return extraData.RemoveExtra(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class TESObjectREFR {
public:
    void SetRadioStation(float frequency);

private:
    char precedingExtraList[0x100];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x14047ca00
void TESObjectREFR::SetRadioStation(float frequency)
{
    ExtraRadioData* radioData = static_cast<ExtraRadioData*>(extraList->GetExtraData(kExtraRadioData));
    if (frequency > 0.0f) {
        if (!radioData) {
            radioData = new ExtraRadioData;
            extraList->AddExtra(radioData);
        }
        radioData->data.station = frequency;
    } else if (radioData) {
        extraList->RemoveExtra(kExtraRadioData);
    }
}
}   // namespace f4m_14047ca00

// @f4 0x14047ce40
namespace f4m_14047ce40 {
struct BSReadWriteLock_14047ce40
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_14047ce40
{
    explicit BSAutoWriteLock_14047ce40(BSReadWriteLock_14047ce40* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_14047ce40() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_14047ce40* lock;
};

struct Found_14047ce40
{
    char pad00[0x1c];
    float value;                // 0x1c
};

struct Table_14047ce40
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_14047ce40 lock;     // 0x20
};

extern const float DAT_142c4b1f0;
Found_14047ce40* FUN_140080680(void* entries, uint8_t kind);

struct Owner_14047ce40
{
    char pad00[0x100];
    Table_14047ce40* table;     // 0x100

    float FUN_14047ce40();
};

float Owner_14047ce40::FUN_14047ce40()
{
    Table_14047ce40* t = table;
    Found_14047ce40* found;
    {
        BSAutoWriteLock_14047ce40 guard(&t->lock);
        found = FUN_140080680(t->entries, 0x64);
    }
    if (found)
        return found->value;
    return DAT_142c4b1f0;
}
}   // namespace f4m_14047ce40
