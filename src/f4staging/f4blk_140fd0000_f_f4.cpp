// src/f4staging/f4blk_140fd0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fdffa0
namespace f4m_140fdffa0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    bool operator==(const BSPointerHandle& arHandle) const { return m_handle.m_handle == arHandle.m_handle.m_handle; }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    float DifficultyLevelAdjustHealthModifier(float afHealthModifier);   // src: PC_PDB_2019 0x140d8cd20
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;   // 00
};

// src: reasoned layout (VATSCommand: the handle of the targeted reference at 08; the start of the object is not
// read here and is written as a virtual table pointer)
class VATSCommand
{
public:
    virtual ~VATSCommand();

    BSPointerHandle<TESObjectREFR> hTarget;   // 08
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbf390
    static float PredictVATSCommandHealthDamage(
        const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
};

// src: reasoned name (adds up the damage the commands aimed at one actor are predicted to do)
class CommandDamageCalculator
{
public:
    explicit CommandDamageCalculator(Actor* apTarget) : pTarget(apTarget), hTarget(apTarget->GetHandle()), fDamage(0.0f)
    {
    }

    // Adds the predicted damage of a command aimed at the target, scaled by the difficulty level.
    void operator()(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand)
    {
        if (arspCommand && arspCommand.pPtr->hTarget == hTarget)
            fDamage += pTarget->DifficultyLevelAdjustHealthModifier(HitData::PredictVATSCommandHealthDamage(arspCommand));
    }

    Actor* pTarget;                           // 00
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    float fDamage;                            // 0c
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    static float PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);
};

// src: PC_PDB_2019 0x140fdffa0
float VATS::PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand)
{
    float fDamage = 0.0f;
    if (aspCommand) {
        // Find the reference the command targets.
        // Q14: the looked-up pointer is copied into a second holder that owns the release, declared once the lookup
        // succeeded; a single holder handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspCommand.pPtr->hTarget, splookup);
        if (splookup) {
            BSScopedHandleRef<TESObjectREFR> sptarget(splookup);
            // Only an actor takes damage.
            Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            if (pActor) {
                // Add up the damage the command is predicted to do to that actor.
                CommandDamageCalculator damageCalculator(pActor);
                damageCalculator(aspCommand);
                fDamage = damageCalculator.fDamage;
            }
        }
    }
    return fDamage;
}
}   // namespace f4m_140fdffa0
