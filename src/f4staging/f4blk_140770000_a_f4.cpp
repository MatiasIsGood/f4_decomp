// src/f4staging/f4blk_140770000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14077a150
namespace f4m_14077a150 {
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
    Handle m_handle;
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();                  // 00
    // src: reasoned name (virtual slot 1: the 32-bit id that identifies the actor in a saved pathing stream)
    virtual uint32_t DoGetFormID() const;   // 01

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x140023870
};

// src: reasoned name (looks an actor up by handle; a pointer that is not null carries one added reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSPathingStreamWrite; 8 bytes, a virtual table only)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();        // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    // src: reasoned name (virtual slot 0a: writes one bool)
    virtual bool WriteBool(bool abValue);               // 0a
    // src: reasoned name (virtual slot 0b: writes one 32-bit value)
    virtual bool WriteUInt32(uint32_t auiValue);        // 0b
};

// src: PC_PDB_2019 (BSPathingLockData, the base of PathingLockData at 0)
// src: RTTI (Write is virtual slot 5)
class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();           // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Write(BSPathingStreamWrite& arStream) const = 0;   // 05

    uint64_t unk08;             // 08
};

// src: PC_PDB_2019 (ActorLockData, the member of PathingLockData at 18; 0x28 bytes, not read here)
class ActorLockData
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
};

// src: PC_PDB_2019 (PathingLockData; 0x48 bytes)
class PathingLockData : public BSPathingLockData
{
public:
    virtual void Write(BSPathingStreamWrite& arStream) const;

    BSPointerHandle<Actor> hActor;      // 10
    ActorLockData LockData;             // 18
    bool bRespectMinUse;                // 40
};

// src: PC_PDB_2019 0x14077a150
void PathingLockData::Write(BSPathingStreamWrite& arStream) const
{
    // Q14: the looked-up pointer is copied into a holder that owns the release; a holder with a destructor
    // handed straight to the lookup compiles to different code (the pointer is read from the stack again).
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hActor));

    // Whether an actor follows, then the actor's id and whether the minimum use is respected.
    bool bHasActor = spactor != 0;
    arStream.WriteBool(bHasActor);
    if (bHasActor) {
        // Q14: the id is kept in a local; passing the call straight as the argument loads the stream's virtual
        // table before the id is fetched.
        uint32_t uiFormID = spactor->DoGetFormID();
        arStream.WriteUInt32(uiFormID);
        arStream.WriteBool(bRespectMinUse);
    }
}
}   // namespace f4m_14077a150
