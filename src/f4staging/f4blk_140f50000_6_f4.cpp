// src/f4staging/f4blk_140f50000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140f56bc0
namespace f4m_140f56bc0 {
// src: FO3 procedure buffer-reader reference; FO4 input wrapper, helper addresses, field widths and optional24-byte object's construction recovered from target.
struct Handle{unsigned value;};struct Value{void* value;};struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_14001de60(Handle*);void FUN_14002abc0(Value*);};struct Input{Buffer* buffer;};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ctor_FUN_140729200{void* field0;void* field8;void* field10;Ctor_FUN_140729200();void FUN_14072a110(Buffer*);};
struct Object{void* field0;unsigned field8;Handle fieldc;unsigned field10,field14;Value field18,field20,field28;Ctor_FUN_140729200* optional;Value field38;unsigned char field40,field41;void FUN_140f56bc0(Input*);};
void Object::FUN_140f56bc0(Input* input){Buffer* b=input->buffer;bool present=false;b->FUN_140d06e20(&field8,4,4);b->FUN_140d06e20(&field14,4,4);b->FUN_140d06e20(&field10,4,4);b->FUN_14001de60(&fieldc);b->FUN_14002abc0(&field20);b->FUN_14002abc0(&field18);b->FUN_14002abc0(&field28);b->FUN_14002abc0(&field38);b->FUN_140d06e20(&field40,1,1);b->FUN_140d06e20(&field41,1,1);b->FUN_140d06e20(&present,1,1);if(present){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(Ctor_FUN_140729200),0,false);optional=memory?new(memory)Ctor_FUN_140729200:0;optional->FUN_14072a110(b);}}
}   // namespace f4m_140f56bc0

// @f4 0x140f56d80
namespace f4m_140f56d80 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f4c10 (TESObjectREFR::SetBypassHavokSettleOnLoad)
    void FUN_1403f4c10(bool abVal);
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class IAIWorldLocation;
class PackageTarget;

// Per-actor data of a package.  src: PC_PDB_2019 ActorPackageData
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

// Per-actor data of a guard package.  src: PC_PDB_2019 GuardActorPackageData (layout)
class GuardActorPackageData : public ActorPackageData {
public:
    // src: PC_PDB_2019 GuardActorPackageData::GUARD_STATE (names not known)
    enum GUARD_STATE {
        GUARD_STATE_0 = 0
    };

    void SetWarnedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

    GUARD_STATE eState;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hGuardWarnedActor;
    int iWarningCount;
    float fGuardTimer;
    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    PackageTarget* pSuspiciousOf;
    const IAIWorldLocation* pWarnFromLoc;
    bool bInterruptMode;
    bool bWaitingForWarnAnimToFinish;
};

// Remembers the warned actor and keeps it from settling when it loads.
// src: PC_PDB_2019 0x140f56d80
void GuardActorPackageData::SetWarnedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    hGuardWarnedActor = ahActor;
    NiPointer<Actor> spguardWarnedActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hGuardWarnedActor, spguardWarnedActor);
    if (spguardWarnedActor) {
        spguardWarnedActor->FUN_1403f4c10(true);
    }
}
}   // namespace f4m_140f56d80

// @f4 0x140f56e10
namespace f4m_140f56e10 {
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

    // Makes sure the heap is set up before the first use.
    static void EnsureInitialized(MemoryManager* manager, uint32_t* fence);

protected:
    static void UpdateInitState(char* manager, uint32_t* fence);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void MemoryManager::EnsureInitialized(MemoryManager* manager, uint32_t* fence)
{
    if (*fence != 2)
        UpdateInitState(reinterpret_cast<char*>(manager), fence);
}

class TESForm;

class PackageTarget
{
public:
    uint8_t eTargType;
    union
    {
        uint32_t iRefHandle;
        TESForm* pObject;
    };
    int32_t iValue;

    PackageTarget();
    ~PackageTarget();

    void Copy(PackageTarget* other);

    static void* operator new(size_t size)
    {
        MemoryManager::EnsureInitialized(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::EnsureInitialized(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

class IAIWorldLocation;

class ActorPackageData
{
public:
    const void* const* vtable;
};

class GuardActorPackageData : public ActorPackageData
{
public:
    uint32_t eState;
    uint32_t hGuardWarnedActor;
    int32_t iWarningCount;
    float fGuardTimer;
    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    PackageTarget* pSuspiciousOf;
    const IAIWorldLocation* pWarnFromLoc;
    bool bInterruptMode;
    bool bWaitingForWarnAnimToFinish;

    void SetSuspiciousOf(PackageTarget* apSuspiciousOf);
};

// Copies the given target into the guard's own suspicion target, or drops it when none is given.
// src: PC_PDB_2019 0x140f56e10
void GuardActorPackageData::SetSuspiciousOf(PackageTarget* apSuspiciousOf)
{
    if (apSuspiciousOf)
    {
        if (!pSuspiciousOf)
            pSuspiciousOf = new PackageTarget;
        pSuspiciousOf->Copy(apSuspiciousOf);
    }
    else
    {
        delete pSuspiciousOf;
        pSuspiciousOf = 0;
    }
}
}   // namespace f4m_140f56e10
