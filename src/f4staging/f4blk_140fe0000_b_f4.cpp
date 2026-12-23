// src/f4staging/f4blk_140fe0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140feb400
namespace f4m_140feb400 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class MagicItem;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool WouldSpellKill(Actor* apAttacker, MagicItem* apSpell, bool abFlag, float& arDamage, float& arDelay, bool abFlag2);
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(data); }
};

class CombatTarget;

struct CombatMember
{
    BSPointerHandle<Actor> hActor;   // name is a guess
    uint64_t uiUnknown8;             // meaning unknown
    uint64_t uiUnknown10;            // meaning unknown
};

class CombatGroup
{
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;   // the player

namespace
{
class WouldKillAllCombatantsAlreadyHaveTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(CombatGroup* apGroup);

    MagicItem* pSpell;   // name is a guess
    bool bFlag;          // name is a guess
    bool bResult;        // name is a guess
};

// src: PC_PDB_2019 0x140feb400
BSContainer::ForEachResult WouldKillAllCombatantsAlreadyHaveTargetFunctor::operator()(CombatGroup* apGroup)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < apGroup->MemberArray.size; ++i)
    {
        NiPointer<Actor> spactor;
        BSPointerHandle<Actor> hMember = apGroup->MemberArray.Data()[i].hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spactor);
        if (spactor)
        {
            float fdamage = 0.0f;
            float fdelay = 0.0f;
            if (!spactor->WouldSpellKill(DAT_145aa4388, pSpell, bFlag, fdamage, fdelay, true))
            {
                bResult = false;
                i = apGroup->MemberArray.size;
                result = BSContainer::kStop;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_140feb400
