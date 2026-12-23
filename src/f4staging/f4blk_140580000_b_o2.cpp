// src/f4staging/f4blk_140580000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14058b0a0
namespace f4m_14058b0a0 {
class BGSKeyword;
class TBO_InstanceData;
template <class T> class BSScrapArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    const void* sourceFiles;
    unsigned int flags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char formType;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const override;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int initial);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    Entry* endEntry;
    Entry* entries;
};

extern BSTScatterTableBase<const BGSScene*, BGSKeywordForm*> DAT_1437146f0;

// src: PC_PDB_2019 0x14058b0a0
void BGSScene::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords, const TBO_InstanceData* instance) const
{
    BGSKeywordForm* keywordForm = nullptr;
    DAT_1437146f0.GetAt(this, keywordForm);
    if (keywordForm)
        keywordForm->CollectAllKeywords(keywords, instance);
}
}   // namespace f4m_14058b0a0

// @f4 0x14058b8f0
namespace f4m_14058b8f0 {
class BGSBaseAlias;
class BGSScene;
class BGSStoryEventManager;
class TESFile;
class TESQuest;

class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);

    bool IsDeleted() const { return ((iFormFlags >> 3) & 1u) != 0; }
    unsigned char GetFormType() const { return cFormType; }

private:
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESQuest : public TESForm {
public:
    void AddScene(BGSScene* scene);
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
    bool GetHasStage(unsigned short stage) const;

    unsigned char questData[0xf8 - sizeof(TESForm)];
    unsigned int uiEventID;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    unsigned int GetEventIndex(unsigned int eventCode) const;
};

class TESCondition {
public:
    void InitItem(TESForm* owner);

private:
    void* firstCondition;
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BGSScenePhase {
public:
    ~BGSScenePhase();
    void InitItem(BGSScene* scene);
    void GetQuestStages(unsigned short& begin, unsigned short& end) const;

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

enum SCENE_ACTION_TYPE {
    kTimerAction = 2,
    kRadioAction = 6
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void ClearData();
    virtual void SetActive(bool active);
    virtual void Copy(BGSSceneAction* action);
    virtual bool AllowsMissingActor() const;
    virtual void Reset();
    virtual SCENE_ACTION_TYPE GetType() const;

    unsigned int GetActorID() const { return actorID; }
    unsigned int GetActionID() const { return actionIDAndFlags & 0x3fffffffu; }

private:
    unsigned int actorID;
    unsigned char actionData[0x18 - 0xc];
    unsigned int actionIDAndFlags;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    unsigned short GetQuestStage() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = size;
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < count && result == UINT32_MAX; ++index) {
            if ((*this)[index] == value)
                result = index;
        }
        return result;
    }

    T* GetAt(unsigned int index)
    {
        return index < size ? static_cast<T*>(this->data) + index : nullptr;
    }

    void Clear(bool freeMemory = true)
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; index < size; ++index)
                items[index].~T();
            if (freeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int previous);
}

extern const unsigned short DAT_142cbbbc0;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

template <class Value>
class SceneMap {
    struct Entry {
        const BGSScene* key;
        Value value;
        Entry* next;
    };

public:
    bool GetAt(const BGSScene* scene, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(scene), 0);
        const Entry* entry = Find(scene, hash);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const BGSScene* scene, unsigned int hash) const
    {
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == scene) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return found;
    }

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* end;
    unsigned __int64 allocatorData;
    Entry* entries;
};

struct SCENE_QUESTSTAGEDATA {
    SCENE_QUESTSTAGEDATA() : begin(DAT_142cbbbc0), end(DAT_142cbbbc0) {}
    unsigned short begin;
    unsigned short end;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual void InitializeDataComponent();
    virtual void RevertDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
};

extern SceneMap<BGSKeywordForm*> DAT_1437146f0;
extern SceneMap<SCENE_QUESTSTAGEDATA> DAT_143714720;

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void InitItemImpl();

private:
    enum {
        kActorDialogue = 1u << 4,
        kRadioScene = 1u << 8,
        kActorDialogueState = 1u << 5,
        kQuestFormType = 0x50,
        kActorDialogueEvent = 0x41494441,
        kDialogueProgressionAction = 2,
        kActorActionCount = 4,
        kNoActorProgression = 0
    };

    void GetQuestStages(unsigned short& begin, unsigned short& end) const
    {
        SCENE_QUESTSTAGEDATA stages;
        DAT_143714720.GetAt(this, stages);
        begin = stages.begin;
        end = stages.end;
    }

    void VerifyQuestStage(unsigned short stage, const char*) const
    {
        if (stage != DAT_142cbbbc0 && pParentQuest)
            pParentQuest->GetHasStage(stage);
    }

    bool FUN_1402c21f0() const;
    bool AllowsPlayerDialogue() const
    {
        if (pTemplateScene)
            return pTemplateScene->FUN_1402c21f0();
        return ((uiFlags >> 5) & 1u) != 0;
    }

    bool HasRadioFlag() const { return ((uiFlags >> 8) & 1u) != 0; }

    static unsigned int ReplaceProgressionFlags(unsigned int flags, unsigned int actionType, unsigned int progression)
    {
        // Each action has one bit for pausing the scene and one for ending it.
        for (unsigned int type = 0; type < 2; ++type) {
            const unsigned int mask = 1u << (actionType * 2 + type);
            if (type + 1 == progression)
                flags |= mask;
            else
                flags &= ~mask;
        }
        return flags;
    }

    void ClearDialogueProgressionFlags(unsigned int aliasID)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            const unsigned int flags = ActorProgressionFlagsA[index];
            ActorProgressionFlagsA[index] = ReplaceProgressionFlags(flags, kDialogueProgressionAction, kNoActorProgression);
        }
    }

    void SetActorProgressionFlags(unsigned int aliasID, unsigned int actionType, unsigned int progression)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            unsigned int* flags = ActorProgressionFlagsA.GetAt(index);
            *flags = ReplaceProgressionFlags(*flags, actionType, progression);
        }
    }

    unsigned int m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    // The loader stores numeric IDs in these slots until the scene is linked.
    union {
        TESQuest* pParentQuest;
        unsigned int parentQuestFormID;
    };
    union {
        BGSScene* pTemplateScene;
        unsigned int templateSceneFormID;
    };
    unsigned int uiFlags;
    TESCondition RepeatConditions;
};

// src: PC_PDB_2019 0x14058b8f0
void BGSScene::InitItemImpl()
{
    if (!IsDeleted()) {
        bool radio = false;
        unsigned int templateID = templateSceneFormID;
        if (templateID) {
            AddCompileIndex(templateID, GetFile(-1));
            pTemplateScene = dynamic_cast<BGSScene*>(GetFormByNumericID(templateID));
        }

        unsigned int parentID = parentQuestFormID;
        AddCompileIndex(parentID, GetFile(-1));
        TESForm* parent = GetFormByNumericID(parentID);
        TESQuest* quest;
        if (parent && parent->GetFormType() == kQuestFormType) {
            quest = static_cast<TESQuest*>(parent);
            pParentQuest = quest;
            quest->AddScene(this);
            if (quest->uiEventID == BGSStoryEventManager::QInstance().GetEventIndex(kActorDialogueEvent)) {
                uiFlags |= kActorDialogue;
                m_uFlags |= kActorDialogueState;
            }

            unsigned short beginStage, endStage;
            GetQuestStages(beginStage, endStage);
            VerifyQuestStage(beginStage, "scene begin");
            VerifyQuestStage(endStage, "scene end");

            char stageDescription[80];
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex) {
                PhasesA[phaseIndex]->InitItem(this);
                PhasesA[phaseIndex]->GetQuestStages(beginStage, endStage);
                if (beginStage != DAT_142cbbbc0) {
                    FormatTextBuffer(stageDescription, sizeof(stageDescription), "phase %u begin", phaseIndex + 1);
                    VerifyQuestStage(beginStage, stageDescription);
                }
                if (endStage != DAT_142cbbbc0) {
                    FormatTextBuffer(stageDescription, sizeof(stageDescription), "phase %u end", phaseIndex + 1);
                    VerifyQuestStage(endStage, stageDescription);
                }
            }

            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                if (!pParentQuest->GetAlias(ActorsA[actorIndex])) {
                    ActorsA.RemoveAt(actorIndex);
                    --actorIndex;
                }
            }

            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex) {
                ActionsA[actionIndex]->InitItem(this);
                unsigned int actorID = ActionsA[actionIndex]->GetActorID();
                switch (ActionsA[actionIndex]->GetType()) {
                case kTimerAction: {
                    BGSSceneActionTimer* timer = static_cast<BGSSceneActionTimer*>(ActionsA[actionIndex]);
                    endStage = timer->GetQuestStage();
                    if (endStage != DAT_142cbbbc0) {
                        FormatTextBuffer(stageDescription, sizeof(stageDescription), "action %u", timer->GetActionID());
                        VerifyQuestStage(endStage, stageDescription);
                    }
                    break;
                }
                case kRadioAction:
                    if (!HasRadioFlag())
                        uiFlags |= kRadioScene;
                    radio = true;
                    break;
                default:
                    radio = false;
                    break;
                }
                if (!pParentQuest->GetAlias(actorID)) {
                    ActionsA[actionIndex]->ClearData();
                    ActionsA.RemoveAt(actionIndex);
                    --actionIndex;
                }
            }
        } else {
            quest = nullptr;
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex)
                delete PhasesA[phaseIndex];
            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex)
                delete ActionsA[actionIndex];
            PhasesA.Clear();
            ActionsA.Clear();
            ActorsA.Clear();
            ActorFlagsA.Clear();
            ActorProgressionFlagsA.Clear();
            pParentQuest = nullptr;
        }

        RepeatConditions.InitItem(this);
        BGSKeywordForm* keywordForm = nullptr;
        if (DAT_1437146f0.GetAt(this, keywordForm) && keywordForm)
            keywordForm->InitComponent(quest);

        if (AllowsPlayerDialogue()) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex)
                ClearDialogueProgressionFlags(ActorsA[actorIndex]);
        }
        if (radio) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                for (unsigned int actionType = 0; actionType < kActorActionCount; ++actionType)
                    SetActorProgressionFlags(ActorsA[actorIndex], actionType, kNoActorProgression);
            }
        }
    }
}
}   // namespace f4m_14058b8f0
