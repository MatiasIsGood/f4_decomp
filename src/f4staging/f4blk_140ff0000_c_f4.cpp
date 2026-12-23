// src/f4staging/f4blk_140ff0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140ffceb0
namespace f4m_140ffceb0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the chosen handle is copied through eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: only the lookup is written here; with pObject also set in both branches the proxy's second member
    // is stored and the function is 12 bytes longer.
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle)
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: PC_PDB_2019 0x14089e260
    bool IsFleeing() const;

    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: reasoned name (the current time of the AI clock)
extern float DAT_145ac7a08;

// src: PC_PDB_2019 (AITimer)
// src: reasoned layout (the time it was started at 0, how long it runs at 4)
class AITimer
{
public:
    // src: reasoned name (starts the timer now for the given time)
    void Start(float afTime)
    {
        fStart = DAT_145ac7a08;
        fTarget = afTime;
    }

    float fStart;                       // 00
    float fTarget;                      // 04
};

// src: PC_PDB_2019 (CombatArea)
// src: reasoned layout (its combat controller at 10)
class CombatArea
{
public:
    virtual ~CombatArea();

    uint64_t unk08;                     // 08
    CombatController* pCombatController;    // 10
    uint64_t unk18;                     // 18
};

// src: PC_PDB_2019 (CombatAreaReference: its CombatArea base is at 0)
// src: reasoned layout (an update timer at 20, a state at 28, an active flag at 2c)
class CombatAreaReference : public CombatArea
{
public:
    // src: PC_PDB_2019 0x140ffbdf0
    virtual void Update();

    AITimer UpdateTimer;                // 20
    int iState;                         // 28
    bool bActive;                       // 2c
};

// src: PC_PDB_2019 (CombatAreaHoldPosition: its CombatAreaReference base is at 0)
class CombatAreaHoldPosition : public CombatAreaReference
{
public:
    virtual void Update();

protected:
    // src: PC_PDB_2019 0x140ffd4e0
    bool CheckActiveAreaValid();
    // src: PC_PDB_2019 0x140ffd850
    void InvalidateActiveArea();
};

// src: reasoned name (how long until the next update of the area)
extern float DAT_143724d70;

// src: PC_PDB_2019 0x140ffceb0
void CombatAreaHoldPosition::Update()
{
    CombatAreaReference::Update();
    // Only areas in the first states keep checking their hold area.
    if (iState < 5) {
        // Look up the attacker of the combat controller this area belongs to and hold it for the update.
        // Q14: the holder takes the pointer straight from the temporary proxy; with the proxy in a named local
        // the saved registers for this and the attacker are exchanged.
        BSScopedHandleRef<Actor> spattacker(pCombatController->GetAttacker().spObject.m_pObject);
        // A fleeing attacker gives up the hold area; otherwise drop areas until the active one is valid.
        if (pCombatController->IsFleeing())
            bActive = false;
        else {
            while (bActive && !CheckActiveAreaValid())
                InvalidateActiveArea();
        }
    }
    // Restart the update timer.
    UpdateTimer.Start(DAT_143724d70);
}
}   // namespace f4m_140ffceb0
