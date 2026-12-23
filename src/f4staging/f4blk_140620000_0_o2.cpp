// src/f4staging/f4blk_140620000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1406203b0
namespace f4m_1406203b0 {
class TESFile;
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void InitItemImpl();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }
    bool IsDeleted() const { return (formFlags >> 6) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESQuest : public TESForm {
public:
    bool GetHasStage(unsigned short stage) const;
};

class TESTopic : public TESForm {
public:
    char dialogueData[0x20];
    TESQuest* pOwnerQuest;
};

class BGSSoundOutput : public TESForm {};
class TESActorBase : public TESForm {};
class BGSScene : public TESForm {};
class TESGlobal : public TESForm {};

class BGSDefaultObjectManager {
public:
    char precedingObjects[0x628];
    BGSSoundOutput* defaultDialogueOutput;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class TESCondition {
public:
    void InitItem(TESForm* owner);
    void* firstCondition;
};

class TESResponse {
public:
    void InitItem(TESForm* owner);
    void* responseData;
    TESResponse* next;
};

class ResponseListWrapper {
public:
    TESResponse* head;
};

struct TOPIC_INFO_DATA {
    enum Flag {
        kRandom = 0x0002,
        kRequiresPlayerActivation = 0x0008,
        kRandomEnd = 0x0020,
        kSoundOutputModel = 0x2000,
    };

    uint16_t flags;
    uint16_t resetHours;

    bool HasSoundOutputModel() const { return (flags >> 13) & 1; }
    bool IsInfoGroup() const { return (flags >> 8) & 1; }
    bool UsesRandomChildren() const { return (flags >> 9) & 1; }
    bool RequiresPlayerActivation() const { return (static_cast<uint8_t>(flags >> 3) & 1u) != 0; }

    static void SetFlag(uint16_t& flags, Flag flag, bool enabled) {
        flags = static_cast<uint16_t>(enabled ? flags | flag : flags & ~flag);
    }

    float GetResetHours() const { return resetHours * (1.0f / 65535.0f); }
    void SetResetHours(float hours) { resetHours = static_cast<uint16_t>(hours * 65535.0f); }
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);
int FormatTextBuffer(char* text, size_t capacity, const char* format, ...);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* FindEntry(const Entry* storage, unsigned int hash, const Key& key) const {
        const Entry* match = nullptr;
        if (storage) {
            const Entry* entry = storage + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const {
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
    const Entry* terminator;
    void* allocatorState;
    const Entry* entries;
};

class TESTopicInfo;
struct TopicInfoQuestStages {
    unsigned short start;
    unsigned short end;
};
extern BSTScatterTableBase<const TESTopicInfo*, TopicInfoQuestStages> DAT_143717b60;
extern const unsigned short DAT_142cbbbc0;

class TESTopicInfo : public TESForm {
public:
    virtual void InitItemImpl();
    BGSSoundOutput* GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput* model);
    TESTopicInfo* GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo* parent);
    TESActorBase* GetSpeaker() const;
    void SetSpeaker(TESActorBase* speaker);
    BGSScene* GetScene() const;
    void SetScene(BGSScene* scene);

private:
    TESQuest* GetOwnerQuest() const { return pParentTopic ? pParentTopic->pOwnerQuest : nullptr; }
    void GetQuestStages(unsigned short& start, unsigned short& end) const {
        TopicInfoQuestStages stages = { DAT_142cbbbc0, DAT_142cbbbc0 };
        DAT_143717b60.GetAt(this, stages);
        start = stages.start;
        end = stages.end;
    }

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};

// src: PC_PDB_2019 0x1406203b0
void TESTopicInfo::InitItemImpl() {
    if (IsInitialized())
        return;

    TESFile* file = GetFile(-1);
    uint32_t soundID = 0;
    if (m_Data.HasSoundOutputModel()) {
        BGSSoundOutput* output = GetSoundOutputModel();
        if (output) {
            soundID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(output));
            if (soundID) {
                AddCompileIndex(soundID, GetFile(-1));
                output = dynamic_cast<BGSSoundOutput*>(GetFormByNumericID(soundID));
                if (!output) {
                    m_Data.flags &= static_cast<uint16_t>(~0x2000);
                    output = nullptr;
                }
            }
            SetSoundOutputModel(output);
        } else {
            SetSoundOutputModel(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultDialogueOutput);
        }
    }

    if (pDataInfo) {
        uint32_t dataInfoID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pDataInfo));
        AddCompileIndex(dataInfoID, file);
        TESForm* dataInfo = GetFormByNumericID(dataInfoID);
        if (dataInfo && dataInfo->formType == 0x4f) {
            pDataInfo = static_cast<TESTopicInfo*>(dataInfo);
        } else {
            pDataInfo = nullptr;
            char description[260];
            if (TESQuest* quest = GetOwnerQuest()) {
                const uint32_t questID = quest->formID;
                const uint32_t infoID = formID;
                const char* editorID = quest->GetFormEditorID();
                FormatTextBuffer(description, sizeof(description), "Info (%08X) in quest '%s' (%08X)",
                                 infoID, editorID, questID);
            } else {
                FormatTextBuffer(description, sizeof(description), "Info (%08X) in unknown quest", formID);
            }
        }
    }

    TESTopicInfo* parent = GetParentInfoGroup();
    if (parent) {
        uint32_t parentID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
        if (parentID) {
            AddCompileIndex(parentID, GetFile(-1));
            if (!(parent = dynamic_cast<TESTopicInfo*>(GetFormByNumericID(parentID))))
                goto setParentGroup;
        }
        if (IsDeleted())
            parent = nullptr;
    setParentGroup:
        SetParentInfoGroup(parent);
        if (parent) {
            if (!parent->m_Data.IsInfoGroup()) {
                m_Data.SetResetHours(parent->m_Data.GetResetHours());
                pResetGlobal = parent->pResetGlobal;
            }
            if (parent->m_Data.UsesRandomChildren()) {
                uint16_t flags = m_Data.flags;
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandomEnd, false);
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandom, true);
                m_Data.flags = flags;
            }
            if (parent->m_Data.RequiresPlayerActivation())
                m_Data.flags |= TOPIC_INFO_DATA::kRequiresPlayerActivation;
        }
    }

    if (TESActorBase* speaker = GetSpeaker()) {
        uint32_t speakerID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(speaker));
        if (speakerID) {
            AddCompileIndex(speakerID, GetFile(-1));
            speaker = dynamic_cast<TESActorBase*>(GetFormByNumericID(speakerID));
        }
        SetSpeaker(speaker);
    }

    TESCondition* conditions = &objConditions;
    if (conditions)
        conditions->InitItem(this);
    for (TESResponse* response = m_ListResponses.head; response; response = response->next)
        response->InitItem(this);

    if (BGSScene* scene = GetScene()) {
        uint32_t sceneID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(scene));
        if (sceneID) {
            AddCompileIndex(sceneID, GetFile(-1));
            scene = dynamic_cast<BGSScene*>(GetFormByNumericID(sceneID));
        }
        SetScene(scene);
    }

    unsigned short startStage;
    unsigned short endStage;
    GetQuestStages(startStage, endStage);
    TESQuest* startQuest = GetOwnerQuest();
    if (startStage != DAT_142cbbbc0 && startQuest)
        startQuest->GetHasStage(startStage);
    TESQuest* endQuest = GetOwnerQuest();
    if (endStage != DAT_142cbbbc0 && endQuest)
        endQuest->GetHasStage(endStage);

    if (!parent || parent->m_Data.IsInfoGroup() || !parent->IsInitialized()) {
        if (TESGlobal* resetGlobal = pResetGlobal) {
            uint32_t resetID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(resetGlobal));
            if (resetID) {
                AddCompileIndex(resetID, GetFile(-1));
                resetGlobal = dynamic_cast<TESGlobal*>(GetFormByNumericID(resetID));
            }
            pResetGlobal = resetGlobal;
        }
    }
    SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
}
}   // namespace f4m_1406203b0

// @f4 0x1406208b0
namespace f4m_1406208b0 {
extern "C" void FUN_140621ff0(void* self, void* a);
extern "C" void FUN_140622280(void* self, uint32_t a);
extern "C" void FUN_140622780(void* self, uint32_t a);
extern "C" void FUN_1406224a0(void* self, uint32_t a);
extern "C" void FUN_140622f80(void* self, uint16_t a, uint16_t b);
extern "C" char DAT_142c4bb83;
extern "C" uint16_t DAT_142cbbbc0;

struct Cls_1406208b0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[5];
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38[8];
    uint64_t unk40;
};

extern "C" void FUN_1406208b0(Cls_1406208b0* self)
{
    self->unk40 = 0x1ffffULL;
    self->unk1a = 0x4f;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    FUN_140621ff0(self, &DAT_142c4bb83);
    FUN_140622280(self, 0);
    FUN_140622780(self, 0);
    FUN_1406224a0(self, 0);
    uint16_t dx = DAT_142cbbbc0;
    FUN_140622f80(self, dx, dx);
}
}   // namespace f4m_1406208b0

// @f4 0x140620920
namespace f4m_140620920 {
class TESTopicInfo;
class TESTopic;
class TESGlobal;
struct TESCondition {
  void *head;
};
struct ResponseListWrapper {
  void *responses;
};
extern void FUN_140619bb0(TESTopic *, TESTopicInfo *);
extern void FUN_14072aec0(TESCondition *);
extern void FUN_14061f100(ResponseListWrapper *);
extern void FUN_1406224a0(TESTopicInfo *, unsigned);
extern void FUN_140622f80(TESTopicInfo *, unsigned short, unsigned short);
extern unsigned short DAT_142cbbbc0;
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);

template <class T> struct TopicTable {
  struct Entry {
    const TESTopicInfo *key;
    T value;
    Entry *next;
  };
  unsigned allocator, capacity, freeCount, freeOffset;
  Entry *sentinel;
  unsigned __int64 allocatorState;
  Entry *entries;
  void MoveEntry(Entry *entry, Entry *next) {
    entry->next = 0;
    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
    next->next = 0;
  }

  void RemoveTail(Entry *entry, Entry *prev) {
    if (prev)
      prev->next = sentinel;
    entry->next = 0;
  }

  Entry *GetBucket(unsigned hash) const {
    return entries + (hash & (capacity - 1));
  }
};
enum CHARISMA_CHALLENGE_DIFFICULTY { ChallengeNone };
struct AlwaysMatchFunctor {};
extern TopicTable<unsigned> DAT_143717c20;
extern TopicTable<CHARISMA_CHALLENGE_DIFFICULTY> DAT_143717c50;
extern TopicTable<TESTopicInfo *> DAT_143717bc0;
extern TopicTable<BSFixedString> DAT_143717bf0;
extern bool FUN_140624960(TopicTable<BSFixedString> *,
                          TopicTable<BSFixedString>::Entry *, unsigned,
                          const TESTopicInfo *const &, AlwaysMatchFunctor &);
class TESTopicInfo {
public:
  virtual void ClearData();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned __int64 formTypeData;
  TESTopic *pParentTopic;
  TESGlobal *pResetGlobal;
  TESTopicInfo *pDataInfo;
  TESCondition objConditions;
  unsigned short iInfoIndex;
  unsigned char ucSubtitlePriority;
  bool bSaidOnce;
  unsigned m_Data;
  ResponseListWrapper m_ListResponses;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
};

// src: PC_PDB_2019 0x140620920
void TESTopicInfo::ClearData() {
  if (!IsTemporary()) {
    if (iInfoIndex != 0xffff && pParentTopic)
      FUN_140619bb0(pParentTopic, this);
    FUN_14072aec0(&objConditions);
    FUN_14061f100(&m_ListResponses);
    FUN_1406224a0(this, 0);
    FUN_140622f80(this, DAT_142cbbbc0, DAT_142cbbbc0);
  }
  {
    typedef TopicTable<unsigned>::Entry Entry;
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717c20.entries) {
      Entry *entry = DAT_143717c20.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717c20.sentinel) {
              DAT_143717c20.RemoveTail(entry, prev);
            } else {
              DAT_143717c20.MoveEntry(entry, next);
            }
            ++DAT_143717c20.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717c20.sentinel);
      }
    }
  }
  {
    typedef TopicTable<CHARISMA_CHALLENGE_DIFFICULTY>::Entry Entry;
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717c50.entries) {
      Entry *entry = DAT_143717c50.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717c50.sentinel) {
              DAT_143717c50.RemoveTail(entry, prev);
            } else {
              DAT_143717c50.MoveEntry(entry, next);
            }
            ++DAT_143717c50.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717c50.sentinel);
      }
    }
  }
  {
    typedef TopicTable<TESTopicInfo *>::Entry Entry;
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717bc0.entries) {
      Entry *entry = DAT_143717bc0.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717bc0.sentinel) {
              DAT_143717bc0.RemoveTail(entry, prev);
            } else {
              DAT_143717bc0.MoveEntry(entry, next);
            }
            ++DAT_143717bc0.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717bc0.sentinel);
      }
    }
  }
  {
    const TESTopicInfo *key = this;
    unsigned hash;
    AlwaysMatchFunctor match;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    FUN_140624960(&DAT_143717bf0, DAT_143717bf0.entries, hash, key, match);
  }
}
}   // namespace f4m_140620920

// @f4 0x140620b90
namespace f4m_140620b90 {
extern "C" void FUN_140619bb0(void* rcx, void* rdx);

extern "C" void FUN_140620b90(void* rcx, void* rdx)
{
    if (rdx != nullptr)
    {
        FUN_140619bb0(rdx, rcx);
    }
}
}   // namespace f4m_140620b90

// @f4 0x140620bb0
namespace f4m_140620bb0 {
struct TopicForm;
typedef void (*TopicStateSetter)(TopicForm*, bool);

struct TopicForm
{
    const void* const* dispatch;
};

struct TopicInfo
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t fileIndex;
    uint8_t formType;
    TopicForm* linkedTopic;

    void FUN_140620bb0(bool enabled);
};

void FUN_140153d90(TopicInfo* info, bool enabled);

void TopicInfo::FUN_140620bb0(bool enabled)
{
    const uint32_t flags = formFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && enabled)
    {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && linkedTopic)
        {
            TopicForm* topic = linkedTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    return FUN_140153d90(this, enabled);
}
}   // namespace f4m_140620bb0

// @f4 0x140620cb0
namespace f4m_140620cb0 {
uint64_t FUN_140152c90(uint32_t);

extern uint32_t DAT_1436d6f60;
extern uint32_t DAT_1436d6810;

struct ObservedLayout2 {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldc;
    uint32_t field10;
};

struct ObservedLayout3 {
    uint8_t unknown0[8];
    uint32_t field8;
    uint32_t fieldc;
};

void FUN_140620cb0(uint64_t arg1, ObservedLayout2* typed2, const ObservedLayout3* typed3)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        typed2->field0 = 0;
        if (!(reinterpret_cast<uintptr_t>(typed3) == 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            if (!(value401 == 0)) {
                const uint32_t value491 = typed3->fieldc;
                if (!(value491 == 0)) {
                    if (!(value491 != 10)) {
                        const uint32_t value621 = typed3->field8;
                        const uint64_t callResult661 = FUN_140152c90(value621);
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        if (!(callResult661 != value711)) {
                            const uint32_t value771 = DAT_1436d6810;
                            typed2->fieldc = 7;
                            typed2->field0 = value771;
                            const uint32_t value921 = *reinterpret_cast<const uint32_t*>(value401 + 0x14);
                            typed2->field4 = 0;
                            typed2->field10 = 0;
                            typed2->field8 = value921;
                        }
                    }
                } else {
                    const uint32_t value1201 = DAT_1436d6f60;
                    const uint32_t value1261 = typed3->field8;
                    if (!(value1261 != value1201)) {
                        const uint32_t value1321 = DAT_1436d6810;
                        typed2->fieldc = 10;
                        typed2->field0 = value1321;
                        const uint64_t value1471 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1471 + 0x14);
                        typed2->field4 = 0;
                        typed2->field10 = 0;
                        typed2->field8 = value1511;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140620cb0

// @f4 0x140620d70
namespace f4m_140620d70 {
// src: RTTI .?AVTESTopicInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESTopicInfo {
public:
    virtual void FUN_140620d70();  // vtable slot 26
};

// Does nothing in this class.
void TESTopicInfo::FUN_140620d70()
{
}
}   // namespace f4m_140620d70

// @f4 0x140620d80
namespace f4m_140620d80 {
struct FUN_140620d80_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern FUN_140620d80_Info DAT_143716438[];

struct FUN_140620d80_Data
{
    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

// Reasoned: the table value for the data's type, 8 without data.
struct FUN_140620d80_Object
{
    uint32_t FUN_140620d80() const;

    uint8_t             unk00[0x20];
    FUN_140620d80_Data* data; // 0x20
};

uint32_t FUN_140620d80_Object::FUN_140620d80() const
{
    if (data)
        return DAT_143716438[data->type].value;
    return 8;
}
}   // namespace f4m_140620d80

// @f4 0x140620db0
namespace f4m_140620db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

void FUN_140620db0(UnkObject* self, uint16_t value) {
    self->unk40 = value;
}
}   // namespace f4m_140620db0

// @f4 0x140620dc0
namespace f4m_140620dc0 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110 (this instantiation)
    uint64_t Allocate(uint64_t size, T*& data);
};

// src: PC_PDB_2019 (class name)
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    // src: PC_PDB_2019 0x140044040 (this instantiation)
    bool Set(const T* text, uint64_t maxLength)
    {
        uint64_t length = text ? strlen(text) : 0;
        uint64_t needed = maxLength ? maxLength + 1 : length + 1;
        T* oldData = data;
        if (needed > capacity) {
            uint64_t allocated = this->Allocate(needed, data);
            capacity = (uint16_t)(allocated <= 0xFFFF ? allocated : 0xFFFF);
            if (capacity < needed) {
                needed = capacity;
            }
        }
        if (needed <= length) {
            length = needed - 1;
        }
        if (data) {
            if (text) {
                if (capacity >= 1) {
                    uint64_t room = capacity < length ? capacity : length;
                    if (text + length > data && data + room > text) {
                        memmove_s(data, room, text, length);
                    } else {
                        memcpy_s(data, room, text, length);
                    }
                    data[length] = 0;
                    size = (uint16_t)(length <= 0xFFFF ? length : 0xFFFF);
                } else {
                    size = 0;
                }
            } else if (needed) {
                data[0] = 0;
                size = 0;
            } else {
                data = 0;
                size = 0;
                capacity = 0;
            }
            if (oldData != data && oldData) {
                MemoryManager::Instance().Deallocate(oldData, false);
            }
        }
        return length != 0;
    }

    // src: PC_PDB_2019 0x14006e150
    BSStringT& operator+=(const T* text);

    T* data;            // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class TESResponse
{
public:
    // src: PC_PDB_2019 0x1406123a0
    const char* GetResponseText() const;

    uint64_t unk00;
    TESResponse* next;  // 08
};

// src: PC_PDB_2019 (class name)
class ResponseListWrapper
{
public:
    TESResponse* head;  // 00
};

// src: PC_PDB_2019 (class name)
class TESTopicInfo
{
public:
    // src: PC_PDB_2019 0x140620dc0
    void GetInfoDisplayText(BSString& text, bool firstOnly);

protected:
    // src: PC_PDB_2019 0x140623df0
    ResponseListWrapper* GetResponseList(ResponseListWrapper* buffer);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TESTopicInfo* sharedInfo;       // 30  src: reasoned name
    uint64_t unk38;
    uint64_t unk40;
    ResponseListWrapper responses;  // 48  src: reasoned name
};

extern const char DAT_142cbe15c[];

// src: PC_PDB_2019 0x140620dc0
void TESTopicInfo::GetInfoDisplayText(BSString& text, bool firstOnly)
{
    text.Set(0, 0);

    ResponseListWrapper* list = sharedInfo ? sharedInfo->GetResponseList(0) : &responses;
    if (sharedInfo) {
        TESTopicInfo* shared = sharedInfo;
        list = shared->sharedInfo ? shared->sharedInfo->GetResponseList(0) : &shared->responses;
        text += "<<Shared>> ";
    }

    for (TESResponse* response = list->head; response; response = response->next) {
        text += response->GetResponseText();
        if (response->next) {
            text += DAT_142cbe15c;
        }
        if (firstOnly) {
            break;
        }
    }
}
}   // namespace f4m_140620dc0

// @f4 0x140620f20
namespace f4m_140620f20 {
// The lock guarding the global map.
struct F20Lock {
    char unk00[0x08];  // 00
};

void FUN_141b10930(F20Lock* lock) throw();   // locks for reading
void FUN_141b10bf0(F20Lock* lock) throw();   // unlocks for reading

// Holds a read lock while in scope.
struct F20ReadLocker {
    F20Lock* lock;

    explicit F20ReadLocker(F20Lock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    ~F20ReadLocker()
    {
        FUN_141b10bf0(lock);
    }
};

// A list of ids.
struct F20IdList {
    uint32_t* data;        // 00
    char unk08[0x08];      // 08
    uint32_t size;         // 10
};

// One entry of the global map (24 bytes): its form, its id list and the chain link.
struct F20Entry {
    const void* key;       // 00
    F20IdList* ids;        // 08
    F20Entry* next;        // 10
};

// A form as this code reads it: flags at +0x10 and +0x44.
struct F20Form {
    char unk00[0x10];      // 00
    uint32_t flags;        // 10
    char unk14[0x30];      // 14
    uint16_t moreFlags;    // 44
};

// What is looked for: its id at +0x14.
struct F20Item {
    char unk00[0x14];      // 00
    uint32_t id;           // 14
};

extern F20Lock DAT_1459db510;       // the map's lock
extern uint32_t DAT_143717a74;      // the map's capacity
extern F20Entry* DAT_143717a80;     // the map's sentinel
extern F20Entry* DAT_143717a90;     // the map's entries

void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed) throw();  // hashes a key

// The id list filed for a form.
__forceinline bool F20Lookup(const F20Form* form, F20IdList*& ids)
{
    uint32_t hash;
    FUN_141b10830(&hash, form, 0);
    F20Entry* found = NULL;
    F20Entry* entries = DAT_143717a90;
    if (entries) {
        F20Entry* entry = &entries[hash & (DAT_143717a74 - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == form) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_143717a80);
        }
    }
    const bool hasEntry = found != NULL;
    if (hasEntry) {
        ids = found->ids;
    }
    return hasEntry;
}

inline bool F20Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

inline bool F20Clear16(uint16_t flags, int bit)
{
    return ~(flags >> bit) & 1;
}

// src: reasoned name (whether a form lists an item; the real name is not known yet).
// For a form with flag 6 set and flag 11 of its second flags clear: whether the id list filed for it (under the
// map's read lock) holds the item's id.
bool FUN_140620f20(F20Form* form, F20Item* item)
{
    bool result = false;
    if (F20Bit(form->flags, 6) && F20Clear16(form->moreFlags, 11)) {
        F20ReadLocker locker(&DAT_1459db510);
        F20IdList* ids;
        if (F20Lookup(form, ids) && ids) {
            const uint32_t size = ids->size;
            const uint32_t id = item->id;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
                if (ids->data[i] == id) {
                    index = i;
                }
            }
            result = index != 0xFFFFFFFF;
        }
    }
    return result;
}
}   // namespace f4m_140620f20
