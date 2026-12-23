// src/f4staging/f4blk_140140000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140148170
namespace f4m_140148170 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
struct FACTION_RANK;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

struct ACTOR_BASE_DATA
{
    unsigned int uiFlags;
    short sXPValueOffset;
    unsigned short usLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    short sDispositionBase;
    unsigned short usBaseTemplateUseFlags;
    short sBleedoutOverride;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual ~TESActorBaseData();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 0x140148170
TESActorBaseData::~TESActorBaseData()
{
    ClearDataComponent();
}
}   // namespace f4m_140148170

// @f4 0x140148280
namespace f4m_140148280 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kActorBaseDataContext = 0x62 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void ComponentSlot01();
    virtual void ComponentSlot02();
    virtual void ComponentSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* component);
};

class TESFile;
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool copyEditorID, void* formMap);
    virtual bool AddChange(int flags);
};

class TESBoundAnimObject : public TESForm {
    char boundObjectFields[0x60];
};

class TESFaction;
class TESLevItem;
class BGSVoiceType;
class TESActorBase;

struct FACTION_RANK {
    TESFaction* faction;
    signed char rank;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
};

class TESActorBaseData : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* component);

private:
    enum { kActorBaseChange = 2, kTemplateCount = 13 };

    void MarkActorBaseChanged();

    struct ACTOR_BASE_DATA {
        int flags;
        short xpValueOffset;
        short level;
        unsigned short calcLevelMin;
        unsigned short calcLevelMax;
        unsigned short dispositionBase;
        unsigned short templateUseFlags;
        unsigned short bleedoutOverride;
    } actorData;
    unsigned int changeFlags;
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    TESForm* baseTemplateForm;
    TESForm** templateForms;
    TESForm* originalBaseTemplateForm;
    TESForm* legendaryTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> factions;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

inline void TESActorBaseData::MarkActorBaseChanged()
{
    TESActorBase* actor = static_cast<TESActorBase*>(this);
    if (actor)
        actor->AddChange(kActorBaseChange);
}

// src: PC_PDB_2019 0x140148280
void TESActorBaseData::CopyComponent(BaseFormComponent* component)
{
    TESActorBaseData* source = dynamic_cast<TESActorBaseData*>(component);
    if (!source)
        return;

    actorData.flags = source->actorData.flags;
    MarkActorBaseChanged();
    actorData.xpValueOffset = source->actorData.xpValueOffset;
    MarkActorBaseChanged();
    actorData.level = source->actorData.level;
    MarkActorBaseChanged();
    actorData.calcLevelMin = source->actorData.calcLevelMin;
    MarkActorBaseChanged();
    actorData.calcLevelMax = source->actorData.calcLevelMax;
    MarkActorBaseChanged();
    actorData.dispositionBase = source->actorData.dispositionBase;
    MarkActorBaseChanged();

    {
        AutoMemContext context(kActorBaseDataContext);
        factions.Clear();
        DAT_146a8c9c0 = kActorBaseDataContext;
        source->factions.CopyTo(factions);
    }

    deathItem = source->deathItem;
    voiceType = source->voiceType;
    baseTemplateForm = source->baseTemplateForm;
    actorData.templateUseFlags = source->actorData.templateUseFlags;
    if (source->templateForms) {
        if (!templateForms) {
            templateForms = static_cast<TESForm**>(
                MemoryManager::GetSingleton().Allocate(kTemplateCount * sizeof(TESForm*), 0, false));
        }
        for (unsigned int index = 0; index < kTemplateCount; ++index)
            templateForms[index] = source->templateForms[index];
    } else {
        ::operator delete[](templateForms);
        templateForms = 0;
    }
    originalBaseTemplateForm = source->originalBaseTemplateForm;
    legendaryTemplate = source->legendaryTemplate;
    actorData.bleedoutOverride = source->actorData.bleedoutOverride;
}
}   // namespace f4m_140148280
