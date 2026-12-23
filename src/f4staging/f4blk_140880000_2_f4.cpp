// src/f4staging/f4blk_140880000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140882c70
namespace f4m_140882c70 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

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

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    bool IsMobile() const throw();
    unsigned char GetMobilityCrippled() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// An actor held through its handle: the looked-up smart pointer and the plain pointer.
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

// The path a movement request follows (a reference-counted object; layout after the vtable assumed).
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();   // slot 5

    char cData08[0x14 - 0x08];
    int eStatus;             // 0x14

    bool IsInProgress() const { return (unsigned int)(eStatus - 1) <= 3; }
    bool IsSuccessful() const { return eStatus == 6; }
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();

    unsigned char GetStatus() const { return (unsigned char)((iFlags >> 29) & 7); }
    void SetStatus(unsigned int auiStatus) { iFlags = (iFlags & 0x1fffffff) | (auiStatus << 29); }

    void* pData08;
    int iFlags;                         // 0x10: the status in the top 3 bits
};

// src: PC_PDB_2019 (CombatMovementRequestFollowActor, 48 bytes: spPath at 0x18, hActor at 0x20, hTarget at 0x24, fDistance at 0x28)
class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    virtual void Update();

    NiPointer<CombatPath> spPath;       // 0x18
    BSPointerHandle<Actor> hActor;      // 0x20
    BSPointerHandle<Actor> hTarget;     // 0x24
    float fDistance;                    // 0x28
};

// Follows the actor while it can move: updates the path and takes over its status (3 when the actor cannot be followed).
// src: PC_PDB_2019 0x140882c70
void CombatMovementRequestFollowActor::Update()
{
    ActorPtr spActor(hActor);
    if (spActor && spActor->IsMobile() && !spActor->GetMobilityCrippled())
    {
        if (GetStatus() == 1)
        {
            spPath->Update();
            int iStatus;
            if (GetStatus() == 1 && spPath->IsInProgress())
                iStatus = 1;
            else
                iStatus = spPath->IsSuccessful() + 2;
            SetStatus(iStatus);
        }
    }
    else
    {
        SetStatus(3);
    }
}
}   // namespace f4m_140882c70
