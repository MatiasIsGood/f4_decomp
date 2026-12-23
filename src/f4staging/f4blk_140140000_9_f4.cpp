// src/f4staging/f4blk_140140000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x140149340
namespace f4m_140149340 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEMPLATE_ACTOR_BASE = 0x64
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// A per-thread flag word. Bit 0 is set while a template actor base is being built. What it switches off is not
// known and the published symbols do not name the two accessors, so they are named after the bit. They are written
// in the sense the game uses them: true means the bit is clear.
extern __declspec(thread) uint32_t DAT_146a8c8bc;

inline bool IsTemplateBuildFlagClear() { return !(DAT_146a8c8bc & 1); }

inline void SetTemplateBuildFlagClear(bool abClear)
{
    if (!abClear)
        DAT_146a8c8bc |= 1;
    else
        DAT_146a8c8bc &= ~1u;
}

class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

class TESActorBase;

// Actor base data (field names from the modding community; layout from the 2019 PC symbols).
struct ACTOR_BASE_DATA
{
    unsigned int   uiActorBaseFlags;    // 0x0
    short          sXPValueOffset;      // 0x4
    short          sLevel;              // 0x6
    short          sCalcLevelMin;       // 0x8
    short          sCalcLevelMax;       // 0xA
    short          sBaseDisposition;    // 0xC
    unsigned short usTemplateUseFlags;  // 0xE: bit 15 marks a base whose template data has been copied in
};

class TESActorBaseData : public BaseFormComponent
{
public:
    // src: shared symbol map ?CopyFromTemplateForms@TESNPC@@UEAAXPEAPEAVTESActorBase@@@Z (the override of this slot)
    virtual void CopyFromTemplateForms(TESActorBase** appTemplateBaseA);   // 0x38

    // src: shared symbol map ?SetCopiedTemplate@TESActorBaseData@@QEAAX_N@Z (inlined in this function)
    void SetCopiedTemplate(bool abCopied)
    {
        if (abCopied)
            actorData.usTemplateUseFlags |= 0x8000;
        else
            actorData.usTemplateUseFlags &= 0x7FFF;
    }

    static TESActorBase* CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA);

    ACTOR_BASE_DATA actorData;   // 0x08
};

// The bound-object part of an actor base (0x68 bytes with TESForm); not modelled here.
class TESBoundAnimObject : public TESForm
{
public:
    std::aligned_storage<0x48, 8>::type unk020;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData   // TESActorBaseData at 0x68
{
};

// src: PC_PDB_2019 0x140149340
TESActorBase* TESActorBaseData::CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA)
{
    AutoMemContext memContext(MEM_CONTEXT_TEMPLATE_ACTOR_BASE);
    const bool bWasClear = IsTemplateBuildFlagClear();
    SetTemplateBuildFlagClear(false);
    TESActorBase* pNewBase = static_cast<TESActorBase*>(
        TESDataHandler::CreateFormOfType(static_cast<ENUM_FORM_ID>(apOriginalBase->cFormType)));
    pNewBase->Copy(apOriginalBase);
    pNewBase->SetCopiedTemplate(false);
    pNewBase->CopyFromTemplateForms(appTemplateBaseA);
    SetTemplateBuildFlagClear(bWasClear);
    return pNewBase;
}
}   // namespace f4m_140149340

// @f4 0x140149ad0
namespace f4m_140149ad0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class TESForm;
class TESFile;
template<class K, class V> class BSTHashMap;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* a_copy);
    virtual void CopyComponent(BaseFormComponent* a_copy, TESForm* a_owner);
};
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* a_file);
    virtual bool LoadPartial(TESFile* a_file);
    virtual bool LoadEdit(TESFile* a_file);
    virtual TESForm* CreateDuplicateForm(bool a_createEditorID, BSTHashMap<TESForm*, TESForm*>* a_copyMap);
    virtual bool AddChange(uint32_t a_changeFlags);

    char formState[24];
};
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
    void RemoveAt(unsigned index) {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
    void SetFactionRank(TESFaction* apFaction, char acRank);
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

// src: PC_PDB_2019 0x140149ad0
void TESActorBaseData::SetFactionRank(TESFaction* apFaction, char acRank)
{
    MemoryContextScope context(0x62);
    if (!apFaction)
        return;
    unsigned index = 0;
    bool found = false;
    for (FACTION_RANK& entry : FactionsA) {
        found = (entry.pFaction == apFaction);
        if (found) {
            if (acRank == -1)
                FactionsA.RemoveAt(index);
            else
                entry.cRank = acRank;
            break;
        }
        ++index;
    }
    if (!found)
        FactionsA.Add(FACTION_RANK(apFaction, acRank));
    TESActorBase* owner = static_cast<TESActorBase*>(this);
    if (owner)
        owner->AddChange(0x40);
}
}   // namespace f4m_140149ad0
