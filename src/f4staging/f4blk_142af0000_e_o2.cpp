// src/f4staging/f4blk_142af0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afe020
namespace f4m_142afe020 {
void FUN_141de5820(void* object);
void FUN_141de5850(void* object);
void* FUN_141de5860();

struct TypeInfo_142afe020
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afe020 DAT_1465684f0;

void FUN_142afe020()
{
    void* classInfo = FUN_141de5860();
    DAT_1465684f0.name = "hkbModifierWrapper";
    DAT_1465684f0.scopedName = "!hkbModifierWrapper";
    DAT_1465684f0.finishLoaded = FUN_141de5820;
    DAT_1465684f0.cleanupLoaded = FUN_141de5850;
    DAT_1465684f0.classInfo = classInfo;
    DAT_1465684f0.size = 0x60;
}
}   // namespace f4m_142afe020

// @f4 0x142afe080
namespace f4m_142afe080 {
extern unsigned char DAT_142e593c0[];
extern unsigned char DAT_142e59438[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568520[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afe080()
{
    FUN_1414ff350(DAT_146568520, "hkbMoveBoneAttachmentModifier", DAT_145b0a110, 112, 0, 0, 0, 0, DAT_142e593c0, 3, DAT_142e59438, 0, 0, 0);
}
}   // namespace f4m_142afe080

// @f4 0x142afe0f0
namespace f4m_142afe0f0 {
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

extern hkTypeInfo DAT_146568570;
const void* FUN_141de5a30();
void DAT_141de5a00(void* object, int finishing);
void DAT_141de5a20(void* object);

// src: string ("hkbMoveBoneAttachmentModifier" type info registration)
void InitTypeInfo_hkbMoveBoneAttachmentModifier()
{
    const void* vtable = FUN_141de5a30();
    DAT_146568570.typeName = "hkbMoveBoneAttachmentModifier";
    DAT_146568570.scopedName = "!hkbMoveBoneAttachmentModifier";
    DAT_146568570.finishLoadedObject = DAT_141de5a00;
    DAT_146568570.cleanupLoadedObject = DAT_141de5a20;
    DAT_146568570.vtable = vtable;
    DAT_146568570.size = 0x70;
}
}   // namespace f4m_142afe0f0

// @f4 0x142afe150
namespace f4m_142afe150 {
extern unsigned char DAT_142e59560[];
extern unsigned char DAT_142e595e0[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465685a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142afe150()
{
    FUN_1414ff350(DAT_1465685a0, "hkbMoveCharacterModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e59560, 2, DAT_142e595e0, 0, 0, 0);
}
}   // namespace f4m_142afe150

// @f4 0x142afe1c0
namespace f4m_142afe1c0 {
// FUN_142afe1c0: registers a Havok behaviour modifier type in the engine's type
// registry.  // src: the strings "hkbMoveCharacterModifier" in the executable.

extern "C" {
void* FUN_141de5aa0();
extern char DAT_141de5a70;
extern char DAT_141de5a90;
extern void* DAT_1465685f0;
extern void* DAT_1465685f8;
extern void* DAT_146568600;
extern void* DAT_146568608;
extern void* DAT_146568610;
extern void* DAT_146568618;
}

void FUN_142afe1c0() {
    void* obj = FUN_141de5aa0();
    DAT_1465685f0 = (void*)"hkbMoveCharacterModifier";
    DAT_146568618 = (void*)0x80;
    DAT_1465685f8 = (void*)"!hkbMoveCharacterModifier";
    DAT_146568600 = &DAT_141de5a70;
    DAT_146568608 = &DAT_141de5a90;
    DAT_146568610 = obj;
}
}   // namespace f4m_142afe1c0

// @f4 0x142afe220
namespace f4m_142afe220 {
extern unsigned char DAT_142e59690[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146568620[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe220()
{
    FUN_1414ff350(DAT_146568620, "hkbMoveCharacterModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e59690, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe220

// @f4 0x142afe290
namespace f4m_142afe290 {
extern const char* DAT_146568670;
extern const char* DAT_146568678;
extern void* DAT_146568680;
extern void* DAT_146568688;
extern void* DAT_146568690;
extern unsigned __int64 DAT_146568698;
void* FUN_141de5b10();
void FUN_141de5ae0(void* apObject);
void FUN_141de5b00(void* apObject);

void FUN_142afe290()
{
	void* pType = FUN_141de5b10();
	DAT_146568670 = "hkbMoveCharacterModifierInternalState";
	DAT_146568678 = "!hkbMoveCharacterModifierInternalState";
	DAT_146568680 = FUN_141de5ae0;
	DAT_146568688 = FUN_141de5b00;
	DAT_146568690 = pType;
	DAT_146568698 = 0x18;
}
}   // namespace f4m_142afe290

// @f4 0x142afe2f0
namespace f4m_142afe2f0 {
extern uint64_t DAT_143858ad0;
extern uint64_t DAT_143858af0;

void FUN_142afe2f0()
{
    DAT_143858af0 = DAT_143858ad0;
}
}   // namespace f4m_142afe2f0

// @f4 0x142afe300
namespace f4m_142afe300 {
extern unsigned char DAT_142e59730[];
extern unsigned char DAT_142e59880[];
extern unsigned char DAT_143858ae0[];
extern unsigned char DAT_146565870[];
extern unsigned char DAT_1465686a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afe300()
{
    FUN_1414ff350(DAT_1465686a0, "hkbParametricMotionGenerator", DAT_146565870, 240, 0, 0, DAT_142e59880, 1, DAT_143858ae0, 7, DAT_142e59730, 0, 0, 2);
}
}   // namespace f4m_142afe300

// @f4 0x142afe380
namespace f4m_142afe380 {
extern const void* DAT_1465686f0;
extern const void* DAT_1465686f8;
extern void (*DAT_146568700)();
extern void (*DAT_146568708)();
extern void* DAT_146568710;
extern unsigned __int64 DAT_146568718;
extern char DAT_142e599b0[];
extern char DAT_142e599d0[];
void* FUN_141de5c40();
void FUN_141de5c10();
void FUN_141de5c30();

void FUN_142afe380()
{
	void* pResult = FUN_141de5c40();
	DAT_1465686f0 = DAT_142e599b0;
	DAT_1465686f8 = DAT_142e599d0;
	DAT_146568700 = FUN_141de5c10;
	DAT_146568708 = FUN_141de5c30;
	DAT_146568710 = pResult;
	DAT_146568718 = 0xf0;
}
}   // namespace f4m_142afe380

// @f4 0x142afe3e0
namespace f4m_142afe3e0 {
extern unsigned char DAT_142e599f0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146568720[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe3e0()
{
    FUN_1414ff350(DAT_146568720, "hkbPoseMatchingGeneratorInternalState", DAT_145b06e30, 40, 0, 0, 0, 0, DAT_142e599f0, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142afe3e0

// @f4 0x142afe450
namespace f4m_142afe450 {
extern uint64_t DAT_146568798;
extern const char* DAT_146568770;
extern void* DAT_146568790;
extern const char* DAT_146568778;
extern void (*DAT_146568780)();
extern void (*DAT_146568788)();

void* FUN_141de5cb0();
void DAT_141de5c80();
void DAT_141de5ca0();

// Fills a global class descriptor record.
void FUN_142afe450()
{
    void* parent = FUN_141de5cb0();
    DAT_146568798 = 0x28;
    DAT_146568770 = "hkbPoseMatchingGeneratorInternalState";
    DAT_146568778 = "!hkbPoseMatchingGeneratorInternalState";
    DAT_146568780 = DAT_141de5c80;
    DAT_146568788 = DAT_141de5ca0;
    DAT_146568790 = parent;
}
}   // namespace f4m_142afe450

// @f4 0x142afe4b0
namespace f4m_142afe4b0 {
extern unsigned char DAT_142e59c48[];
extern unsigned char DAT_142e59c60[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_1465687a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afe4b0()
{
    FUN_1414ff350(DAT_1465687a0, "hkbPoweredRagdollControlsModifier", DAT_145b0a110, 160, 0, 0, 0, 0, DAT_142e59c60, 5, DAT_142e59c48, 0, 0, 6);
}
}   // namespace f4m_142afe4b0

// @f4 0x142afe520
namespace f4m_142afe520 {
extern const void* DAT_1465687f0;
extern const void* DAT_1465687f8;
extern void (*DAT_146568800)();
extern void (*DAT_146568808)();
extern void* DAT_146568810;
extern unsigned __int64 DAT_146568818;
extern char DAT_142ddba10[];
extern char DAT_142e59f20[];
void* FUN_141de5d20();
void FUN_141de5cf0();
void FUN_141de5d10();

void FUN_142afe520()
{
	void* pResult = FUN_141de5d20();
	DAT_1465687f0 = DAT_142ddba10;
	DAT_1465687f8 = DAT_142e59f20;
	DAT_146568800 = FUN_141de5cf0;
	DAT_146568808 = FUN_141de5d10;
	DAT_146568810 = pResult;
	DAT_146568818 = 0xa0;
}
}   // namespace f4m_142afe520

// @f4 0x142afe580
namespace f4m_142afe580 {
extern const char DAT_142e59f50[];
extern unsigned char DAT_142e59fc0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146568870[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afe580()
{
    FUN_1414ff350(DAT_146568870, "hkGeometry", DAT_145b06e30, 48, 0, 0, DAT_142e59fc0, 1, DAT_142e59f50, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142afe580

// @f4 0x142afe5f0
namespace f4m_142afe5f0 {
extern unsigned char DAT_142e59ff0[];
extern unsigned char DAT_146568820[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe5f0()
{
    FUN_1414ff350(DAT_146568820, "hkGeometryTriangle", 0, 16, 0, 0, 0, 0, DAT_142e59ff0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afe5f0

// @f4 0x142afe650
namespace f4m_142afe650 {
struct TypeInfo_142afe650
{
    const char* name;           // 0x00
    const char* nameInverted;   // 0x08
    void* construct;            // 0x10
    void* destruct;             // 0x18
    void* parent;               // 0x20
    size_t size;                // 0x28
};

extern TypeInfo_142afe650 DAT_1465688c0;

void* FUN_141de5db0();
void FUN_141de5d80();
void FUN_141de5da0();

void FUN_142afe650()
{
    void* parent = FUN_141de5db0();
    DAT_1465688c0.name = "hkGeometry";
    DAT_1465688c0.nameInverted = "!hkGeometry";
    DAT_1465688c0.construct = (void*)FUN_141de5d80;
    DAT_1465688c0.destruct = (void*)FUN_141de5da0;
    DAT_1465688c0.parent = parent;
    DAT_1465688c0.size = 0x30;
}
}   // namespace f4m_142afe650

// @f4 0x142afe6b0
namespace f4m_142afe6b0 {
extern unsigned char DAT_142e5a120[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_1465688f0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe6b0()
{
    FUN_1414ff350(DAT_1465688f0, "hkbReferencePoseGenerator", DAT_145b077a0, 144, 0, 0, 0, 0, DAT_142e5a120, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe6b0

// @f4 0x142afe720
namespace f4m_142afe720 {
extern const void* DAT_146568940;
extern const void* DAT_146568948;
extern void (*DAT_146568950)();
extern void (*DAT_146568958)();
extern void* DAT_146568960;
extern unsigned __int64 DAT_146568968;
extern char DAT_142ddc7d0[];
extern char DAT_142e5a148[];
void* FUN_141de5e20();
void FUN_141de5df0();
void FUN_141de5e10();

void FUN_142afe720()
{
	void* pResult = FUN_141de5e20();
	DAT_146568940 = DAT_142ddc7d0;
	DAT_146568948 = DAT_142e5a148;
	DAT_146568950 = FUN_141de5df0;
	DAT_146568958 = FUN_141de5e10;
	DAT_146568960 = pResult;
	DAT_146568968 = 0x90;
}
}   // namespace f4m_142afe720

// @f4 0x142afe780
namespace f4m_142afe780 {
extern unsigned char DAT_142e5a168[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146568970[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe780()
{
    FUN_1414ff350(DAT_146568970, "hkStringObject", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e5a168, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe780

// @f4 0x142afe7f0
namespace f4m_142afe7f0 {
extern const char* DAT_1465689c0;
extern const char* DAT_1465689c8;
extern void* DAT_1465689d0;
extern void* DAT_1465689d8;
extern void* DAT_1465689e0;
extern unsigned __int64 DAT_1465689e8;
void* FUN_141de5ea0();
void FUN_141de5e60(void* apObject);
void FUN_141de5e90(void* apObject);

void FUN_142afe7f0()
{
	void* pType = FUN_141de5ea0();
	DAT_1465689c0 = "hkStringObject";
	DAT_1465689c8 = "!hkStringObject";
	DAT_1465689d0 = FUN_141de5e60;
	DAT_1465689d8 = FUN_141de5e90;
	DAT_1465689e0 = pType;
	DAT_1465689e8 = 0x18;
}
}   // namespace f4m_142afe7f0

// @f4 0x142afe850
namespace f4m_142afe850 {
extern unsigned char DAT_142e5a230[];
extern unsigned char DAT_146568a40[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe850()
{
    FUN_1414ff350(DAT_146568a40, "hkbGeneratorSyncInfoActiveInterval", 0, 20, 0, 0, 0, 0, DAT_142e5a230, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afe850

// @f4 0x142afe8b0
namespace f4m_142afe8b0 {
extern unsigned char DAT_142e5a280[];
extern unsigned char DAT_146568a90[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142afe8b0()
{
    FUN_1414ff350(DAT_146568a90, "hkbGeneratorSyncInfo", 0, 168, 0, 0, 0, 0, DAT_142e5a280, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142afe8b0

// @f4 0x142afe920
namespace f4m_142afe920 {
extern const char DAT_142e5a1e0[];
extern unsigned char DAT_1465689f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afe920()
{
    FUN_1414ff350(DAT_1465689f0, "hkbGeneratorSyncInfoSyncPoint", 0, 8, 0, 0, 0, 0, DAT_142e5a1e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afe920

// @f4 0x142afe980
namespace f4m_142afe980 {
class hkClassMember;

class hkClass
{
public:
    void FUN_1414ff350(const char* name, const hkClass* parent, int objectSize, const void* interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass DAT_146568ae0;
extern hkClass DAT_145b06e30;
extern const hkClassMember DAT_142e5a410[];

// Static initializer: builds the reflection class for hkbReferencedGeneratorSyncInfo.
void FUN_142afe980()
{
    DAT_146568ae0.FUN_1414ff350("hkbReferencedGeneratorSyncInfo", &DAT_145b06e30, 0xb8, 0, 0, 0, 0,
                                DAT_142e5a410, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe980

// @f4 0x142afe9f0
namespace f4m_142afe9f0 {
extern const char* DAT_146568b30;
extern const char* DAT_146568b38;
extern void* DAT_146568b40;
extern void* DAT_146568b48;
extern void* DAT_146568b50;
extern unsigned __int64 DAT_146568b58;
void* FUN_141de60d0();
void FUN_141de60a0(void* apObject);
void FUN_141de60c0(void* apObject);

void FUN_142afe9f0()
{
	void* pType = FUN_141de60d0();
	DAT_146568b30 = "hkbReferencedGeneratorSyncInfo";
	DAT_146568b38 = "!hkbReferencedGeneratorSyncInfo";
	DAT_146568b40 = FUN_141de60a0;
	DAT_146568b48 = FUN_141de60c0;
	DAT_146568b50 = pType;
	DAT_146568b58 = 0xb8;
}
}   // namespace f4m_142afe9f0

// @f4 0x142afea50
namespace f4m_142afea50 {
extern unsigned char DAT_142e5a640[];
extern unsigned char DAT_142e5a6b8[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568b60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afea50()
{
    FUN_1414ff350(DAT_146568b60, "hkbRigidBodyRagdollControlsModifier", DAT_145b0a110, 176, 0, 0, 0, 0, DAT_142e5a640, 3, DAT_142e5a6b8, 0, 0, 4);
}
}   // namespace f4m_142afea50

// @f4 0x142afeac0
namespace f4m_142afeac0 {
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

extern hkTypeInfo DAT_146568bb0;
const void* FUN_141de6160();
void DAT_141de6130(void* object, int finishing);
void DAT_141de6150(void* object);

// src: string ("hkbRigidBodyRagdollControlsModifier" type info registration)
void InitTypeInfo_hkbRigidBodyRagdollControlsModifier()
{
    const void* vtable = FUN_141de6160();
    DAT_146568bb0.typeName = "hkbRigidBodyRagdollControlsModifier";
    DAT_146568bb0.scopedName = "!hkbRigidBodyRagdollControlsModifier";
    DAT_146568bb0.finishLoadedObject = DAT_141de6130;
    DAT_146568bb0.cleanupLoadedObject = DAT_141de6150;
    DAT_146568bb0.vtable = vtable;
    DAT_146568bb0.size = 0xb0;
}
}   // namespace f4m_142afeac0

// @f4 0x142afeb20
namespace f4m_142afeb20 {
extern unsigned char DAT_142e5a6f0[];
extern unsigned char DAT_142e5a868[];
extern unsigned char DAT_145b0a110[];
extern unsigned char DAT_146568be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142afeb20()
{
    FUN_1414ff350(DAT_146568be0, "hkbRotateCharacterModifier", DAT_145b0a110, 128, 0, 0, 0, 0, DAT_142e5a6f0, 4, DAT_142e5a868, 0, 0, 1);
}
}   // namespace f4m_142afeb20

// @f4 0x142afeb90
namespace f4m_142afeb90 {
extern const void* DAT_146568c30;
extern const void* DAT_146568c38;
extern void (*DAT_146568c40)();
extern void (*DAT_146568c48)();
extern void* DAT_146568c50;
extern unsigned __int64 DAT_146568c58;
extern char DAT_142ddd528[];
extern char DAT_142e5a920[];
void* FUN_141de61d0();
void FUN_141de61a0();
void FUN_141de61c0();

void FUN_142afeb90()
{
	void* pResult = FUN_141de61d0();
	DAT_146568c30 = DAT_142ddd528;
	DAT_146568c38 = DAT_142e5a920;
	DAT_146568c40 = FUN_141de61a0;
	DAT_146568c48 = FUN_141de61c0;
	DAT_146568c50 = pResult;
	DAT_146568c58 = 0x80;
}
}   // namespace f4m_142afeb90

// @f4 0x142afebf0
namespace f4m_142afebf0 {
extern unsigned char DAT_142e5a940[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_146568c60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afebf0()
{
    FUN_1414ff350(DAT_146568c60, "hkbRotateCharacterModifierInternalState", DAT_145b06e30, 24, 0, 0, 0, 0, DAT_142e5a940, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afebf0

// @f4 0x142afec60
namespace f4m_142afec60 {
extern const char* DAT_146568cb0;
extern const char* DAT_146568cb8;
extern void* DAT_146568cc0;
extern void* DAT_146568cc8;
extern void* DAT_146568cd0;
extern unsigned __int64 DAT_146568cd8;
void* FUN_141de6240();
void FUN_141de6210(void* apObject);
void FUN_141de6230(void* apObject);

void FUN_142afec60()
{
	void* pType = FUN_141de6240();
	DAT_146568cb0 = "hkbRotateCharacterModifierInternalState";
	DAT_146568cb8 = "!hkbRotateCharacterModifierInternalState";
	DAT_146568cc0 = FUN_141de6210;
	DAT_146568cc8 = FUN_141de6230;
	DAT_146568cd0 = pType;
	DAT_146568cd8 = 0x18;
}
}   // namespace f4m_142afec60

// @f4 0x142afecc0
namespace f4m_142afecc0 {
extern unsigned char DAT_142e5aa28[];
extern unsigned char DAT_145b0abe0[];
extern unsigned char DAT_146568ce0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afecc0()
{
    FUN_1414ff350(DAT_146568ce0, "hkbScriptCondition", DAT_145b0abe0, 24, 0, 0, 0, 0, DAT_142e5aa28, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afecc0

// @f4 0x142afed30
namespace f4m_142afed30 {
extern const char* DAT_146568d30;
extern const char* DAT_146568d38;
extern void* DAT_146568d40;
extern void* DAT_146568d48;
extern void* DAT_146568d50;
extern unsigned __int64 DAT_146568d58;
void* FUN_141de6380();
void FUN_141de6340(void* apObject);
void FUN_141de6370(void* apObject);

void FUN_142afed30()
{
	void* pType = FUN_141de6380();
	DAT_146568d30 = "hkbScriptCondition";
	DAT_146568d38 = "!hkbScriptCondition";
	DAT_146568d40 = FUN_141de6340;
	DAT_146568d48 = FUN_141de6370;
	DAT_146568d50 = pType;
	DAT_146568d58 = 0x18;
}
}   // namespace f4m_142afed30

// @f4 0x142afed90
namespace f4m_142afed90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass DAT_146568db0;
extern const hkClassMember DAT_142e5abf0[];

hkClass* FUN_1414ff350(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void FUN_142afed90()
{
    FUN_1414ff350(&DAT_146568db0,
                  "hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator",
                  nullptr, 0x18, nullptr, 0, nullptr, 0, DAT_142e5abf0, 1, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142afed90

// @f4 0x142afedf0
namespace f4m_142afedf0 {
extern unsigned char DAT_142e5ab10[];
extern unsigned char DAT_146568e00[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afedf0()
{
    FUN_1414ff350(DAT_146568e00, "hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, DAT_142e5ab10, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afedf0

// @f4 0x142afee50
namespace f4m_142afee50 {
extern unsigned char DAT_146568d60[];
extern unsigned char DAT_146568db0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void FUN_142afee50()
{
    FUN_1414ff350(DAT_146568d60, "hkBitField", DAT_146568db0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142afee50

// @f4 0x142afeeb0
namespace f4m_142afeeb0 {
extern unsigned char DAT_142e5ab40[];
extern unsigned char DAT_146568e50[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afeeb0()
{
    FUN_1414ff350(DAT_146568e50, "hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, DAT_142e5ab40, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afeeb0

// @f4 0x142afef10
namespace f4m_142afef10 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_146568ea0;
extern hkClass DAT_146568e00;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkOffsetBitField"); named like the bound hkClassInit_ siblings
void hkClassInit_hkOffsetBitField()
{
    FUN_1414ff350(&DAT_146568ea0, "hkOffsetBitField", &DAT_146568e00, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142afef10

// @f4 0x142afef70
namespace f4m_142afef70 {
extern unsigned char DAT_142e5ab90[];
extern unsigned char DAT_146568ef0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afef70()
{
    FUN_1414ff350(DAT_146568ef0, "hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, DAT_142e5ab90, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afef70

// @f4 0x142afefd0
namespace f4m_142afefd0 {
extern unsigned char DAT_142e5b070[];
extern unsigned char DAT_145b077a0[];
extern unsigned char DAT_146568f40[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142afefd0()
{
    FUN_1414ff350(DAT_146568f40, "hkbScriptGenerator", DAT_145b077a0, 208, 0, 0, 0, 0, DAT_142e5b070, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142afefd0
