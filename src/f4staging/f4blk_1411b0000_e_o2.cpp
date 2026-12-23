// src/f4staging/f4blk_1411b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411be890
namespace f4m_1411be890 {
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration)
    {
        Start(afDuration);
    }

    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }

    static float DAT_145ac7a08;

    float fStartTime;
    float fDuration;
};

template <class T>
class CombatBlackboardKey
{
public:
    uint32_t index;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

struct CombatCoverSearch
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t searchState;
    uint32_t resultState;
};

struct CombatGroupData
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    CombatBlackboard* pBlackboard;
};

struct CombatController
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroupData* pGroupData;
};

struct CombatBehaviorThreadData
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    CombatController* pController;
};

struct CombatBehaviorThread
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorThreadData* pData;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern float DAT_143721248;
extern CombatBlackboardKey<AITimer> DAT_145ada228;

namespace CombatBehaviorTreeUtils
{
    inline CombatController* GetCombatController()
    {
        return DAT_146a8c8f0->pData->pController;
    }

    inline CombatBlackboard* GetCombatBlackboard()
    {
        return GetCombatController()->pGroupData->pBlackboard;
    }
}

class CombatBehaviorFindCover
{
public:
    void Update();

    CombatCoverSearch* pCoverSearch;
};

class CombatBehaviorCoverFlank : public CombatBehaviorFindCover
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1411be890
void CombatBehaviorCoverFlank::Update()
{
    CombatBehaviorFindCover::Update();
    if (pCoverSearch->searchState == 2 && pCoverSearch->resultState != 2)
    {
        CombatBlackboard* blackboard = CombatBehaviorTreeUtils::GetCombatBlackboard();
        blackboard->Set(DAT_145ada228, AITimer(DAT_143721248));
    }
}
}   // namespace f4m_1411be890
