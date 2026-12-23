// src/f4staging/f4blk_140ed0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140ede140
namespace f4m_140ede140 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_RESULT_STOP = 0,
        FOR_EACH_RESULT_CONTINUE = 1
    };
}

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((AtomicDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;     // 0x08
};

// TESObjectREFR : TESForm, BSHandleRefObject (+0x20), ...
class Projectile : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0x224 - 0x30];
    float fAge;                     // 0x224
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class FindReplacementSlotFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >& arhRune, unsigned int auiArrayIndex);

    unsigned int uiReplacementIndex;    // 0
    float fMaxAge;                      // 4
};

// src: PC_PDB_2019 0x140ede140
BSContainer::ForEachResult FindReplacementSlotFunctor::operator()(const BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >& arhRune, unsigned int auiArrayIndex)
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_RESULT_CONTINUE;
    NiPointer<Projectile> sprune;
    BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(arhRune, sprune);
    if (!sprune)
    {
        uiReplacementIndex = auiArrayIndex;
        eResult = BSContainer::FOR_EACH_RESULT_STOP;
    }
    else if (!(fMaxAge >= sprune->fAge))
    {
        uiReplacementIndex = auiArrayIndex;
        fMaxAge = sprune->fAge;
    }
    return eResult;
}
}   // namespace f4m_140ede140
