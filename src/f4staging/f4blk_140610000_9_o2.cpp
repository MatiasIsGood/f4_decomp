// src/f4staging/f4blk_140610000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1406191d0
namespace f4m_1406191d0 {
class TESFile;

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void FUN_141b10830(uint32_t& crc, uint64_t key, uint32_t seed);
}

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* FUN_140152c90(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* FUN_140153690(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void FUN_1401549f0(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void FUN_140153d70(bool initialized);
    // src: symbol map (TESForm::InitItem)
    void FUN_140152bc0();

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    uint8_t pad08[0x10 - 0x08];
};

class TESTopic;

class TESQuest : public TESForm
{
public:
    // src: symbol map (TESQuest::AddTopic)
    void FUN_1405df8a0(TESTopic* topic);
};

class BGSDialogueBranch : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class TESTopicInfo : public TESForm
{
public:
    // src: symbol map (TESTopicInfo::SetInfoIndex)
    void FUN_140620db0(uint16_t index);

    TESTopic* pParentTopic;     // 20
};

// src: PC_PDB_2019 (DIALOGUE_DATA)
struct DIALOGUE_DATA
{
    uint8_t cFlags;     // 00
    uint8_t eType;      // 01
    uint16_t eSubtype;  // 02
};

// src: reasoned name (the topic -> owner quest form ID table filled while the topics load)
struct TopicQuestMap
{
    struct Entry
    {
        TESTopic* key;      // 00
        uint32_t value;     // 08
        Entry* next;        // 10
    };

    Entry* Find(TESTopic* key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, (uint64_t)key, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(TESTopic* key, uint32_t& value) const
    {
        Entry* entry = Find(key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;    // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;      // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* m_entries;       // 28
};

extern TopicQuestMap DAT_1437178c0;

class TESTopic : public TESForm, public TESFullName
{
public:
    // src: PC_PDB_2019 (TESTopic::InfoTree)
    struct InfoTree;

    virtual void InitItemImpl();

    // src: symbol map (TESTopic::Compact)
    void FUN_14061bf50(bool shrink);
    // src: symbol map (TESTopic::InitInfoTree)
    void FUN_14061c3f0();

    DIALOGUE_DATA m_Data;                   // 30
    uint32_t m_uiPriorityAndJournalIndex;   // 34
    BGSDialogueBranch* pOwnerBranch;        // 38
    TESQuest* pOwnerQuest;                  // 40
    BGSKeyword* pSubtypeKeyword;            // 48
    TESTopicInfo** pTopicInfosA;            // 50
    InfoTree* pInfoTree;                    // 58
    uint32_t uiNumTopicInfos;               // 60
    uint32_t uiTopicInfoAllocSize;          // 64
    uint32_t uiFirstFileOffset;             // 68
    BSFixedString cFormEditorID;            // 70
};

// src: PC_PDB_2019 0x1406191d0
void TESTopic::InitItemImpl()
{
    if (IsInitialized())
        return;
    FUN_140153d70(true);
    FUN_14061bf50(true);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        if (pTopicInfosA[i])
            pTopicInfosA[i]->FUN_140620db0(i);
    }
    uint32_t uiid;
    if (!pOwnerQuest) {
        uiid = 0;
        uint32_t questID = 0;
        if (DAT_1437178c0.GetAt(this, questID) && questID) {
            pOwnerQuest = (TESQuest*)(uintptr_t)questID;
            uiid = (uint32_t)(uintptr_t)pOwnerQuest;
            if (uiid) {
                FUN_1401549f0(uiid, FUN_140153690(-1));
                pOwnerQuest = dynamic_cast<TESQuest*>(FUN_140152c90(uiid));
            }
        }
    }
    if (pOwnerBranch) {
        uiid = (uint32_t)(uintptr_t)pOwnerBranch;
        FUN_1401549f0(uiid, FUN_140153690(-1));
        TESForm* form = FUN_140152c90(uiid);
        if (form && form->m_formType == 0x77)
            pOwnerBranch = static_cast<BGSDialogueBranch*>(form);
        else
            pOwnerBranch = 0;
    }
    if (pOwnerQuest)
        pOwnerQuest->FUN_1405df8a0(this);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        TESTopicInfo* info = pTopicInfosA[i];
        if (info) {
            info->pParentTopic = this;
            info->FUN_140152bc0();
            info->FUN_140620db0(i);
        }
    }
    FUN_14061c3f0();
    uint32_t tempID = (uint32_t)(uintptr_t)pSubtypeKeyword;
    if (tempID) {
        FUN_1401549f0(tempID, FUN_140153690(-1));
        pSubtypeKeyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(tempID));
    }
    if (pSubtypeKeyword && m_Data.eSubtype != 0)
        pSubtypeKeyword = 0;
}
}   // namespace f4m_1406191d0

// @f4 0x140619430
namespace f4m_140619430 {
struct FormV {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void SetDelete(bool);
};
struct TESTopic {
    void* vt; char pad[8]; unsigned int flags; char pad2[0x2c]; FormV* owner;
    void FUN_140153d90(bool);
    void FUN_140619430(bool deleted);
};
void TESTopic::FUN_140619430(bool deleted) {
    unsigned int f = flags;
    if (!(static_cast<unsigned char>(f >> 14) & 1) && deleted && (static_cast<unsigned char>(f >> 3) & 1) && owner)
        owner->SetDelete(true);
    FUN_140153d90(deleted);
}
}   // namespace f4m_140619430

// @f4 0x140619490
namespace f4m_140619490 {
// addr: 0x140619490
// src: public PC_PDB_2019 0x140619490 TESTopic::BelongsInGroup

struct GroupForm_140619490
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140619490
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool BelongsInGroup(GroupForm_140619490* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Topic_140619490
{
    char pad00[0x40];
    Quest_140619490* pOwnerQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d6f30;

bool FUN_1401547e0(const Quest_140619490* apForm, unsigned int aiFormID);

bool FUN_140619490(Topic_140619490* self, GroupForm_140619490* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140619490* quest = self->pOwnerQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && FUN_1401547e0(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d6f30)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140619490

// @f4 0x140619560
namespace f4m_140619560 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (TESTopic); ownerQuest after CommonLibF4 TESForms.h
class TESTopic : public TESForm
{
public:
    void FUN_140619560(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x20];
    TESQuest* ownerQuest;   // 040
};

void TESTopic::FUN_140619560(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = ownerQuest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_140619560

// @f4 0x1406195b0
namespace f4m_1406195b0 {
extern char DAT_14371643c[];
struct Rec { int key; char rest[0x24]; };
int FUN_1406195b0(int key)
{
    const Rec* table = (const Rec*)DAT_14371643c;
    int found = 0x7d;
    unsigned int index = 0;
loop:
    if (index >= 0x7d) goto done;
    if (table[index].key == key) found = (int)index;
    ++index;
    if (found == 0x7d) goto loop;
done:
    return found;
}
}   // namespace f4m_1406195b0

// @f4 0x1406195e0
namespace f4m_1406195e0 {
extern "C" float DAT_142c4b7a8;
extern "C" float DAT_142c48d60;

extern "C" void FUN_1406195e0(void* self, float value)
{
    uint32_t eax = 0;
    if (value > DAT_142c4b7a8) {
        eax = 0xFF;
    } else if (value >= DAT_142c48d60) {
        eax = static_cast<uint32_t>(static_cast<int64_t>(value));
    }
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x34);
    *field = (*field & 0xFFFFFF) | (eax << 24);
}
}   // namespace f4m_1406195e0

// @f4 0x140619620
namespace f4m_140619620 {
struct FUN_140619620_Info
{
    uint8_t flag;
    uint8_t unk01[0x27];
};

extern const FUN_140619620_Info DAT_143716444[]; // per-type flags (40-byte stride)

// Reasoned: whether the flag for this object's type (0x32) is clear.
struct FUN_140619620_Object
{
    bool FUN_140619620() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

bool FUN_140619620_Object::FUN_140619620() const
{
    return DAT_143716444[type].flag == 0;
}
}   // namespace f4m_140619620

// @f4 0x140619640
namespace f4m_140619640 {
class TESTopicInfo
{
public:
    unsigned int GetFormID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 20); }
};
class TESTopic
{
public:
    unsigned int GetInfoCount() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 96); }
    TESTopicInfo* GetInfo(unsigned int index) const
    {
        if (index >= GetInfoCount())
            return 0;
        return (*reinterpret_cast<TESTopicInfo* const* const*>(reinterpret_cast<const char*>(this) + 80))[index];
    }
    TESTopicInfo* GetInfoByID(unsigned int aiInfoID, bool abReverse);
};

// src: PC_PDB_2019 0x140619640
TESTopicInfo* TESTopic::GetInfoByID(unsigned int aiInfoID, bool abReverse)
{
    TESTopicInfo* found = 0;
    if (abReverse && GetInfoCount())
    {
        for (unsigned int i = GetInfoCount(); i; --i)
        {
            TESTopicInfo* info = (*reinterpret_cast<TESTopicInfo***>(reinterpret_cast<char*>(this) + 80))[i - 1];
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = 1;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < GetInfoCount(); ++i)
        {
            TESTopicInfo* info = GetInfo(i);
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = GetInfoCount();
            }
        }
    }
    return found;
}
}   // namespace f4m_140619640

// @f4 0x1406196f0
namespace f4m_1406196f0 {
struct EntryItem // src: reasoned
{
    uint64_t headerData[2]; // src: reasoned
    uint32_t flags;         // src: reasoned

    bool IsFilteredOut() const // src: reasoned
    {
        return ( ( flags >> 5 ) & 1 ) != 0;
    }
};

struct EntryOwner // src: reasoned
{
    void*                 vftable;   // src: reasoned
    uint64_t              field08;   // src: reasoned
    uint64_t              field10;   // src: reasoned
    uint64_t              field18;   // src: reasoned
    uint64_t              field20;   // src: reasoned
    uint64_t              field28;   // src: reasoned
    uint64_t              field30;   // src: reasoned
    uint64_t              field38;   // src: reasoned
    uint64_t              field40;   // src: reasoned
    uint64_t              field48;   // src: reasoned
    BSTArrayHeapAllocator allocator; // src: reasoned
    BSTArrayBase          arrayBase; // src: reasoned

    EntryItem* FUN_1406196f0( uint32_t targetIndex ); // src: reasoned
};

EntryItem* EntryOwner::FUN_1406196f0( uint32_t targetIndex ) // src: reasoned
{
    EntryItem* result      = nullptr;
    uint32_t   activeIndex = 0;
    uint32_t   totalCount  = arrayBase.size;

    for ( uint32_t i = 0; result == nullptr && i < totalCount; ++i )
    {
        EntryItem** entries = static_cast<EntryItem**>( allocator.data );
        EntryItem*  entry   = entries[activeIndex];
        if ( entry != nullptr && !entry->IsFilteredOut() )
        {
            if ( activeIndex == targetIndex )
            {
                result = static_cast<EntryItem**>( allocator.data )[targetIndex];
            }
            ++activeIndex;
        }
    }

    return result;
}
}   // namespace f4m_1406196f0

// @f4 0x1406197a0
namespace f4m_1406197a0 {
struct Item_1406197a0
{
    char pad[0x43];
    uint8_t flag43;
    uint16_t pad44 : 2;
    uint16_t bit2 : 1;
    bool IsBit2() const { return bit2; }
};

struct Owner_1406197a0
{
    char pad[0x50];
    Item_1406197a0** items;
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;
};
void FUN_140623660(Item_1406197a0* item);
void FUN_1406197a0(Owner_1406197a0* self)
{
    for (uint32_t i = 0; i < self->count; ++i)
    {
        Item_1406197a0* item = self->items[i];
        if (item && item->IsBit2() && item->flag43)
            FUN_140623660(item);
    }
}
}   // namespace f4m_1406197a0

// @f4 0x140619800
namespace f4m_140619800 {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

unsigned int GetLocalizedFullNameLength(const detail::BSFixedString<char, true>& name);

// Type info with its default name at 8.
struct TypeInfo_1406598e0
{
    void*       unk00;
    const char* name; // 0x08
};

// A 40-byte per-type table entry.
struct Entry_1406598e0
{
    TypeInfo_1406598e0* info; // 0x00
    uint8_t             unk08[0x20];
};

extern Entry_1406598e0 DAT_143716448[];

struct Object_1406598e0
{
    uint32_t FUN_1406598e0();

    void*    unk00;
    uint8_t  name[8]; // 0x08
    uint8_t  unk10[2];
    uint16_t type;    // 0x12
};

// The localised name's length, or the type's default name length.
uint32_t Object_1406598e0::FUN_1406598e0()
{
    uint32_t length = GetLocalizedFullNameLength(*(const detail::BSFixedString<char, true>*)name);
    if (length)
    {
        return length;
    }
    return (uint32_t)strlen(DAT_143716448[type].info->name);
}
}   // namespace f4m_140619800

// @f4 0x140619850
namespace f4m_140619850 {
extern "C" const char* FUN_1401b2e10(const void* fixedString);

struct LocalizedTextEntry_140619850 {
    uint64_t unk00;
    const char* text;
};

struct LocalizedTextOwner_140619850 {
    uint64_t unk00;
    void* fixedStringA;
    uint8_t unk10;
    uint8_t unk11;
    uint16_t typeIndex;
};

extern LocalizedTextEntry_140619850* DAT_143716448[];

const char* FUN_140619850(LocalizedTextOwner_140619850* owner)
{
    if (FUN_1401b2e10(&owner->fixedStringA) != 0)
    {
        const char* text = FUN_1401b2e10(&owner->fixedStringA);
        if (*text != 0)
        {
            return FUN_1401b2e10(&owner->fixedStringA);
        }
    }
    uint16_t index = owner->typeIndex;
    LocalizedTextEntry_140619850** table = DAT_143716448;
    return table[index * 5]->text;
}
}   // namespace f4m_140619850

// @f4 0x1406198c0
namespace f4m_1406198c0 {
struct SlotOwner;

void FUN_140620db0(void* item, uint16_t index);

struct SlotOwner {
    uint8_t unk00[0x50];
    void** items;
    uint8_t unk58[0x08];
    uint32_t count;
};

void FUN_1406198c0(SlotOwner* owner)
{
    for (uint16_t i = 0; i < owner->count; ++i) {
        void* item = owner->items[i];
        if (item != 0)
            FUN_140620db0(item, i);
    }
}
}   // namespace f4m_1406198c0

// @f4 0x140619920
namespace f4m_140619920 {
struct DialogueTopic;
struct TopicInfo {
  char formHeader[0x14];
  unsigned formID;
  void *formData;
  DialogueTopic *topic;
  char responseData[0x18];
  unsigned short index;
};
extern void FUN_140620db0(TopicInfo *, unsigned short);
extern void *FUN_140042ee0(size_t);
struct InfoSlot {
  TopicInfo *info;
  static void *operator new[](size_t bytes) { return FUN_140042ee0(bytes); }
};
struct DialogueTopic {
  char topicData[0x50];
  InfoSlot *infos;
  void *infoState;
  unsigned count, capacity;
};
static TopicInfo *findForm(DialogueTopic *topic, unsigned formID) {
  TopicInfo *previous = 0;
  if (topic->count) {
    for (unsigned i = topic->count; i; --i) {
      TopicInfo *item = topic->infos[i - 1].info;
      if (item && item->formID == formID) {
        previous = item;
        i = 1;
      }
    }
  }
  return previous;
}
extern void FUN_14061c0d0(DialogueTopic *, unsigned, TopicInfo *);
extern void FUN_14061bf50(DialogueTopic *, bool);

extern void FUN_140021bd0(void *);

static unsigned insertionPoint(DialogueTopic *topic, TopicInfo *previous) {
  unsigned position = ~0u;
  if (previous) {
    if (previous->index == 0xffff) {
      for (unsigned i = 0; i < topic->count; ++i) {
        if (topic->infos[i].info == previous) {
          position = i + 1;
          i = topic->count;
        }
      }
    } else
      position = previous->index + 1;
  } else
    position = 0;
  return position;
}
bool FUN_140619920(DialogueTopic *topic, TopicInfo *info, unsigned after) {
  if (!info)
    return false;
  switch (after) {
  case 0: {
    FUN_14061c0d0(topic, 0, info);
    FUN_14061bf50(topic, false);
    break;
  }
  case ~0u: {
    if (info->index == 0xffff) {

      if (topic->capacity) {
        unsigned index = topic->count;
        while (index &&
               (index - 1 >= topic->count || !topic->infos[index - 1].info))
          --index;
        FUN_140620db0(info, static_cast<unsigned short>(index));
        if (index < topic->count)
          topic->infos[index].info = info;
        else if (index < topic->capacity) {
          topic->infos[topic->count].info = info;
          ++topic->count;
        } else {
          unsigned doubled = topic->capacity * 2;
          topic->capacity = doubled > 2 ? doubled : 2;
          InfoSlot *grown = new InfoSlot[topic->capacity];
          for (unsigned i = 0; i < topic->count; ++i)
            grown[i].info = topic->infos[i].info;
          grown[topic->count].info = info;
          FUN_140021bd0(topic->infos);
          ++topic->count;
          topic->infos = grown;
        }
      } else {
        topic->infos = new InfoSlot[1];
        topic->infos[0].info = info;
        FUN_140620db0(info, 0);
        topic->capacity = 1;
        topic->count = 1;
      }
    }
    break;
  }
  default: {
    if (info->index < topic->count)
      topic->infos[info->index].info = 0;
    TopicInfo *previous = findForm(topic, after);
    if (previous) {
      FUN_14061c0d0(topic, insertionPoint(topic, previous), info);
    } else {
      FUN_14061c0d0(topic, 0, info);
    }
    FUN_14061bf50(topic, false);
    break;
  }
  }
  for (unsigned short i = 0; i < topic->count; ++i) {
    if (topic->infos[i].info)
      FUN_140620db0(topic->infos[i].info, i);
  }
  info->topic = topic;
  return true;
}
}   // namespace f4m_140619920

// @f4 0x140619bb0
namespace f4m_140619bb0 {
// Clears the slot that holds the given item and, when one was found, refreshes the owner and tells every
// remaining item its slot number.

class SlotItem;

class SlotOwner
{
public:
    void FUN_140619bb0(SlotItem* item);

    char       unknown_00[0x50];
    SlotItem** items;               // 0x50
    uint32_t   unknown_58;
    uint32_t   unknown_5c;
    uint32_t   count;               // 0x60
};

void FUN_14061bf50(SlotOwner* owner, uint32_t flags);
void FUN_140620db0(SlotItem* item, uint16_t slot);

void SlotOwner::FUN_140619bb0(SlotItem* item)
{
    uint32_t zero = 0;
    bool found = false;
    uint32_t i = zero;
    uint32_t n = count;
    if (n)
    {
        do
        {
            if (items[i] == item)
            {
                items[i] = 0;
                n = count;
                found = true;
                i = n;
            }
            ++i;
        } while (i < n);
        if (found)
        {
            FUN_14061bf50(this, 0);
            if (count > zero)
            {
                uint16_t j = 0;
                do
                {
                    if (items[j])
                        FUN_140620db0(items[j], j);
                    ++j;
                } while (j < count);
            }
        }
    }
}
}   // namespace f4m_140619bb0

// @f4 0x140619c80
namespace f4m_140619c80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct SortedItem;

bool FUN_140619db0(SortedItem* current, SortedItem* item, bool flag);

struct SortedItemList {
    SortedItem* item;
    SortedItemList* next;

    bool IsEmpty() const { return !next && !item; }

    void FUN_14061dc00(SortedItem* const& value, SortedItemList* (*create)(SortedItem*, void*), void* context);
};

void FUN_140619c80(SortedItem* item, SortedItemList* list, bool flag)
{
    SortedItem* value = item;
    if (!value || !list)
        return;
    if (list->IsEmpty()) {
        list->item = value;
        return;
    }
    SortedItemList* node = list;
    while (!node->IsEmpty()) {
        if (node->item == value)
            return;
        if (FUN_140619db0(node->item, value, flag)) {
            if (node->item) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = DAT_1438cc980.Allocate(sizeof(SortedItemList), 0, false);
                SortedItemList* moved;
                if (memory) {
                    moved = static_cast<SortedItemList*>(memory);
                    moved->item = node->item;
                    moved->next = 0;
                } else {
                    moved = 0;
                }
                moved->next = node->next;
                node->next = moved;
            }
            node->item = value;
            return;
        }
        if (!node->next) {
            node->FUN_14061dc00(item, 0, 0);
            return;
        }
        node = node->next;
    }
}
}   // namespace f4m_140619c80

// @f4 0x140619db0
namespace f4m_140619db0 {
// src: PC_PDB_2019 0x140619db0
// TESTopic layout and virtual slots (0-58) from PC_PDB_2019 (BaseFormComponent 0-6, TESForm 7-58).

struct TESFile; struct TESForm; struct BGSSaveFormBuffer; struct BGSLoadFormBuffer; struct TBO_InstanceData;
struct TESObjectREFR; struct BSFixedString; struct FORM; struct FORM_GROUP; struct CHUNK_ID;

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() { return 0; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent(TESForm*) {}
    virtual void CopyComponent(BaseFormComponent*) {}
    virtual void CopyComponent(BaseFormComponent*, TESForm*) {}
};

struct TESForm : BaseFormComponent
{
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load(TESFile*) { return false; }
    virtual bool LoadPartial(TESFile*) { return false; }
    virtual bool LoadEdit(TESFile*) { return false; }
    virtual TESForm* CreateDuplicateForm(bool, void*) { return 0; }
    virtual bool AddChange(int) { return false; }
    virtual void RemoveChange(int) {}
    virtual bool FindInFileFast(TESFile*) { return false; }
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) { return false; }
    virtual void SaveGame(BGSSaveFormBuffer*) {}
    virtual void LoadGame(BGSLoadFormBuffer*) {}
    virtual void InitLoadGame(BGSLoadFormBuffer*) {}
    virtual void FinishLoadGame(BGSLoadFormBuffer*) {}
    virtual void Revert(BGSLoadFormBuffer*) {}
    virtual void InitItemImpl() {}
    virtual TESFile* GetRevertFile() { return 0; }
    virtual TESFile* GetDescriptionOwnerFile() { return 0; }
    virtual int GetSavedFormType() { return 0; }
    virtual void GetFormDetailedString(char*, unsigned int) {}
    virtual bool GetKnown() { return false; }
    virtual bool GetRandomAnim() { return false; }
    virtual bool GetPlayable(const TBO_InstanceData*) { return false; }
    virtual bool IsHeadingMarker() { return false; }
    virtual bool IsHeadtrackMarker() { return false; }
    virtual bool GetDangerous() { return false; }
    virtual bool QHasCurrents() { return false; }
    virtual bool GetObstacle() { return false; }
    virtual bool QIsLODLandObject() { return false; }
    virtual bool GetOnLocalMap() { return false; }
    virtual bool GetMustUpdate() { return false; }
    virtual void SetOnLocalMap(bool) {}
    virtual bool GetIgnoredBySandbox() { return false; }
    virtual void SetDelete(bool) {}
    virtual void SetAltered(bool) {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound(TESFile*) {}
    virtual void SavePreviewTransform(unsigned int) {}
    virtual void LoadPreviewTransform(TESFile*) {}
    virtual bool IsBoundObject() { return false; }
    virtual bool IsObject() { return false; }
    virtual bool IsMagicItem() { return false; }
    virtual bool IsWater() { return false; }
    virtual TESObjectREFR* IsReference() { return 0; }
    virtual const TESObjectREFR* IsReference() const { return 0; }
    virtual unsigned int GetRefCount() { return 0; }
    virtual const char* GetTextForParsedSubTag(const BSFixedString&) { return 0; }
    virtual void Copy(TESForm*) {}
    virtual bool BelongsInGroup(FORM*, bool, bool) { return false; }
    virtual void CreateGroupData(FORM*, FORM_GROUP*) {}
    virtual unsigned int GetFormEditorIDLength() { return 0; }
    virtual const char* GetFormEditorID() { return 0; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

struct TESFullName : BaseFormComponent
{
    void* strFullName;
};

struct DIALOGUE_DATA
{
    char cFlags;
    char type;
    unsigned short iSubtype;
};

struct TESTopic : TESForm, TESFullName
{
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
};

bool FUN_140619db0(TESTopic* apTopic1, TESTopic* apTopic2, bool abUsePriority)
{
    bool bRetVal = false;
    if (apTopic1 && apTopic2)
    {
        if (abUsePriority)
        {
            unsigned int cPri1 = apTopic1->m_uiPriorityAndJournalIndex >> 24;
            unsigned int cPri2 = apTopic2->m_uiPriorityAndJournalIndex >> 24;
            bRetVal = cPri2 > cPri1 || (cPri2 == cPri1 && _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0);
        }
        else
        {
            bRetVal = _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0;
        }
    }
    return bRetVal;
}
}   // namespace f4m_140619db0
