// src/f4staging/f4blk_140eb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x140eb02c0
namespace f4m_140eb02c0 {
class TESForm;
class TESLevSpell;
class TESShout;

// A magic item; its virtual functions before GetData are not used here.
class MagicItem
{
public:
    // The data block shared by spells, potions and enchantments.
    struct Data
    {
        int32_t iCostOverride;
        uint32_t iFlags;
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual Data* GetData();
};

class SpellItem : public MagicItem
{
};

class TESSpellList
{
public:
    struct SpellData
    {
        SpellItem** pSpells;
        TESLevSpell** pLevSpells;
        TESShout** pShouts;
        uint32_t iNumSpells;
        uint32_t iNumLevSpells;
        uint32_t iNumShouts;
    };

    virtual void Unk_00();

    void RemoveSpell(SpellItem* apSpell, bool abNoClear);

    uint32_t GetSpellCount() const { return pSpellData ? pSpellData->iNumSpells : 0; }
    SpellItem* GetNthSpell(uint32_t auiIndex) const { return pSpellData ? pSpellData->pSpells[auiIndex] : 0; }

    SpellData* pSpellData;
};

class TESActorBase
{
public:
    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    TESSpellList spellList;  // +0xe8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

class TESDataHandler
{
public:
    uint8_t unk00[0x2c0];
    BSTArray<TESForm*> spellArray;  // +0x2c0 (the SPEL forms)
};

extern TESDataHandler* DAT_1458cf080;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

BSContainer::ForEachResult FUN_140ec57e0(TESForm* apForm);

class EffectSettingCollection
{
public:
    static void ClearKnownEffects();
};

class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

class PlayerCharacter : public Actor
{
public:
    void SetPlayerStartSpells();
};

// src: PC_PDB_2019 0x140eb02c0
void PlayerCharacter::SetPlayerStartSpells()
{
    TESActorBase* pBase = GetActorBase();
    if (pBase)
    {
        EffectSettingCollection::ClearKnownEffects();
        uint32_t i = 0;
        while (i < pBase->spellList.GetSpellCount())
        {
            SpellItem* pSpell = pBase->spellList.GetNthSpell(i);
            if (pSpell->GetData()->iFlags & 0x20000)
                pBase->spellList.RemoveSpell(pSpell, false);
            else
                ++i;
        }

        for (TESForm* pForm : DAT_1458cf080->spellArray)
        {
            if (pForm && FUN_140ec57e0(pForm) == BSContainer::FER_STOP)
                break;
        }
    }
}
}   // namespace f4m_140eb02c0

// @f4 0x140eb03a0
namespace f4m_140eb03a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140eb03a0;

struct Object_140eb03a0
{
    uint8_t pad0[0x25];
    unsigned char m25; // +0x25
};

extern Object_140eb03a0* DAT_145aa4278;
extern unsigned char DAT_145ac7bb6;
extern void* DAT_145a735c8;
void FUN_140cf0170(void*);

void FUN_140eb03a0(unsigned char apArg1)
{
    DAT_145ac7bb6 = 0;
    if (apArg1 == 1)
    {
        FUN_140cf0170(DAT_145a735c8);
        return;
    }
    if (apArg1 == 2)
    {
        DAT_145aa4278->m25 = 1;
    }
}
}   // namespace f4m_140eb03a0

// @f4 0x140eb03d0
namespace f4m_140eb03d0 {
// src: PC_PDB_2019 0x140eb03d0

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// The world state: two flags that suspend border checks.
struct TES140eb03d0 {
    uint8_t unk00[0xc5];
    bool bSuspendA;
    bool bSuspendB;
};

extern bool DAT_143795e18;
extern TES140eb03d0* DAT_145aa4288;
extern const char* DAT_14372f0b0;

class PlayerCharacter {
public:
    bool CheckInBorderRegion(bool* apbShowMessage) const;
    void ReturnToLastKnownGoodPosition(bool abForce);
    void SetLastKnownGoodPosition();
    void CheckBorderRegion();
};

// Keeps the player inside the world border: inside, remember the position; outside, move back. Warns when asked.
void PlayerCharacter::CheckBorderRegion()
{
    if (!DAT_143795e18)
        return;
    if (DAT_145aa4288->bSuspendA || DAT_145aa4288->bSuspendB)
        return;
    bool bShowMessage;
    {
        bool bShow = false;
        if (!CheckInBorderRegion(&bShow))
            ReturnToLastKnownGoodPosition(false);
        else
            SetLastKnownGoodPosition();
        bShowMessage = bShow;
    }
    if (bShowMessage)
        SendHUDMessage::ShowHUDMessage(DAT_14372f0b0, 0, true, true);
}
}   // namespace f4m_140eb03d0

// @f4 0x140eb0450
namespace f4m_140eb0450 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class HandleRef {
public:
  virtual ~HandleRef();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char form[32];
  HandleRef handle;
  char referenceState[160];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char processState[80];
  unsigned movementFlags;
  unsigned flying() const { return (movementFlags >> 14) & 7; }
  bool grounded() const { return !flying() || flying() == 5; }
};
class PlayerCharacter : public Actor {
public:
  bool CheckInBorderRegion(bool *apbOutClose) const;
};
class TESWorldSpace;
class PlayerRegionState {
public:
  char regionData[96];
  bool ignoreBorders;
};
struct BorderSettings {
  char state[197];
  bool disabled, suspended;
};
struct CameraNode {
  char localTransform[112];
  NiPoint3 forward;
  char worldRotation[36];
  NiPoint3 origin;
  void GetForward(NiPoint3 &out) const {
    out.x = forward.x;
    out.y = forward.y;
    out.z = forward.z;
  }
  NiPoint3 direction() const {
    NiPoint3 out;
    GetForward(out);
    return out;
  }
};
struct CameraState {
  char data[320];
  CameraNode *node;
};
extern SettingT<INISettingCollection> bEnableBorderRegion;
extern BorderSettings *DAT_145aa4288;
extern PlayerRegionState *DAT_1458d3300;
extern CameraState *DAT_145aa4358;
extern SettingT<INISettingCollection> fTooCloseToBorderDistance;
extern TESWorldSpace *FUN_14040f290(TESObjectREFR const *);
extern bool FUN_140493200(TESWorldSpace const *);
extern bool FUN_140e0f2c0(Actor const *, void *);
extern bool FUN_140f01c70(PlayerRegionState *, NiPoint3 const &);
extern void FUN_1400269b0(NiPoint3 *);
struct ActorPtr {
  Actor *ptr;
  ActorPtr() : ptr(0) {}
};
// src: PC_PDB_2019 0x140eb0450
bool PlayerCharacter::CheckInBorderRegion(bool *apbOutClose) const {
  if (!bEnableBorderRegion.uValue.b || DAT_145aa4288->disabled ||
      DAT_145aa4288->suspended || DAT_1458d3300->ignoreBorders ||
      !FUN_14040f290(this) || !FUN_140493200(FUN_14040f290(this)))
    return true;
  ActorPtr spmount;
  unsigned mounted = FUN_140e0f2c0(this, &spmount);
  Actor *mount = spmount.ptr;
  NiPoint3 loc(static_cast<unsigned char>(mounted) ? mount->location
                                                   : location);

  bool inside;
  if (mount && !mount->grounded()) {
    inside = true;
  } else {
    inside = FUN_140f01c70(DAT_1458d3300, loc);
    if (apbOutClose) {
      CameraNode *camera = DAT_145aa4358->node;
      NiPoint3 origin(camera->origin);
      const NiPoint3 start(origin);
      NiPoint3 dir;
      dir = camera->direction();
      dir.z = 0;
      FUN_1400269b0(&dir);
      const float distance = fTooCloseToBorderDistance.uValue.f;
      float x = dir.x * distance;
      float y = dir.y * distance;
      float z = dir.z * distance;
      origin = NiPoint3(start.x + x, start.y + y, start.z + z);
      *apbOutClose = !(FUN_140f01c70(DAT_1458d3300, origin) && inside);
    }
  }
  Actor *held = spmount.ptr;
  if (held)
    held->handle.release();
  return inside;
}
}   // namespace f4m_140eb0450

// @f4 0x140eb06b0
namespace f4m_140eb06b0 {
extern int DAT_143795c60;
extern uint8_t DAT_143795de0;

int FUN_140eb06b0()
{
    int value = DAT_143795c60;
    if (value <= 6)
    {
        if (value < 0)
            return 0;
        if (value < 5)
            return value;
    }
    return (DAT_143795de0 != 0) + 5;
}
}   // namespace f4m_140eb06b0

// @f4 0x140eb06e0
namespace f4m_140eb06e0 {
// enumerator names: src: reasoned name
enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL = 5,
    DIFFICULTY_TRUE_SURVIVAL = 6
};

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e11e0
    int SetVal(const BSFixedString& name, int value);
}

struct PlayerDifficultySettingChanged
{
    struct Event
    {
        DifficultyLevel oldDifficulty;
        DifficultyLevel newDifficulty;
    };
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

extern bool DAT_143795de0;
extern DifficultyLevel DAT_143795c60;
extern BSFixedString DAT_1458df408;

BSTEventSource<PlayerDifficultySettingChanged::Event>* FUN_140ec3460();

// src: reasoned name
inline DifficultyLevel ValidateDifficultyLevel(DifficultyLevel level)
{
    DifficultyLevel result;
    if (level > DIFFICULTY_TRUE_SURVIVAL)
    {
        result = DIFFICULTY_TRUE_SURVIVAL;
    }
    else if (level < DIFFICULTY_VERY_EASY)
    {
        result = DIFFICULTY_VERY_EASY;
    }
    else
    {
        result = level;
    }
    if (result >= DIFFICULTY_SURVIVAL)
    {
        result = DAT_143795de0 ? DIFFICULTY_TRUE_SURVIVAL : DIFFICULTY_SURVIVAL;
    }
    return result;
}

class PlayerCharacter
{
public:
    void SetDifficultyLevel(DifficultyLevel level, bool force, bool updateForms);

private:
    void UpdateHardcoreSettingsFormList() const;
};

// src: PC_PDB_2019 0x140eb06e0
void PlayerCharacter::SetDifficultyLevel(DifficultyLevel level, bool force, bool updateForms)
{
    DifficultyLevel newLevel = ValidateDifficultyLevel(level);
    DifficultyLevel oldLevel = ValidateDifficultyLevel(DAT_143795c60);
    if (oldLevel != newLevel || force)
    {
        DAT_143795c60 = ValidateDifficultyLevel(newLevel);
        MiscStatManager::SetVal(DAT_1458df408, DAT_143795c60 + 1);
        if (updateForms)
        {
            UpdateHardcoreSettingsFormList();
        }
        PlayerDifficultySettingChanged::Event event;
        event.oldDifficulty = oldLevel;
        event.newDifficulty = newLevel;
        FUN_140ec3460()->Notify(event);
    }
}
}   // namespace f4m_140eb06e0

// @f4 0x140eb07c0
namespace f4m_140eb07c0 {
extern "C" uint8_t DAT_143795de0;

extern "C" int FUN_140eb07c0(int unused, int value)
{
    if (value <= 6) {
        if (value < 0) {
            return 0;
        }
        if (value < 5) {
            return value;
        }
    }
    int result = 0;
    result = (DAT_143795de0 != 0) ? 1 : 0;
    result += 5;
    return result;
}
}   // namespace f4m_140eb07c0

// @f4 0x140eb07f0
namespace f4m_140eb07f0 {
void FUN_140eb0920();

void FUN_140eb07f0(void)
{
    FUN_140eb0920();
    return;
}
}   // namespace f4m_140eb07f0

// @f4 0x140eb0800
namespace f4m_140eb0800 {
void FUN_140eb0a20();

void FUN_140eb0800(void)
{
    FUN_140eb0a20();
    return;
}
}   // namespace f4m_140eb0800

// @f4 0x140eb0810
namespace f4m_140eb0810 {
// PlayerCharacter::ApplyDifficultyForNewGame
// src: PC_PDB_2019 0x140eb0810 (Game/AI/PlayerCharacter.cpp)

extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;   // iDifficulty:GamePlay
extern SettingT<INISettingCollection> bStroud;                    // survival mode
extern BSFixedString DAT_1458df408;                               // difficulty misc stat name

namespace MiscStatManager
{
    int SetVal(const BSFixedString& name, int value);
}

// src: reasoned (game difficulty levels; 6 is Survival, 5 the level it falls back to outside survival mode)
enum DIFFICULTY_LEVEL
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL_LEGACY = 5,
    DIFFICULTY_SURVIVAL = 6
};

namespace PlayerDifficultySettingChanged
{
    struct Event
    {
        Event(DIFFICULTY_LEVEL eOld, DIFFICULTY_LEVEL eNew) : eOldDifficulty(eOld), eNewDifficulty(eNew) {}

        DIFFICULTY_LEVEL eOldDifficulty;   // 00
        DIFFICULTY_LEVEL eNewDifficulty;   // 04
    };
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

// PlayerDifficultySettingChanged::`anonymous namespace'::QEventSource
BSTEventSource<PlayerDifficultySettingChanged::Event>* FUN_140ec3460();

// src: reasoned name. Survival difficulties only exist in their own mode: the top two levels follow the survival setting.
inline DIFFICULTY_LEVEL GetValidDifficulty(int iDifficulty)
{
    DIFFICULTY_LEVEL eDifficulty;
    if (iDifficulty > DIFFICULTY_SURVIVAL)
        eDifficulty = DIFFICULTY_SURVIVAL;
    else if (iDifficulty < DIFFICULTY_VERY_EASY)
        eDifficulty = DIFFICULTY_VERY_EASY;
    else
        eDifficulty = (DIFFICULTY_LEVEL)iDifficulty;

    if (eDifficulty >= DIFFICULTY_SURVIVAL_LEGACY)
        eDifficulty = bStroud.uValue.b ? DIFFICULTY_SURVIVAL : DIFFICULTY_SURVIVAL_LEGACY;
    return eDifficulty;
}

class PlayerCharacter
{
public:
    void ApplyDifficultyForNewGame();

private:
    void UpdateHardcoreSettingsFormList() const;
};

void PlayerCharacter::ApplyDifficultyForNewGame()
{
    DIFFICULTY_LEVEL eNew = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    DIFFICULTY_LEVEL eOld = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    iDifficultySetting_G.uValue.i = GetValidDifficulty(eNew);
    MiscStatManager::SetVal(DAT_1458df408, iDifficultySetting_G.uValue.i + 1);
    UpdateHardcoreSettingsFormList();
    PlayerDifficultySettingChanged::Event event(eOld, eNew);
    FUN_140ec3460()->Notify(event);
}
}   // namespace f4m_140eb0810

// @f4 0x140eb0920
namespace f4m_140eb0920 {
namespace MiscStatManager
{
    bool QueryStat(const BSFixedString& arName, int& ariValue) throw();
    int SetVal(const BSFixedString& arName, int aiValue) throw();
}

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

namespace BSTGlobalEvent
{
    // src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the event source at 0x10)
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSourceList) throw();

        void* pVTable;            // 0x00
        void* pEventSourceList;   // 0x08
        BSTEventSource<T> kSource;  // 0x10
    };
}

// src: PC_PDB_2019 (QueueSurvivalBumpDownMessage, 1 byte)
struct QueueSurvivalBumpDownMessage
{
    bool bFromLoad;
};

// The global event manager: its list of event sources at 0x10
class GlobalEventManager
{
public:
    char cData00[0x10];
    char cEventSourceList[1];   // 0x10
};

extern GlobalEventManager* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* DAT_145a64310;
extern char DAT_145a64550[];

extern int DAT_143795c60;
extern bool DAT_143795de0;
extern BSFixedString DAT_1458df408;

enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_HARDEST = 5,
    DIFFICULTY_HIGH = 6,
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
private:
    void LoadGameDifficultyLevel();
};

// PlayerCharacter::ConstrainDifficultyLevel, with the survival flag passed in.
// Q14: the clamped value goes into a separate result, the parameter itself is only read: the survival mapping then
// tests a value of its own, which keeps the `>= DIFFICULTY_HARDEST` test on the bump-down path.
inline int ConstrainDifficulty(int aiDifficulty, bool abTrueSurvival)
{
    int iResult;
    if (aiDifficulty > DIFFICULTY_HIGH)
        iResult = DIFFICULTY_HIGH;
    else if (aiDifficulty < DIFFICULTY_VERY_EASY)
        iResult = DIFFICULTY_VERY_EASY;
    else
        iResult = aiDifficulty;
    if (iResult >= DIFFICULTY_HARDEST)
        iResult = abTrueSurvival ? DIFFICULTY_HIGH : DIFFICULTY_HARDEST;
    return iResult;
}

inline void SendSurvivalBumpDown(const QueueSurvivalBumpDownMessage& kMessage)
{
    if (!DAT_145a64310)
        DAT_145a64310 = new (DAT_145a64550) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(DAT_1458cec18->cEventSourceList);
    DAT_145a64310->kSource.Notify(kMessage);
}

// src: PC_PDB_2019 0x140eb0920
void PlayerCharacter::LoadGameDifficultyLevel()
{
    int iDifficulty = ConstrainDifficulty(DAT_143795c60, DAT_143795de0);
    int igameDifficulty = 0;
    MiscStatManager::QueryStat(DAT_1458df408, igameDifficulty);
    bool bTrueSurvival = DAT_143795de0;
    if (igameDifficulty > 0)
        iDifficulty = ConstrainDifficulty(igameDifficulty - 1, bTrueSurvival);
    else if (iDifficulty == DIFFICULTY_HIGH)
    {
        // Q14: the new level is set before the message is sent, so its store comes before the message is built
        iDifficulty = DIFFICULTY_VERY_HARD;
        QueueSurvivalBumpDownMessage kMessage = QueueSurvivalBumpDownMessage();
        SendSurvivalBumpDown(kMessage);
        bTrueSurvival = DAT_143795de0;
    }
    iDifficulty = ConstrainDifficulty(iDifficulty, bTrueSurvival);
    DAT_143795c60 = iDifficulty;
    MiscStatManager::SetVal(DAT_1458df408, iDifficulty + 1);
}
}   // namespace f4m_140eb0920

// @f4 0x140eb0a20
namespace f4m_140eb0a20 {
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
extern SettingT<INISettingCollection> bStroud;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;   // +0x1a
    uint8_t pad1b[0x20 - 0x1b];
};

// A global variable form (GLOB).
class TESGlobal : public TESForm {
public:
    uint8_t pad20[0x30 - 0x20];
    float value;   // +0x30
};

// A form list (FLST).
class BGSListForm : public TESForm {
public:
    class const_iterator {
    public:
        const_iterator(TESForm** item) : item(item) {}
        bool operator!=(const const_iterator& other) const { return item != other.item; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }
        TESForm* operator*() const { return *item; }

        TESForm** item;
    };

    bool empty() const { return count == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : forms); }
    const_iterator end() const { return const_iterator(empty() ? 0 : forms + count); }

    TESForm** forms;      // +0x20
    uint32_t capacity;    // +0x28
    uint32_t pad2c;
    uint32_t count;       // +0x30
};

enum DIFFICULTY_LEVEL {
    DIFFICULTY_VERY_EASY,
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_VERY_HARD,
    DIFFICULTY_SURVIVAL,
    DIFFICULTY_SURVIVAL_HARDCORE,
};

// The difficulty setting, clamped; survival counts as hardcore only while hardcore mode is on.
inline int GetDifficultyLevel() {
    int level = iDifficultySetting_G.uValue.i;
    if (level > DIFFICULTY_SURVIVAL_HARDCORE) {
        level = DIFFICULTY_SURVIVAL_HARDCORE;
    } else if (level < DIFFICULTY_VERY_EASY) {
        level = DIFFICULTY_VERY_EASY;
    }
    if (level >= DIFFICULTY_SURVIVAL) {
        level = bStroud.uValue.b ? DIFFICULTY_SURVIVAL_HARDCORE : DIFFICULTY_SURVIVAL;
    }
    return level;
}

extern BGSListForm* DAT_1459dde10;

class PlayerCharacter {
private:
    void UpdateHardcoreSettingsFormList() const;
};

// Sets every global in the hardcore settings list to 1 in hardcore survival, else to 0.
// src: PC_PDB_2019 0x140eb0a20
void PlayerCharacter::UpdateHardcoreSettingsFormList() const {
    BGSListForm* list = DAT_1459dde10;
    if (list) {
        float value = GetDifficultyLevel() == DIFFICULTY_SURVIVAL_HARDCORE ? 1.0f : 0.0f;
        for (TESForm* form : *list) {
            if (form && form->formType == 0xb) {
                static_cast<TESGlobal*>(form)->value = value;
            }
        }
    }
}
}   // namespace f4m_140eb0a20

// @f4 0x140eb0ab0
namespace f4m_140eb0ab0 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac8110(void* self);
extern "C" void FUN_141ac8720(void* self, void* form);
extern "C" void FUN_141ac8040(void* self);
extern "C" void* FUN_14007b8c0(uint32_t formId);
extern "C" void* FUN_140da9650(void* self, void** out, void* form, uint32_t a);

struct Cls_140eb0ab0 {
    uint8_t unk00[0x9d0];
    void* unk_9d0;
};

extern "C" void FUN_140eb0ab0(Cls_140eb0ab0* self, uint32_t formId)
{
    if (FUN_141ac81f0(&self->unk_9d0)) {
        FUN_141ac8110(&self->unk_9d0);
        void** vtbl = *reinterpret_cast<void***>(self);
        void* form = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        FUN_141ac8720(&self->unk_9d0, form);
        FUN_141ac8040(&self->unk_9d0);
        return;
    }
    void* form = FUN_14007b8c0(formId);
    if (form != nullptr) {
        void* out;
        void* result = FUN_140da9650(self, &out, form, 0);
        self->unk_9d0 = *reinterpret_cast<void**>(result);
    }
}
}   // namespace f4m_140eb0ab0

// @f4 0x140eb0eb0
namespace f4m_140eb0eb0 {
struct Point3_140eb0eb0
{
    Point3_140eb0eb0 operator+(const Point3_140eb0eb0& other) const
    {
        Point3_140eb0eb0 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }

    float x;
    float y;
    float z;
};

struct Node_140eb0eb0
{
    char pad000[0xa0];
    Point3_140eb0eb0 worldTranslate;    // 0xa0
};

// An attached node and whether it follows its owner.
struct Attachment_140eb0eb0
{
    Node_140eb0eb0* node;
    bool follows;                       // 0x08
};

// A position in the attachment array.
struct AttachmentIterator_140eb0eb0
{
    AttachmentIterator_140eb0eb0(Attachment_140eb0eb0* position) : position(position) {}

    bool operator!=(const AttachmentIterator_140eb0eb0& other) const { return position != other.position; }
    AttachmentIterator_140eb0eb0& operator++() { ++position; return *this; }
    Attachment_140eb0eb0* operator->() const { return position; }

    Attachment_140eb0eb0* position;
};

class Owner_140eb0eb0
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();             // 0x470: true when attachments must not be moved

    void FUN_140eb0eb0(const Point3_140eb0eb0& offset);

    char pad008[0x7b0 - 0x8];
    Attachment_140eb0eb0* attachments;  // 0x7b0
    uint32_t attachmentCapacity;        // 0x7b8
    uint32_t pad7bc;
    uint32_t attachmentCount;           // 0x7c0
};

// Moves the world position of every following attachment by offset.
void Owner_140eb0eb0::FUN_140eb0eb0(const Point3_140eb0eb0& offset)
{
    if (Slot142())
        return;
    Attachment_140eb0eb0* final = 0;
    Attachment_140eb0eb0* first = 0;
    if (attachmentCount)
    {
        first = attachments;
        final = attachments + attachmentCount;
    }
    for (AttachmentIterator_140eb0eb0 it(first), last(final); it != last; ++it)
    {
        if (it->follows)
            it->node->worldTranslate = it->node->worldTranslate + offset;
    }
}
}   // namespace f4m_140eb0eb0

// @f4 0x140eb0f60
namespace f4m_140eb0f60 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class NiLight;
class PlayerCharacter;

// src: Gamebryo (NiAVObject: slot 45 sets whether the object is culled)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void SetAppCulled(bool abCulled);   // slot 45 (+0x168)
};

// src: PC_PDB_2019 (BipedAnim: the first-person flag in bit 0 at 0x108)
class BipedAnim
{
public:
    static bool FadeNodeOrParentCulled(NiAVObject* apObject);

    char cBipedData[0x108];
    unsigned char ucFlags;   // 0x108
};

// src: PC_PDB_2019 (BSLight: its NiLight at 0xb8)
class BSLight
{
public:
    char cLightData[0xb8];
    NiLight* pLight;   // 0xb8
};

// The torch light's equipped nodes (one per view).
struct TorchNode
{
    NiAVObject* pNode;     // 0x0
    bool bFirstPerson;     // 0x8
};

// Hands the torch light the lit equipment of one view.
struct TorchLightFunctor
{
    PlayerCharacter* pPlayer;
    const bool* pbFirstPerson;
};

// The player's equipment (names assumed).
class EquippedItems
{
public:
    void FUN_140ecfc20(char acEquipSlot, TorchLightFunctor& arFunctor);
};

// src: PC_PDB_2019 (TESObjectREFR::SetLight)
class TESObjectREFR
{
public:
    void SetLight(NiLight* apLight, BSLight* apBSLight);
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE: 3 and up is sitting or sleeping in place)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3,
};

// src: PC_PDB_2019 (PlayerCharacter: the torch lights at 0xc28 (first person) and 0xc30, the torch nodes at 0x7b0)
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1a0();
    virtual void Unknown1a8();
    virtual void Unknown1b0();
    virtual void Unknown1b8();
    virtual void Unknown1c0();
    virtual void Unknown1c8();
    virtual void Unknown1d0();
    virtual void Unknown1d8();
    virtual void Unknown1e0();
    virtual void Unknown1e8();
    virtual void Unknown1f0();
    virtual void Unknown1f8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2a0();
    virtual void Unknown2a8();
    virtual void Unknown2b0();
    virtual void Unknown2b8();
    virtual void Unknown2c0();
    virtual void Unknown2c8();
    virtual void Unknown2d0();
    virtual void Unknown2d8();
    virtual void Unknown2e0();
    virtual void Unknown2e8();
    virtual void Unknown2f0();
    virtual void Unknown2f8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3a0();
    virtual void Unknown3a8();
    virtual void Unknown3b0();
    virtual void Unknown3b8();
    virtual void Unknown3c0();
    virtual void Unknown3c8();
    virtual void Unknown3d0();
    virtual void Unknown3d8();
    virtual void Unknown3e0();
    virtual void Unknown3e8();
    virtual void Unknown3f0();
    virtual void Unknown3f8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual BipedAnim* GetBiped(bool abFirstPerson) const;   // slot 139 (+0x458)

    void EnableTorchLight();
    SIT_SLEEP_STATE GetSitSleepState() const { return static_cast<SIT_SLEEP_STATE>(uiSitSleepState); }

    char cPlayerData08[0x134 - 0x8];
    unsigned int uiActorFlags0 : 1;      // 0x134
    unsigned int uiSitSleepState : 3;
    unsigned int uiActorFlags1 : 28;
    char cPlayerData138[0x300 - 0x138];
    EquippedItems* pEquippedItems;       // 0x300
    char cPlayerData308[0x7b0 - 0x308];
    BSTArray<TorchNode> kTorchNodes;     // 0x7b0
    char cPlayerData7c8[0xc28 - 0x7c8];
    BSLight* pFirstPersonTorchLight;     // 0xc28
    BSLight* pThirdPersonTorchLight;     // 0xc30
};

// Turns on the torch light of the current view and shows the torch nodes of that view only.
// src: PC_PDB_2019 0x140eb0f60
void PlayerCharacter::EnableTorchLight()
{
    bool bFirstPerson = GetBiped(false)->ucFlags & 1;
    if (pFirstPersonTorchLight || pThirdPersonTorchLight)
    {
        TorchLightFunctor kFunctor = { this, &bFirstPerson };
        pEquippedItems->FUN_140ecfc20(0x22, kFunctor);
        BSLight* pLight = bFirstPerson ? pFirstPersonTorchLight : pThirdPersonTorchLight;
        reinterpret_cast<TESObjectREFR*>(this)->SetLight(pLight ? pLight->pLight : 0, pLight);
    }
    for (BSTArray<TorchNode>::iterator it = kTorchNodes.begin(), itEnd = kTorchNodes.end(); it != itEnd; ++it)
    {
        it->pNode->SetAppCulled(!(bFirstPerson == it->bFirstPerson && !BipedAnim::FadeNodeOrParentCulled(it->pNode) && GetSitSleepState() >= SIT_SLEEP_STATE_IS_SITTING));
    }
}
}   // namespace f4m_140eb0f60
