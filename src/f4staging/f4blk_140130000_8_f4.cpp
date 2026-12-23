// src/f4staging/f4blk_140130000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140138260
namespace f4m_140138260 {
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    // slots 1-3 are not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void InitComponent(TESForm* apOwner);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long l = _InterlockedDecrement(&uiRefCount);
        if (l == 0)
            DeleteSelf();
        return l;
    }
    long uiRefCount;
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
    NiPointer(const NiPointer& aPointer)
    {
        T* pObject = aPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& aPointer)
    {
        if (m_pObject != aPointer.m_pObject)
        {
            T* pOld = m_pObject;
            if (aPointer.m_pObject)
                aPointer.m_pObject->IncRefCount();
            m_pObject = aPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSAttackDataMap : public NiRefObject
{
public:
    void InitItem(TESForm* apOwner);
};

class TESFileContainer
{
public:
    void* pFiles;   // meaning unknown
};

// form types (only the values used here; enumerator names are guesses)
enum ENUM_FORM_ID
{
    FORM_TYPE_RACE = 0x11,
    FORM_TYPE_NPC_ = 0x2D
};

class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSAttackDataForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);
    void AllocateData();

    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

// TESRace bases before BGSAttackDataForm (pdb offsets 0x20..0x98); their fields are not used here
class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSSkinForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm
{
};

// TESActorBase bases (pdb offsets); their fields are not used here
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESActorBaseData : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESAIForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class ActorValueOwner
{
public:
    virtual void UnknownVirtual0();   // slots are not used here
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
};

class BGSPerkRankArray : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet
{
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace;   // name is a guess
};

class TESNPC : public TESActorBase, public TESRaceForm
{
};

// src: PC_PDB_2019 0x140138260
void BGSAttackDataForm::InitComponent(TESForm* apOwner)
{
    if (spAttackDataMap)
    {
        spAttackDataMap->InitItem(apOwner);
        return;
    }

    switch (apOwner->GetFormType())
    {
    case FORM_TYPE_RACE:
        AllocateData();
        break;
    case FORM_TYPE_NPC_:
        {
            TESRace* pRace = static_cast<TESNPC*>(apOwner)->pFormRace;
            spAttackDataMap = pRace ? pRace->spAttackDataMap : 0;
        }
        break;
    }
}
}   // namespace f4m_140138260

// @f4 0x140138860
namespace f4m_140138860 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e70(char* value);
};

// src: RTTI (class key)
class BGSBehaviorGraphModel {
public:
    void SetModel(char* value);

    uint8_t pad00[0x8];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void BGSBehaviorGraphModel::SetModel(char* value)
{
    MemoryContextScope context(98);
    bSFixedString.FUN_141b41e70(value);
}
}   // namespace f4m_140138860
