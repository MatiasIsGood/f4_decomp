#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's heap operators, which the game's code inlines.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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

class NiObject : public NiRefObject
{
public:
    NiObject* Clone();
};

class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

class TES
{
public:
    // src: PC_PDB_2019 (TES::ParticleObjectCache, 0x18 bytes)
    struct ParticleObjectCache
    {
        ParticleObjectCache() : pspClones(0), pNext(0) {}
        ~ParticleObjectCache();

        NiPointer<NiAVObject> spModel;       // 0x00
        NiPointer<NiAVObject>* pspClones;    // 0x08
        ParticleObjectCache* pNext;          // 0x10
    };

    void AddTemporaryParticleObjectToCache(NiAVObject* apObject);

    unsigned char pad_0000[0x118];             // the event sink bases and the fields before the cache (not modelled)
    ParticleObjectCache* pParticleCacheHead;   // 0x118
};

// src: PC_PDB_2019 0x1400fdaf0
void TES::AddTemporaryParticleObjectToCache(NiAVObject* apObject)
{
    if (!apObject)
        return;

    MemoryContextScope kContext(0x5c);

    for (ParticleObjectCache* pCache = pParticleCacheHead; pCache; pCache = pCache->pNext)
    {
        if (pCache->spModel == apObject)
            return;
    }

    ParticleObjectCache* pCache = new ParticleObjectCache;
    pCache->spModel = apObject;
    pCache->pNext = pParticleCacheHead;
    pParticleCacheHead = pCache;

    pCache->pspClones = new NiPointer<NiAVObject>[3];
    pCache->pspClones[0] = apObject;
    for (int i = 1; i < 3; ++i)
        pCache->pspClones[i] = static_cast<NiAVObject*>(apObject->Clone());
}
