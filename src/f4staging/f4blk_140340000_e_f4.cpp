// src/f4staging/f4blk_140340000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14034e150
namespace f4m_14034e150 {
// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes (TESObjectWEAP.obj)
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (the thread's memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern BGSKeyword* DAT_1458e3df0;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

// src: PC_PDB_2019 class IKeywordFormBase (slot 1 is HasKeyword)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// src: PC_PDB_2019 class BaseFormComponent (size 0x8)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 class BGSKeywordForm (BaseFormComponent@0, IKeywordFormBase@8, size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;      // 0x10
    unsigned int uiNumKeywords;   // 0x18
    unsigned int pad_001c;        // 0x1c
};

// src: PC_PDB_2019 class TESBoundObject (size 0x68)
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    uint8_t pad_008[0x68 - 0x8];
};

// src: PC_PDB_2019 TESObjectWEAP bases before BGSKeywordForm (sizes from their PDB offsets)
class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    uint8_t pad_008[0x40 - 0x8];
};
class TESIcon {
public:
    virtual ~TESIcon();
    uint8_t pad_008[0x10 - 0x8];
};
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSEquipType {
public:
    virtual ~BGSEquipType();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSPreloadable {
public:
    virtual ~BGSPreloadable();
};
class BGSMessageIcon {
public:
    virtual ~BGSMessageIcon();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSPickupPutdownSounds {
public:
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSBlockBashData {
public:
    virtual ~BGSBlockBashData();
    uint8_t pad_008[0x18 - 0x8];
};
class TESDescription {
public:
    virtual ~TESDescription();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSInstanceNamingRulesForm {
public:
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad_008[0x10 - 0x8];
};

// src: PC_PDB_2019 class TESObjectWEAP (size 0x300)
class TESObjectWEAP : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSEquipType,
                      public BGSPreloadable,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 struct TESObjectWEAP::InstanceData (size 0x138)
    struct InstanceData {
        uint8_t pad_000[0xc0];
        float fAttackSeconds;   // 0xc0
        uint8_t pad_0c4[0x138 - 0xc4];
    };
    // src: PC_PDB_2019 struct TESObjectWEAP::Data (InstanceData at 0)
    struct Data : InstanceData {
    };

    void SetFireSeconds(float afVal);
    // src: PC_PDB_2019 TESObjectWEAP statics (their folded values are 0.0f)
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;

    Data WeaponData;   // 0x198
    uint8_t pad_2d0[0x300 - 0x2d0];
};

const float TESObjectWEAP::fDefaultReloadSeconds = 0.0f;
const float TESObjectWEAP::fDefaultBoltChargeSeconds = 0.0f;

// src: PC_PDB_2019 SetRangedData insts. 0x140357990 (reload) and 0x140357150 (bolt charge),
// both called with a captureless lambda, the embedded InstanceData, the default value and the value.
struct lambda_e6c73420463155b926f030f436fcfccb {
};
struct lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b {
};
void FUN_140357990(const lambda_e6c73420463155b926f030f436fcfccb& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);
void FUN_140357150(const lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);

namespace WeaponUtils {
// src: PC_PDB_2019 WeaponUtils::GetAnimationTimes
bool GetAnimationTimes(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData, float& arfAttackSeconds, float& arfFireSeconds, float& arfReloadSeconds, float& arfBoltChargeSeconds);

// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes
bool FillWeaponAnimationTimes(TESObjectWEAP& arWeapon)
{
    bool bresult = false;
    {
        MemoryContextScope context(0x73);
        if (!arWeapon.HasKeyword(DAT_1458e3df0, 0)) {
            float freloadSeconds;
            float fboltChargeSeconds;
            {
                float fattackSeconds;
                float ffireSeconds;
                bresult = GetAnimationTimes(arWeapon, 0, fattackSeconds, ffireSeconds, freloadSeconds, fboltChargeSeconds);
                if (fattackSeconds > 0.0f)
                    arWeapon.WeaponData.fAttackSeconds = fattackSeconds;
                if (ffireSeconds >= 0.0f)
                    arWeapon.SetFireSeconds(ffireSeconds);
            }
            if (freloadSeconds > TESObjectWEAP::fDefaultReloadSeconds) {
                lambda_e6c73420463155b926f030f436fcfccb lam;
                FUN_140357990(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultReloadSeconds, freloadSeconds);
            }
            if (fboltChargeSeconds > TESObjectWEAP::fDefaultBoltChargeSeconds) {
                lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b lam;
                FUN_140357150(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultBoltChargeSeconds, fboltChargeSeconds);
            }
        }
    }
    return bresult;
}

}   // namespace WeaponUtils
}   // namespace f4m_14034e150

// @f4 0x14034e270
namespace f4m_14034e270 {
struct MemoryManager;

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Tuning values attached to an entry; the defaults are used when no template is available.
struct EntrySettings
{
    EntrySettings()
        : unk00(0), unk08(0.0f), unk0c(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f), unk1c(0.0f), unk20(0.25f),
          unk24(0.0f), unk28(0), enabled(true)
    {
    }

    void* unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    uint32_t unk28;
    bool enabled;
};

struct Entry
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    EntrySettings* settings;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float unkC0;
};

struct EntryLoader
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
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    EntrySettings* defaultSettings;

    bool FUN_140352b60(Entry* entry, float* first, float* second, float* third, float* fourth);
    bool FUN_14034e270(Entry* entry);
};

// Reads the entry, makes sure it has settings (copied from the loader's defaults when present) and applies the
// positive values that were read.
bool EntryLoader::FUN_14034e270(Entry* entry)
{
    AllocationContextScope scope;
    scope.Enter(0x73);

    float first;
    float second;
    float third;
    float fourth;
    bool result = FUN_140352b60(entry, &first, &second, &third, &fourth);

    if (!entry->settings)
    {
        entry->settings = defaultSettings ? new (Allocate(sizeof(EntrySettings))) EntrySettings(*defaultSettings)
                                          : new (Allocate(sizeof(EntrySettings))) EntrySettings();
    }

    if (first > 0.0f)
        entry->unkC0 = first;
    if (second >= 0.0f)
        entry->settings->unk08 = second;
    if (third > 0.0f)
        entry->settings->unk18 = third;
    if (fourth > 0.0f)
        entry->settings->unk1c = fourth;

    scope.Leave();
    return result;
}
}   // namespace f4m_14034e270
