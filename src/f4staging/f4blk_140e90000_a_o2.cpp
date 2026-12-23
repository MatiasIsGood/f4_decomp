// src/f4staging/f4blk_140e90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e9a180
namespace f4m_140e9a180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250(Object5*, int, uint8_t, unsigned char);
    uint8_t pad8[0xc8];
    __m128 md0;
    uint8_t pad230[0x21e];
    void* __restrict m300;
    uint8_t pad308[0xaf6];
    unsigned char mdfe;
    void FUN_140e9a180(Object4* apArg2);
};

struct Object4
{
    uint8_t pad0[0xd0];
    __m128 md0;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    uint8_t pad48[0x78];
    int32_t mc0;
};

struct StackObj30
{
    void* __restrict m0;
    float m8;
};

extern Object2* DAT_1459da218;
extern void* DAT_1458ceb28;
void* FUN_1403f7520(void*, const char*, int);
void* FUN_140411410(void*, void*);
Object5* FUN_140717660(int);
void* FUN_1407186e0(Object5*, void*);
void* FUN_140718a60(Object5*, void*);
void* FUN_1407264f0(void*);
void* FUN_1407265f0(void*);
void* FUN_140726620(void*, int);
void* FUN_140726850(void*, void*);
void* FUN_140729200(void*);
void* FUN_1407293e0(void*);
void* FUN_140729620(void*, int);
void* FUN_1407296f0(void*, void*);
void* FUN_140729780(void*, int);
void* FUN_140d72540(void*);
unsigned char FUN_140d878e0(void*);
void* FUN_140da8ba0(void*, void*);
Object* FUN_140dadbf0(void*);
void* FUN_140e29120(void*);
void* FUN_140e454a0(void*, void*, int);
void* FUN_140e72bd0(void*, int, void*);
void* FUN_140f28c40(void*);
void* FUN_14124a3d0(void*);
float FUN_141b8f780(void*);

void Object3::FUN_140e9a180(Object4* apArg2)
{
    __m128 tmp;
    StackObj30 tmp2;
    unsigned char tmp3[40];
    unsigned char tmp4[24];
    uint32_t tmp5;
    if (0 != apArg2)
    {
        unsigned char result = FUN_140d878e0(apArg2);
        if (0 == result)
        {
            FUN_1403f7520(this, "InitiateCannibalPackage", 0xde5);
            Object* result3 = (Object*)FUN_140dadbf0(this);
            FUN_140f28c40(result3->m0);
            FUN_140d72540(this);
            DAT_1459da218->m88 = 0;
            this->mdfe |= 2;
            FUN_14124a3d0(DAT_1458ceb28);
            tmp = _mm_sub_ps(apArg2->md0, this->md0);
            float result7 = FUN_141b8f780(&tmp);
            tmp2.m0 = 0;
            tmp2.m8 = result7;
            FUN_140da8ba0(this, &tmp2);
            FUN_140e72bd0(this->m300, 0, this);
            FUN_140e454a0(this->m300, this, 0);
            Object5* result11 = (Object5*)FUN_140717660(0x26);
            result11->m20 |= 6;
            FUN_1407264f0(tmp3);
            FUN_140726620(tmp3, 0);
            FUN_140726850(tmp3, this);
            FUN_1407186e0(result11, tmp3);
            FUN_140729200(tmp4);
            FUN_140718a60(result11, tmp4);
            result11->mc0 = 0x2d;
            FUN_140729620(result11->m40, 0);
            void* value21 = result11->m40;
            FUN_1407296f0(value21, (FUN_140411410(apArg2, &tmp5)));
            auto t1 = result11->m40;
            FUN_140729780(t1, 0);
            FUN_140e29120(this->m300);
            this->vf250(result11, 0, 1, 0);
            FUN_1407293e0(tmp4);
            FUN_1407265f0(tmp3);
        }
    }
}
}   // namespace f4m_140e9a180

// @f4 0x140e9a4c0
namespace f4m_140e9a4c0 {
class TESObjectREFR {
public:
    float GetCarryWeight();
};

extern "C" {
float FUN_140400470(TESObjectREFR* a);
}

void FUN_140e9a4c0(TESObjectREFR* a1, float* currentWeightOut, float* carryWeightOut)
{
    *carryWeightOut = a1->GetCarryWeight();
    *currentWeightOut = FUN_140400470(a1);
}
}   // namespace f4m_140e9a4c0

// @f4 0x140e9a720
namespace f4m_140e9a720 {
struct CellPoint {
  float x, y;
  CellPoint(float a, float b) : x(a), y(b) {}
  CellPoint operator+(const CellPoint &p) const {
    return CellPoint(x + p.x, y + p.y);
  }
};
extern const float DAT_142c86928;
struct TESObjectCELL {
  char formData[0x40];
  unsigned short flags;
  bool interior() const { return (flags & 1) != 0; }
  bool hasWater() const { return ((flags >> 1) & 1) != 0; }
};
struct TESWorldSpace;
struct TES {
  TESWorldSpace *FUN_1400f7a80() const;
  TESObjectCELL *FUN_1400f89c0(int x, int y) const;
  TESObjectCELL **FUN_1400f8810() const;
};
extern TES *DAT_145aa4288;

static int cellCoordinate(float coordinate) {
  float whole = float(int(coordinate));
  if (!(coordinate - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}

struct TESObjectREFR {
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  float x, y, z;
  TESObjectCELL *FUN_140e9a720(float radius) const;
};

TESObjectCELL *TESObjectREFR::FUN_140e9a720(float radius) const {
  bool wide = false;
  if (radius > 2048.0f) {
    radius = 2048.0f;
    wide = true;
  }
  TESObjectCELL *cell = parentCell;
  if (!cell || (!cell->interior() && !cell->hasWater() &&
                DAT_145aa4288->FUN_1400f7a80())) {
    float px = x, py = y;
    int cx = cellCoordinate(px), cy = cellCoordinate(py);
    CellPoint low(float(cx * 4096), float(cy * 4096));
    CellPoint span(DAT_142c86928, DAT_142c86928);
    CellPoint high = span + low;
    int dx = 0;
    if (!(px - radius > low.x))
      dx = -1;
    else if (px + radius >= high.x)
      dx = 1;
    if (dx)
      cell = DAT_145aa4288->FUN_1400f89c0(cx + dx, cy);
    if (!cell || !cell->hasWater()) {
      int dy = 0;
      if (!(py - radius > low.y))
        dy = -1;
      else if (py + radius >= high.y)
        dy = 1;
      if (dy)
        cell = DAT_145aa4288->FUN_1400f89c0(cx, cy + dy);
      if ((!cell || !cell->hasWater()) && dx && dy) {
        cell = DAT_145aa4288->FUN_1400f89c0(cx + dx, cy + dy);
        if ((!cell || !cell->hasWater()) && wide) {
          TESObjectCELL **found = DAT_145aa4288->FUN_1400f8810();
          if (found)
            cell = *found;
        }
      }
    }
  }
  if (cell && !cell->hasWater())
    cell = 0;
  return cell;
}
}   // namespace f4m_140e9a720

// @f4 0x140e9a990
namespace f4m_140e9a990 {
class BGSEncounterZone;
class NiPoint3;
class TES;
class TESDataHandler;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
extern void FUN_140d3c220();
extern class TESForm *FUN_140152eb0(char const *apSearchID);
extern void FUN_1400f9310(TES *self);
extern class TESWorldSpace *FUN_140112fb0(TESDataHandler *self,
                                          char const *apCellID, int &aiOutX,
                                          int &aiOutY);
extern class BGSEncounterZone *FUN_140493450(TESWorldSpace const *self);
extern void FUN_140ec4e50(class BGSEncounterZone *apNewZone);
extern class TESObjectCELL *FUN_140492560(TESWorldSpace *self, int aiInX,
                                          int aiInY);
extern void FUN_1403b1080(TESObjectCELL const *self, int &arX, int &arY);
extern void FUN_1400f9340(TES *self);
extern class BGSEncounterZone *FUN_1403b3400(TESObjectCELL const *self);
extern void FUN_1403bafb0(TESObjectCELL *self, class NiPoint3 &aOutPos,
                          class NiPoint3 &aOutRot, bool abAllowCellLoad);
extern TES *DAT_145aa4288;
extern TESDataHandler *DAT_1458cf080;
extern bool DAT_145aa425c;

extern const unsigned DAT_1438cce04;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
class TESForm {
public:
  char header[26];
  unsigned char type;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x40 - sizeof(TESForm)];
  unsigned flags;
  char cellState[0xc8 - 0x44];
  TESWorldSpace *world;
  bool Interior() const { return (flags & 1) != 0; }
};
extern NiPoint3 const DAT_145c08da0;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle &operator=(const unsigned &id) {
    value = id;
    return *this;
  }
};
struct PLAYER_TARGET_LOC {
  TESWorldSpace *world;
  TESObjectCELL *interior;
  class DoorTeleportData *transitionTel;
  NiPoint3 location, angle;
  class TESObjectREFR *walkThroughDoor;
  void (*arrivalFunc)(void *);
  void *arrivalFuncData;
  ObjectRefHandle furnitureRef, fastTravelMarker;
  float fastTravelDist;
  bool resetWeather, allowAutoSave, preventLoadMenu, skyTransition, isValid;
  void Clear() {
    world = 0;
    interior = 0;
    transitionTel = 0;
    location = DAT_145c08da0;
    angle = DAT_145c08da0;
    walkThroughDoor = 0;
    arrivalFunc = 0;
    arrivalFuncData = 0;
    furnitureRef = DAT_1438cce04;
    fastTravelMarker = DAT_1438cce04;
    fastTravelDist = 0.0f;
    resetWeather = false;
    allowAutoSave = true;
    skyTransition = false;
    isValid = false;
    preventLoadMenu = false;
  }
};
class PlayerCharacter {
public:
  char actorData[0x8e8];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  bool CenterOnCell(const char *, TESObjectCELL *);
};
// src: PC_PDB_2019 0x140e9a990
bool PlayerCharacter::CenterOnCell(const char *apCellID,
                                   TESObjectCELL *apCellIn) {
  FUN_140d3c220();
  if (!apCellIn) {
    TESForm *form = FUN_140152eb0(apCellID);
    if (form && form->type == 63)
      apCellIn = static_cast<TESObjectCELL *>(form);
  }
  FUN_1400f9310(DAT_145aa4288);
  if (!apCellIn) {
    int ix = 0, iy = 0;
    TESWorldSpace *world = FUN_140112fb0(DAT_1458cf080, apCellID, ix, iy);
    if (world) {
      FUN_140ec4e50(FUN_140493450(world));
      apCellIn = FUN_140492560(world, ix, iy);
    }
  } else if (!apCellIn->Interior()) {
    TESWorldSpace *world = apCellIn->world;
    if (world) {
      FUN_140ec4e50(FUN_140493450(world));
      int icellX, icellY;
      FUN_1403b1080(apCellIn, icellX, icellY);
      FUN_140492560(world, icellX, icellY);
    }
  }
  FUN_1400f9340(DAT_145aa4288);
  bool found = false;
  if (apCellIn) {
    found = true;
    DAT_145aa425c = true;
    if (apCellIn->Interior())
      FUN_140ec4e50(FUN_1403b3400(apCellIn));
    NiPoint3 pos, rot;
    rot = DAT_145c08da0;
    FUN_1403bafb0(apCellIn, pos, rot, true);
    kQueuedTargetLoc.Clear();
    kQueuedTargetLoc.location = pos;
    kQueuedTargetLoc.angle = rot;
    kQueuedTargetLoc.resetWeather = true;
    if (apCellIn->Interior())
      kQueuedTargetLoc.interior = apCellIn;
    else
      kQueuedTargetLoc.world = apCellIn->world;
    kQueuedTargetLoc.isValid = true;
  }
  return found;
}
}   // namespace f4m_140e9a990
