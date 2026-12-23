// src/f4staging/f4blk_140610000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x14061a1d0
namespace f4m_14061a1d0 {
class TESTopic;

bool FUN_14061a1d0(const TESTopic*)
{
    return true;
}
}   // namespace f4m_14061a1d0

// @f4 0x14061a1e0
namespace f4m_14061a1e0 {
// TESTopic virtual slot 62 (src: RTTI). Compares the incoming character
// against 'O' and reports whether they are equal.
class TESTopic
{
public:
    virtual bool FUN_14061a1e0(char c);
};

bool TESTopic::FUN_14061a1e0(char c)
{
    return c == 'O';
}
}   // namespace f4m_14061a1e0

// @f4 0x14061a1f0
namespace f4m_14061a1f0 {
bool FUN_14061a1f0(unsigned char value)
{
    return value == 0x4fu;
}
}   // namespace f4m_14061a1f0

// @f4 0x14061a7a0
namespace f4m_14061a7a0 {
uint64_t FUN_14061a820(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14061a7a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_14061a820(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3, static_cast<uint8_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0));
    const uint8_t value3 = outputValue1;
    return (value3 != static_cast<uint8_t>(0)) ? static_cast<uint64_t>(0) : callResult1;
}
}   // namespace f4m_14061a7a0

// @f4 0x14061a7f0
namespace f4m_14061a7f0 {
void FUN_14061a820(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14061a7f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14061a820(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0, 0, 0);
}
}   // namespace f4m_14061a7f0

// @f4 0x14061a820
namespace f4m_14061a820 {
class TESCondition;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;
struct ConditionCheckParams;
extern bool FUN_14072afe0(TESCondition const *self, struct ConditionCheckParams & aParamData);
extern class TESTopicInfo * FUN_14061b080(TESTopic const *self, class TESQuest * apQuest, bool & abDispositionFailure, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, bool abIsConversation, class TESTopic * apPreviousTopic, void * apConversationList, class TESTopicInfo * apAllowedInfoGroup);
struct TESFormMethods {
    void* precedingMethods[0x4c];
    TESCondition* (*GetConditions)(const TESQuest*);
};
class TESForm {
public:
    TESFormMethods* methods;
    void* sourceFiles;
    unsigned iFormFlags;
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
};
class TESQuest : public TESForm {
    char questState[0xdc];
public:
    unsigned short flags;
    char runningState[0x1da];
    void* spPromoteTask;
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsStopping() const { return (flags & 0x80) != 0; }
    bool IsRunning() const { return IsEnabled() && !IsStopping() && !spPromoteTask; }
};
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    void* context[12];
    unsigned uiExtraFormCount;
    bool bOutDispFailure;
};
class DialogueItem;
struct DIALOGUE_DATA { unsigned char flags, category; unsigned short subtype; };
class TESTopic : public TESForm {
    char topicState[0x18];
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    void* pOwnerBranch;
    TESQuest* pOwnerQuest;
    void* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    void* pInfoTree;
public:
    TESTopicInfo* GetMatchingInfo(bool&,TESObjectREFR*,TESObjectREFR*,bool,TESTopic*,BSSimpleList<DialogueItem*>*,TESTopicInfo*) const;
};

// src: PC_PDB_2019 0x14061a820
TESTopicInfo* TESTopic::GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget,
    bool abIsConversation, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList,
    TESTopicInfo* apAllowedInfoGroup) const {
    abDispositionFailure = false;
    TESTopicInfo* result = 0;
    if (!IsDeleted() && pInfoTree) {
        TESQuest* quest = pOwnerQuest;
        if (quest && quest->IsRunning()) {
            ConditionCheckParams conditionParams(apSpeaker, apTarget, quest);
            if (m_Data.subtype == 17 || FUN_14072afe0(quest->methods->GetConditions(quest), conditionParams))
                result = FUN_14061b080(this, quest, abDispositionFailure, apSpeaker, apTarget,
                                       abIsConversation, apPreviousTopic, apConversationList, apAllowedInfoGroup);
        }
    }
    return result;
}
}   // namespace f4m_14061a820

// @f4 0x14061aa60
namespace f4m_14061aa60 {
// addr: 0x14061aa60
// src: PC_PDB_2019 0x14061aa60
// src: public symbols, TESTopic::GetTopicChallangeSuccess
extern "C" unsigned int FUN_140621cb0(void* info);
struct Topic_14061aa60 {
    char pad[0x50];
    void** pTopicInfosA;
    void* pInfoTree;
    unsigned int uiNumTopicInfos;
};
unsigned int FUN_14061aa60(Topic_14061aa60* self) {
    int r = -1;
    for (unsigned int i = 0; i < self->uiNumTopicInfos; i++) {
        if (r == 0) break;
        void* info = self->pTopicInfosA[i];
        if (info && (r == -1 || (int)FUN_140621cb0(info) != -1))
            r = FUN_140621cb0(info);
    }
    return r;
}
}   // namespace f4m_14061aa60

// @f4 0x14061aaf0
namespace f4m_14061aaf0 {
// Stand-in owner: the array of element pointers lives at 0x50, its count at 0x60.
// src: REASONED - the loop shape matches the engine's pointer-array teardown pattern.
class FUN_14061aaf0_Owner {
public:
    void FUN_14061aaf0();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void** entries;
    uint64_t unk58;
    uint32_t count;
};

void FUN_140621d50(void* element, int arg);
void FUN_1406213c0(void* element, int arg);

void FUN_14061aaf0_Owner::FUN_14061aaf0() {
    for (uint32_t i = 0; i < count; ++i) {
        void* element = entries[i];
        if (element) {
            FUN_140621d50(element, -1);
            FUN_1406213c0(element, 0);
        }
    }
}
}   // namespace f4m_14061aaf0

// @f4 0x14061ab60
namespace f4m_14061ab60 {
struct FUN_14061ab60_Sub {
    virtual void FUN_14061ab60_vf0();
    virtual void FUN_14061ab60_vf1();
    virtual void FUN_14061ab60_vf2();
    virtual void FUN_14061ab60_vf3();
    virtual void FUN_14061ab60_vf4();
    virtual void FUN_14061ab60_vf5();
    virtual void FUN_14061ab60_vf6();
    virtual void FUN_14061ab60_vf7();
    virtual void FUN_14061ab60_vf8();
    virtual void FUN_14061ab60_vf9();
    virtual void FUN_14061ab60_vf10();
    virtual void FUN_14061ab60_vf11();
    virtual void FUN_14061ab60_vf12();
    virtual void FUN_14061ab60_vf13();
    virtual void FUN_14061ab60_vf14();
    virtual void FUN_14061ab60_vf15();
    virtual void FUN_14061ab60_vf16();
    virtual void FUN_14061ab60_vf17();
    virtual void FUN_14061ab60_vf18();
    virtual void FUN_14061ab60_vf19();
    virtual void FUN_14061ab60_vf20();
    virtual void FUN_14061ab60_vf21();
    virtual void FUN_14061ab60_vf22();
    virtual void FUN_14061ab60_vf23();
    virtual void FUN_14061ab60_vf24();
    virtual void FUN_14061ab60_vf25();
    virtual void FUN_14061ab60_vf26();
    virtual void FUN_14061ab60_vf27();
    virtual void FUN_14061ab60_vf28();
    virtual void FUN_14061ab60_vf29();
    virtual void FUN_14061ab60_vf30();
    virtual void FUN_14061ab60_vf31();
    virtual void FUN_14061ab60_vf32();
    virtual void FUN_14061ab60_vf33();
    virtual void FUN_14061ab60_vf34();
    virtual void FUN_14061ab60_vf35();
    virtual void FUN_14061ab60_vf36();
    virtual void FUN_14061ab60_vf37();
    virtual void FUN_14061ab60_vf38();
    virtual void FUN_14061ab60_vf39();
    virtual void FUN_14061ab60_vf40();
    virtual void FUN_14061ab60_vf41(uint32_t arg);
};

struct FUN_14061ab60_Obj {
    uint8_t unk00[0x34];
    uint32_t flags;
    uint8_t unk38[0x18];
    FUN_14061ab60_Sub** items;
    uint8_t unk58[0x08];
    uint32_t count;
};

extern "C" void FUN_14061ab60(FUN_14061ab60_Obj* self)
{
    self->flags &= 0xFF000000U;
    for (uint32_t i = 0; i < self->count; ++i) {
        FUN_14061ab60_Sub* item = self->items[i];
        item->FUN_14061ab60_vf41(0);
    }
}
}   // namespace f4m_14061ab60

// @f4 0x14061abb0
namespace f4m_14061abb0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void* DAT_142c4bb83;

extern "C" void* FUN_14061abb0(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x70;
    void* result = FUN_141b41fe0(sub);
    if (result != nullptr) {
        return FUN_141b41fe0(sub);
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_14061abb0

// @f4 0x14061ac70
namespace f4m_14061ac70 {
// src: PC_PDB_2019 0x14061ac70

class TESFile {
public:
    char m_pad00[0x14];
    unsigned int m_compileIndex;
};

class TESForm {
public:
    TESFile* GetFile(int aFileType);
    static void AddCompileIndex(unsigned int& aIndex, TESFile* apFile);

    char m_pad00[0x10];
    unsigned int m_flags;
    char m_pad14[0x2C];
    union {
        TESFile* m_pCompileFile;
        unsigned int m_uiCompileIndex;
    };
};

bool FUN_14061ac70(TESForm* pSelf, TESForm* apTopic)
{
    unsigned int imyQuestID = 0;
    if (((unsigned char)(pSelf->m_flags >> 3)) & 1)
    {
        TESFile* pFile = pSelf->m_pCompileFile;
        unsigned int uiIndex = pFile ? pFile->m_compileIndex : 0;
        imyQuestID = uiIndex;
    }
    else
    {
        imyQuestID = pSelf->m_uiCompileIndex;
        TESForm::AddCompileIndex(imyQuestID, pSelf->GetFile(-1));
    }

    unsigned int iyourQuestID = 0;
    if (((unsigned char)(apTopic->m_flags >> 3)) & 1)
    {
        TESFile* pFile = apTopic->m_pCompileFile;
        iyourQuestID = pFile ? pFile->m_compileIndex : 0;
    }
    else
    {
        iyourQuestID = apTopic->m_uiCompileIndex;
        TESForm::AddCompileIndex(iyourQuestID, apTopic->GetFile(-1));
    }

    return imyQuestID == iyourQuestID;
}
}   // namespace f4m_14061ac70

// @f4 0x14061afb0
namespace f4m_14061afb0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void FUN_141b0f450(void* allocator, int32_t* state);
void FUN_141b0f2e0(void* allocator, void* block, int flags);
void FUN_141b41e60(void* str); // releases a fixed string

// src: reasoned (a table entry: an allocated name and its data)
struct Entry_14061afb0
{
    void*    name; // 0x00
    uint64_t unk08[4];
};

extern Entry_14061afb0 DAT_143716450[125];

// Frees every entry's name block in the table.
void FUN_14061afb0()
{
    Entry_14061afb0* entry = DAT_143716450;
    size_t count = 125;
    do
    {
        void* name = entry->name;
        if (name)
        {
            FUN_141b41e60(name);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, name, 0);
        }
        ++entry;
    } while (--count);
}
}   // namespace f4m_14061afb0
