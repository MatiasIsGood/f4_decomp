// src/f4staging/f4blk_141c20000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c22280
namespace f4m_141c22280 {
// src: PC_PDB_2019 0x141c22280 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member); the assignment takes the new object, stores it, then releases the old one, as the game
// does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base, GetSequenceData and its parameters)
class NiFloatData : public NiRefObject
{
public:
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiFloatData>& aspFloatData);
};

// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetPctData, GetSequenceInterpolator and its parameters, the local)
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetPctData(NiFloatData* pPctData) { m_spPctData = pPctData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x8];
    unsigned int m_uiLastPctIdx;
    uint8_t unknown024[0xC];
    NiPointer<NiFloatData> m_spPctData;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the percent keys in
// that range.
NiInterpolator* NiPathInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiPathInterpolator* sequenceInterpolator =
        static_cast<NiPathInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spPctData && sequenceInterpolator)
    {
        NiPointer<NiFloatData> spnewPctData;
        m_spPctData->GetSequenceData(aStartTime, aEndTime, spnewPctData);
        sequenceInterpolator->SetPctData(spnewPctData);
        sequenceInterpolator->m_uiLastPctIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace f4m_141c22280
