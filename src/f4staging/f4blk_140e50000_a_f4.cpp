// src/f4staging/f4blk_140e50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <intrin.h>

// @f4 0x140e5a7d0
namespace f4m_140e5a7d0 {
class Actor;
class AIProcess;
class BGSKeyword;
class HandleManager;
class MiddleLowProcessData;
class TESBoundObject;
class TESObjectREFR;

// The engine's intrusive smart pointer. Assigning adds the new reference before it lets go of the old one.
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(const NiPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
        {
            pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
            {
                apObject->IncRefCount();
            }
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            if (pNew)
            {
                pNew->IncRefCount();
            }
            pObject = pNew;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// The handle classes have copy constructors of their own in the game (a handle travels through a temporary, never
// in a register), which the shared layout-only headers cannot express.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer; its body is further down.
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspObject);

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    // The object the handle stands for, or null when it is gone.
    NiPointer<T> get() const
    {
        NiPointer<T> spObject;
        FUN_14000ac90(*this, spObject);
        return spObject;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// What a package target names. The enumerator names are reasoned from how each value is handled below.
enum PACK_TARG_TYPE
{
    PTT_REFERENCE = 0,        // one reference
    PTT_OBJECT = 1,           // a base object
    PTT_OBJECT_TYPE = 2,      // any object of a type
    PTT_LINKED_REFERENCE = 3  // the actor's linked reference
};

enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

class PackageTarget
{
    friend class AIProcess;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;

private:
    ObjectRefHandle GetTargReference() const;
};

// The base object of a PTT_OBJECT target (a PackageTarget member; the published symbols do not name it).
TESBoundObject* FUN_140729530(const PackageTarget* apTarget);

// Only the target pointer is read here; the member and accessor names are reasoned.
class TESPackage
{
public:
    PackageTarget* GetPackTarg() const { return pPackTarg; }

    uint8_t unk00[0x40];
    PackageTarget* pPackTarg; // 0x40
};

// The package an actor is running; hTarget is the reference it currently works on (names reasoned).
class ActorPackage
{
public:
    ObjectRefHandle QTarget() const { return hTarget; }

    uint8_t unk00[0x18];
    ObjectRefHandle hTarget; // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    uint8_t unk030[0xe0 - 0x30];
    TESBoundObject* pObjectReference; // 0xe0
    uint8_t unk0e8[0x110 - 0xe8];
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFormID, PACKAGE_OBJECT_TYPE& areFoundType) const;
};

// Only the object type that Actor::HasObjects reports back is used here (name reasoned).
class MiddleHighProcessData
{
public:
    uint8_t unk000[0x490];
    PACKAGE_OBJECT_TYPE eFoundObjectType; // 0x490
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();

private:
    bool CheckIfHasObject_High(Actor* apActor, int ainumb);

public:
    MiddleLowProcessData* pMiddleLow;   // 0x00
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

// AIProcess::GetPackageThatIsRunning (PC_PDB_2019 name; the shared map does not bind it yet).
TESPackage* FUN_140e2a710(AIProcess* apProcess);

// The handle that stands for "no reference".
extern ObjectRefHandle DAT_1438cce04;

// One slot of the handle manager's table.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer. The game compiles this template
// member in every file that uses it, so it is carried here too: the caller's code depends on its body being known.
bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspObject)
{
    uint32_t uiBits = arHandle.iBits;
    if (uiBits)
    {
        uint32_t uiIndex = uiBits & 0x1fffff;
        const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arspObject = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!((rEntry.uiBits >> 26) & 1) || (rEntry.uiBits & 0x3e00000) != (uiBits & 0x3e00000) ||
            (arspObject->m_uiRefCount >> 11) != uiIndex)
        {
            arspObject = 0;
        }
    }
    else
    {
        arspObject = 0;
    }
    return arspObject != 0;
}

// The handle of a reference that may be null. A reference nobody holds any more gets the empty handle.
inline ObjectRefHandle GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
    {
        return DAT_1438cce04;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// Whether the actor carries what its running package's target asks for: the target reference's base object, a
// given object, or ainumb objects of a type.
// src: PC_PDB_2019 0x140e5a7d0
bool AIProcess::CheckIfHasObject_High(Actor* apActor, int ainumb)
{
    TESPackage* pPackage = FUN_140e2a710(this);
    PackageTarget* pTarget = pPackage ? pPackage->GetPackTarg() : 0;
    if (!pTarget)
    {
        return false;
    }
    PACK_TARG_TYPE eType = pTarget->GetTargType();
    bool bHasObject = false;
    switch (eType)
    {
    case PTT_REFERENCE:
    case PTT_LINKED_REFERENCE:
    {
        // The reference the package already settled on, else the one its target names.
        NiPointer<TESObjectREFR> sptarget = GetActorPackageThatIsRunning()->QTarget().get();
        if (!sptarget)
        {
            sptarget = (eType == PTT_REFERENCE) ? pTarget->GetTargReference().get() : GetHandle(apActor->GetLinkedRef(0)).get();
        }
        if (sptarget)
        {
            unsigned int uiFormID = sptarget->iFormID;
            bHasObject = apActor->HasObjects(sptarget->pObjectReference, POTYPE_NONE, 1, uiFormID, pMiddleHigh->eFoundObjectType);
        }
        break;
    }
    case PTT_OBJECT_TYPE:
        bHasObject = apActor->HasObjects(0, pTarget->GetTargObjectType(), ainumb, 0, pMiddleHigh->eFoundObjectType);
        break;
    case PTT_OBJECT:
        bHasObject = apActor->HasObjects(FUN_140729530(pTarget), POTYPE_NONE, ainumb, 0, pMiddleHigh->eFoundObjectType);
        break;
    }
    return bHasObject;
}
}   // namespace f4m_140e5a7d0
