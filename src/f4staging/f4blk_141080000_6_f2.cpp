// src/f4staging/f4blk_141080000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141086db0
namespace f4m_141086db0 {
extern const float DAT_142c4b1f4;   // -FLT_MAX (unset time stamp)

class BSIMusicType;

class BGSMusicType {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSMusicTypeImpl : public BGSMusicType {
};

BGSMusicType* FUN_14082fd60();   // BGSAudio::QBattleMusic

struct BSMusicEvent {
    enum MUSIC_MESSAGE_TYPE { MUSIC_MESSAGE_STOP = 2 };
    BSMusicEvent(BSIMusicType* apType, MUSIC_MESSAGE_TYPE aeMessage) : pMusicType(apType), eMessage(aeMessage), pName("") {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
    BSIMusicType* pMusicType;      // 00
    MUSIC_MESSAGE_TYPE eMessage;   // 08
    const char* pName;             // 10
};

inline BSIMusicType* AsMusicType(BGSMusicType* apMusic) {
    return apMusic ? reinterpret_cast<BSIMusicType*>(reinterpret_cast<char*>(apMusic) + 0x20) : 0;
}

class CombatGroup {
public:
    void StopCombat();
};

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    uint16_t GetSize() const { return m_usSize; }
    T GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

class PlayerCharacter {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void VUnk065();
    virtual void VUnk066();
    virtual void VUnk067();
    virtual void VUnk068();
    virtual void VUnk069();
    virtual void VUnk070();
    virtual void VUnk071();
    virtual void VUnk072();
    virtual void VUnk073();
    virtual void VUnk074();
    virtual void VUnk075();
    virtual void VUnk076();
    virtual void VUnk077();
    virtual void VUnk078();
    virtual void VUnk079();
    virtual void VUnk080();
    virtual void VUnk081();
    virtual void VUnk082();
    virtual void VUnk083();
    virtual void VUnk084();
    virtual void VUnk085();
    virtual void VUnk086();
    virtual void VUnk087();
    virtual void VUnk088();
    virtual void VUnk089();
    virtual void VUnk090();
    virtual void VUnk091();
    virtual void VUnk092();
    virtual void VUnk093();
    virtual void VUnk094();
    virtual void VUnk095();
    virtual void VUnk096();
    virtual void VUnk097();
    virtual void VUnk098();
    virtual void VUnk099();
    virtual void VUnk100();
    virtual void VUnk101();
    virtual void VUnk102();
    virtual void VUnk103();
    virtual void VUnk104();
    virtual void VUnk105();
    virtual void VUnk106();
    virtual void VUnk107();
    virtual void VUnk108();
    virtual void VUnk109();
    virtual void VUnk110();
    virtual void VUnk111();
    virtual void VUnk112();
    virtual void VUnk113();
    virtual void VUnk114();
    virtual void VUnk115();
    virtual void VUnk116();
    virtual void VUnk117();
    virtual void VUnk118();
    virtual void VUnk119();
    virtual void VUnk120();
    virtual void VUnk121();
    virtual void VUnk122();
    virtual void VUnk123();
    virtual void VUnk124();
    virtual void VUnk125();
    virtual void VUnk126();
    virtual void VUnk127();
    virtual void VUnk128();
    virtual void VUnk129();
    virtual void VUnk130();
    virtual void VUnk131();
    virtual void VUnk132();
    virtual void VUnk133();
    virtual void VUnk134();
    virtual void VUnk135();
    virtual void VUnk136();
    virtual void VUnk137();
    virtual void VUnk138();
    virtual void VUnk139();
    virtual void VUnk140();
    virtual void VUnk141();
    virtual void VUnk142();
    virtual void VUnk143();
    virtual void VUnk144();
    virtual void VUnk145();
    virtual void VUnk146();
    virtual void VUnk147();
    virtual void VUnk148();
    virtual void VUnk149();
    virtual void VUnk150();
    virtual void VUnk151();
    virtual void VUnk152();
    virtual void VUnk153();
    virtual void VUnk154();
    virtual void VUnk155();
    virtual void VUnk156();
    virtual void VUnk157();
    virtual void VUnk158();
    virtual void VUnk159();
    virtual void VUnk160();
    virtual void VUnk161();
    virtual void VUnk162();
    virtual void VUnk163();
    virtual void VUnk164();
    virtual void VUnk165();
    virtual void VUnk166();
    virtual void VUnk167();
    virtual void VUnk168();
    virtual void VUnk169();
    virtual void VUnk170();
    virtual void VUnk171();
    virtual void VUnk172();
    virtual void VUnk173();
    virtual void VUnk174();
    virtual void VUnk175();
    virtual void VUnk176();
    virtual void VUnk177();
    virtual void VUnk178();
    virtual void VUnk179();
    virtual void VUnk180();
    virtual void VUnk181();
    virtual void VUnk182();
    virtual void VUnk183();
    virtual void VUnk184();
    virtual void VUnk185();
    virtual void VUnk186();
    virtual void VUnk187();
    virtual void VUnk188();
    virtual void VUnk189();
    virtual void VUnk190();
    virtual void VUnk191();
    virtual void VUnk192();
    virtual void VUnk193();
    virtual void VUnk194();
    virtual void VUnk195();
    virtual void VUnk196();
    virtual void VUnk197();
    virtual void VUnk198();
    virtual void VUnk199();
    virtual void VUnk200();
    virtual void VUnk201();
    virtual void VUnk202();
    virtual void VUnk203();
    virtual void VUnk204();
    virtual void VUnk205();
    virtual void VUnk206();
    virtual void VUnk207();
    virtual void VUnk208();
    virtual void VUnk209();
    virtual void VUnk210();
    virtual void VUnk211();
    virtual void VUnk212();
    virtual void VUnk213();
    virtual void VUnk214();
    virtual void VUnk215();
    virtual void VUnk216();
    virtual void VUnk217();
    virtual void VUnk218();
    virtual void VUnk219();
    virtual void VUnk220();
    virtual void VUnk221();
    virtual void VUnk222();
    virtual void VUnk223();
    virtual void VUnk224();
    virtual void VUnk225();
    virtual void VUnk226();
    virtual void VUnk227();
    virtual void VUnk228();
    virtual void VUnk229();
    virtual void VUnk230();
    virtual void VUnk231();
    virtual void VUnk232();
    virtual void VUnk233();
    virtual void VUnk234();
    virtual void VUnk235();
    virtual void VUnk236();
    virtual void VUnk237();
    virtual void VUnk238();
    virtual void VUnk239();
    virtual void VUnk240();
    virtual void VUnk241();
    virtual void VUnk242();
    virtual void SetCombatMusicPlaying(bool abPlaying);
};
extern PlayerCharacter* DAT_145aa4388;   // PlayerCharacter::pinstanceS

class AITimer {
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}
    void Reset() { fStartTime = -3.402823466e+38f; fTargetTime = -3.402823466e+38f; }
    float fStartTime;
    float fTargetTime;
};

class BGSLoadGameBuffer;

class CombatManager {
public:
    void Revert(BGSLoadGameBuffer*);
    void ClearData();
    void InitializeData();

    uint64_t unk00;
    NiTPrimitiveArray<CombatGroup*> CombatGroups;   // 08
    void* pLocalActorTargetingMap;                  // 20
    void* pCombatBlackboard;                        // 28
    uint64_t CombatGroupLock;                       // 30
    uint64_t LocalActorLock;                        // 38
    float fCombatMusicStartedTimeStamp;             // 40
    AITimer CombatMusicStopTimer;                   // 44
    AITimer CombatMusicUpdateTimer;                 // 4c
    uint32_t uiCombatantCount;                      // 54
    uint32_t uiNextGroupID;                         // 58
};

// src: PC_PDB_2019 0x141086db0
void CombatManager::Revert(BGSLoadGameBuffer*) {
    if (fCombatMusicStartedTimeStamp != DAT_142c4b1f4)
        BSMusicEvent::ProcessEvent(BSMusicEvent(AsMusicType(FUN_14082fd60()), BSMusicEvent::MUSIC_MESSAGE_STOP));
    fCombatMusicStartedTimeStamp = -3.402823466e+38f;
    CombatMusicStopTimer.Reset();
    CombatMusicUpdateTimer.Reset();
    uiCombatantCount = 0;
    uiNextGroupID = 1;
    DAT_145aa4388->SetCombatMusicPlaying(false);
    for (uint32_t i = 0; i < CombatGroups.GetSize(); ++i) {
        CombatGroup* pGroup = CombatGroups.GetAt(i);
        if (pGroup)
            pGroup->StopCombat();
    }
    ClearData();
    InitializeData();
}
}   // namespace f4m_141086db0
