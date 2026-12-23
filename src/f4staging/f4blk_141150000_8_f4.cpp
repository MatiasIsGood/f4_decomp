// src/f4staging/f4blk_141150000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x141158070
namespace f4m_141158070 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    NiPointer(const NiPointer& arPointer)
    {
        if (arPointer.m_pObject)
            arPointer.m_pObject->IncRefCount();
        m_pObject = arPointer.m_pObject;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    float GetRadius() const throw();
    void IncRefCount() { kHandleRefObject.IncRefCount(); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// An actor looked up from its handle, held while the holder lives.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

extern const float DAT_143721c80;   // 64.0, the smallest radius worth avoiding

// src: PC_PDB_2019 (CombatHandlePtr<T>: a held object and its pointer, 16 bytes)
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const NiPointer<T>& arspObject) : spObject(arspObject), pObject(arspObject) {}

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U akItem);
};

// src: PC_PDB_2019 (FindLandingAvoidActorsFunctor, 1040 bytes: Array, a BSTSmallArray<Actor*, 128>)
class FindLandingAvoidActorsFunctor
{
public:
    bool operator()(BSPointerHandle<Actor> ahActor);

    BSTArray<Actor*, BSTSmallArrayHeapAllocator<0x400> > Array;
};

// Collects the actors large enough to avoid when landing.
// src: PC_PDB_2019 0x141158070
bool FindLandingAvoidActorsFunctor::operator()(BSPointerHandle<Actor> ahActor)
{
    ActorPtr spactor(ahActor);
    if (spactor)
    {
        const float fMinRadius = DAT_143721c80;
        if (fMinRadius < spactor->GetRadius())
            Array.Add(CombatHandlePtr<Actor>(spactor.spActor));
    }
    return true;
}
}   // namespace f4m_141158070
