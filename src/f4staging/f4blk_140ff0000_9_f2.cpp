// src/f4staging/f4blk_140ff0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140ff9960
namespace f4m_140ff9960 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pData;
};

class NiPoint3
{
public:
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float x;
    float y;
    float z;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class IdleMovementData
{
public:
    IdleMovementData();
    char cUnknown[0xa8];
    float fDuration;
    char cUnknownAC[4];
    float fCorrectionDuration;
    char cUnknownB4[0x1c];
};

struct IdleResultMovementData : public IdleMovementData
{
    IdleResultMovementData() : uiFlags(0) {}
    BSFixedString strIdle;
    unsigned int uiFlags;
};

class MovementCorrection
{
public:
    MovementCorrection();
    ~MovementCorrection();
    void SetupCorrectionFixedDelta(const IdleResultMovementData& arData, const NiPoint3& arLocationDelta, const NiPoint3& arAngleDelta);
    char cData[0x90];
};

class IMovementSetCorrection
{
public:
    virtual ~IMovementSetCorrection();
    virtual bool SetCorrection(const MovementCorrection& arCorrection);
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual IMovementSetCorrection* QueryInterface(const void* apID);
};

class Actor
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual float GetHeading();
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    void ClearTweenerData();
};

template <class T>
class BSScrapArray
{
public:
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
    void* pAllocator;
    unsigned int uiPad;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;
    float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClipData);
}

class TESActionData
{
public:
    virtual ~TESActionData();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual bool Process();
    Actor* pSource;
    char cData[0x50];
};

class CombatAnimation
{
public:
    bool ExecuteTween(float afDirection) throw();
    float GetDirection();
protected:
    bool LoadClipData();
public:
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    int eState;
};

float GetAngleDelta(float afFrom, float afTo);

extern const float DAT_145ad72b8;
extern const float DAT_145ad72d0;
extern float DAT_1437247a0;
extern const NiPoint3 DAT_145c08da0;
extern const char DAT_146594698;

// src: PC_PDB_2019 0x140ff9960
bool CombatAnimation::ExecuteTween(float afDirection) throw()
{
    bool bResult = false;
    IdleResultMovementData animData;
    MovementCorrection correction;
    Actor* pActor = ActionData.pSource;
    float fDelta = GetAngleDelta(pActor->GetHeading() + GetDirection(), afDirection);
    float fEndTime = LoadClipData() ? AnimationSystemUtils::GetAnimationEndTime(ClipData) : 0.0f;
    float fAngle = fmodf(fabsf(fDelta), DAT_145ad72d0);
    if (fAngle < 0.0f)
        fAngle += DAT_145ad72d0;
    float fTime = fAngle / (DAT_145ad72b8 * DAT_1437247a0);
    if (fTime >= fEndTime)
        fTime = fEndTime;
    animData.fCorrectionDuration = fTime;
    animData.fDuration = fTime;
    correction.SetupCorrectionFixedDelta(animData, DAT_145c08da0, NiPoint3(0.0f, 0.0f, fDelta));
    IMovementSetCorrection* pSetCorrection = ActionData.pSource->QMovementControllerNPC()->QueryInterface(&DAT_146594698);
    if (pSetCorrection && pSetCorrection->SetCorrection(correction))
    {
        bResult = ActionData.Process();
        if (!bResult)
            ActionData.pSource->ClearTweenerData();
    }
    return bResult;
}
}   // namespace f4m_140ff9960

// @f4 0x140ff9f50
namespace f4m_140ff9f50 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct ScaledObject {
    uint8_t pad00[8];
    void* sceneNode;
    uint8_t pad10[0x50];
    uint8_t transform[1];
};

bool FUN_140ffa6b0(ScaledObject* self);
bool FUN_140800520(void* transform, Vector3* out);
float FUN_1403f8540(void* sceneNode);

float FUN_140ff9f50(ScaledObject* self)
{
    Vector3 offset;
    if (FUN_140ffa6b0(self) && FUN_140800520(self->transform, &offset)) {
        float scale = FUN_1403f8540(self->sceneNode);
        float y = offset.y * scale;
        float x = offset.x * scale;
        float z = offset.z * scale;
        float lengthSquared = y * y;
        lengthSquared += x * x;
        lengthSquared += z * z;
        return sqrtf(lengthSquared);
    }
    return 0.0f;
}
}   // namespace f4m_140ff9f50

// @f4 0x140ff9fd0
namespace f4m_140ff9fd0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator*=(const float& scale) { x *= scale; y *= scale; z *= scale; return *this; }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float GetZAngleFromVector() const;
};
inline NiPoint3 operator*(const float& scale, const NiPoint3& v) { return NiPoint3(v.x * scale, v.y * scale, v.z * scale); }
class TESObjectREFR {public: float GetScale() const;};
template<class T> class BSScrapArray { void* data; size_t allocator[3]; };
namespace AnimationSystemUtils {
struct UtilsClipData;
bool GetAnimationTranslation(const BSScrapArray<UtilsClipData>&, NiPoint3&);
}
class CombatAnimation {
    void* actionType;
    TESObjectREFR* source;
    char actionState[0x50];
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
protected:
    bool LoadClipData();
public:
    float GetDirection();
};
// src: PC_PDB_2019 0x140ff9fd0
float CombatAnimation::GetDirection() {
    if (LoadClipData()) {
        NiPoint3 translation;
        if (AnimationSystemUtils::GetAnimationTranslation(ClipData, translation)) {
            translation = source->GetScale() * translation;
            if (translation.x != 0 || translation.y != 0)
                return translation.GetZAngleFromVector();
        }
    }
    return 0;
}
}   // namespace f4m_140ff9fd0
