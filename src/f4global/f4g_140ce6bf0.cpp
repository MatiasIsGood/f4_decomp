#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() { return _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& ptr);
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    float fStrength;           // 0x10 (name a guess)
    unsigned int uiUnknown14;  // meaning unknown
    uint64_t uiUnknown18;      // meaning unknown
    unsigned int uiUnknown20;  // meaning unknown
    unsigned int uiFlags;      // 0x24 (name a guess); bit 0 keeps the modifier on revert
};

typedef NiPointer<ImageSpaceModifierInstance> ImageSpaceModifierInstancePtr;

// The game's BSSimpleList<T>::Remove (out-of-line copy 0x1403986c0) and destructor (0x140106170).
template <>
class BSSimpleList<ImageSpaceModifierInstancePtr>
{
public:
    ~BSSimpleList();

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void Remove(const ImageSpaceModifierInstancePtr& item, void (*pfnCallback)(BSSimpleList*, void*) = 0, void* pData = 0)
    {
        if (!item)
            return;
        if (IsEmpty())
            return;
        BSSimpleList* pCur = this;
        BSSimpleList* pPrev = this;
        while (pCur && pCur->m_item != item)
        {
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            BSSimpleList* pNext = m_pkNext;
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = 0;
                if (pfnCallback)
                    pfnCallback(pNext, pData);
                else
                    delete pNext;
            }
            else
            {
                m_item = 0;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = 0;
            if (pfnCallback)
                pfnCallback(pCur, pData);
            else
                delete pCur;
        }
    }

    ImageSpaceModifierInstancePtr m_item;
    BSSimpleList* m_pkNext;
};

class TESWorldSpace;
class TESObjectCELL;
class Sky;

// Layout from PC_PDB_2019, declared up to listActiveImageSpaceModifiers.
class TES
{
public:
    void* pEventSinkVtblA;              // 0x00 BSTEventSink<StreamOpenedEvent> base
    void* pEventSinkVtblB;              // 0x08 BSTEventSink<PositionPlayerEvent> base
    void* pGridDistantA;
    void* pGridCellA;
    void* pObjRoot;
    void* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<ImageSpaceModifierInstancePtr> listActiveImageSpaceModifiers;   // 0xA0
};

extern TES* DAT_145aa4288;   // TES singleton

class BSParticleSystemManager
{
public:
    void ClearAllParticles();
};

extern BSParticleSystemManager* DAT_14609a030;   // BSParticleSystemManager singleton

class ScreenSplatter
{
public:
    static void Clear();
};

namespace NVFlex
{
    void Reset();
}

class BGSSaveLoadGlobalData
{
protected:
    static void RevertEffects();
};

// src: PC_PDB_2019 0x140ce6bf0
void BGSSaveLoadGlobalData::RevertEffects()
{
    ScreenSplatter::Clear();
    DAT_14609a030->ClearAllParticles();
    NVFlex::Reset();

    BSSimpleList<ImageSpaceModifierInstancePtr>* pIter = &DAT_145aa4288->listActiveImageSpaceModifiers;
    while (pIter)
    {
        ImageSpaceModifierInstance* pModifier = pIter->m_item;
        if (pModifier && !(pModifier->uiFlags & 1))
        {
            ImageSpaceModifierInstancePtr spModifier = pModifier;
            pIter->Remove(spModifier);
        }
        else
        {
            if (pModifier)
                pModifier->fStrength = 0.0f;
            pIter = pIter->m_pkNext;
        }
    }
}
