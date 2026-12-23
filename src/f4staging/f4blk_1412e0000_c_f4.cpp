// src/f4staging/f4blk_1412e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412ec5b0
namespace f4m_1412ec5b0 {
class HandleManager;
class TESObjectREFR;

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes; AsReference in virtual slots 0x32 and 0x33)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31();
    virtual TESObjectREFR* AsReference();               // the overloads sit in reverse order: const at 0x32
    virtual const TESObjectREFR* AsReference() const;   // 0x32

    static TESForm* GetFormByNumericID(uint32_t auiFormID);  // src: PC_PDB_2019 0x140152c90

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    NiPointer& operator=(T* apObject)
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

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType>& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

class TESQuest;

// src: PC_PDB_2019 (BGSBaseAlias: the owning quest at 10 and the alias ID at 18)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    // src: reasoned name (the quest that owns the alias)
    TESQuest* GetOwningQuest() const { return pOwningQuest; }

    uint64_t uiUnknown08;
    TESQuest* pOwningQuest;     // 10
    uint32_t uiAliasID;         // 18
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSRefCollectionAlias : public BGSBaseAlias
{
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t auiAliasID) const;                                // 0x1405dcf60
    uint32_t FindRefInCollectionAlias(const BGSRefCollectionAlias& arAlias, TESObjectREFR& arRef);      // 0x1405db690
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiType, uint64_t ahHandle) const;
        virtual bool GetHandleType(uint64_t ahHandle, uint32_t& aeType) const;           // 02
        virtual bool IsHandleObjectAvailable(uint64_t ahHandle) const;
        virtual bool ShouldAttemptToCleanHandle(uint64_t ahHandle) const;
        virtual void Virtual05() const;
        virtual uint64_t EmptyHandle() const;                                           // 06
        virtual void Virtual07() const; virtual void Virtual08() const; virtual void Virtual09() const;
        virtual void Virtual0A() const; virtual void Virtual0B() const;
        virtual void* GetObjectForHandle(uint32_t auiType, uint64_t ahHandle) const;    // 0c
    };
}

// GameScript::`anonymous namespace'::FormPassesFilter(const TESForm*, const TESForm*) (its anonymous-namespace name
// cannot be written in another unit)
bool FUN_1412ec4f0(const TESForm* apFormToCheck, const TESForm* apFormToCheckAgainst);

namespace GameScript
{
    // src: PC_PDB_2019 0x1412ec5b0 (in an anonymous namespace in the game)
    bool FormPassesFilter(const TESForm* apFormToCheck, uint64_t ahFormToCheckAgainst, const BSScript::IObjectHandlePolicy& aHandlePolicy)
    {
        bool bPasses = ahFormToCheckAgainst == aHandlePolicy.EmptyHandle();
        if (!bPasses && apFormToCheck)
        {
            const TESForm* pFilterForm = static_cast<const TESForm*>(aHandlePolicy.GetObjectForHandle(0, ahFormToCheckAgainst));
            if (pFilterForm)
            {
                bPasses = FUN_1412ec4f0(apFormToCheck, pFilterForm);
            }
            else
            {
                const TESObjectREFR* pRef = apFormToCheck->AsReference();
                if (pRef)
                {
                    uint32_t ehandleType = 0;
                    if (aHandlePolicy.GetHandleType(ahFormToCheckAgainst, ehandleType))
                    {
                        if (ehandleType == 0xa1)
                        {
                            const BGSRefAlias* pAlias = static_cast<const BGSRefAlias*>(aHandlePolicy.GetObjectForHandle(0xa1, ahFormToCheckAgainst));
                            TESQuest* pQuest = pAlias ? pAlias->GetOwningQuest() : 0;
                            if (pQuest)
                            {
                                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > paliasedObj(pQuest->GetAliasedRef(pAlias->uiAliasID));
                                if (paliasedObj)
                                    bPasses = paliasedObj->uiFormID == pRef->uiFormID;
                            }
                        }
                        else if (ehandleType == 0xa5)
                        {
                            const BGSRefCollectionAlias* pCollection = static_cast<const BGSRefCollectionAlias*>(aHandlePolicy.GetObjectForHandle(0xa5, ahFormToCheckAgainst));
                            TESQuest* pQuest = pCollection ? pCollection->GetOwningQuest() : 0;
                            if (pQuest)
                                bPasses = pQuest->FindRefInCollectionAlias(*pCollection, *TESForm::GetFormByNumericID(pRef->uiFormID)->AsReference()) != 0xffffffff;
                        }
                    }
                }
            }
        }
        return bPasses;
    }
}
}   // namespace f4m_1412ec5b0
