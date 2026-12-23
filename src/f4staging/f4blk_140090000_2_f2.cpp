// src/f4staging/f4blk_140090000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140092240
namespace f4m_140092240 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float DAT_1458d06b0, DAT_1458d06b4, DAT_1458d06b8, DAT_1436d2870, DAT_1458d06bc, DAT_1458d06c0;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = DAT_1458d06b0;
        fFade = DAT_1458d06b4;
        fEndDistanceCap = DAT_1458d06b8;
        fShadowDepthBias = DAT_1436d2870;
        fNearClip = DAT_1458d06bc;
        fVolumetricIntensity = DAT_1458d06c0;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return fFOV == DAT_1458d06b0 && DAT_1458d06b4 == fFade && DAT_1458d06b8 == fEndDistanceCap &&
               DAT_1436d2870 == fShadowDepthBias && DAT_1458d06bc == fNearClip &&
               DAT_1458d06c0 == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightFOV(float afFOV);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092240
void ExtraDataList::SetLightFOV(float afFOV)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fFOV = afFOV;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = FUN_140080530(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afFOV != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fFOV = afFOV;
        FUN_140042fa0(this, pExtra);
    }
}
}   // namespace f4m_140092240

// @f4 0x140092460
namespace f4m_140092460 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = aContext;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
}

extern float DAT_1458d06b0;
extern float DAT_1458d06b4;
extern float DAT_1458d06b8;
extern float DAT_1436d2870;
extern float DAT_1458d06bc;
extern float DAT_1458d06c0;

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForWrite();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
};

class BSExtraData
{
public:
    BSExtraData(uint8_t acType)
        : pNext(0)
        , usFlags(0)
        , cType(acType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData()
        : BSExtraData(0x91)
        , fFOV(DAT_1458d06b0)
        , fFade(DAT_1458d06b4)
        , fEndDistanceCap(DAT_1458d06b8)
        , fShadowDepthBias(DAT_1436d2870)
        , fRadius(DAT_1458d06bc)
        , fNearClip(DAT_1458d06c0)
    {
    }

    virtual ~ExtraLightData();

    void* operator new(size_t auiSize)
    {
        return AllocateMemory(auiSize);
    }

    bool IsDefault() const
    {
        return DAT_1458d06b0 == fFOV &&
               DAT_1458d06b4 == fFade &&
               DAT_1458d06b8 == fEndDistanceCap &&
               DAT_1436d2870 == fShadowDepthBias &&
               DAT_1458d06bc == fRadius &&
               DAT_1458d06c0 == fNearClip;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fRadius;
    float fNearClip;
};

class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(uint8_t acType);

    void* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* FUN_1400436a0(uint8_t acType);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetLightFade(float afFade);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140092460
void ExtraDataList::SetLightFade(float afFade)
{
    AllocationContextScope kContext;
    kContext.Enter(0x5e);

    ExtraLightData* pLightData = static_cast<ExtraLightData*>(FUN_1400436a0(0x91));
    if (pLightData)
    {
        pLightData->fFade = afFade;
        if (pLightData->IsDefault())
        {
            BSAutoWriteLock kLock;
            kLock.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pLightData->cType);
            if (pRemoved)
                delete pRemoved;
            kLock.Leave();
        }
    }
    else if (afFade != 0.0f)
    {
        ExtraLightData* pCreated = new ExtraLightData();
        pCreated->fFade = afFade;
        AddExtra(pCreated);
    }

    kContext.Leave();
}
}   // namespace f4m_140092460

// @f4 0x1400928c0
namespace f4m_1400928c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float DAT_1458d06b0, DAT_1458d06b4, DAT_1458d06b8, DAT_1436d2870, DAT_1458d06bc, DAT_1458d06c0;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = DAT_1458d06b0;
        fFade = DAT_1458d06b4;
        fEndDistanceCap = DAT_1458d06b8;
        fShadowDepthBias = DAT_1436d2870;
        fNearClip = DAT_1458d06bc;
        fVolumetricIntensity = DAT_1458d06c0;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return DAT_1458d06b0 == fFOV && DAT_1458d06b4 == fFade && DAT_1458d06b8 == fEndDistanceCap &&
               DAT_1436d2870 == fShadowDepthBias && DAT_1458d06bc == fNearClip &&
               DAT_1458d06c0 == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightShadowDepthBias(float afShadowDepthBias);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x1400928c0
void ExtraDataList::SetLightShadowDepthBias(float afShadowDepthBias)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fShadowDepthBias = afShadowDepthBias;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = FUN_140080530(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afShadowDepthBias != 1.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fShadowDepthBias = afShadowDepthBias;
        FUN_140042fa0(this, pExtra);
    }
}
}   // namespace f4m_1400928c0

// @f4 0x140092af0
namespace f4m_140092af0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

extern float DAT_1458d06b0;
extern float DAT_1458d06b4;
extern float DAT_1458d06b8;
extern float DAT_1436d2870;
extern float DAT_1458d06bc;
extern float DAT_1458d06c0;

void FUN_141b0f450(char* buffer, uint32_t* initFence);

struct ThreadMemoryContextScope {
    int32_t previousContext;

    void Enter(int32_t context) {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previousContext;
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockWord;
};

struct WriteLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& lock) {
        pLock = &lock;
        pLock->LockForWrite();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

class BSExtraData {
public:
    virtual void Release(uint32_t flags);

    BSExtraData(uint8_t type) : pNext(0), usPad10(0), cType(type) {}

    BSExtraData* pNext;
    uint16_t usPad10;
    uint8_t cType;
    uint8_t cPad13;
    uint32_t uiPad14;
};

class ExtraLightData : public BSExtraData {
public:
    virtual void Release(uint32_t flags);

    ExtraLightData() : BSExtraData(0x91) {}

    float fField18;
    float fField1C;
    float fField20;
    float fField24;
    float fSpotNearClip;
    float fField2C;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetLightSpotNearClip(float afSpotNearClip);

    uint64_t refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);

// src: PC_PDB_2019 0x140092af0
void ExtraDataList::SetLightSpotNearClip(float afSpotNearClip) {
    ThreadMemoryContextScope memScope;
    memScope.Enter(0x5e);

    ExtraLightData* pExtra = static_cast<ExtraLightData*>(FUN_1400436a0(this, 0x91));
    if (pExtra) {
        pExtra->fSpotNearClip = afSpotNearClip;
        if (DAT_1458d06b0 == pExtra->fField18 &&
            DAT_1458d06b4 == pExtra->fField1C &&
            DAT_1458d06b8 == pExtra->fField20 &&
            DAT_1436d2870 == pExtra->fField24 &&
            DAT_1458d06bc == afSpotNearClip &&
            DAT_1458d06c0 == pExtra->fField2C)
        {
            WriteLockGuard lockGuard;
            lockGuard.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->cType);
            if (pRemoved) {
                pRemoved->Release(1);
            }
            lockGuard.Leave();
        }
    } else if (afSpotNearClip != 0.0f) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(ExtraLightData), 0, false);
        ExtraLightData* pNew;
        if (pMem) {
            pNew = new (pMem) ExtraLightData();
            pNew->fField18 = DAT_1458d06b0;
            pNew->fField1C = DAT_1458d06b4;
            pNew->fField20 = DAT_1458d06b8;
            pNew->fField24 = DAT_1436d2870;
            pNew->fSpotNearClip = DAT_1458d06bc;
            pNew->fField2C = DAT_1458d06c0;
        } else {
            pNew = 0;
        }
        pNew->fSpotNearClip = afSpotNearClip;
        AddExtra(pNew);
    }

    memScope.Leave();
}
}   // namespace f4m_140092af0
