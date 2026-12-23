// src/f4staging/f4blk_1410b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1410b0010
namespace f4m_1410b0010 {
// Stand-in vector used by the movement code.
struct Vec3 { float x, y, z; };

// The host class has a large vtable; the two calls used here live at vtable slots 172 and 217.
class Host {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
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
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172(Vec3* out);   // 0x560
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual float slot217();           // 0x6c8
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    Vec3 position;  // 0xd0

    void FUN_1410b0010(Vec3* dir, float factor, Vec3* out);
};

bool FUN_1410b0090(const Vec3* from, const Vec3* to, float scale, const Vec3* dir, float angle, Vec3* result);

void Host::FUN_1410b0010(Vec3* dir, float factor, Vec3* out) {
    Vec3 local;
    slot172(&local);
    float scale = slot217();
    FUN_1410b0090(&position, &local, scale, dir, factor, out);
}
}   // namespace f4m_1410b0010

// @f4 0x1410b0090
namespace f4m_1410b0090 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point operator+(const Point &v) const {
    return Point(x + v.x, y + v.y, z + v.z);
  }
  Point operator-(const Point &v) const {
    return Point(x - v.x, y - v.y, z - v.z);
  }
  Point operator*(float scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  float squaredLength() const {
    Point squared(x * x, y * y, z * z);
    return squared.x + squared.y + squared.z;
  }
  float dot(const Point &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct Segment {
  Point origin, direction;
  float lengthSquared;
  Segment(const Point &start, const Point &end)
      : origin(start), direction(end - start),
        lengthSquared(direction.squaredLength()) {}
};
extern unsigned char DAT_145a5cfd0;
extern float DAT_145c08da8;
extern float DAT_145ad87c0;

struct Plane {
  unsigned short flags;
  unsigned char group, options;
  Point normal;
  float constant;
  Point origin;
  Plane() : flags(0), group(DAT_145a5cfd0), options(0) {}
};

extern bool FUN_1408c7f00(const Segment &, const Plane &, float &, float &);

bool FUN_1410b0090(const Point &start, const Point &velocity,
                   float gravityScale, const Point &planeOrigin, float heading,
                   Point &result) {
  Segment segment(start, start + velocity);
  Plane plane;
  plane.normal.z = DAT_145c08da8;
  plane.normal.x = sinf(heading);
  plane.normal.y = cosf(heading);
  plane.constant = planeOrigin.dot(plane.normal);
  plane.origin = planeOrigin;
  float enter = 0.0f, leave = 0.0f;
  if (FUN_1408c7f00(segment, plane, enter, leave)) {
    float t = leave >= FLT_MAX ? enter : leave;
    Point hit = segment.origin + segment.direction * t;
    result = hit;
    float drop = 0.0f;
    if (gravityScale > 0) {
      float dx = start.x - hit.x, dy = start.y - hit.y;
      float distanceSquared = dx * dx + dy * dy;
      float speedSquared = velocity.x * velocity.x + velocity.y * velocity.y;
      drop = (0.5f * gravityScale * DAT_145ad87c0) * distanceSquared /
             speedSquared;

    }
    result.z -= (gravityScale > 0.0f ? drop : 0.0f);
    return true;
  }
  return false;
}
}   // namespace f4m_1410b0090

// @f4 0x1410b04d0
namespace f4m_1410b04d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* FUN_140d70650(void*, void*, void*);
void* FUN_1410b0570(void*, void*, void*, void*, void*, void*, float, void*, unsigned char);

void FUN_1410b04d0(Object2* apArg1, Object* apArg2, void* apArg3, float apArg4, void* apArg5, unsigned char apArg6)
{
    unsigned char tmp[16];
    FUN_1410b0570(apArg1, apArg2, &apArg1->md0, (FUN_140d70650(apArg1, tmp, apArg3)), &apArg2->md0, apArg3, apArg4, apArg5, apArg6);
}
}   // namespace f4m_1410b04d0
