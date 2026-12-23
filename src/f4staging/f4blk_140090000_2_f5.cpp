// src/f4staging/f4blk_140090000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140092690
namespace f4m_140092690 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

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
    static void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }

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
    void SetLightEndDistanceCap(float afEndDistanceCap);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092690
void ExtraDataList::SetLightEndDistanceCap(float afEndDistanceCap)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fEndDistanceCap = afEndDistanceCap;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = FUN_140080530(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afEndDistanceCap != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fEndDistanceCap = afEndDistanceCap;
        FUN_140042fa0(this, pExtra);
    }
}
}   // namespace f4m_140092690

// @f4 0x140092d20
namespace f4m_140092d20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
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
    void SetLightVolumetricIntensity(float afVolumetricIntensity);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092d20
void ExtraDataList::SetLightVolumetricIntensity(float afVolumetricIntensity)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = FUN_140080530(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afVolumetricIntensity != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        FUN_140042fa0(this, pExtra);
    }
}
}   // namespace f4m_140092d20
