// src/f4staging/f4blk_142a80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a82000
namespace f4m_142a82000 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82000()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a82000

// @f4 0x142a82050
namespace f4m_142a82050 {
extern unsigned char DAT_145a66b58[];
extern unsigned char DAT_145a66b68[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcb550();

void FUN_142a82050()
{
    FUN_141b10fd0(DAT_145a66b58);
    FUN_141b10d00(DAT_145a66b68);
    FUN_142936bcc(FUN_142bcb550);
}
}   // namespace f4m_142a82050

// @f4 0x142a82080
namespace f4m_142a82080 {
extern unsigned char DAT_145a66b50[];
void FUN_141b10910(void*);

void FUN_142a82080()
{
    FUN_141b10910(DAT_145a66b50);
}
}   // namespace f4m_142a82080

// @f4 0x142a822c0
namespace f4m_142a822c0 {
void FUN_142936bcc(void (*)());
void FUN_142bcb6f0();

void FUN_142a822c0()
{
    FUN_142936bcc(FUN_142bcb6f0);
}
}   // namespace f4m_142a822c0

// @f4 0x142a822d0
namespace f4m_142a822d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb710();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a822d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb710);
}
}   // namespace f4m_142a822d0

// @f4 0x142a82300
namespace f4m_142a82300 {
extern char DAT_1438cd028;
void FUN_141b10910(void *object);

void FUN_142a82300() { FUN_141b10910(&DAT_1438cd028); }
}   // namespace f4m_142a82300

// @f4 0x142a82310
namespace f4m_142a82310 {
extern int DAT_1438cce04;
extern unsigned char DAT_145a66bb0[];
extern unsigned char DAT_145a66bc8[];
extern unsigned int DAT_145a66bb8;
void FUN_1401a33e0(void*, void*, int);
void FUN_140aa08d0(void*, int);
void FUN_141b10d00(void*);
void FUN_142936bcc(void (*)());
void FUN_142bcb770();

void FUN_142a82310()
{
    {
        int tmp;
        tmp = DAT_1438cce04;
        FUN_1401a33e0(DAT_145a66bb0, &tmp, 0);
    }
    DAT_145a66bb8 = 0x80000000;
    FUN_141b10d00(DAT_145a66bc8);
    FUN_140aa08d0(DAT_145a66bb0, 0);
    FUN_142936bcc(FUN_142bcb770);
}
}   // namespace f4m_142a82310

// @f4 0x142a82400
namespace f4m_142a82400 {
extern float DAT_145a66b90;
extern float DAT_145a66b9c;

// Derives one global setting from another at startup.
void FUN_142a82400()
{
    DAT_145a66b9c = DAT_145a66b90 * 15.0f;
}
}   // namespace f4m_142a82400

// @f4 0x142a82420
namespace f4m_142a82420 {
extern float DAT_14377c790;
extern float DAT_145a66b90;

void FUN_142a82420()
{
    DAT_145a66b90 = DAT_14377c790;
}
}   // namespace f4m_142a82420

// @f4 0x142a82440
namespace f4m_142a82440 {
extern unsigned char DAT_145a66b88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a82440()
{
	FUN_1414a5bf0(DAT_145a66b88, 0);
}
}   // namespace f4m_142a82440

// @f4 0x142a82450
namespace f4m_142a82450 {
// InventoryUserUIInterface.cpp: builds the table of resistances shown in the UI,
// each entry pairing an actor value with the perk that grants immunity to it.

class ActorValueInfo;
class BGSDefaultObject;
struct Perk;

// src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
	ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
	ActorValueInfo* pRAD_HEALTH_MAX;
	ActorValueInfo* pRADS;
	ActorValueInfo* pFATIGUE_AP_MAX;
	ActorValueInfo* pFATIGUE;
	ActorValueInfo* pREFLECT_DAMAGE;
	ActorValueInfo* pRESTORE_CONDITION_RATE;
	ActorValueInfo* pRIGHT_ATTACK_CONDITION;
	ActorValueInfo* pRIGHT_ITEM_CHARGE;
	ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
	ActorValueInfo* pROTATION_SPEED_CONDITION;
	ActorValueInfo* pSHIELD_PERKS;
	ActorValueInfo* pSHOUT_RECOVERY_MULT;
	ActorValueInfo* pSNEAK;
	ActorValueInfo* pSPEECHCRAFT;
	ActorValueInfo* pSPEED_MULT;
	ActorValueInfo* pSTAMINA;
	ActorValueInfo* pSTRENGTH;
	ActorValueInfo* pSUSPICIOUS;
	ActorValueInfo* pTELEKINESIS;
	ActorValueInfo* pUNARMED_DAMAGE;
	ActorValueInfo* pVANS_PERK;
	ActorValueInfo* pWARD_POWER;
	ActorValueInfo* pWAITING_FOR_PLAYER;
	ActorValueInfo* pWATER_BREATHING;
	ActorValueInfo* pWATER_WALKING;
	ActorValueInfo* pWEAPON_SPEED_MULT;
	ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
	ActorValueInfo* pRESTORE_HEALTH_RATE;
	ActorValueInfo* pRESTORE_AP_RATE;
	ActorValueInfo* pAP_RATE_MULT;
	ActorValueInfo* pRESTORE_RADS_RATE;
	ActorValueInfo* pRADS_RATE_MULT;
	ActorValueInfo* pRESTORE_FATIGUE_RATE;
	ActorValueInfo* pFATIGUE_RATE_MULT;
	ActorValueInfo* pCONDITION_RATE_MULT;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pENERGY;
	ActorValueInfo* pENERGY_RESISTANCE;
};

ActorValue* FUN_14006b1f0();

extern BGSDefaultObject DAT_1459dd648;
extern BGSDefaultObject DAT_1459dd680;
extern BGSDefaultObject DAT_1459dd6b8;
extern BGSDefaultObject DAT_1459dd6f0;

extern ActorValueInfo* DAT_145a66bf0;
extern BGSDefaultObject* DAT_145a66bf8;
extern unsigned int DAT_145a66c00;
extern ActorValueInfo* DAT_145a66c08;
extern BGSDefaultObject* DAT_145a66c10;
extern unsigned int DAT_145a66c18;
extern ActorValueInfo* DAT_145a66c20;
extern BGSDefaultObject* DAT_145a66c28;
extern unsigned int DAT_145a66c30;
extern ActorValueInfo* DAT_145a66c38;
extern BGSDefaultObject* DAT_145a66c40;
extern unsigned int DAT_145a66c48;
extern ActorValueInfo* DAT_145a66c50;
extern BGSDefaultObject* DAT_145a66c58;
extern unsigned int DAT_145a66c60;
extern ActorValueInfo* DAT_145a66c68;
extern BGSDefaultObject* DAT_145a66c70;
extern unsigned int DAT_145a66c78;
extern ActorValueInfo* DAT_145a66c80;
extern BGSDefaultObject* DAT_145a66c88;
extern unsigned int DAT_145a66c90;
extern ActorValueInfo* DAT_145a66c98;
extern BGSDefaultObject* DAT_145a66ca0;
extern unsigned int DAT_145a66ca8;
extern ActorValueInfo* DAT_145a66cb0;
extern BGSDefaultObject* DAT_145a66cb8;
extern unsigned int DAT_145a66cc0;

// dynamic initializer for the resistance table
BGSDefaultObject* FUN_142a82450()
{
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pENERGY_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pPOISON_RESISTANCE;

	pDAMAGE_RESISTANCE = FUN_14006b1f0()->pDAMAGE_RESISTANCE;
	DAT_145a66bf8 = nullptr;
	DAT_145a66c00 = 1;
	DAT_145a66bf0 = pDAMAGE_RESISTANCE;

	pELECTRICAL_RESISTANCE = FUN_14006b1f0()->pELECTRICAL_RESISTANCE;
	DAT_145a66c10 = nullptr;
	DAT_145a66c18 = 4;
	DAT_145a66c08 = pELECTRICAL_RESISTANCE;

	pMAGIC_RESISTANCE = FUN_14006b1f0()->pMAGIC_RESISTANCE;
	DAT_145a66c28 = nullptr;
	DAT_145a66c30 = 4;
	DAT_145a66c20 = pMAGIC_RESISTANCE;

	pENERGY_RESISTANCE = FUN_14006b1f0()->pENERGY_RESISTANCE;
	DAT_145a66c40 = nullptr;
	DAT_145a66c48 = 4;
	DAT_145a66c38 = pENERGY_RESISTANCE;

	pRAD_INGESTION_RESISTANCE = FUN_14006b1f0()->pRAD_INGESTION_RESISTANCE;
	DAT_145a66c58 = nullptr;
	DAT_145a66c60 = 6;
	DAT_145a66c50 = pRAD_INGESTION_RESISTANCE;

	pRAD_EXPOSURE_RESISTANCE = FUN_14006b1f0()->pRAD_EXPOSURE_RESISTANCE;
	DAT_145a66c78 = 6;
	DAT_145a66c68 = pRAD_EXPOSURE_RESISTANCE;
	DAT_145a66c70 = &DAT_1459dd6b8;

	pFIRE_RESISTANCE = FUN_14006b1f0()->pFIRE_RESISTANCE;
	DAT_145a66c90 = 3;
	DAT_145a66c80 = pFIRE_RESISTANCE;
	DAT_145a66c88 = &DAT_1459dd648;

	pFROST_RESISTANCE = FUN_14006b1f0()->pFROST_RESISTANCE;
	DAT_145a66ca8 = 5;
	DAT_145a66c98 = pFROST_RESISTANCE;
	DAT_145a66ca0 = &DAT_1459dd680;

	pPOISON_RESISTANCE = FUN_14006b1f0()->pPOISON_RESISTANCE;
	DAT_145a66cc0 = 2;
	DAT_145a66cb0 = pPOISON_RESISTANCE;
	DAT_145a66cb8 = &DAT_1459dd6f0;

	return &DAT_1459dd6f0;
}
}   // namespace f4m_142a82450

// @f4 0x142a825c0
namespace f4m_142a825c0 {
struct GlobalObject;
extern GlobalObject DAT_14377c7c8;
void FUN_140d3e560(GlobalObject* object);
void FUN_142bcb820();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a825c0()
{
    FUN_140d3e560(&DAT_14377c7c8);
    return FUN_142936bcc(FUN_142bcb820);
}
}   // namespace f4m_142a825c0

// @f4 0x142a825e0
namespace f4m_142a825e0 {
extern float DAT_14377c7c4;
extern float DAT_145a66ba4;

// Derives one global setting from another at startup.
void FUN_142a825e0()
{
    DAT_145a66ba4 = 1.0f / DAT_14377c7c4;
}
}   // namespace f4m_142a825e0

// @f4 0x142a82600
namespace f4m_142a82600 {
extern float DAT_145a66b9c;
extern float DAT_145a66ba0;

void FUN_142a82600()
{
    DAT_145a66ba0 = DAT_145a66b9c;
}
}   // namespace f4m_142a82600

// @f4 0x142a82620
namespace f4m_142a82620 {
extern float DAT_145a66b9c;
extern float DAT_145a66ba8;

void FUN_142a82620()
{
    DAT_145a66ba8 = DAT_145a66b9c;
}
}   // namespace f4m_142a82620

// @f4 0x142a82640
namespace f4m_142a82640 {
extern float DAT_145a66b90;
extern float DAT_145a66b94;

void FUN_142a82640()
{
    DAT_145a66b94 = DAT_145a66b90;
}
}   // namespace f4m_142a82640

// @f4 0x142a82660
namespace f4m_142a82660 {
extern float DAT_145a66b90;
extern float DAT_145a66b98;

void FUN_142a82660()
{
    DAT_145a66b98 = DAT_145a66b90;
}
}   // namespace f4m_142a82660

// @f4 0x142a82680
namespace f4m_142a82680 {
extern float DAT_145a66ba4;
extern float DAT_145a66be0;
extern float DAT_145a66be4;
extern float DAT_145a66be8;

// Fills three global settings from one at startup.
void FUN_142a82680()
{
    DAT_145a66be0 = DAT_145a66ba4;
    DAT_145a66be4 = DAT_145a66ba4;
    DAT_145a66be8 = DAT_145a66ba4;
}
}   // namespace f4m_142a82680

// @f4 0x142a826b0
namespace f4m_142a826b0 {
extern float DAT_14377c7c4;
extern float DAT_145a66bd0;
extern float DAT_145a66bd4;
extern float DAT_145a66bd8;

// Fills three global settings from one at startup.
void FUN_142a826b0()
{
    DAT_145a66bd0 = DAT_14377c7c4;
    DAT_145a66bd4 = DAT_14377c7c4;
    DAT_145a66bd8 = DAT_14377c7c4;
}
}   // namespace f4m_142a826b0

// @f4 0x142a826e0
namespace f4m_142a826e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb860();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a826e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb860);
}
}   // namespace f4m_142a826e0

// @f4 0x142a82710
namespace f4m_142a82710 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a82710()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a82710

// @f4 0x142a82720
namespace f4m_142a82720 {
void FUN_142936bcc(void (*)());
void FUN_142bcb8c0();

void FUN_142a82720()
{
    FUN_142936bcc(FUN_142bcb8c0);
}
}   // namespace f4m_142a82720

// @f4 0x142a82730
namespace f4m_142a82730 {
void FUN_142936bcc(void (*)());
void FUN_142bcb8d0();

void FUN_142a82730()
{
    FUN_142936bcc(FUN_142bcb8d0);
}
}   // namespace f4m_142a82730

// @f4 0x142a82740
namespace f4m_142a82740 {
void FUN_142936bcc(void (*)());
void FUN_142bcb8e0();

void FUN_142a82740()
{
    FUN_142936bcc(FUN_142bcb8e0);
}
}   // namespace f4m_142a82740

// @f4 0x142a82750
namespace f4m_142a82750 {
void FUN_142936bcc(void (*)());
void FUN_142bcb8f0();

void FUN_142a82750()
{
    FUN_142936bcc(FUN_142bcb8f0);
}
}   // namespace f4m_142a82750

// @f4 0x142a82760
namespace f4m_142a82760 {
void FUN_142936bcc(void (*)());
void FUN_142bcb900();

void FUN_142a82760()
{
    FUN_142936bcc(FUN_142bcb900);
}
}   // namespace f4m_142a82760

// @f4 0x142a82770
namespace f4m_142a82770 {
void FUN_142936bcc(void (*)());
void FUN_142bcb910();

void FUN_142a82770()
{
    FUN_142936bcc(FUN_142bcb910);
}
}   // namespace f4m_142a82770

// @f4 0x142a82780
namespace f4m_142a82780 {
extern int DAT_1438cce04;
extern int DAT_145a66cf0;

void FUN_142a82780()
{
	DAT_145a66cf0 = DAT_1438cce04;
}
}   // namespace f4m_142a82780

// @f4 0x142a82790
namespace f4m_142a82790 {
extern float DAT_145a66cd8;
extern float DAT_145a66ce4;

// Derives one global setting from another at startup.
void FUN_142a82790()
{
    DAT_145a66ce4 = DAT_145a66cd8 * 15.0f;
}
}   // namespace f4m_142a82790

// @f4 0x142a827b0
namespace f4m_142a827b0 {
extern float DAT_14377c80c;
extern float DAT_145a66cd8;

void FUN_142a827b0()
{
    DAT_145a66cd8 = DAT_14377c80c;
}
}   // namespace f4m_142a827b0

// @f4 0x142a827d0
namespace f4m_142a827d0 {
extern unsigned char DAT_145a66cd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a827d0()
{
	FUN_1414a5bf0(DAT_145a66cd0, 0);
}
}   // namespace f4m_142a827d0

// @f4 0x142a827e0
namespace f4m_142a827e0 {
extern float DAT_14377c840;
extern float DAT_145a66cec;

// Derives one global setting from another at startup.
void FUN_142a827e0()
{
    DAT_145a66cec = 1.0f / DAT_14377c840;
}
}   // namespace f4m_142a827e0

// @f4 0x142a82800
namespace f4m_142a82800 {
extern float DAT_145a66ce4;
extern float DAT_145a66ce8;

void FUN_142a82800()
{
    DAT_145a66ce8 = DAT_145a66ce4;
}
}   // namespace f4m_142a82800

// @f4 0x142a82820
namespace f4m_142a82820 {
extern float DAT_145a66cd8;
extern float DAT_145a66cdc;

void FUN_142a82820()
{
    DAT_145a66cdc = DAT_145a66cd8;
}
}   // namespace f4m_142a82820

// @f4 0x142a82840
namespace f4m_142a82840 {
extern float DAT_145a66cd8;
extern float DAT_145a66ce0;

void FUN_142a82840()
{
    DAT_145a66ce0 = DAT_145a66cd8;
}
}   // namespace f4m_142a82840

// @f4 0x142a82860
namespace f4m_142a82860 {
extern float DAT_145a66cec;
extern float DAT_145a66d10;
extern float DAT_145a66d14;
extern float DAT_145a66d18;

// Fills three global settings from one at startup.
void FUN_142a82860()
{
    DAT_145a66d10 = DAT_145a66cec;
    DAT_145a66d14 = DAT_145a66cec;
    DAT_145a66d18 = DAT_145a66cec;
}
}   // namespace f4m_142a82860

// @f4 0x142a82890
namespace f4m_142a82890 {
extern float DAT_14377c840;
extern float DAT_145a66d00;
extern float DAT_145a66d04;
extern float DAT_145a66d08;

// Fills three global settings from one at startup.
void FUN_142a82890()
{
    DAT_145a66d00 = DAT_14377c840;
    DAT_145a66d04 = DAT_14377c840;
    DAT_145a66d08 = DAT_14377c840;
}
}   // namespace f4m_142a82890

// @f4 0x142a828c0
namespace f4m_142a828c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcb920();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a828c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcb920);
}
}   // namespace f4m_142a828c0

// @f4 0x142a828f0
namespace f4m_142a828f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a828f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a828f0

// @f4 0x142a82900
namespace f4m_142a82900 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82900()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a82900

// @f4 0x142a82950
namespace f4m_142a82950 {
void FUN_142936bcc(void (*)());
void FUN_142bcb980();

void FUN_142a82950()
{
    FUN_142936bcc(FUN_142bcb980);
}
}   // namespace f4m_142a82950

// @f4 0x142a82960
namespace f4m_142a82960 {
void FUN_142936bcc(void (*)());
void FUN_142bcb990();

void FUN_142a82960()
{
    FUN_142936bcc(FUN_142bcb990);
}
}   // namespace f4m_142a82960

// @f4 0x142a82970
namespace f4m_142a82970 {
void FUN_142936bcc(void (*)());
void FUN_142bcb9a0();

void FUN_142a82970()
{
    FUN_142936bcc(FUN_142bcb9a0);
}
}   // namespace f4m_142a82970

// @f4 0x142a82980
namespace f4m_142a82980 {
void FUN_142936bcc(void (*)());
void FUN_142bcb9b0();

void FUN_142a82980()
{
    FUN_142936bcc(FUN_142bcb9b0);
}
}   // namespace f4m_142a82980

// @f4 0x142a82990
namespace f4m_142a82990 {
void FUN_142936bcc(void (*)());
void FUN_142bcb9c0();

void FUN_142a82990()
{
    FUN_142936bcc(FUN_142bcb9c0);
}
}   // namespace f4m_142a82990

// @f4 0x142a829a0
namespace f4m_142a829a0 {
void FUN_142936bcc(void (*)());
void FUN_142bcb9d0();

void FUN_142a829a0()
{
    FUN_142936bcc(FUN_142bcb9d0);
}
}   // namespace f4m_142a829a0

// @f4 0x142a829b0
namespace f4m_142a829b0 {
extern float DAT_145a66d28;
extern float DAT_145a66d34;

// Derives one global setting from another at startup.
void FUN_142a829b0()
{
    DAT_145a66d34 = DAT_145a66d28 * 15.0f;
}
}   // namespace f4m_142a829b0

// @f4 0x142a829d0
namespace f4m_142a829d0 {
extern float DAT_14377c874;
extern float DAT_145a66d28;

void FUN_142a829d0()
{
    DAT_145a66d28 = DAT_14377c874;
}
}   // namespace f4m_142a829d0

// @f4 0x142a829f0
namespace f4m_142a829f0 {
extern unsigned char DAT_145a66d20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a829f0()
{
	FUN_1414a5bf0(DAT_145a66d20, 0);
}
}   // namespace f4m_142a829f0

// @f4 0x142a82a00
namespace f4m_142a82a00 {
extern float DAT_14377c8a8;
extern float DAT_145a66d3c;

// Derives one global setting from another at startup.
void FUN_142a82a00()
{
    DAT_145a66d3c = 1.0f / DAT_14377c8a8;
}
}   // namespace f4m_142a82a00

// @f4 0x142a82a20
namespace f4m_142a82a20 {
extern float DAT_145a66d34;
extern float DAT_145a66d38;

void FUN_142a82a20()
{
    DAT_145a66d38 = DAT_145a66d34;
}
}   // namespace f4m_142a82a20

// @f4 0x142a82a40
namespace f4m_142a82a40 {
extern float DAT_145a66d34;
extern float DAT_145a66d40;

void FUN_142a82a40()
{
    DAT_145a66d40 = DAT_145a66d34;
}
}   // namespace f4m_142a82a40

// @f4 0x142a82a60
namespace f4m_142a82a60 {
extern float DAT_145a66d28;
extern float DAT_145a66d2c;

void FUN_142a82a60()
{
    DAT_145a66d2c = DAT_145a66d28;
}
}   // namespace f4m_142a82a60

// @f4 0x142a82a80
namespace f4m_142a82a80 {
extern float DAT_145a66d28;
extern float DAT_145a66d30;

void FUN_142a82a80()
{
    DAT_145a66d30 = DAT_145a66d28;
}
}   // namespace f4m_142a82a80

// @f4 0x142a82aa0
namespace f4m_142a82aa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct MenuManager;
typedef void (*MenuCreator)();

void FUN_140b03570();
MenuManager* FUN_1420419c0(unsigned char* storage);
void FUN_142043cf0(MenuManager* manager, const char* name, MenuCreator creator, int flags);

extern MenuManager* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_142a82aa0()
{
    MenuManager* manager = DAT_1458d0898;
    if (manager == NULL)
    {
        manager = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    FUN_142043cf0(manager, "BarterMenu", FUN_140b03570, 0);
}
}   // namespace f4m_142a82aa0

// @f4 0x142a82ae0
namespace f4m_142a82ae0 {
extern float DAT_145a66d3c;
extern float DAT_145a66d60;
extern float DAT_145a66d64;
extern float DAT_145a66d68;

// Fills three global settings from one at startup.
void FUN_142a82ae0()
{
    DAT_145a66d60 = DAT_145a66d3c;
    DAT_145a66d64 = DAT_145a66d3c;
    DAT_145a66d68 = DAT_145a66d3c;
}
}   // namespace f4m_142a82ae0

// @f4 0x142a82b10
namespace f4m_142a82b10 {
extern float DAT_14377c8a8;
extern float DAT_145a66d50;
extern float DAT_145a66d54;
extern float DAT_145a66d58;

// Fills three global settings from one at startup.
void FUN_142a82b10()
{
    DAT_145a66d50 = DAT_14377c8a8;
    DAT_145a66d54 = DAT_14377c8a8;
    DAT_145a66d58 = DAT_14377c8a8;
}
}   // namespace f4m_142a82b10

// @f4 0x142a82b40
namespace f4m_142a82b40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcba40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a82b40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcba40);
}
}   // namespace f4m_142a82b40

// @f4 0x142a82b70
namespace f4m_142a82b70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a82b70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a82b70

// @f4 0x142a82b80
namespace f4m_142a82b80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82b80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a82b80

// @f4 0x142a82bd0
namespace f4m_142a82bd0 {
void FUN_142936bcc(void (*)());
void FUN_142bcbaa0();

void FUN_142a82bd0()
{
    FUN_142936bcc(FUN_142bcbaa0);
}
}   // namespace f4m_142a82bd0

// @f4 0x142a82be0
namespace f4m_142a82be0 {
void FUN_142936bcc(void (*)());
void FUN_142bcbab0();

void FUN_142a82be0()
{
    FUN_142936bcc(FUN_142bcbab0);
}
}   // namespace f4m_142a82be0

// @f4 0x142a82bf0
namespace f4m_142a82bf0 {
extern unsigned char DAT_145a67020[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a82bf0()
{
	FUN_1414a5bf0(DAT_145a67020, 0);
}
}   // namespace f4m_142a82bf0

// @f4 0x142a82c00
namespace f4m_142a82c00 {
// src: reasoned
extern void* DAT_1458d0898;
// src: reasoned
extern uint8_t DAT_145a66dd0[];

// src: reasoned
extern void* FUN_1420419c0(void* storage);
// src: reasoned
extern void* FUN_140b08260();
// src: reasoned
extern void FUN_142043cf0(void* uiManager, const char* menuName, void* (*creator)(), void* arg);

// src: string in executable
void RegisterButtonBarMenu() {
    void* uiManager = DAT_1458d0898;
    if (!uiManager) {
        uiManager = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = uiManager;
    }
    FUN_142043cf0(uiManager, "ButtonBarMenu", FUN_140b08260, 0);
}
}   // namespace f4m_142a82c00

// @f4 0x142a82d30
namespace f4m_142a82d30 {
extern float DAT_145a670c0;
extern float DAT_145a670cc;

// Derives one global setting from another at startup.
void FUN_142a82d30()
{
    DAT_145a670cc = DAT_145a670c0 * 15.0f;
}
}   // namespace f4m_142a82d30

// @f4 0x142a82d50
namespace f4m_142a82d50 {
extern float DAT_14377d280;
extern float DAT_145a670c0;

void FUN_142a82d50()
{
    DAT_145a670c0 = DAT_14377d280;
}
}   // namespace f4m_142a82d50

// @f4 0x142a82d70
namespace f4m_142a82d70 {
extern unsigned char DAT_145a670b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a82d70()
{
	FUN_1414a5bf0(DAT_145a670b8, 0);
}
}   // namespace f4m_142a82d70

// @f4 0x142a82d80
namespace f4m_142a82d80 {
extern float DAT_14377d2b4;
extern float DAT_145a670d4;

// Derives one global setting from another at startup.
void FUN_142a82d80()
{
    DAT_145a670d4 = 1.0f / DAT_14377d2b4;
}
}   // namespace f4m_142a82d80
