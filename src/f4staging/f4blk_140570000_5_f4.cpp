// src/f4staging/f4blk_140570000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"

// @f4 0x140575090
namespace f4m_140575090 {
class TESFile;
class TESQuest;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSLocation : public TESForm
{
};

// The engine's intrusive smart pointer.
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
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: cl can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// A quest alias; only what is read here.  src: PC_PDB_2019 (layout)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(TESQuest* apQuest);
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};

// The type names of a reference alias and of a reference collection alias.
extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;

// Whether the alias holds references (a reference alias or a reference collection alias).
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->QType().pData == DAT_1459da838.pData || apAlias->QType().pData == DAT_1458e29a8.pData);
}

class BGSQuestInstanceText
{
public:
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140575090
// The form ID whose full name stands for an alias: the aliased reference's, or else the aliased location's.
unsigned int BGSQuestInstanceText::GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest)
{
    unsigned int uiFormID = 0;
    if (IsRefAlias(apAlias))
    {
        ObjectRefHandle hRef = apQuest->GetAliasedRef(apAlias->uiAliasID);
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
            uiFormID = GetFullNameFormIDForRef(*spRef);
    }
    else
    {
        BGSLocation* pLocation = apQuest->GetAliasedLoc(apAlias->uiAliasID);
        if (pLocation)
            uiFormID = pLocation->iFormID;
    }
    return uiFormID;
}
}   // namespace f4m_140575090
