// src/f4staging/f4blk_141160000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14116e420
namespace f4m_14116e420 {
class HandleManager;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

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

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x140023740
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

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue);             // src: PC_PDB_2019 0x140d09c70
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);  // src: PC_PDB_2019 0x140d09aa0
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0; its own members are not needed here)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apBuffer) const;   // src: PC_PDB_2019 0x140e8f060

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
};

// src: PC_PDB_2019 (CombatPath, a CombatObject)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 (CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* apBuffer, T* apObject);    // src: PC_PDB_2019 0x14108bbf0
};

// src: PC_PDB_2019 (a lambda of Game/AI/Combat/CombatBehaviorMisc.cpp handed to ForEachImpl)
// src: reasoned name (the closure type; it holds the save buffer it captured by reference)
struct UnreachableTargetSaveLambda
{
    BGSSaveFormBuffer*& rpBuffer;
};

// src: PC_PDB_2019 (BSTScatterTableBase<...BSPointerHandle<Actor>,AITimeStamp...>, at 08 in the hash map)
// src: modding-community layout (the BSTScatterTable members)
class UnreachableTargetTable
{
public:
    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    void* pEntries;             // 20
};

// src: PC_PDB_2019 0x141171fb0 (BSTScatterTableBase<...>::ForEachImpl<lambda>, calls the functor for every entry)
void FUN_141171fb0(const UnreachableTargetTable* apTable, UnreachableTargetSaveLambda& arFunctor);

// src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<Actor>,AITimeStamp,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (eight bytes ahead of the scatter table)
class UnreachableTargetHashMap
{
public:
    void* pHashPolicyPad;           // 00
    UnreachableTargetTable Table;   // 08
};

// src: PC_PDB_2019 (CombatBehaviorAction, the base at 0; it carries the virtual table)
class CombatBehaviorAction
{
public:
    virtual ~CombatBehaviorAction();
};

// src: PC_PDB_2019 (CombatBehaviorCheckUnreachableTarget; 0x50 bytes; its event sink bases are empty)
class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    UnreachableTargetHashMap UnreachableTargetMap;  // 08
    NiPointer<CombatPath> spPath;                   // 38
    AITimer WaitTimer;                              // 40
    BSPointerHandle<Actor> hCurrentTarget;          // 48
};

// src: PC_PDB_2019 0x14116e420
void CombatBehaviorCheckUnreachableTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of unreachable targets, then each target with its time stamp.
    // Q14: the table is reached through a local pointer for both the count and the walk; written as
    // UnreachableTargetMap.Table in both places, this lands in another saved register and the table address is
    // set up before the functor address.
    const UnreachableTargetTable* pTable = &UnreachableTargetMap.Table;
    apSaveGameBuffer->SaveVariableSizedValue(pTable->uiCapacity - pTable->uiFree);
    UnreachableTargetSaveLambda save = {apSaveGameBuffer};
    FUN_141171fb0(pTable, save);

    // Save the wait timer and the combat path.
    WaitTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer, spPath);

    // Save the current target as the form ID of the actor its handle refers to.
    // Q14: the handle is copied first and the buffer pointer is kept in a local before the lookup; using the buffer
    // parameter at the call reloads it after the lookup, and copying the buffer before the handle takes a third
    // saved register.
    BSPointerHandle<Actor> hTarget = hCurrentTarget;
    NiPointer<Actor> spLookup;
    BGSSaveFormBuffer* pBuffer = apSaveGameBuffer;
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder handed straight
    // to the lookup is read back from the stack before the release.
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spLookup);
    BSScopedHandleRef<Actor> spref(spLookup);
    pBuffer->SaveFormID(spref, 0);
}
}   // namespace f4m_14116e420
