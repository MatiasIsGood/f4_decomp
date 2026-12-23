// src/f4staging/f4blk_142bf0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142bfcbf0
namespace f4m_142bfcbf0 {
// Reference-counted pointer to a NiRefObject-derived object.
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the object is read into a local before the test. With the member tested directly, the release of
    // a pointer that is already empty is dropped before the registers are assigned, and the function loses
    // the rbx save and the second test of the old object that the game has.
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arObject);
};

// A pointer whose object is handed to the garbage list when the pointer goes away.
class NiGarbagePointer : public NiPointer<NiRefObject>
{
public:
    ~NiGarbagePointer()
    {
        if (m_pObject)
        {
            NiObjectGarbage::Add(NiPointer<NiRefObject>(m_pObject));
            *static_cast<NiPointer<NiRefObject>*>(this) = 0;
        }
    }
};

// NullMessageC, a constant of the audio manager's file (anonymous namespace).
extern NiGarbagePointer DAT_145b0d2c0;

// src: PC_PDB_2019 0x142bfcbf0
// `anonymous namespace'::`dynamic atexit destructor for 'NullMessageC'': the exit-time destructor of the
// pointer above. The compiler writes this function for the definition of the object; it is spelled out
// here because the object is only declared.
void FUN_142bfcbf0()
{
    DAT_145b0d2c0.~NiGarbagePointer();
}
}   // namespace f4m_142bfcbf0
