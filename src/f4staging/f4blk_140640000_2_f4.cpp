// src/f4staging/f4blk_140640000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406423b0
namespace f4m_1406423b0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad0[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->handleRefObject.DecRefCount(); }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};

class hknpBody;

namespace ActiveTriggers {
void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arspTrigger);
}

struct BodyLeftFunctor
{
    const hknpBody* pBody;

    int operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const;
};

// src: PC_PDB_2019 0x1406423b0
int BodyLeftFunctor::operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const
{
    NiPointer<TESObjectREFR> spTrigger;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrigger, spTrigger);
    ActiveTriggers::BodyLeftTrigger(*pBody, spTrigger);
    return 1;
}
}   // namespace f4m_1406423b0
