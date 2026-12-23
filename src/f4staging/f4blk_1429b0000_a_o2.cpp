// src/f4staging/f4blk_1429b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429ba010
namespace f4m_1429ba010 {
extern unsigned char DAT_1458e03f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f070();

void FUN_1429ba010()
{
    FUN_1402d1b70(DAT_1458e03f0, "WorkshopItemPlaceFailSound", 0x84, "Default sound played when an item can not be placed.");
    FUN_142936bcc(FUN_142b5f070);
}
}   // namespace f4m_1429ba010

// @f4 0x1429ba050
namespace f4m_1429ba050 {
extern unsigned char DAT_1458dfdc8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f080();

void FUN_1429ba050()
{
    FUN_1402d1b70(DAT_1458dfdc8, "Workshop", 4, "Keyword to signify workshop activator.");
    FUN_142936bcc(FUN_142b5f080);
}
}   // namespace f4m_1429ba050

// @f4 0x1429ba090
namespace f4m_1429ba090 {
extern unsigned char DAT_1458e0950[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f090();

void FUN_1429ba090()
{
    FUN_1402d1b70(DAT_1458e0950, "WorkshopLinkedBuildAreaEdgeKeyword", 4, "Buildable area edge references are linked to a workshop using this keyword.");
    FUN_142936bcc(FUN_142b5f090);
}
}   // namespace f4m_1429ba090

// @f4 0x1429ba0d0
namespace f4m_1429ba0d0 {
extern unsigned char DAT_1458e01f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0a0();

void FUN_1429ba0d0()
{
    FUN_1402d1b70(DAT_1458e01f8, "WorkshopLinkedPrimitiveKeyword", 4, "Link one or more Primitive references to a workshop reference using this keyword to define the extents of the workshop.");
    FUN_142936bcc(FUN_142b5f0a0);
}
}   // namespace f4m_1429ba0d0

// @f4 0x1429ba110
namespace f4m_1429ba110 {
extern unsigned char DAT_1458dff90[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0b0();

void FUN_1429ba110()
{
    FUN_1402d1b70(DAT_1458dff90, "WorkshopLocationLink", 4, "Keyword to link a location with a workshop.");
    FUN_142936bcc(FUN_142b5f0b0);
}
}   // namespace f4m_1429ba110

// @f4 0x1429ba150
namespace f4m_1429ba150 {
extern unsigned char DAT_1458e01c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0c0();

void FUN_1429ba150()
{
    FUN_1402d1b70(DAT_1458e01c0, "WorkshopLocationShareResourcesKeyword", 4, "Keyword to link a location to another one so that their workshop containers share resources.");
    FUN_142936bcc(FUN_142b5f0c0);
}
}   // namespace f4m_1429ba150

// @f4 0x1429ba190
namespace f4m_1429ba190 {
extern unsigned char DAT_1458e0818[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0d0();

void FUN_1429ba190()
{
    FUN_1402d1b70(DAT_1458e0818, "WorkshopMenuRootFormList_DO", 0x5e, "Formatted form list of keywords and other lists used to build the workshop menu keyword hierarchy.");
    FUN_142936bcc(FUN_142b5f0d0);
}
}   // namespace f4m_1429ba190

// @f4 0x1429ba1d0
namespace f4m_1429ba1d0 {
extern unsigned char DAT_1458e0498[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0e0();

void FUN_1429ba1d0()
{
    FUN_1402d1b70(DAT_1458e0498, "WorkshopMissingFoodAVObject", 0x62, "Actor Value used to indicate a Workshop has missing food resources.");
    FUN_142936bcc(FUN_142b5f0e0);
}
}   // namespace f4m_1429ba1d0

// @f4 0x1429ba210
namespace f4m_1429ba210 {
extern unsigned char DAT_1458e0508[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f0f0();

void FUN_1429ba210()
{
    FUN_1402d1b70(DAT_1458e0508, "WorkshopMissingSafetyAVObject", 0x62, "Actor Value used to indicate a Workshop has missing safety resources.");
    FUN_142936bcc(FUN_142b5f0f0);
}
}   // namespace f4m_1429ba210

// @f4 0x1429ba250
namespace f4m_1429ba250 {
extern unsigned char DAT_1458e04d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f100();

void FUN_1429ba250()
{
    FUN_1402d1b70(DAT_1458e04d0, "WorkshopMissingWaterAVObject", 0x62, "Actor Value used to indicate a Workshop has missing water resources.");
    FUN_142936bcc(FUN_142b5f100);
}
}   // namespace f4m_1429ba250

// @f4 0x1429ba290
namespace f4m_1429ba290 {
extern unsigned char DAT_1458df888[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f110();

void FUN_1429ba290()
{
    FUN_1402d1b70(DAT_1458df888, "WorkshopNewDLC05_DO", 0x5e, "Workshop category keywords that we want to indicate are new in DLC05, even if they originate in Fallout4.esm");
    FUN_142936bcc(FUN_142b5f110);
}
}   // namespace f4m_1429ba290

// @f4 0x1429ba2d0
namespace f4m_1429ba2d0 {
extern unsigned char DAT_1458dfad0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f120();

void FUN_1429ba2d0()
{
    FUN_1402d1b70(DAT_1458dfad0, "WorkshopNoRepairKeyword_DO", 4, "Keyword indicating that this reference cannot be repaired.");
    FUN_142936bcc(FUN_142b5f120);
}
}   // namespace f4m_1429ba2d0

// @f4 0x1429ba310
namespace f4m_1429ba310 {
extern unsigned char DAT_1458dfb08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f130();

void FUN_1429ba310()
{
    FUN_1402d1b70(DAT_1458dfb08, "WorkshopNoScrapKeyword_DO", 4, "Keyword indicating that this reference cannot be scrapped.");
    FUN_142936bcc(FUN_142b5f130);
}
}   // namespace f4m_1429ba310

// @f4 0x1429ba350
namespace f4m_1429ba350 {
extern unsigned char DAT_1458dfbb0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f140();

void FUN_1429ba350()
{
    FUN_1402d1b70(DAT_1458dfbb0, "WorkshopOverrideXBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum X bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f140);
}
}   // namespace f4m_1429ba350

// @f4 0x1429ba390
namespace f4m_1429ba390 {
extern unsigned char DAT_1458dfb78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f150();

void FUN_1429ba390()
{
    FUN_1402d1b70(DAT_1458dfb78, "WorkshopOverrideXBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum X bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f150);
}
}   // namespace f4m_1429ba390

// @f4 0x1429ba3d0
namespace f4m_1429ba3d0 {
extern unsigned char DAT_1458dfb40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f160();

void FUN_1429ba3d0()
{
    FUN_1402d1b70(DAT_1458dfb40, "WorkshopOverrideXYBoundAV", 0x62, "Actor Value used to override BOTH the XY bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f160);
}
}   // namespace f4m_1429ba3d0

// @f4 0x1429ba410
namespace f4m_1429ba410 {
extern unsigned char DAT_1458dfc20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f170();

void FUN_1429ba410()
{
    FUN_1402d1b70(DAT_1458dfc20, "WorkshopOverrideYBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Y bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f170);
}
}   // namespace f4m_1429ba410

// @f4 0x1429ba450
namespace f4m_1429ba450 {
extern unsigned char DAT_1458dfbe8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f180();

void FUN_1429ba450()
{
    FUN_1402d1b70(DAT_1458dfbe8, "WorkshopOverrideYBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Y bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f180);
}
}   // namespace f4m_1429ba450

// @f4 0x1429ba490
namespace f4m_1429ba490 {
extern unsigned char DAT_1458dfc90[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f190();

void FUN_1429ba490()
{
    FUN_1402d1b70(DAT_1458dfc90, "WorkshopOverrideZBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Z bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f190);
}
}   // namespace f4m_1429ba490

// @f4 0x1429ba4d0
namespace f4m_1429ba4d0 {
extern unsigned char DAT_1458dfc58[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f1a0();

void FUN_1429ba4d0()
{
    FUN_1402d1b70(DAT_1458dfc58, "WorkshopOverrideZBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Z bound of an item being snapped, for use in the intersection test.");
    FUN_142936bcc(FUN_142b5f1a0);
}
}   // namespace f4m_1429ba4d0

// @f4 0x1429ba510
namespace f4m_1429ba510 {
extern unsigned char DAT_1458e0150[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f1b0();

void FUN_1429ba510()
{
    FUN_1402d1b70(DAT_1458e0150, "WorkshopPenetrationMaterialTypes", 0x5e, "List of material types that workshop items with a Sink Depth can sink into.");
    FUN_142936bcc(FUN_142b5f1b0);
}
}   // namespace f4m_1429ba510

// @f4 0x1429ba550
namespace f4m_1429ba550 {
extern unsigned char DAT_1458e00a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f1c0();

void FUN_1429ba550()
{
    FUN_1402d1b70(DAT_1458e00a8, "WorkshopPlacementWaterAllowedAV", 0x62, "Actor Value to indicate a workshop item may be placed in water. Absence of this or WorkshopPlacementWaterOnly means it may not be placed in water.");
    FUN_142936bcc(FUN_142b5f1c0);
}
}   // namespace f4m_1429ba550

// @f4 0x1429ba590
namespace f4m_1429ba590 {
extern unsigned char DAT_1458e0070[]; // src: PDB 1.10.155 (WorkshopPlacementWaterOnlyAV)
extern const char DAT_142c64cb8[];    // "WorkshopPlacementWaterOnlyAV"
extern const char DAT_142c64c70[];    // "Actor Value to indicate a workshop item can only be placed in water."

void FUN_1402d1b70(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 FUN_142936bcc(__int64 func); // src: PDB 1.10.155 (atexit)
void FUN_142b5f1d0(void); // src: PDB 1.10.155 (dynamic atexit destructor for 'WorkshopPlacementWaterOnlyAV')

// dynamic initializer for 'WorkshopPlacementWaterOnlyAV'  // src: PDB 1.10.155
__int64 FUN_1429ba590()
{
    FUN_1402d1b70(&DAT_1458e0070, DAT_142c64cb8, 0x62, DAT_142c64c70);
    return FUN_142936bcc((__int64)FUN_142b5f1d0);
}
}   // namespace f4m_1429ba590

// @f4 0x1429ba5d0
namespace f4m_1429ba5d0 {
extern unsigned char DAT_1458e00e0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f1e0();

void FUN_1429ba5d0()
{
    FUN_1402d1b70(DAT_1458e00e0, "WorkshopPlacementTerrainOnlyAV", 0x62, "Actor Value to indicate a workshop item can only be placed on terrain.");
    FUN_142936bcc(FUN_142b5f1e0);
}
}   // namespace f4m_1429ba5d0

// @f4 0x1429ba610
namespace f4m_1429ba610 {
extern unsigned char DAT_1458e0380[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f1f0();

void FUN_1429ba610()
{
    FUN_1402d1b70(DAT_1458e0380, "WorkshopRatingBedsKey", 4, "Keyword to link workshop beds rating with a location.");
    FUN_142936bcc(FUN_142b5f1f0);
}
}   // namespace f4m_1429ba610

// @f4 0x1429ba650
namespace f4m_1429ba650 {
extern unsigned char DAT_1458e0230[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f200();

void FUN_1429ba650()
{
    FUN_1402d1b70(DAT_1458e0230, "WorkshopRatingFoodKey", 4, "Keyword to link workshop food rating with a location.");
    FUN_142936bcc(FUN_142b5f200);
}
}   // namespace f4m_1429ba650

// @f4 0x1429ba690
namespace f4m_1429ba690 {
struct WorkshopRatingKey;
struct WorkshopRatingDefault;

extern WorkshopRatingKey DAT_1458e0268;
extern const WorkshopRatingDefault DAT_142c650e0;

typedef void (*CleanupCallback)();
void DAT_142b5f210();
void FUN_1402d1b70(WorkshopRatingKey* setting, const char* name, uint8_t type,
                  const WorkshopRatingDefault* initialValue);
int FUN_142936bcc(CleanupCallback callback);

int FUN_1429ba690()
{
    FUN_1402d1b70(&DAT_1458e0268, "WorkshopRatingHappinessKey", 4, &DAT_142c650e0);
    return FUN_142936bcc(DAT_142b5f210);
}
}   // namespace f4m_1429ba690

// @f4 0x1429ba6d0
namespace f4m_1429ba6d0 {
extern unsigned char DAT_1458e02a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f220();

void FUN_1429ba6d0()
{
    FUN_1402d1b70(DAT_1458e02a0, "WorkshopRatingPopulationKey", 4, "Keyword to link workshop population rating with a location.");
    FUN_142936bcc(FUN_142b5f220);
}
}   // namespace f4m_1429ba6d0

// @f4 0x1429ba710
namespace f4m_1429ba710 {
extern unsigned char DAT_1458e0348[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f230();

void FUN_1429ba710()
{
    FUN_1402d1b70(DAT_1458e0348, "WorkshopRatingPowerKey", 4, "Keyword to link workshop power rating with a location.");
    FUN_142936bcc(FUN_142b5f230);
}
}   // namespace f4m_1429ba710

// @f4 0x1429ba750
namespace f4m_1429ba750 {
extern unsigned char DAT_1458e02d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f240();

void FUN_1429ba750()
{
    FUN_1402d1b70(DAT_1458e02d8, "WorkshopRatingSafetyKey", 4, "Keyword to link workshop safety rating with a location.");
    FUN_142936bcc(FUN_142b5f240);
}
}   // namespace f4m_1429ba750

// @f4 0x1429ba790
namespace f4m_1429ba790 {
extern unsigned char DAT_1458e0310[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f250();

void FUN_1429ba790()
{
    FUN_1402d1b70(DAT_1458e0310, "WorkshopRatingWaterKey", 4, "Keyword to link workshop water rating with a location.");
    FUN_142936bcc(FUN_142b5f250);
}
}   // namespace f4m_1429ba790

// @f4 0x1429ba7d0
namespace f4m_1429ba7d0 {
extern unsigned char DAT_1458e0038[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f260();

void FUN_1429ba7d0()
{
    FUN_1402d1b70(DAT_1458e0038, "WorkshopResourceObjectAV", 0x62, "Actor Value used to indicate an item is a Workshop Resource Object.");
    FUN_142936bcc(FUN_142b5f260);
}
}   // namespace f4m_1429ba7d0

// @f4 0x1429ba810
namespace f4m_1429ba810 {
extern unsigned char DAT_1458e0578[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f270();

void FUN_1429ba810()
{
    FUN_1402d1b70(DAT_1458e0578, "WorkshopResourceProvisionerAVObject", 0x62, "Actor Value used for a provisioner in Workshop.");
    FUN_142936bcc(FUN_142b5f270);
}
}   // namespace f4m_1429ba810

// @f4 0x1429ba850
namespace f4m_1429ba850 {
extern unsigned char DAT_1458e05b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f280();

void FUN_1429ba850()
{
    FUN_1402d1b70(DAT_1458e05b0, "WorkshopResourceScavengerAVObject", 0x62, "Actor Value used for a scavenger in Workshop.");
    FUN_142936bcc(FUN_142b5f280);
}
}   // namespace f4m_1429ba850

// @f4 0x1429ba890
namespace f4m_1429ba890 {
extern unsigned char DAT_1458e0690[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f290();

void FUN_1429ba890()
{
    FUN_1402d1b70(DAT_1458e0690, "WorkshopResourceVendorArmorAVObject", 0x62, "Actor Value used for an armor vendor in Workshop.");
    FUN_142936bcc(FUN_142b5f290);
}
}   // namespace f4m_1429ba890

// @f4 0x1429ba8d0
namespace f4m_1429ba8d0 {
struct ActorValue;
extern ActorValue DAT_1458e0700;
extern void DAT_142b5f2a0();
void FUN_1402d1b70(ActorValue*, const char*, uint8_t, const char*);
int FUN_142936bcc(void (*)());

int FUN_1429ba8d0()
{
    FUN_1402d1b70(&DAT_1458e0700, "WorkshopResourceVendorBarAVObject", 0x62,
                  "Actor Value used for a bar vendor in Workshop.");
    return FUN_142936bcc(DAT_142b5f2a0);
}
}   // namespace f4m_1429ba8d0

// @f4 0x1429ba910
namespace f4m_1429ba910 {
struct NamedStatic_1458e0620;
struct NamedStaticInfo;
extern NamedStatic_1458e0620 DAT_1458e0620;
extern const NamedStaticInfo DAT_142c65908;

void FUN_1402d1b70(NamedStatic_1458e0620* object, const char* name, uint8_t kind, const NamedStaticInfo* info);
void FUN_142b5f2b0();                   // its exit-time destructor
int  FUN_142936bcc(void (*function)()); // atexit

// Start-up initialiser: constructs the static object named "WorkshopResourceVendorClinicAVObject" and registers
// its destructor to run at exit.
void FUN_1429ba910()
{
    FUN_1402d1b70(&DAT_1458e0620, "WorkshopResourceVendorClinicAVObject", 0x62, &DAT_142c65908);
    FUN_142936bcc(FUN_142b5f2b0);
}
}   // namespace f4m_1429ba910

// @f4 0x1429ba950
namespace f4m_1429ba950 {
extern unsigned char DAT_1458e0658[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f2c0();

void FUN_1429ba950()
{
    FUN_1402d1b70(DAT_1458e0658, "WorkshopResourceVendorClothingAVObject", 0x62, "Actor Value used for a clothing vendor in Workshop.");
    FUN_142936bcc(FUN_142b5f2c0);
}
}   // namespace f4m_1429ba950

// @f4 0x1429ba990
namespace f4m_1429ba990 {
extern unsigned char DAT_1458e05e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f2d0();

void FUN_1429ba990()
{
    FUN_1402d1b70(DAT_1458e05e8, "WorkshopResourceVendorGeneralAVObject", 0x62, "Actor Value used for a general vendor in Workshop.");
    FUN_142936bcc(FUN_142b5f2d0);
}
}   // namespace f4m_1429ba990

// @f4 0x1429ba9d0
namespace f4m_1429ba9d0 {
struct ActorValue;
extern ActorValue DAT_1458e06c8;

void FUN_1402d1b70(ActorValue* value, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*cleanup)());
void DAT_142b5f2e0();

int FUN_1429ba9d0()
{
    FUN_1402d1b70(&DAT_1458e06c8, "WorkshopResourceVendorWeaponsAVObject", 0x62,
                  "Actor Value used for a weapons vendor in Workshop.");
    return FUN_142936bcc(DAT_142b5f2e0);
}
}   // namespace f4m_1429ba9d0

// @f4 0x1429baa10
namespace f4m_1429baa10 {
extern unsigned char DAT_1458dfa98[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f2f0();

void FUN_1429baa10()
{
    FUN_1402d1b70(DAT_1458dfa98, "WorkshopScrappableKeyword", 4, "Keyword indicating a constructible object represents a scrap list.");
    FUN_142936bcc(FUN_142b5f2f0);
}
}   // namespace f4m_1429baa10

// @f4 0x1429baa50
namespace f4m_1429baa50 {
extern unsigned char DAT_1458e0460[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f300();

void FUN_1429baa50()
{
    FUN_1402d1b70(DAT_1458e0460, "WorkshopSplineObject", 0x35, "The Bendable Spline used as wire for Workshop.");
    FUN_142936bcc(FUN_142b5f300);
}
}   // namespace f4m_1429baa50

// @f4 0x1429baa90
namespace f4m_1429baa90 {
extern unsigned char DAT_1458df770[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f310();

void FUN_1429baa90()
{
    FUN_1402d1b70(DAT_1458df770, "WorkshopStackedItemParentObject", 4, "Items that are stacked on other items are linked with this keyword.");
    FUN_142936bcc(FUN_142b5f310);
}
}   // namespace f4m_1429baa90

// @f4 0x1429baad0
namespace f4m_1429baad0 {
extern unsigned char DAT_1458dfd38[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f320();

void FUN_1429baad0()
{
    FUN_1402d1b70(DAT_1458dfd38, "WorkshopStacksWhenSnappedAV", 0x62, "If nonzero, a workshop item with this actor value stacks onto the reference it snaps to.");
    FUN_142936bcc(FUN_142b5f320);
}
}   // namespace f4m_1429baad0

// @f4 0x1429bab10
namespace f4m_1429bab10 {
extern unsigned char DAT_1458dfa50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f330();

void FUN_1429bab10()
{
    FUN_1402d1b70(DAT_1458dfa50, "WorkshopStartPoweredOffObject", 4, "Items with this keyword on them will start in a Powered Off state when placed.");
    FUN_142936bcc(FUN_142b5f330);
}
}   // namespace f4m_1429bab10

// @f4 0x1429bab50
namespace f4m_1429bab50 {
extern unsigned char DAT_1458dfa18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f340();

void FUN_1429bab50()
{
    FUN_1402d1b70(DAT_1458dfa18, "WorkshopStartPoweredOnObject", 4, "Items with this keyword on them will start in a Powered On state when placed.");
    FUN_142936bcc(FUN_142b5f340);
}
}   // namespace f4m_1429bab50

// @f4 0x1429bab90
namespace f4m_1429bab90 {
extern unsigned char DAT_1458e0000[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f350();

void FUN_1429bab90()
{
    FUN_1402d1b70(DAT_1458e0000, "WorkshopUseMinimumBuildRadiusKW", 4, "Items having this keyword cannot be built within a minimum distance other radius-restricted items.");
    FUN_142936bcc(FUN_142b5f350);
}
}   // namespace f4m_1429bab90

// @f4 0x1429babd0
namespace f4m_1429babd0 {
extern unsigned char DAT_1458e0188[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5f360();

void FUN_1429babd0()
{
    FUN_1402d1b70(DAT_1458e0188, "WorkshopWallMaterialTypes", 0x5e, "FormList of materials that are associated with walls, posts, or other vertical elements.");
    FUN_142936bcc(FUN_142b5f360);
}
}   // namespace f4m_1429babd0

// @f4 0x1429bac10
namespace f4m_1429bac10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dbf70;   // INISetting "bInfiniteItems:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f370();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bInfiniteItems:Workshop": registers it with the INISettingCollection.
// src: STRING "bInfiniteItems:Workshop" (the key of the setting at DAT_1436dbf70)
void InitINISetting_bInfiniteItems_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dbf70);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f370);
}
}   // namespace f4m_1429bac10

// @f4 0x1429bac70
namespace f4m_1429bac70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dbf40;   // INISetting "bUseAutoDrop:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f3b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseAutoDrop:Workshop": registers it with the INISettingCollection.
// src: STRING "bUseAutoDrop:Workshop" (the key of the setting at DAT_1436dbf40)
void InitINISetting_bUseAutoDrop_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dbf40);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f3b0);
}
}   // namespace f4m_1429bac70

// @f4 0x1429bacd0
namespace f4m_1429bacd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dbf10;   // INISetting "bUseDropProxy:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f3f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseDropProxy:Workshop": registers it with the INISettingCollection.
// src: STRING "bUseDropProxy:Workshop" (the key of the setting at DAT_1436dbf10)
void InitINISetting_bUseDropProxy_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dbf10);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f3f0);
}
}   // namespace f4m_1429bacd0

// @f4 0x1429bad90
namespace f4m_1429bad90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dbc88;   // INISetting "bWorkshopForceGreenDefaultShader:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f470();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopForceGreenDefaultShader:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopForceGreenDefaultShader:Workshop" (the key of the setting at DAT_1436dbc88)
void InitINISetting_bWorkshopForceGreenDefaultShader_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dbc88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f470);
}
}   // namespace f4m_1429bad90

// @f4 0x1429bae50
namespace f4m_1429bae50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dbca0;   // INISetting "bWorkshopShaderOutlineByDefault:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f4f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopShaderOutlineByDefault:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopShaderOutlineByDefault:Workshop" (the key of the setting at DAT_1436dbca0)
void InitINISetting_bWorkshopShaderOutlineByDefault_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dbca0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f4f0);
}
}   // namespace f4m_1429bae50

// @f4 0x1429baeb0
namespace f4m_1429baeb0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436dc1e0;   // INISetting "bWorkshopShowItemsUsedMessage:Workshop"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b5f530();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopShowItemsUsedMessage:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopShowItemsUsedMessage:Workshop" (the key of the setting at DAT_1436dc1e0)
void InitINISetting_bWorkshopShowItemsUsedMessage_Workshop()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436dc1e0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b5f530);
}
}   // namespace f4m_1429baeb0

// @f4 0x1429baf10
namespace f4m_1429baf10 {
extern float DAT_1436dba9c;
extern float DAT_1458df638;

void FUN_1429baf10()
{
    DAT_1458df638 = 1.0f / DAT_1436dba9c;
}
}   // namespace f4m_1429baf10

// @f4 0x1429baf30
namespace f4m_1429baf30 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbb98;
void DestroyINISetting_fCreatedScrapplePhysicsRadius_Havok();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fCreatedScrapplePhysicsRadius:Havok"
void InitINISetting_fCreatedScrapplePhysicsRadius_Havok()
{
    INISettingCollection::Register(&DAT_1436dbb98, 64.0f);
    FUN_142936bcc(DestroyINISetting_fCreatedScrapplePhysicsRadius_Havok);
}
}   // namespace f4m_1429baf30

// @f4 0x1429bafa0
namespace f4m_1429bafa0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbf28;
void DestroyINISetting_fDropModeCastDist_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fDropModeCastDist:Workshop"
void InitINISetting_fDropModeCastDist_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbf28, 1.0f);
    FUN_142936bcc(DestroyINISetting_fDropModeCastDist_Workshop);
}
}   // namespace f4m_1429bafa0
