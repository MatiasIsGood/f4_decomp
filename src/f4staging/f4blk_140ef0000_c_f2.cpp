// src/f4staging/f4blk_140ef0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x140efc560
namespace f4m_140efc560 {
class AIProcess;
class Actor;
class ActorStance {
public:
    bool a, b, c;
    ActorStance(bool x, bool y, bool z) : a(x), b(y), c(z) {}
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 Cross(const NiPoint3 &o) const { return NiPoint3(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float len = Length();
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv; y *= inv; z *= inv;
            return len;
        }
        x = 0.0f; y = 0.0f; z = 0.0f;
        return 0.0f;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    __m128 Load() const { return _mm_load_ps(&x); }
};

extern NiPoint3 DAT_1438487c0;
extern NiPoint3 DAT_145c08da0;
extern SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance;
extern SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount;
extern SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount;
extern SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck;

class PlayerCharacter;
extern bool FUN_140efc000(PlayerCharacter const *self);
extern void FUN_140efc210(PlayerCharacter *self, float afUpdateTime);
extern void FUN_140effd30(float afDistance, class NiPoint3 & arLocation, class NiPoint3 & arVector);
extern float FUN_140d86da0(PlayerCharacter const *self, class ActorStance const & arStance);
extern float FUN_140effe20(class NiPoint3 const & arLocation, class NiPoint3 const & arVector, bool abProjectileLOS);
extern bool FUN_140e75ff0(AIProcess const *self);

struct GlobalFlags {
    char pad[0x8a];
    bool flag;
};
extern GlobalFlags *DAT_1459da218;

struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    float peekTimer;
    float updateTimer;
    float blockedTimer;
    int peekState;
    bool gunBlocked;
};

class PlayerCharacter {
public:
    virtual void slot000();
    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual bool Slot142();
    char pad0[0xd0 - 8];
    NiPoint3A location;
    char pad1[0x134 - 0xe0];
    unsigned stateFlags;
    char pad2[0x300 - 0x138];
    AIProcess *currentProcess;
    char pad3[0x698 - 0x308];
    PlayerCoverData CoverData;
    bool CanEnterIronSights();
};

// src: PC_PDB_2019 0x140efc560
bool PlayerCharacter::CanEnterIronSights() {
    bool bResult = true;
    if (FUN_140efc000(this)) {
        FUN_140efc210(this, 0.0f);
        if (CoverData.gunBlocked) {
            NiPoint3 location, vector;
            FUN_140effd30(fPlayerCoverPeekLOFDistance.uValue.f, location, vector);
            NiPoint3 sideways = vector.Cross(DAT_1438487c0);
            sideways.Unitize();
            CoverData.peekState = 0;
            if ((stateFlags & 0x3800) == 0x800) {
                ActorStance stance(false, true, false);
                if (FUN_140effe20(NiPoint3(location.x, location.y, FUN_140d86da0(this, stance) + this->location.z), vector, true) >= 1.0f)
                    CoverData.peekState = 1;
            }
            unsigned count = CoverData.peekState == 1 ? iPlayerCoverPeekOverIntervalCount.uValue.u : iPlayerCoverPeekIntervalCount.uValue.u;
            NiPoint3A offset(0.0f, 0.0f, fPlayerCoverMoveHeightCheck.uValue.f);
            __m128 sum = _mm_add_ps(this->location.Load(), offset.Load());
            NiPoint3 checkMovementLocation(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
            float buffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float total = (float)count * fPlayerCoverPeekIntervalDistance.uValue.f + buffer;
            float leftMax = FUN_140effe20(checkMovementLocation, sideways * total, false) * total - buffer;
            float rightBuffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float rightMax = FUN_140effe20(checkMovementLocation, -sideways * total, false) * total - rightBuffer;
            NiPoint3 far = DAT_145c08da0;
            for (unsigned i = 1; i <= count; ++i) {
                if (CoverData.peekState > 1)
                    break;
                float dist = (float)i * fPlayerCoverPeekIntervalDistance.uValue.f;
                NiPoint3 step = sideways * dist;
                far = sideways * (fPlayerCoverPeekBufferDistance.uValue.f + dist);
                if (!(dist > leftMax) && FUN_140effe20(location + step, vector, true) >= 1.0f &&
                    FUN_140effe20(location + far, vector, true) >= 1.0f) {
                    CoverData.peekState = 3;
                } else if (!(dist > rightMax) && FUN_140effe20(location - step, vector, true) >= 1.0f &&
                           FUN_140effe20(location - far, vector, true) >= 1.0f) {
                    CoverData.peekState = 2;
                }
            }
            if (CoverData.peekState != 0) {
                CoverData.coverLocation = this->location;
                CoverData.peekLocation = CoverData.peekState == 1 ? CoverData.coverLocation
                                       : CoverData.peekState == 3 ? far + CoverData.coverLocation
                                                                  : CoverData.coverLocation - far;
                CoverData.peekTimer = -FLT_MAX;
            } else {
                bResult = false;
            }
        }
    } else if (currentProcess && FUN_140e75ff0(currentProcess)) {
        if (Slot142())
            bResult = false;
    }
    if (DAT_1459da218->flag)
        bResult = false;
    return bResult;
}
}   // namespace f4m_140efc560
