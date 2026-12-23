// src/f4staging/f4blk_142b00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b02040
namespace f4m_142b02040 {
extern const char* DAT_14656b070;
extern const char* DAT_14656b078;
extern void* DAT_14656b080;
extern void* DAT_14656b088;
extern void* DAT_14656b090;
extern unsigned __int64 DAT_14656b098;
void* FUN_141dea100();
void FUN_141dea0d0(void* apObject);
void FUN_141dea0f0(void* apObject);

void FUN_142b02040()
{
	void* pType = FUN_141dea100();
	DAT_14656b070 = "hkcdDynamicAabbTree";
	DAT_14656b078 = "!hkcdDynamicAabbTree";
	DAT_14656b080 = FUN_141dea0d0;
	DAT_14656b088 = FUN_141dea0f0;
	DAT_14656b090 = pType;
	DAT_14656b098 = 0x20;
}
}   // namespace f4m_142b02040

// @f4 0x142b020a0
namespace f4m_142b020a0 {
extern const char DAT_142e64d30[];
extern unsigned char DAT_14656b0a0[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b020a0()
{
    FUN_1414ff350(DAT_14656b0a0, "hkcdStaticAabbTree", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e64d30, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b020a0

// @f4 0x142b02110
namespace f4m_142b02110 {
typedef void (*hkFinishLoadedObjectFunction)(void* object, int finishing);
typedef void (*hkCleanupLoadedObjectFunction)(void* object);

// Havok serialization type info.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;                           // 0x08
    hkFinishLoadedObjectFunction finishLoadedObject;  // 0x10
    hkCleanupLoadedObjectFunction cleanupLoadedObject; // 0x18
    const void* vtable;                               // 0x20
    size_t size;                                      // 0x28
};

extern hkTypeInfo DAT_14656b0f0;

const void* FUN_141dea170();
void DAT_141dea140(void* object, int finishing);
void DAT_141dea160(void* object);

// Dynamic initializer: fills in the type info for hkcdStaticAabbTree.
void FUN_142b02110()
{
    const void* vtable = FUN_141dea170();
    DAT_14656b0f0.typeName = "hkcdStaticAabbTree";
    DAT_14656b0f0.scopedName = "!hkcdStaticAabbTree";
    DAT_14656b0f0.finishLoadedObject = DAT_141dea140;
    DAT_14656b0f0.cleanupLoadedObject = DAT_141dea160;
    DAT_14656b0f0.vtable = vtable;
    DAT_14656b0f0.size = 0x20;
}
}   // namespace f4m_142b02110

// @f4 0x142b02170
namespace f4m_142b02170 {
extern unsigned char DAT_142e64f30[];
extern unsigned char DAT_14656b170[];
extern unsigned char DAT_145b07be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02170()
{
    FUN_1414ff350(DAT_14656b170, "hkcdSimdTree", DAT_145b07be0, 24, 0, 0, 0, 0, DAT_142e64f30, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b02170

// @f4 0x142b021e0
namespace f4m_142b021e0 {
extern unsigned char DAT_142e64ee0[];
extern unsigned char DAT_142e64f08[];
extern unsigned char DAT_14656b120[];
extern unsigned char DAT_14656c7f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b021e0()
{
    FUN_1414ff350(DAT_14656b120, "hkcdSimdTreeNode", DAT_14656c7f0, 112, 0, 0, DAT_142e64ee0, 1, DAT_142e64f08, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b021e0

// @f4 0x142b02250
namespace f4m_142b02250 {
extern const char* DAT_14656b1c0;
extern const char* DAT_14656b1c8;
extern void* DAT_14656b1d0;
extern void* DAT_14656b1d8;
extern void* DAT_14656b1e0;
extern unsigned __int64 DAT_14656b1e8;
void* FUN_141dea210();
void FUN_141dea1e0(void* apObject);
void FUN_141dea200(void* apObject);

void FUN_142b02250()
{
	void* pType = FUN_141dea210();
	DAT_14656b1c0 = "hkcdSimdTree";
	DAT_14656b1c8 = "!hkcdSimdTree";
	DAT_14656b1d0 = FUN_141dea1e0;
	DAT_14656b1d8 = FUN_141dea200;
	DAT_14656b1e0 = pType;
	DAT_14656b1e8 = 0x18;
}
}   // namespace f4m_142b02250

// @f4 0x142b022b0
namespace f4m_142b022b0 {
extern unsigned char DAT_142e650e0[];
extern unsigned char DAT_14656b1f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b022b0()
{
    FUN_1414ff350(DAT_14656b1f0, "hkcdAdf", 0, 128, 0, 0, 0, 0, DAT_142e650e0, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b022b0

// @f4 0x142b02310
namespace f4m_142b02310 {
extern char DAT_142e652a0[];
extern char DAT_14656b240[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbWorldEnums (FUN_1414ff350).
void FUN_142b02310()
{
    FUN_1414ff350(DAT_14656b240, "hkbWorldEnums", 0, 1, 0, 0, DAT_142e652a0, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b02310

// @f4 0x142b02370
namespace f4m_142b02370 {
extern unsigned char DAT_142e653d0[];
extern unsigned char DAT_142e653e8[];
extern unsigned char DAT_14385ad00[];
extern unsigned char DAT_14656b290[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142b02370()
{
    FUN_1414ff350(DAT_14656b290, "hkbWorldFromModelModeData", 0, 8, 0, 0, DAT_142e653e8, 1, DAT_14385ad00, 4, DAT_142e653d0, 0, 0, 0);
}
}   // namespace f4m_142b02370

// @f4 0x142b023e0
namespace f4m_142b023e0 {
extern void* DAT_14385ac70;
extern void* DAT_14385ad88;

void* FUN_142b023e0()
{
    DAT_14385ad88 = DAT_14385ac70;
    return DAT_14385ac70;
}
}   // namespace f4m_142b023e0

// @f4 0x142b023f0
namespace f4m_142b023f0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b2e0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void FUN_142b023f0()
{
    FUN_1414ff350(DAT_14656b2e0, "hkbPhysicsInterface", DAT_145b06e30, 24, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0);
}
}   // namespace f4m_142b023f0

// @f4 0x142b02450
namespace f4m_142b02450 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b330[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142b02450()
{
    FUN_1414ff350(DAT_14656b330, "hkbRagdollInterface", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b02450

// @f4 0x142b024b0
namespace f4m_142b024b0 {
extern unsigned char DAT_142e65bf8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b380[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b024b0()
{
    FUN_1414ff350(DAT_14656b380, "hkbAiControlCancelPathCommand", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e65bf8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b024b0

// @f4 0x142b02520
namespace f4m_142b02520 {
extern const char* DAT_14656b3d0;
extern const char* DAT_14656b3d8;
extern void* DAT_14656b3e0;
extern void* DAT_14656b3e8;
extern void* DAT_14656b3f0;
extern unsigned __int64 DAT_14656b3f8;
void* FUN_141dea640();
void FUN_141dea610(void* apObject);
void FUN_141dea630(void* apObject);

void FUN_142b02520()
{
	void* pType = FUN_141dea640();
	DAT_14656b3d0 = "hkbAiControlCancelPathCommand";
	DAT_14656b3d8 = "!hkbAiControlCancelPathCommand";
	DAT_14656b3e0 = FUN_141dea610;
	DAT_14656b3e8 = FUN_141dea630;
	DAT_14656b3f0 = pType;
	DAT_14656b3f8 = 0x18;
}
}   // namespace f4m_142b02520

// @f4 0x142b02580
namespace f4m_142b02580 {
extern unsigned char DAT_142e66320[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b400[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b02580()
{
    FUN_1414ff350(DAT_14656b400, "hkbAiControlPathToCommand", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e66320, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b02580

// @f4 0x142b025f0
namespace f4m_142b025f0 {
extern const char* DAT_14656b450;
extern const char* DAT_14656b458;
extern void* DAT_14656b460;
extern void* DAT_14656b468;
extern void* DAT_14656b470;
extern unsigned __int64 DAT_14656b478;
void* FUN_141dea680();
void FUN_141dea650(void* apObject);
void FUN_141dea670(void* apObject);

void FUN_142b025f0()
{
	void* pType = FUN_141dea680();
	DAT_14656b450 = "hkbAiControlPathToCommand";
	DAT_14656b458 = "!hkbAiControlPathToCommand";
	DAT_14656b460 = FUN_141dea650;
	DAT_14656b468 = FUN_141dea670;
	DAT_14656b470 = pType;
	DAT_14656b478 = 0x30;
}
}   // namespace f4m_142b025f0

// @f4 0x142b02650
namespace f4m_142b02650 {
extern unsigned char DAT_14385adf0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b480[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02650()
{
    FUN_1414ff350(DAT_14656b480, "hkbAuxiliaryNodeInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_14385adf0, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142b02650

// @f4 0x142b026c0
namespace f4m_142b026c0 {
extern void* DAT_14385ade8;
extern void* DAT_14385ae00;

void* FUN_142b026c0()
{
    DAT_14385ae00 = DAT_14385ade8;
    return DAT_14385ade8;
}
}   // namespace f4m_142b026c0

// @f4 0x142b026d0
namespace f4m_142b026d0 {
extern const char* DAT_14656b4d0;
extern const char* DAT_14656b4d8;
extern void* DAT_14656b4e0;
extern void* DAT_14656b4e8;
extern void* DAT_14656b4f0;
extern unsigned __int64 DAT_14656b4f8;
void* FUN_141dea6d0();
void FUN_141dea690(void* apObject);
void FUN_141dea6c0(void* apObject);

void FUN_142b026d0()
{
	void* pType = FUN_141dea6d0();
	DAT_14656b4d0 = "hkbAuxiliaryNodeInfo";
	DAT_14656b4d8 = "!hkbAuxiliaryNodeInfo";
	DAT_14656b4e0 = FUN_141dea690;
	DAT_14656b4e8 = FUN_141dea6c0;
	DAT_14656b4f0 = pType;
	DAT_14656b4f8 = 0x30;
}
}   // namespace f4m_142b026d0

// @f4 0x142b02730
namespace f4m_142b02730 {
extern unsigned char DAT_142e65900[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b500[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02730()
{
    FUN_1414ff350(DAT_14656b500, "hkbBehaviorEventsInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e65900, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b02730

// @f4 0x142b027a0
namespace f4m_142b027a0 {
extern const char* DAT_14656b550;
extern const char* DAT_14656b558;
extern void* DAT_14656b560;
extern void* DAT_14656b568;
extern void* DAT_14656b570;
extern unsigned __int64 DAT_14656b578;
void* FUN_141dea730();
void FUN_141dea700(void* apObject);
void FUN_141dea720(void* apObject);

void FUN_142b027a0()
{
	void* pType = FUN_141dea730();
	DAT_14656b550 = "hkbBehaviorEventsInfo";
	DAT_14656b558 = "!hkbBehaviorEventsInfo";
	DAT_14656b560 = FUN_141dea700;
	DAT_14656b568 = FUN_141dea720;
	DAT_14656b570 = pType;
	DAT_14656b578 = 0x30;
}
}   // namespace f4m_142b027a0

// @f4 0x142b02800
namespace f4m_142b02800 {
extern unsigned char DAT_142e65a90[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b580[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02800()
{
    FUN_1414ff350(DAT_14656b580, "hkbBehaviorGraphInternalStateInfo", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_142e65a90, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b02800

// @f4 0x142b02870
namespace f4m_142b02870 {
void FUN_141dea740(void* object);
void FUN_141dea760(void* object);
void* FUN_141dea770();

struct TypeInfo_142b02870
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b02870 DAT_14656b5d0;

// Registers the Havok type info for hkbBehaviorGraphInternalStateInfo.
void FUN_142b02870()
{
    void* classInfo = FUN_141dea770();
    DAT_14656b5d0.name = "hkbBehaviorGraphInternalStateInfo";
    DAT_14656b5d0.scopedName = "!hkbBehaviorGraphInternalStateInfo";
    DAT_14656b5d0.finishLoaded = FUN_141dea740;
    DAT_14656b5d0.cleanupLoaded = FUN_141dea760;
    DAT_14656b5d0.classInfo = classInfo;
    DAT_14656b5d0.size = 0x50;
}
}   // namespace f4m_142b02870

// @f4 0x142b028d0
namespace f4m_142b028d0 {
extern unsigned char DAT_142e65b80[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b650[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b028d0()
{
    FUN_1414ff350(DAT_14656b650, "hkbBehaviorInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e65b80, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b028d0

// @f4 0x142b02940
namespace f4m_142b02940 {
extern unsigned char DAT_14385ae90[];
extern unsigned char DAT_14656b600[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02940()
{
    FUN_1414ff350(DAT_14656b600, "hkbBehaviorInfoIdToNamePair", 0, 24, 0, 0, 0, 0, DAT_14385ae90, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b02940

// @f4 0x142b029b0
namespace f4m_142b029b0 {
extern const char* DAT_14656b6a0;
extern const char* DAT_14656b6a8;
extern void* DAT_14656b6b0;
extern void* DAT_14656b6b8;
extern void* DAT_14656b6c0;
extern unsigned __int64 DAT_14656b6c8;
void* FUN_141dea820();
void FUN_141dea7f0(void* apObject);
void FUN_141dea810(void* apObject);

void FUN_142b029b0()
{
	void* pType = FUN_141dea820();
	DAT_14656b6a0 = "hkbBehaviorInfo";
	DAT_14656b6a8 = "!hkbBehaviorInfo";
	DAT_14656b6b0 = FUN_141dea7f0;
	DAT_14656b6b8 = FUN_141dea810;
	DAT_14656b6c0 = pType;
	DAT_14656b6c8 = 0x30;
}
}   // namespace f4m_142b029b0

// @f4 0x142b02a10
namespace f4m_142b02a10 {
extern void* DAT_14385ade8;
extern void* DAT_14385aef0;

void* FUN_142b02a10()
{
    DAT_14385aef0 = DAT_14385ade8;
    return DAT_14385ade8;
}
}   // namespace f4m_142b02a10

// @f4 0x142b02a20
namespace f4m_142b02a20 {
extern unsigned char DAT_142e65c80[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b6d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b02a20()
{
    FUN_1414ff350(DAT_14656b6d0, "hkbCameraVariablesChangedCommand", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_142e65c80, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b02a20

// @f4 0x142b02a90
namespace f4m_142b02a90 {
extern const void* DAT_14656b720;
extern const void* DAT_14656b728;
extern void (*DAT_14656b730)();
extern void (*DAT_14656b738)();
extern void* DAT_14656b740;
extern unsigned __int64 DAT_14656b748;
extern char DAT_142e66dc8[];
extern char DAT_142e66df0[];
void* FUN_141dea860();
void FUN_141dea830();
void FUN_141dea850();

void FUN_142b02a90()
{
	void* pResult = FUN_141dea860();
	DAT_14656b720 = DAT_142e66dc8;
	DAT_14656b728 = DAT_142e66df0;
	DAT_14656b730 = FUN_141dea830;
	DAT_14656b738 = FUN_141dea850;
	DAT_14656b740 = pResult;
	DAT_14656b748 = 0x50;
}
}   // namespace f4m_142b02a90

// @f4 0x142b02af0
namespace f4m_142b02af0 {
extern unsigned char DAT_142e65d20[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b750[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02af0()
{
    FUN_1414ff350(DAT_14656b750, "hkbCharacterAddedInfo", DAT_145b06e30, 144, 0, 0, 0, 0, DAT_142e65d20, 9, 0, 0, 0, 1);
}
}   // namespace f4m_142b02af0

// @f4 0x142b02b60
namespace f4m_142b02b60 {
extern const void* DAT_14656b7a0;
extern const void* DAT_14656b7a8;
extern void (*DAT_14656b7b0)();
extern void (*DAT_14656b7b8)();
extern void* DAT_14656b7c0;
extern unsigned __int64 DAT_14656b7c8;
extern char DAT_142e66e18[];
extern char DAT_142e66e30[];
void* FUN_141dea8f0();
void FUN_141dea870();
void FUN_141dea8e0();

void FUN_142b02b60()
{
	void* pResult = FUN_141dea8f0();
	DAT_14656b7a0 = DAT_142e66e18;
	DAT_14656b7a8 = DAT_142e66e30;
	DAT_14656b7b0 = FUN_141dea870;
	DAT_14656b7b8 = FUN_141dea8e0;
	DAT_14656b7c0 = pResult;
	DAT_14656b7c8 = 0x90;
}
}   // namespace f4m_142b02b60

// @f4 0x142b02bc0
namespace f4m_142b02bc0 {
extern unsigned char DAT_142e65a68[];
extern unsigned char DAT_14385af60[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b7d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02bc0()
{
    FUN_1414ff350(DAT_14656b7d0, "hkbCharacterControlCommand", DAT_145b06e30, 32, 0, 0, DAT_142e65a68, 1, DAT_14385af60, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b02bc0

// @f4 0x142b02c30
namespace f4m_142b02c30 {
extern void* DAT_14385add0;
extern void* DAT_14385af98;

void* FUN_142b02c30()
{
    DAT_14385af98 = DAT_14385add0;
    return DAT_14385add0;
}
}   // namespace f4m_142b02c30

// @f4 0x142b02c40
namespace f4m_142b02c40 {
extern const char* DAT_14656b820;
extern const char* DAT_14656b828;
extern void* DAT_14656b830;
extern void* DAT_14656b838;
extern void* DAT_14656b840;
extern unsigned __int64 DAT_14656b848;
void* FUN_141dea990();
void FUN_141dea960(void* apObject);
void FUN_141dea980(void* apObject);

void FUN_142b02c40()
{
	void* pType = FUN_141dea990();
	DAT_14656b820 = "hkbCharacterControlCommand";
	DAT_14656b828 = "!hkbCharacterControlCommand";
	DAT_14656b830 = FUN_141dea960;
	DAT_14656b838 = FUN_141dea980;
	DAT_14656b840 = pType;
	DAT_14656b848 = 0x20;
}
}   // namespace f4m_142b02c40

// @f4 0x142b02ca0
namespace f4m_142b02ca0 {
extern unsigned char DAT_142e65b58[];
extern unsigned char DAT_14385b000[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b850[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02ca0()
{
    FUN_1414ff350(DAT_14656b850, "hkbCharacterInfo", DAT_145b06e30, 32, 0, 0, DAT_142e65b58, 1, DAT_14385b000, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b02ca0

// @f4 0x142b02d10
namespace f4m_142b02d10 {
extern void* DAT_14385add8;
extern void* DAT_14385b038;

void* FUN_142b02d10()
{
    DAT_14385b038 = DAT_14385add8;
    return DAT_14385add8;
}
}   // namespace f4m_142b02d10

// @f4 0x142b02d20
namespace f4m_142b02d20 {
extern const char* DAT_14656b8a0;
extern const char* DAT_14656b8a8;
extern void* DAT_14656b8b0;
extern void* DAT_14656b8b8;
extern void* DAT_14656b8c0;
extern unsigned __int64 DAT_14656b8c8;
void* FUN_141dea9d0();
void FUN_141dea9a0(void* apObject);
void FUN_141dea9c0(void* apObject);

void FUN_142b02d20()
{
	void* pType = FUN_141dea9d0();
	DAT_14656b8a0 = "hkbCharacterInfo";
	DAT_14656b8a8 = "!hkbCharacterInfo";
	DAT_14656b8b0 = FUN_141dea9a0;
	DAT_14656b8b8 = FUN_141dea9c0;
	DAT_14656b8c0 = pType;
	DAT_14656b8c8 = 0x20;
}
}   // namespace f4m_142b02d20

// @f4 0x142b02d80
namespace f4m_142b02d80 {
extern unsigned char DAT_142e65fb0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b8d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b02d80()
{
    FUN_1414ff350(DAT_14656b8d0, "hkbCharacterSelectedInfo", DAT_145b06e30, 32, 0, 0, 0, 0, DAT_142e65fb0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b02d80

// @f4 0x142b02df0
namespace f4m_142b02df0 {
extern const char* DAT_14656b920;
extern const char* DAT_14656b928;
extern void* DAT_14656b930;
extern void* DAT_14656b938;
extern void* DAT_14656b940;
extern unsigned __int64 DAT_14656b948;
void* FUN_141deaa10();
void FUN_141dea9e0(void* apObject);
void FUN_141deaa00(void* apObject);

void FUN_142b02df0()
{
	void* pType = FUN_141deaa10();
	DAT_14656b920 = "hkbCharacterSelectedInfo";
	DAT_14656b928 = "!hkbCharacterSelectedInfo";
	DAT_14656b930 = FUN_141dea9e0;
	DAT_14656b938 = FUN_141deaa00;
	DAT_14656b940 = pType;
	DAT_14656b948 = 0x20;
}
}   // namespace f4m_142b02df0

// @f4 0x142b02e50
namespace f4m_142b02e50 {
extern unsigned char DAT_142e66030[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b950[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02e50()
{
    FUN_1414ff350(DAT_14656b950, "hkbCharacterSkinInfo", DAT_145b06e30, 56, 0, 0, 0, 0, DAT_142e66030, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b02e50

// @f4 0x142b02ec0
namespace f4m_142b02ec0 {
extern const void* DAT_14656b9a0;
extern const void* DAT_14656b9a8;
extern void (*DAT_14656b9b0)();
extern void (*DAT_14656b9b8)();
extern void* DAT_14656b9c0;
extern unsigned __int64 DAT_14656b9c8;
extern char DAT_142e66ef8[];
extern char DAT_142e66f10[];
void* FUN_141deaa50();
void FUN_141deaa20();
void FUN_141deaa40();

void FUN_142b02ec0()
{
	void* pResult = FUN_141deaa50();
	DAT_14656b9a0 = DAT_142e66ef8;
	DAT_14656b9a8 = DAT_142e66f10;
	DAT_14656b9b0 = FUN_141deaa20;
	DAT_14656b9b8 = FUN_141deaa40;
	DAT_14656b9c0 = pResult;
	DAT_14656b9c8 = 0x38;
}
}   // namespace f4m_142b02ec0

// @f4 0x142b02f20
namespace f4m_142b02f20 {
extern unsigned char DAT_142e660b0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656b9d0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02f20()
{
    FUN_1414ff350(DAT_14656b9d0, "hkbCharacterSteppedInfo", DAT_145b06e30, 112, 0, 0, 0, 0, DAT_142e660b0, 5, 0, 0, 0, 2);
}
}   // namespace f4m_142b02f20

// @f4 0x142b02f90
namespace f4m_142b02f90 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo DAT_14656ba20;
const void* FUN_141deaa90();
void FUN_141deaa60(void* object, int finishing);
void FUN_141deaa80(void* object);

// src: string ("hkbCharacterSteppedInfo" type info registration)
void InitTypeInfo_hkbCharacterSteppedInfo()
{
    const void* vtable = FUN_141deaa90();
    DAT_14656ba20.typeName = "hkbCharacterSteppedInfo";
    DAT_14656ba20.scopedName = "!hkbCharacterSteppedInfo";
    DAT_14656ba20.finishLoadedObject = FUN_141deaa60;
    DAT_14656ba20.cleanupLoadedObject = FUN_141deaa80;
    DAT_14656ba20.vtable = vtable;
    DAT_14656ba20.size = 0x70;
}
}   // namespace f4m_142b02f90

// @f4 0x142b02ff0
namespace f4m_142b02ff0 {
extern unsigned char DAT_142e66180[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_14656ba50[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b02ff0()
{
    FUN_1414ff350(DAT_14656ba50, "hkbEventRaisedInfo", DAT_145b06e30, 48, 0, 0, 0, 0, DAT_142e66180, 5, 0, 0, 0, 2);
}
}   // namespace f4m_142b02ff0
