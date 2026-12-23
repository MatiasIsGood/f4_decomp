// src/f4staging/f4blk_140ea0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"

// @f4 0x140ea41a0
namespace f4m_140ea41a0 {
class TESObjectREFR;
class TESObjectWEAP;

class TESQuest
{
public:
    float QCompletionXP() const;
    bool QShowsCompletion() const { return ((usFlags >> 5) & 1) != 0; }
    char pad000[0xf4];
    unsigned short usFlags;   // +0xf4
};

void FUN_140ae22f0(TESQuest* apQuest, void* apData);

class Actor
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon);
};

struct QuestCompleteData { int iUnk0; int iUnk4; int iUnk8; int iUnkC; bool bPending; };

class PlayerCharacter : public Actor
{
public:
    void OnQuestCompleted(TESQuest& arQuest);
    char pad000[0xde0];
    QuestCompleteData kQuestCompleteData;   // +0xde0
    char padDF4[0x8];
    unsigned char bFlag0 : 1;
    unsigned char bQuestCompleting : 1;     // +0xdfc bit 1
};

// src: PC_PDB_2019 0x140ea41a0
void PlayerCharacter::OnQuestCompleted(TESQuest& arQuest)
{
    float fExperience = arQuest.QCompletionXP();
    if (!arQuest.QShowsCompletion())
    {
        RewardExperience(fExperience, false, 0, 0);
        return;
    }
    QuestCompleteData& rData = kQuestCompleteData;
    bQuestCompleting = true;
    RewardExperience(fExperience, false, 0, 0);
    FUN_140ae22f0(&arQuest, &rData);
    bQuestCompleting = false;
    if (rData.bPending)
        rData.bPending = false;
}
}   // namespace f4m_140ea41a0

// @f4 0x140ea4a70
namespace f4m_140ea4a70 {
// src: PC_PDB_2019 (TESQuest: QUEST_DATA at 0xf0, quest type byte at 0xf7)
enum QUEST_TYPE
{
    QTYPE_NONE = 0,
    QTYPE_MAINQUEST = 1,
    QTYPE_BROTHERHOOD = 2,
    QTYPE_INSTITUTE = 3,
    QTYPE_MINUTEMEN = 4,
    QTYPE_RAILROAD = 5,
    QTYPE_MISCELLANEOUS = 6
};

struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

class TESQuest
{
public:
    bool GetActive() const;

    unsigned char unknown000[0xf0];
    QUEST_DATA data;
};

class BGSQuestObjective
{
public:
    unsigned char unknown000[8];
    TESQuest* pOwnerQuest;
};

enum QUEST_OBJECTIVE_STATE
{
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;

    TESQuest* GetOwnerQuest() const { return pObjective->pOwnerQuest; }

    bool QDisplayed() const
    {
        return eInstanceState == QOS_DISPLAYED || eInstanceState == QOS_COMPLETED_DISPLAYED || eInstanceState == QOS_FAILED_DISPLAYED;
    }

    bool QCompleted() const
    {
        return eInstanceState == QOS_COMPLETED || eInstanceState == QOS_COMPLETED_DISPLAYED;
    }

    bool QFailed() const
    {
        return eInstanceState == QOS_FAILED || eInstanceState == QOS_FAILED_DISPLAYED;
    }
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: listObjectives at 0x7d8)
class PlayerCharacter
{
public:
    bool HasActiveQuests() const;

    unsigned char unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    unsigned char unknown7f0[0xe10 - 0x7f0];
};

// Returns true if any instanced objective belongs to an active quest (for miscellaneous quests, requiring an active displayed objective).
// src: PC_PDB_2019 0x140ea4a70
bool PlayerCharacter::HasActiveQuests() const
{
    bool bHasActiveQuests = false;
    const BGSInstancedQuestObjective* iter = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data);
    const BGSInstancedQuestObjective* iterEnd = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data) + listObjectives.size;
    for (; iter != iterEnd; ++iter)
    {
        if (iter->GetOwnerQuest()->GetActive() &&
            (iter->GetOwnerQuest()->data.ucQuestType != QTYPE_MISCELLANEOUS ||
             (iter->QDisplayed() && !iter->QCompleted() && !iter->QFailed())))
        {
            bHasActiveQuests = true;
        }
    }
    return bHasActiveQuests;
}
}   // namespace f4m_140ea4a70

// @f4 0x140ea4cf0
namespace f4m_140ea4cf0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140ea4cf0 {
    uint8_t unk00[0x630];
    BSSpinLock lock;
    uint8_t unk638[0x1c0];
    uint8_t sub7f8[8];
};

extern "C" bool FUN_140ee2d30(void* sub, void* a, void* b);

bool FUN_140ea4cf0(Obj_140ea4cf0* self, void* a, void* b) {
    LockGuard guard(&self->lock);
    return FUN_140ee2d30(self->sub7f8, a, b);
}
}   // namespace f4m_140ea4cf0

// @f4 0x140ea4d70
namespace f4m_140ea4d70 {
// addr: 0x140ea4d70
// src: public symbol name, PC_PDB_2019 0x140ea4d70
// PlayerCharacter::RemoveQuestObjectives
//
// Drops every tracked objective instance that belongs to the given quest.

struct BGSQuestObjective_140ea4d70
{
    char pad00[8];
    void* pQuest;                               // 08
};

// One tracked objective instance, 0x10 bytes.
struct BGSInstancedQuestObjective_140ea4d70
{
    BGSQuestObjective_140ea4d70* pObjective;    // 00
    uint32_t uiInstanceID;                      // 08
};

struct TESQuest_140ea4d70;

class QuestObjectiveArray_140ea4d70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator_140ea4d70
    {
    public:
        iterator_140ea4d70(QuestObjectiveArray_140ea4d70& arArray, uint32_t auiIndex)
        {
            BGSInstancedQuestObjective_140ea4d70* pResult = arArray.size == 0 ? 0 : (BGSInstancedQuestObjective_140ea4d70*)arArray.data + auiIndex;
            pItem = pResult;
        }
        ~iterator_140ea4d70() {}

        bool operator!=(const iterator_140ea4d70& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140ea4d70& operator++() { ++pItem; return *this; }
        BGSInstancedQuestObjective_140ea4d70* operator->() const { return pItem; }

        BGSInstancedQuestObjective_140ea4d70* pItem;
    };

    // BSTArray::Remove, single element
    void Remove(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
            {
                size = 0;
            }
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(BGSInstancedQuestObjective_140ea4d70));
            --size;
        }
    }
};

class PlayerCharacter_140ea4d70
{
public:
    void FUN_140ea4d70(TESQuest_140ea4d70* apQuest);

    char pad00[0x7d8];
    QuestObjectiveArray_140ea4d70 listObjectives;   // 7d8
};

void PlayerCharacter_140ea4d70::FUN_140ea4d70(TESQuest_140ea4d70* apQuest)
{
    QuestObjectiveArray_140ea4d70& rArray = listObjectives;
    QuestObjectiveArray_140ea4d70::iterator_140ea4d70 iter(rArray, 0);
    while (true && iter != QuestObjectiveArray_140ea4d70::iterator_140ea4d70(rArray, rArray.size))
    {
        if (iter->pObjective->pQuest == apQuest)
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - (BGSInstancedQuestObjective_140ea4d70*)rArray.data);
            rArray.Remove(uiIndex);
            iter = QuestObjectiveArray_140ea4d70::iterator_140ea4d70(rArray, uiIndex);
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace f4m_140ea4d70
