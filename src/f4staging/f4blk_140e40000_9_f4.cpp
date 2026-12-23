// src/f4staging/f4blk_140e40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e494a0
namespace f4m_140e494a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSGeometry : public NiRefObject
{
public:
    char pad[0xb0 - 0x10];
    NiPoint3 m_kWorldTranslate;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject && AtomicDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    T* m_pObject;
};

void FUN_140e62880(const Actor* apActor, NiPointer<BSGeometry>& arGeo);

class AIProcess
{
public:
    bool GetActorEyeLocation(const Actor* apActor, NiPoint3& arEyeLocation) const;
};

// src: PC_PDB_2019 0x140e494a0
bool AIProcess::GetActorEyeLocation(const Actor* apActor, NiPoint3& arEyeLocation) const
{
    NiPointer<BSGeometry> speyeGeometry;
    FUN_140e62880(apActor, speyeGeometry);
    if (speyeGeometry.m_pObject)
        arEyeLocation = speyeGeometry.m_pObject->m_kWorldTranslate;
    return speyeGeometry.m_pObject != 0;
}
}   // namespace f4m_140e494a0
