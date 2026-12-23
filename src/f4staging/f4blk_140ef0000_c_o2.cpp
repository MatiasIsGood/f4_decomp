// src/f4staging/f4blk_140ef0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140efc000
namespace f4m_140efc000 {
struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x470];
    bool (__fastcall *Is3rdPersonVisible)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc000
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0x12c];           // 0x008
    unsigned int weaponStateBits;  // 0x134
};

struct TESObjectWEAP
{
    char pad[0x2cf];
    char eType;  // src: PDB 1.10.155
};

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();
    volatile long refCount;  // BSIntrusiveRefCounted
};

struct BGSObjectInstanceT_TESObjectWEAP
{
    TESObjectWEAP* pObject;           // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern unsigned DAT_1458e2998;

void FUN_140dffd00(PlayerCharacter*, BGSObjectInstanceT_TESObjectWEAP*, int);  // Actor::GetCurrentWeapon

// PlayerCharacter::CanUseCover  // src: PC_PDB_2019 0x140efc000
extern "C" bool FUN_140efc000(PlayerCharacter* player)
{
    BGSObjectInstanceT_TESObjectWEAP weapon;
    FUN_140dffd00(player, &weapon, DAT_1458e2998);

    bool canUse = !player->vtbl->Is3rdPersonVisible(player)
        && weapon.pObject != nullptr
        && (weapon.pObject->eType == 7 || weapon.pObject->eType == 9)
        && (((int)(player->weaponStateBits >> 1)) & 7) >= 3;

    TBO_InstanceData* instanceData = weapon.pInstanceData;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
        delete instanceData;

    return canUse;
}
}   // namespace f4m_140efc000

// @f4 0x140efc080
namespace f4m_140efc080 {
extern float DAT_143729030;
extern float DAT_143729090;

struct PlayerCoverData  // src: PDB 1.10.155
{
    enum PEEK_STATE
    {
        PEEK_UP = 0,
        PEEK_DOWN
    };

    NiPoint3 CoverLocation;  // 0x00
    NiPoint3 PeekLocation;   // 0x0C
    float fPeekTimer;        // 0x18
    float fUpdateTimer;      // 0x1C
    float fBlockedTimer;     // 0x20
    int ePeekState;          // 0x24
    bool bGunBlocked;        // 0x28
};

struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x638];
    float (__fastcall *GetHeading)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc080
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0xc8];            // 0x008
    NiPoint3 Location;          // 0x0d0
    char pad2[0x5bc];           // 0x0dc
    PlayerCoverData CoverData;  // 0x698
};

extern "C" {
bool FUN_140efc000(PlayerCharacter*);
void FUN_140efc210(PlayerCharacter*, float);
void FUN_140e05100(PlayerCharacter*, int);
void FUN_141c94530(NiPoint3*, float, unsigned int);
void FUN_140d8cd80(PlayerCharacter*, float, const NiPoint3*, bool);
}

// PlayerCharacter::UpdateCover  // src: PC_PDB_2019 0x140efc080
extern "C" void FUN_140efc080(PlayerCharacter* player, float afDelta)
{
    if (FUN_140efc000(player))
    {
        float updateTimer = afDelta + player->CoverData.fUpdateTimer;
        player->CoverData.fUpdateTimer = updateTimer;
        if (updateTimer >= DAT_143729030)
        {
            FUN_140efc210(player, updateTimer);
            player->CoverData.fUpdateTimer = 0.0f;
        }

        float peekTimer = player->CoverData.fPeekTimer;
        if (peekTimer >= 0.0f)
        {
            if (peekTimer >= DAT_143729090)
            {
                player->CoverData.fPeekTimer = -FLT_MAX;
                return;
            }

            bool peekUp = player->CoverData.ePeekState == PlayerCoverData::PEEK_UP;
            float newTimer = peekTimer + afDelta;
            player->CoverData.fPeekTimer = newTimer;
            NiPoint3* source = &player->CoverData.PeekLocation;
            if (peekUp)
                source = &player->CoverData.CoverLocation;

            float ratio = newTimer / DAT_143729090;
            if (ratio >= 1.0f)
                ratio = 1.0f;
            __m128 scale = _mm_set1_ps(ratio);

            __declspec(align(16)) NiPoint3 vec;
            vec.x = source->x - player->Location.x;
            vec.y = source->y - player->Location.y;
            vec.z = source->z - player->Location.z;
            __m128 v = _mm_mul_ps(_mm_load_ps(&vec.x), scale);
            _mm_store_ss(&vec.x, v);
            _mm_store_ss(&vec.y, _mm_shuffle_ps(v, v, 0x55));
            _mm_store_ss(&vec.z, _mm_shuffle_ps(v, v, 0xAA));

            float heading = player->vtbl->GetHeading(player);
            FUN_141c94530(&vec, heading, 2);
            FUN_140d8cd80(player, afDelta, &vec, false);
        }
    }
    else
    {
        if (player->CoverData.bGunBlocked)
        {
            FUN_140e05100(player, 0);
            player->CoverData.bGunBlocked = false;
        }
        else
        {
            player->CoverData.fPeekTimer = -FLT_MAX;
        }
    }
}
}   // namespace f4m_140efc080

// @f4 0x140efcc20
namespace f4m_140efcc20 {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

class KeywordList
{
public:
    virtual void Slot00();
    virtual bool HasKeyword(void* keyword, RefCounted* instance);
};

struct ActorData
{
    uint8_t unk000[0x158];
    KeywordList keywords;
};

struct LookupResult
{
    ActorData* actor;
    RefCounted* instance;

    void Release()
    {
        RefCounted* current = instance;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct ActorManager
{
    LookupResult FUN_140dffd00(uint32_t handle);
};

struct SoundGroup
{
    uint8_t unk00[0x20];
    void* sound;
};

struct TaskQueue;

extern ActorManager* DAT_145aa4388;
extern uint32_t DAT_1458e2998;
extern TaskQueue* DAT_1459da218;
extern void* DAT_1459dbd18;
extern SoundGroup DAT_1459dbc18;
extern SoundGroup DAT_1459dbc88;

void FUN_140f42fe0(TaskQueue* queue, uint32_t id, uint32_t priority);
void FUN_1412be3f0(void* sound, bool play);

struct MenuState
{
    uint8_t unk000[0x6b0];
    uint32_t unk6B0;
    uint8_t unk6B4[8];
    uint32_t mode;
    bool ready;

    bool FUN_140efc000();
    bool FUN_140efc560();
    void FUN_140efcc20();
};

void MenuState::FUN_140efcc20()
{
    if (!FUN_140efc000())
        return;
    if (mode == 0 && (!FUN_140efc560() || !ready))
        return;
    if (mode == 1)
        FUN_140f42fe0(DAT_1459da218, 0x30, 2);
    else
        unk6B0 = 0;
    LookupResult result = DAT_145aa4388->FUN_140dffd00(DAT_1458e2998);
    if (result.actor)
    {
        SoundGroup* group = !result.actor->keywords.HasKeyword(DAT_1459dbd18, result.instance) ? &DAT_1459dbc88 : &DAT_1459dbc18;
        FUN_1412be3f0(group->sound, true);
    }
    result.Release();
}
}   // namespace f4m_140efcc20

// @f4 0x140efcd10
namespace f4m_140efcd10 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

enum ACTOR_STANCE { kCrouchedStance = 1 };
enum ACTOR_STANCE_MODIFIER { kUnmodifiedStance = 0 };

class ActorStance {
public:
    ActorStance(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier, bool graphStance)
        : stance(static_cast<uint8_t>(stance)), modifier(static_cast<uint8_t>(modifier)), graphStance(graphStance)
    {}

private:
    uint8_t stance;
    uint8_t modifier;
    bool graphStance;
};

enum DEFAULT_OBJECT { kActionSneak = 0x30 };
class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern "C" PlayerControls* DAT_1459da218;
extern "C" const float DAT_143729120;
extern "C" const float DAT_143729048;
extern "C" const float DAT_142c48d60;
extern "C" void FUN_140effd30(float distance, NiPoint3& origin, NiPoint3& ray);
extern "C" float FUN_140effe20(const NiPoint3& origin, const NiPoint3& ray, bool useWeapon);

class Actor {
public:
    float GetStanceEyeLevel(const ActorStance& stance) const;

protected:
    enum { kStanceMask = 0x3800, kSneaking = 0x800 };
    bool IsSneaking() const { return (movementState & kStanceMask) == kSneaking; }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    unsigned char beforeMovementState[0x134 - 0xe0];
    unsigned int movementState;
};

class PlayerCharacter : public Actor {
public:
    void ExitIronSights();
    bool CanUseCover() const;
    void UpdateGunBlocked(float amount);

private:
    enum CoverState { kNoCover, kCoverCrouch };
    unsigned char beforePlayerFields[0x6a4 - 0x140];
    NiPoint3 coverPosition;
    float coverOffset;
    unsigned char beforeCoverState[8];
    CoverState coverState;
};

// src: PC_PDB_2019 0x140efcd10
void PlayerCharacter::ExitIronSights()
{
    if (!CanUseCover() || coverState == kNoCover)
        return;
    {
        const float coverX = coverPosition.x;
        const float coverY = coverPosition.y;
        const __m128 playerPosition = _mm_load_ps(&position.x);
        NiPoint3A cover(coverX, coverY, coverPosition.z);
        const __m128 delta = _mm_sub_ps(playerPosition, _mm_load_ps(&cover.x));
        const float radiusSquared = DAT_143729120 * DAT_143729120;
        const float deltaX = _mm_cvtss_f32(delta);
        const float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
        const float distanceSquared = deltaY * deltaY + deltaX * deltaX;
        if (!(distanceSquared >= radiusSquared)) {
            if (coverState != kCoverCrouch)
                coverOffset = 0.0f;
            else if (!IsSneaking())
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        } else if (coverState == kCoverCrouch && !IsSneaking()) {
            NiPoint3 rayOrigin;
            FUN_140effd30(DAT_143729048, rayOrigin, cover);
            const ActorStance crouch(kCrouchedStance, kUnmodifiedStance, false);
            const float eyeHeight = GetStanceEyeLevel(crouch);
            const NiPoint3 crouchedOrigin = { rayOrigin.x, rayOrigin.y, eyeHeight + position.z };
            if (!(FUN_140effe20(crouchedOrigin, cover, true) >= DAT_142c48d60))
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        }
    }
    coverState = kNoCover;
    return UpdateGunBlocked(0.0f);
}
}   // namespace f4m_140efcd10
