// src/f4staging/f4blk_140a30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140a39000
namespace f4m_140a39000 {
extern float DAT_1437303d0;
extern float DAT_1437303e8;
extern float DAT_143730400;
extern float DAT_143730418;

float FUN_140a39000(int64_t argument1)
{
  float value1;
  float value2;

  value2 = ((*(float *)(argument1 + 0x20) - DAT_143730400) / (DAT_143730418 - DAT_143730400)) *
          (DAT_1437303d0 - DAT_1437303e8) + DAT_1437303e8;
  if (DAT_1437303e8 < value2) {
    return DAT_1437303e8;
  }
  value1 = DAT_1437303d0;
  if (DAT_1437303d0 <= value2) {
    value1 = value2;
  }
  return value1;
}
}   // namespace f4m_140a39000

// @f4 0x140a39150
namespace f4m_140a39150 {
// src: reasoned name. The fields this function touches.
struct Record_140a39150 {
    uint32_t id;  // 0
    char unk4[0x20];
    uint32_t kind;  // 24
};

// src: reasoned name. Whether both records have the same id and kind.
bool FUN_140a39150(const Record_140a39150* record, const Record_140a39150* other)
{
    if (record->id == other->id && record->kind == other->kind) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a39150

// @f4 0x140a39320
namespace f4m_140a39320 {
extern int DAT_145a614b8;
extern unsigned char DAT_145a614b0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc92d0();

void* FUN_140a39320()
{
    if ((DAT_145a614b8 & 1) == 0)
    {
        DAT_145a614b8 = DAT_145a614b8 | 1;
        FUN_141b42740(DAT_145a614b0, "Quest");
        FUN_142936bcc(FUN_142bc92d0);
    }
    return DAT_145a614b0;
}
}   // namespace f4m_140a39320

// @f4 0x140a39380
namespace f4m_140a39380 {
extern int DAT_145a614c8;
extern unsigned char DAT_145a614c0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc92b0();

void* FUN_140a39380()
{
    if ((DAT_145a614c8 & 1) == 0)
    {
        DAT_145a614c8 = DAT_145a614c8 | 1;
        FUN_141b42740(DAT_145a614c0, "QuestDoor");
        FUN_142936bcc(FUN_142bc92b0);
    }
    return DAT_145a614c0;
}
}   // namespace f4m_140a39380

// @f4 0x140a393e0
namespace f4m_140a393e0 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145a614d8;
extern Obj DAT_145a614d0;
extern void* DAT_142bc9240;
void FUN_141b42740(Obj* obj, const char* name);
void FUN_142936bcc(void* reg);
// Returns the singleton, constructing it on first use.
Obj* FUN_140a393e0()
{
    if (!(DAT_145a614d8 & 1)) {
        DAT_145a614d8 |= 1;
        FUN_141b42740(&DAT_145a614d0, "PlayerSet");
        FUN_142936bcc(&DAT_142bc9240);
    }
    return &DAT_145a614d0;
}
}   // namespace f4m_140a393e0

// @f4 0x140a39440
namespace f4m_140a39440 {
extern int DAT_145a614e8;
extern unsigned char DAT_145a614e0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8fe0();

void* FUN_140a39440()
{
    if ((DAT_145a614e8 & 1) == 0)
    {
        DAT_145a614e8 = DAT_145a614e8 | 1;
        FUN_141b42740(DAT_145a614e0, "Enemy");
        FUN_142936bcc(FUN_142bc8fe0);
    }
    return DAT_145a614e0;
}
}   // namespace f4m_140a39440

// @f4 0x140a394a0
namespace f4m_140a394a0 {
extern int DAT_145a614f8;
extern unsigned char DAT_145a614f0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9140();

void* FUN_140a394a0()
{
    if ((DAT_145a614f8 & 1) == 0)
    {
        DAT_145a614f8 = DAT_145a614f8 | 1;
        FUN_141b42740(DAT_145a614f0, "Location");
        FUN_142936bcc(FUN_142bc9140);
    }
    return DAT_145a614f0;
}
}   // namespace f4m_140a394a0

// @f4 0x140a39500
namespace f4m_140a39500 {
extern int DAT_145a61508;
extern unsigned char DAT_145a61500[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8ff0();

void* FUN_140a39500()
{
    if ((DAT_145a61508 & 1) == 0)
    {
        DAT_145a61508 = DAT_145a61508 | 1;
        FUN_141b42740(DAT_145a61500, "EnemyTargeted");
        FUN_142936bcc(FUN_142bc8ff0);
    }
    return DAT_145a61500;
}
}   // namespace f4m_140a39500

// @f4 0x140a39560
namespace f4m_140a39560 {
extern int DAT_145a61518;
extern unsigned char DAT_145a61510[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9040();

void* FUN_140a39560()
{
    if ((DAT_145a61518 & 1) == 0)
    {
        DAT_145a61518 = DAT_145a61518 | 1;
        FUN_141b42740(DAT_145a61510, "Follower");
        FUN_142936bcc(FUN_142bc9040);
    }
    return DAT_145a61510;
}
}   // namespace f4m_140a39560

// @f4 0x140a395c0
namespace f4m_140a395c0 {
extern int DAT_145a61528;
extern unsigned char DAT_145a61520[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9330();

void* FUN_140a395c0()
{
    if ((DAT_145a61528 & 1) == 0)
    {
        DAT_145a61528 = DAT_145a61528 | 1;
        FUN_141b42740(DAT_145a61520, "Recon");
        FUN_142936bcc(FUN_142bc9330);
    }
    return DAT_145a61520;
}
}   // namespace f4m_140a395c0

// @f4 0x140a39620
namespace f4m_140a39620 {
extern int DAT_145a61538;
extern unsigned char DAT_145a61530[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f60();

void* FUN_140a39620()
{
    if ((DAT_145a61538 & 1) == 0)
    {
        DAT_145a61538 = DAT_145a61538 | 1;
        FUN_141b42740(DAT_145a61530, "Direction");
        FUN_142936bcc(FUN_142bc8f60);
    }
    return DAT_145a61530;
}
}   // namespace f4m_140a39620

// @f4 0x140a39680
namespace f4m_140a39680 {
extern int DAT_145a61548;
extern unsigned char DAT_145a61540[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8e70();

void* FUN_140a39680()
{
    if ((DAT_145a61548 & 1) == 0)
    {
        DAT_145a61548 = DAT_145a61548 | 1;
        FUN_141b42740(DAT_145a61540, "BelowPlayer");
        FUN_142936bcc(FUN_142bc8e70);
    }
    return DAT_145a61540;
}
}   // namespace f4m_140a39680

// @f4 0x140a396e0
namespace f4m_140a396e0 {
extern int DAT_145a61558;
extern unsigned char DAT_145a61550[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9120();

void* FUN_140a396e0()
{
    if ((DAT_145a61558 & 1) == 0)
    {
        DAT_145a61558 = DAT_145a61558 | 1;
        FUN_141b42740(DAT_145a61550, "LevelWithPlayer");
        FUN_142936bcc(FUN_142bc9120);
    }
    return DAT_145a61550;
}
}   // namespace f4m_140a396e0

// @f4 0x140a39740
namespace f4m_140a39740 {
extern int DAT_145a61568;
extern unsigned char DAT_145a61560[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8e50();

void* FUN_140a39740()
{
    if ((DAT_145a61568 & 1) == 0)
    {
        DAT_145a61568 = DAT_145a61568 | 1;
        FUN_141b42740(DAT_145a61560, "AbovePlayer");
        FUN_142936bcc(FUN_142bc8e50);
    }
    return DAT_145a61560;
}
}   // namespace f4m_140a39740

// @f4 0x140a397a0
namespace f4m_140a397a0 {
extern int DAT_145a61578;
extern unsigned char DAT_145a61570[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f80();

void* FUN_140a397a0()
{
    if ((DAT_145a61578 & 1) == 0)
    {
        DAT_145a61578 = DAT_145a61578 | 1;
        FUN_141b42740(DAT_145a61570, "Discovered");
        FUN_142936bcc(FUN_142bc8f80);
    }
    return DAT_145a61570;
}
}   // namespace f4m_140a397a0

// @f4 0x140a39800
namespace f4m_140a39800 {
extern int DAT_145a61588;
extern unsigned char DAT_145a61580[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9470();

void* FUN_140a39800()
{
    if ((DAT_145a61588 & 1) == 0)
    {
        DAT_145a61588 = DAT_145a61588 | 1;
        FUN_141b42740(DAT_145a61580, "Undiscovered");
        FUN_142936bcc(FUN_142bc9470);
    }
    return DAT_145a61580;
}
}   // namespace f4m_140a39800

// @f4 0x140a39860
namespace f4m_140a39860 {
extern int DAT_145a61598;
extern unsigned char DAT_145a61590[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9420();

void* FUN_140a39860()
{
    if ((DAT_145a61598 & 1) == 0)
    {
        DAT_145a61598 = DAT_145a61598 | 1;
        FUN_141b42740(DAT_145a61590, "Targeted");
        FUN_142936bcc(FUN_142bc9420);
    }
    return DAT_145a61590;
}
}   // namespace f4m_140a39860

// @f4 0x140a398c0
namespace f4m_140a398c0 {
extern int DAT_145a615a8;
extern unsigned char DAT_145a615a0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f00();

void* FUN_140a398c0()
{
    if ((DAT_145a615a8 & 1) == 0)
    {
        DAT_145a615a8 = DAT_145a615a8 | 1;
        FUN_141b42740(DAT_145a615a0, "CaveMarker");
        FUN_142936bcc(FUN_142bc8f00);
    }
    return DAT_145a615a0;
}
}   // namespace f4m_140a398c0

// @f4 0x140a39920
namespace f4m_140a39920 {
extern int DAT_145a615b8;
extern unsigned char DAT_145a615b0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f20();

void* FUN_140a39920()
{
    if ((DAT_145a615b8 & 1) == 0)
    {
        DAT_145a615b8 = DAT_145a615b8 | 1;
        FUN_141b42740(DAT_145a615b0, "CityMarker");
        FUN_142936bcc(FUN_142bc8f20);
    }
    return DAT_145a615b0;
}
}   // namespace f4m_140a39920

// @f4 0x140a39980
namespace f4m_140a39980 {
extern int DAT_145a615c8;
extern unsigned char DAT_145a615c0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8f50();

void* FUN_140a39980()
{
    if ((DAT_145a615c8 & 1) == 0)
    {
        DAT_145a615c8 = DAT_145a615c8 | 1;
        FUN_141b42740(DAT_145a615c0, "DiamondCityMarker");
        FUN_142936bcc(FUN_142bc8f50);
    }
    return DAT_145a615c0;
}
}   // namespace f4m_140a39980

// @f4 0x140a399e0
namespace f4m_140a399e0 {
extern int DAT_145a615d8;
extern unsigned char DAT_145a615d0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8fd0();

void* FUN_140a399e0()
{
    if ((DAT_145a615d8 & 1) == 0)
    {
        DAT_145a615d8 = DAT_145a615d8 | 1;
        FUN_141b42740(DAT_145a615d0, "EncampmentMarker");
        FUN_142936bcc(FUN_142bc8fd0);
    }
    return DAT_145a615d0;
}
}   // namespace f4m_140a399e0

// @f4 0x140a39a40
namespace f4m_140a39a40 {
extern int DAT_145a615e8;
extern unsigned char DAT_145a615e0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9000();

void* FUN_140a39a40()
{
    if ((DAT_145a615e8 & 1) == 0)
    {
        DAT_145a615e8 = DAT_145a615e8 | 1;
        FUN_141b42740(DAT_145a615e0, "FactoryMarker");
        FUN_142936bcc(FUN_142bc9000);
    }
    return DAT_145a615e0;
}
}   // namespace f4m_140a39a40

// @f4 0x140a39aa0
namespace f4m_140a39aa0 {
extern int DAT_145a615f8;
extern unsigned char DAT_145a615f0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc91b0();

void* FUN_140a39aa0()
{
    if ((DAT_145a615f8 & 1) == 0)
    {
        DAT_145a615f8 = DAT_145a615f8 | 1;
        FUN_141b42740(DAT_145a615f0, "MonumentMarker");
        FUN_142936bcc(FUN_142bc91b0);
    }
    return DAT_145a615f0;
}
}   // namespace f4m_140a39aa0

// @f4 0x140a39b00
namespace f4m_140a39b00 {
extern int DAT_145a61608;
extern unsigned char DAT_145a61600[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9170();

void* FUN_140a39b00()
{
    if ((DAT_145a61608 & 1) == 0)
    {
        DAT_145a61608 = DAT_145a61608 | 1;
        FUN_141b42740(DAT_145a61600, "MetroMarker");
        FUN_142936bcc(FUN_142bc9170);
    }
    return DAT_145a61600;
}
}   // namespace f4m_140a39b00

// @f4 0x140a39b60
namespace f4m_140a39b60 {
extern uint32_t DAT_145a61618;
extern BSFixedString DAT_145a61610;
void FUN_141b42740(BSFixedString* string, const char* text);
void DAT_142bc9180();
int FUN_142936bcc(void (*func)());

// src: STRING "MilitaryBaseMarker" (function-local static keyword name)
BSFixedString* GetMilitaryBaseMarkerString()
{
    if (!(DAT_145a61618 & 1)) {
        DAT_145a61618 |= 1;
        FUN_141b42740(&DAT_145a61610, "MilitaryBaseMarker");
        FUN_142936bcc(DAT_142bc9180);
    }
    return &DAT_145a61610;
}
}   // namespace f4m_140a39b60

// @f4 0x140a39bc0
namespace f4m_140a39bc0 {
extern int DAT_145a61628;
extern unsigned char DAT_145a61620[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9110();

void* FUN_140a39bc0()
{
    if ((DAT_145a61628 & 1) == 0)
    {
        DAT_145a61628 = DAT_145a61628 | 1;
        FUN_141b42740(DAT_145a61620, "LandmarkMarker");
        FUN_142936bcc(FUN_142bc9110);
    }
    return DAT_145a61620;
}
}   // namespace f4m_140a39bc0

// @f4 0x140a39c20
namespace f4m_140a39c20 {
extern int DAT_145a61638;
extern unsigned char DAT_145a61630[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc91d0();

void* FUN_140a39c20()
{
    if ((DAT_145a61638 & 1) == 0)
    {
        DAT_145a61638 = DAT_145a61638 | 1;
        FUN_141b42740(DAT_145a61630, "OfficeMarker");
        FUN_142936bcc(FUN_142bc91d0);
    }
    return DAT_145a61630;
}
}   // namespace f4m_140a39c20

// @f4 0x140a39c80
namespace f4m_140a39c80 {
extern int DAT_145a61648;
extern unsigned char DAT_145a61640[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9450();

void* FUN_140a39c80()
{
    if ((DAT_145a61648 & 1) == 0)
    {
        DAT_145a61648 = DAT_145a61648 | 1;
        FUN_141b42740(DAT_145a61640, "TownRuinsMarker");
        FUN_142936bcc(FUN_142bc9450);
    }
    return DAT_145a61640;
}
}   // namespace f4m_140a39c80

// @f4 0x140a39ce0
namespace f4m_140a39ce0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a61650;
extern uint32_t DAT_145a61658;
void FUN_142bc9480();

void FUN_141b42740(FixedString* destination, const char* text);
int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_140a39ce0()
{
    const uint32_t initialized = 1;
    if (!(DAT_145a61658 & initialized))
    {
        DAT_145a61658 |= initialized;
        FUN_141b42740(&DAT_145a61650, "UrbanRuinsMarker");
        FUN_142936bcc(FUN_142bc9480);
    }
    return &DAT_145a61650;
}
}   // namespace f4m_140a39ce0

// @f4 0x140a39d40
namespace f4m_140a39d40 {
extern int DAT_145a61668;
extern unsigned char DAT_145a61660[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9370();

void* FUN_140a39d40()
{
    if ((DAT_145a61668 & 1) == 0)
    {
        DAT_145a61668 = DAT_145a61668 | 1;
        FUN_141b42740(DAT_145a61660, "SancHillsMarker");
        FUN_142936bcc(FUN_142bc9370);
    }
    return DAT_145a61660;
}
}   // namespace f4m_140a39d40

// @f4 0x140a39da0
namespace f4m_140a39da0 {
extern int DAT_145a61678;
extern unsigned char DAT_145a61670[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc93b0();

void* FUN_140a39da0()
{
    if ((DAT_145a61678 & 1) == 0)
    {
        DAT_145a61678 = DAT_145a61678 | 1;
        FUN_141b42740(DAT_145a61670, "SettlementMarker");
        FUN_142936bcc(FUN_142bc93b0);
    }
    return DAT_145a61670;
}
}   // namespace f4m_140a39da0

// @f4 0x140a39e00
namespace f4m_140a39e00 {
extern int DAT_145a61688;
extern unsigned char DAT_145a61680[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc93c0();

void* FUN_140a39e00()
{
    if ((DAT_145a61688 & 1) == 0)
    {
        DAT_145a61688 = DAT_145a61688 | 1;
        FUN_141b42740(DAT_145a61680, "SewerMarker");
        FUN_142936bcc(FUN_142bc93c0);
    }
    return DAT_145a61680;
}
}   // namespace f4m_140a39e00

// @f4 0x140a39e60
namespace f4m_140a39e60 {
extern int DAT_145a61698;
extern unsigned char DAT_145a61690[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc94a0();

void* FUN_140a39e60()
{
    if ((DAT_145a61698 & 1) == 0)
    {
        DAT_145a61698 = DAT_145a61698 | 1;
        FUN_141b42740(DAT_145a61690, "VaultMarker");
        FUN_142936bcc(FUN_142bc94a0);
    }
    return DAT_145a61690;
}
}   // namespace f4m_140a39e60

// @f4 0x140a39ec0
namespace f4m_140a39ec0 {
extern int DAT_145a616a8;
extern unsigned char DAT_145a616a0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8e60();

void* FUN_140a39ec0()
{
    if ((DAT_145a616a8 & 1) == 0)
    {
        DAT_145a616a8 = DAT_145a616a8 | 1;
        FUN_141b42740(DAT_145a616a0, "AirfieldMarker");
        FUN_142936bcc(FUN_142bc8e60);
    }
    return DAT_145a616a0;
}
}   // namespace f4m_140a39ec0

// @f4 0x140a39f20
namespace f4m_140a39f20 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145a616b8;
extern Obj DAT_145a616b0;
extern void* DAT_142bc8eb0;
void FUN_141b42740(Obj* obj, const char* name);
void FUN_142936bcc(void* reg);
// Returns the singleton, constructing it on first use.
Obj* FUN_140a39f20()
{
    if (!(DAT_145a616b8 & 1)) {
        DAT_145a616b8 |= 1;
        FUN_141b42740(&DAT_145a616b0, "BunkerHillMarker");
        FUN_142936bcc(&DAT_142bc8eb0);
    }
    return &DAT_145a616b0;
}
}   // namespace f4m_140a39f20

// @f4 0x140a39f80
namespace f4m_140a39f80 {
extern int DAT_145a616c8;
extern unsigned char DAT_145a616c0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8ed0();

void* FUN_140a39f80()
{
    if ((DAT_145a616c8 & 1) == 0)
    {
        DAT_145a616c8 = DAT_145a616c8 | 1;
        FUN_141b42740(DAT_145a616c0, "CamperMarker");
        FUN_142936bcc(FUN_142bc8ed0);
    }
    return DAT_145a616c0;
}
}   // namespace f4m_140a39f80

// @f4 0x140a39fe0
namespace f4m_140a39fe0 {
extern int DAT_145a616d8;
extern unsigned char DAT_145a616d0[];
void FUN_141b42740(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc8ee0();

void* FUN_140a39fe0()
{
    if ((DAT_145a616d8 & 1) == 0)
    {
        DAT_145a616d8 = DAT_145a616d8 | 1;
        FUN_141b42740(DAT_145a616d0, "CarMarker");
        FUN_142936bcc(FUN_142bc8ee0);
    }
    return DAT_145a616d0;
}
}   // namespace f4m_140a39fe0
