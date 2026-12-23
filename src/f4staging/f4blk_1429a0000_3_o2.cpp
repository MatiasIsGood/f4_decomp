// src/f4staging/f4blk_1429a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a3010
namespace f4m_1429a3010 {
extern void* DAT_1436cef00;
extern void* DAT_142c4dc38[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b52ae0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a3010()
{
	FUN_140151bd0(0x85, &DAT_1436cef00);
	DAT_1436cef00 = DAT_142c4dc38;
	FUN_142936bcc(FUN_142b52ae0);
}
}   // namespace f4m_1429a3010

// @f4 0x1429a3060
namespace f4m_1429a3060 {
struct ActorValueInfo;
extern ActorValueInfo** FUN_14006b1f0();

struct EffectArchetype {
    const char* name;
    unsigned flags;
    unsigned castingType;
    unsigned delivery;
    ActorValueInfo* actorValue;
    unsigned valueMode;


};

extern EffectArchetype DAT_1436cf1a0[];

void FUN_1429a3060() {
    DAT_1436cf1a0[0].actorValue = FUN_14006b1f0()[2];
    DAT_1436cf1a0[0].valueMode = 0;
    DAT_1436cf1a0[1].name = "Demoralize";
    DAT_1436cf1a0[1].flags = 2;
    DAT_1436cf1a0[1].castingType = 0;
    DAT_1436cf1a0[1].delivery = 0;
    DAT_1436cf1a0[1].actorValue = FUN_14006b1f0()[19];
    DAT_1436cf1a0[1].valueMode = 0;
    DAT_1436cf1a0[2].name = "Frenzy";
    DAT_1436cf1a0[2].flags = 2;
    DAT_1436cf1a0[2].castingType = 0;
    DAT_1436cf1a0[2].delivery = 0;
    DAT_1436cf1a0[2].actorValue = FUN_14006b1f0()[2];
    DAT_1436cf1a0[2].valueMode = 0;
    DAT_1436cf1a0[3].name = "Disarm";
    DAT_1436cf1a0[3].flags = 0;
    DAT_1436cf1a0[3].castingType = 0;
    DAT_1436cf1a0[3].delivery = 0;
    DAT_1436cf1a0[3].actorValue = 0;
    DAT_1436cf1a0[3].valueMode = 0;
    DAT_1436cf1a0[4].name = "Command Summoned";
    DAT_1436cf1a0[4].flags = 0;
    DAT_1436cf1a0[4].castingType = 0;
    DAT_1436cf1a0[4].delivery = 0;
    DAT_1436cf1a0[4].actorValue = 0;
    DAT_1436cf1a0[4].valueMode = 0;
    DAT_1436cf1a0[5].name = "Invisibility";
    DAT_1436cf1a0[5].flags = 0x22;
    DAT_1436cf1a0[5].castingType = 0;
    DAT_1436cf1a0[5].delivery = 0;
    DAT_1436cf1a0[5].actorValue = FUN_14006b1f0()[33];
    DAT_1436cf1a0[5].valueMode = 0;
    DAT_1436cf1a0[6].name = "Light";
    DAT_1436cf1a0[6].flags = 0x104;
    DAT_1436cf1a0[6].castingType = 0;
    DAT_1436cf1a0[6].delivery = 0;
    DAT_1436cf1a0[6].actorValue = 0;
    DAT_1436cf1a0[6].valueMode = 0x22;
    DAT_1436cf1a0[7].name = "Darkness";
    DAT_1436cf1a0[7].flags = 1;
    DAT_1436cf1a0[7].castingType = 0;
    DAT_1436cf1a0[7].delivery = 0;
    DAT_1436cf1a0[7].actorValue = 0;
    DAT_1436cf1a0[7].valueMode = 0;
    DAT_1436cf1a0[8].name = "Night Eye";
    DAT_1436cf1a0[8].flags = 3;
    DAT_1436cf1a0[8].castingType = 0;
    DAT_1436cf1a0[8].delivery = 0;
    DAT_1436cf1a0[8].actorValue = FUN_14006b1f0()[45];
    DAT_1436cf1a0[8].valueMode = 0;
    DAT_1436cf1a0[9].name = "Lock";
    DAT_1436cf1a0[9].flags = 0;
    DAT_1436cf1a0[9].castingType = 0;
    DAT_1436cf1a0[9].delivery = 0;
    DAT_1436cf1a0[9].actorValue = 0;
    DAT_1436cf1a0[9].valueMode = 0;
    DAT_1436cf1a0[10].name = "Open";
    DAT_1436cf1a0[10].flags = 0;
    DAT_1436cf1a0[10].castingType = 0;
    DAT_1436cf1a0[10].delivery = 0;
    DAT_1436cf1a0[10].actorValue = 0;
    DAT_1436cf1a0[10].valueMode = 0;
    DAT_1436cf1a0[11].name = "Bound Weapon";
    DAT_1436cf1a0[11].flags = 0x94;
    DAT_1436cf1a0[11].castingType = 0;
    DAT_1436cf1a0[11].delivery = 0;
    DAT_1436cf1a0[11].actorValue = 0;
    DAT_1436cf1a0[11].valueMode = 0x2b;
    DAT_1436cf1a0[12].name = "Summon Creature";
    DAT_1436cf1a0[12].flags = 0x94;
    DAT_1436cf1a0[12].castingType = 0;
    DAT_1436cf1a0[12].delivery = 0;
    DAT_1436cf1a0[12].actorValue = 0;
    DAT_1436cf1a0[12].valueMode = 0x2d;
    DAT_1436cf1a0[13].name = "Detect Life";
    DAT_1436cf1a0[13].flags = 0x80;
    DAT_1436cf1a0[13].castingType = 0;
    DAT_1436cf1a0[13].delivery = 0;
    DAT_1436cf1a0[13].actorValue = 0;
    DAT_1436cf1a0[13].valueMode = 0;
    DAT_1436cf1a0[14].name = "Telekinesis";
    DAT_1436cf1a0[14].flags = 0x80;
    DAT_1436cf1a0[14].castingType = 0;
    DAT_1436cf1a0[14].delivery = 0;
    DAT_1436cf1a0[14].actorValue = 0;
    DAT_1436cf1a0[14].valueMode = 0;
    DAT_1436cf1a0[15].name = "Paralysis";
    DAT_1436cf1a0[15].flags = 0x12;
    DAT_1436cf1a0[15].castingType = 0;
    DAT_1436cf1a0[15].delivery = 0;
    DAT_1436cf1a0[15].actorValue = FUN_14006b1f0()[100];
    DAT_1436cf1a0[15].valueMode = 0;
    DAT_1436cf1a0[16].name = "Reanimate";
    DAT_1436cf1a0[16].flags = 0x280;
    DAT_1436cf1a0[16].castingType = 0;
    DAT_1436cf1a0[16].delivery = 0;
    DAT_1436cf1a0[16].actorValue = 0;
    DAT_1436cf1a0[16].valueMode = 0;
    DAT_1436cf1a0[17].name = "Soul Trap";
    DAT_1436cf1a0[17].flags = 0;
    DAT_1436cf1a0[17].castingType = 0;
    DAT_1436cf1a0[17].delivery = 0;
    DAT_1436cf1a0[17].actorValue = 0;
    DAT_1436cf1a0[17].valueMode = 0;
    DAT_1436cf1a0[18].name = "Turn Undead";
    DAT_1436cf1a0[18].flags = 2;
    DAT_1436cf1a0[18].castingType = 0;
    DAT_1436cf1a0[18].delivery = 0;
    DAT_1436cf1a0[18].actorValue = FUN_14006b1f0()[19];
    DAT_1436cf1a0[18].valueMode = 0;
    DAT_1436cf1a0[19].name = "Guide";
    DAT_1436cf1a0[19].flags = 4;
    DAT_1436cf1a0[19].castingType = 0;
    DAT_1436cf1a0[19].delivery = 0;
    DAT_1436cf1a0[19].actorValue = 0;
    DAT_1436cf1a0[19].valueMode = 0x34;
    DAT_1436cf1a0[20].name = "";
    DAT_1436cf1a0[20].flags = 0;
    DAT_1436cf1a0[20].castingType = 0;
    DAT_1436cf1a0[20].delivery = 0;
    DAT_1436cf1a0[20].actorValue = 0;
    DAT_1436cf1a0[20].valueMode = 0;
    DAT_1436cf1a0[21].name = "Cure Paralysis";
    DAT_1436cf1a0[21].flags = 0;
    DAT_1436cf1a0[21].castingType = 0;
    DAT_1436cf1a0[21].delivery = 0;
    DAT_1436cf1a0[21].actorValue = 0;
    DAT_1436cf1a0[21].valueMode = 0;
    DAT_1436cf1a0[22].name = "Cure Addiction";
    DAT_1436cf1a0[22].flags = 0;
    DAT_1436cf1a0[22].castingType = 0;
    DAT_1436cf1a0[22].delivery = 0;
    DAT_1436cf1a0[22].actorValue = 0;
    DAT_1436cf1a0[22].valueMode = 0;
    DAT_1436cf1a0[23].name = "Cure Poison";
    DAT_1436cf1a0[23].flags = 0;
    DAT_1436cf1a0[23].castingType = 0;
    DAT_1436cf1a0[23].delivery = 0;
    DAT_1436cf1a0[23].actorValue = 0;
    DAT_1436cf1a0[23].valueMode = 0;
    DAT_1436cf1a0[24].name = "Concussion";
    DAT_1436cf1a0[24].flags = 0;
    DAT_1436cf1a0[24].castingType = 0;
    DAT_1436cf1a0[24].delivery = 0;
    DAT_1436cf1a0[24].actorValue = 0;
    DAT_1436cf1a0[24].valueMode = 0;
    DAT_1436cf1a0[25].name = "Stimpak";
    DAT_1436cf1a0[25].flags = 0x9a;
    DAT_1436cf1a0[25].castingType = 0;
    DAT_1436cf1a0[25].delivery = 0;
    DAT_1436cf1a0[25].actorValue = FUN_14006b1f0()[27];
    DAT_1436cf1a0[25].valueMode = 0;
    DAT_1436cf1a0[26].name = "Accum. Magnitude";
    DAT_1436cf1a0[26].flags = 0x9a;
    DAT_1436cf1a0[26].castingType = 0;
    DAT_1436cf1a0[26].delivery = 0;
    DAT_1436cf1a0[26].actorValue = 0;
    DAT_1436cf1a0[26].valueMode = 0;
    DAT_1436cf1a0[27].name = "Stagger";
    DAT_1436cf1a0[27].flags = 0;
    DAT_1436cf1a0[27].castingType = 0;
    DAT_1436cf1a0[27].delivery = 0;
    DAT_1436cf1a0[27].actorValue = 0;
    DAT_1436cf1a0[27].valueMode = 0;
    DAT_1436cf1a0[28].name = "Peak Value Modifier";
    DAT_1436cf1a0[28].flags = 0x8e;
    DAT_1436cf1a0[28].castingType = 0;
    DAT_1436cf1a0[28].delivery = 0;
    DAT_1436cf1a0[28].actorValue = 0;
    DAT_1436cf1a0[28].valueMode = 4;
    DAT_1436cf1a0[29].name = "Cloak";
    DAT_1436cf1a0[29].flags = 4;
    DAT_1436cf1a0[29].castingType = 0;
    DAT_1436cf1a0[29].delivery = 0;
    DAT_1436cf1a0[29].actorValue = 0;
    DAT_1436cf1a0[29].valueMode = 0x19;
    DAT_1436cf1a0[30].name = "";
    DAT_1436cf1a0[30].flags = 0;
    DAT_1436cf1a0[30].castingType = 0;
    DAT_1436cf1a0[30].delivery = 0;
    DAT_1436cf1a0[30].actorValue = 0;
    DAT_1436cf1a0[30].valueMode = 0;
    DAT_1436cf1a0[31].name = "Slow Time";
    DAT_1436cf1a0[31].flags = 4;
    DAT_1436cf1a0[31].castingType = 0;
    DAT_1436cf1a0[31].delivery = 0;
    DAT_1436cf1a0[31].actorValue = 0;
    DAT_1436cf1a0[31].valueMode = 0x16;
    DAT_1436cf1a0[32].name = "Rally";
    DAT_1436cf1a0[32].flags = 2;
    DAT_1436cf1a0[32].castingType = 0;
    DAT_1436cf1a0[32].delivery = 0;
    DAT_1436cf1a0[32].actorValue = FUN_14006b1f0()[19];
    DAT_1436cf1a0[32].valueMode = 0;
    DAT_1436cf1a0[33].name = "Enhance Weapon";
    DAT_1436cf1a0[33].flags = 6;
    DAT_1436cf1a0[33].castingType = 0;
    DAT_1436cf1a0[33].delivery = 0;
    DAT_1436cf1a0[33].actorValue = FUN_14006b1f0()[82];
    DAT_1436cf1a0[33].valueMode = 0x18;
    DAT_1436cf1a0[34].name = "Spawn Hazard";
    DAT_1436cf1a0[34].flags = 4;
    DAT_1436cf1a0[34].castingType = 0;
    DAT_1436cf1a0[34].delivery = 0;
    DAT_1436cf1a0[34].actorValue = 0;
    DAT_1436cf1a0[34].valueMode = 0x34;
    DAT_1436cf1a0[35].name = "Etherealize";
    DAT_1436cf1a0[35].flags = 0;
    DAT_1436cf1a0[35].castingType = 0;
    DAT_1436cf1a0[35].delivery = 0;
    DAT_1436cf1a0[35].actorValue = 0;
    DAT_1436cf1a0[35].valueMode = 0;
    DAT_1436cf1a0[36].name = "Banish";
    DAT_1436cf1a0[36].flags = 2;
    DAT_1436cf1a0[36].castingType = 0;
    DAT_1436cf1a0[36].delivery = 0;
    DAT_1436cf1a0[36].actorValue = FUN_14006b1f0()[19];
    DAT_1436cf1a0[36].valueMode = 0;
    DAT_1436cf1a0[37].name = "Spawn Scripted Ref";
    DAT_1436cf1a0[37].flags = 0x44;
    DAT_1436cf1a0[37].castingType = 0;
    DAT_1436cf1a0[37].delivery = 0;
    DAT_1436cf1a0[37].actorValue = 0;
    DAT_1436cf1a0[37].valueMode = 0x16;
    DAT_1436cf1a0[38].name = "Disguise";
    DAT_1436cf1a0[38].flags = 0;
    DAT_1436cf1a0[38].castingType = 0;
    DAT_1436cf1a0[38].delivery = 0;
    DAT_1436cf1a0[38].actorValue = 0;
    DAT_1436cf1a0[38].valueMode = 0;
    DAT_1436cf1a0[39].name = "Damage";
    DAT_1436cf1a0[39].flags = 4;
    DAT_1436cf1a0[39].castingType = 5;
    DAT_1436cf1a0[39].delivery = 0;
    DAT_1436cf1a0[39].actorValue = 0;
    DAT_1436cf1a0[39].valueMode = 0xc;
    DAT_1436cf1a0[40].name = "Immunity";
    DAT_1436cf1a0[40].flags = 4;
    DAT_1436cf1a0[40].castingType = 2;
    DAT_1436cf1a0[40].delivery = 5;
    DAT_1436cf1a0[40].actorValue = 0;
    DAT_1436cf1a0[40].valueMode = 0xc;
    DAT_1436cf1a0[41].name = "Permanent Reanimate";
    DAT_1436cf1a0[41].flags = 0x80;
    DAT_1436cf1a0[41].castingType = 0;
    DAT_1436cf1a0[41].delivery = 0;
    DAT_1436cf1a0[41].actorValue = 0;
    DAT_1436cf1a0[41].valueMode = 0;
    DAT_1436cf1a0[42].name = "Jetpack";
    DAT_1436cf1a0[42].flags = 2;
    DAT_1436cf1a0[42].castingType = 0x204;
    DAT_1436cf1a0[42].delivery = 0;
    DAT_1436cf1a0[42].actorValue = 0;
    DAT_1436cf1a0[42].valueMode = 0;
    DAT_1436cf1a0[43].name = "Chameleon";
    DAT_1436cf1a0[43].flags = 0x22;
    DAT_1436cf1a0[43].castingType = 0;
    DAT_1436cf1a0[43].delivery = 0;
    DAT_1436cf1a0[43].actorValue = FUN_14006b1f0()[33];
    DAT_1436cf1a0[43].valueMode = 0;
}
}   // namespace f4m_1429a3060

// @f4 0x1429a3880
namespace f4m_1429a3880 {
void FUN_140d3e560(void* object);
void FUN_142936bcc(void (*callback)());
void FUN_142b52b30();
extern uint64_t DAT_1436cf880;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a3880() {
    FUN_140d3e560(&DAT_1436cf880);
    FUN_142936bcc(FUN_142b52b30);
}
}   // namespace f4m_1429a3880

// @f4 0x1429a3910
namespace f4m_1429a3910 {
extern float DAT_1458d0478;
extern float DAT_1458d0484;

// Derives one global setting from another at startup.
void FUN_1429a3910()
{
    DAT_1458d0484 = DAT_1458d0478 * 15.0f;
}
}   // namespace f4m_1429a3910

// @f4 0x1429a3930
namespace f4m_1429a3930 {
extern float DAT_1436cf908;
extern float DAT_1458d0478;

void FUN_1429a3930()
{
    DAT_1458d0478 = DAT_1436cf908;
}
}   // namespace f4m_1429a3930

// @f4 0x1429a3950
namespace f4m_1429a3950 {
extern unsigned char DAT_1458d0470[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a3950()
{
	FUN_1414a5bf0(DAT_1458d0470, 0);
}
}   // namespace f4m_1429a3950

// @f4 0x1429a3960
namespace f4m_1429a3960 {
extern float DAT_1436cf93c;
extern float DAT_1458d048c;

// Derives one global setting from another at startup.
void FUN_1429a3960()
{
    DAT_1458d048c = 1.0f / DAT_1436cf93c;
}
}   // namespace f4m_1429a3960

// @f4 0x1429a3980
namespace f4m_1429a3980 {
extern float DAT_1458d0484;
extern float DAT_1458d0488;

void FUN_1429a3980()
{
    DAT_1458d0488 = DAT_1458d0484;
}
}   // namespace f4m_1429a3980

// @f4 0x1429a39a0
namespace f4m_1429a39a0 {
extern float DAT_1458d0478;
extern float DAT_1458d047c;

void FUN_1429a39a0()
{
    DAT_1458d047c = DAT_1458d0478;
}
}   // namespace f4m_1429a39a0

// @f4 0x1429a39c0
namespace f4m_1429a39c0 {
extern float DAT_1458d0478;
extern float DAT_1458d0480;

void FUN_1429a39c0()
{
    DAT_1458d0480 = DAT_1458d0478;
}
}   // namespace f4m_1429a39c0
