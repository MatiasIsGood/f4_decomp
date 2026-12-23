// src/f4staging/f4blk_142ae0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8040
namespace f4m_142ae8040 {
extern const char* DAT_145b0ad70;
extern const char* DAT_145b0ad78;
extern void* DAT_145b0ad80;
extern void* DAT_145b0ad88;
extern void* DAT_145b0ad90;
extern unsigned __int64 DAT_145b0ad98;
void* FUN_141a68ec0();
void FUN_141a68e60(void* apObject);
void FUN_141a68eb0(void* apObject);

void FUN_142ae8040()
{
	void* pType = FUN_141a68ec0();
	DAT_145b0ad70 = "hkxMeshUserChannelInfo";
	DAT_145b0ad78 = "!hkxMesh::UserChannelInfo";
	DAT_145b0ad80 = FUN_141a68e60;
	DAT_145b0ad88 = FUN_141a68eb0;
	DAT_145b0ad90 = pType;
	DAT_145b0ad98 = 0x30;
}
}   // namespace f4m_142ae8040

// @f4 0x142ae80a0
namespace f4m_142ae80a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ae20;
extern hkClassMember const DAT_142dff2d0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaBone()
{
    FUN_1414ff350(&DAT_145b0ae20, "hkaBone", 0, 0x10, 0, 0, 0, 0, DAT_142dff2d0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae80a0

// @f4 0x142ae8100
namespace f4m_142ae8100 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ae70;
extern hkClassMember const DAT_142dff360[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableBounds"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableBounds()
{
    FUN_1414ff350(&DAT_145b0ae70, "hkbVariableBounds", 0, 8, 0, 0, 0, 0, DAT_142dff360, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8100

// @f4 0x142ae8160
namespace f4m_142ae8160 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0aec0;
extern hkClassMember const DAT_142dff330[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableValue"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableValue()
{
    FUN_1414ff350(&DAT_145b0aec0, "hkbVariableValue", 0, 4, 0, 0, 0, 0, DAT_142dff330, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8160

// @f4 0x142ae81c0
namespace f4m_142ae81c0 {
extern unsigned char DAT_142dff418[];
extern unsigned char DAT_14383e5b0[];
extern unsigned char DAT_145b0af10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae81c0()
{
    FUN_1414ff350(DAT_145b0af10, "hkbEventInfo", 0, 4, 0, 0, DAT_142dff418, 1, DAT_14383e5b0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae81c0

// @f4 0x142ae8230
namespace f4m_142ae8230 {
extern uint64_t DAT_14383e5a8;
extern uint64_t DAT_14383e5c0;

void FUN_142ae8230()
{
    DAT_14383e5c0 = DAT_14383e5a8;
}
}   // namespace f4m_142ae8230

// @f4 0x142ae8240
namespace f4m_142ae8240 {
extern unsigned char DAT_142dff470[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0af60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae8240()
{
    FUN_1414ff350(DAT_145b0af60, "hkbBehaviorGraphStringData", DAT_145b06e30, 80, 0, 0, 0, 0, DAT_142dff470, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142ae8240

// @f4 0x142ae82b0
namespace f4m_142ae82b0 {
extern const void* DAT_145b0afb0;
extern const void* DAT_145b0afb8;
extern void (*DAT_145b0afc0)();
extern void (*DAT_145b0afc8)();
extern void* DAT_145b0afd0;
extern unsigned __int64 DAT_145b0afd8;
extern char DAT_142dde9c0[];
extern char DAT_142dff510[];
void* FUN_141a6a540();
void FUN_141a6a510();
void FUN_141a6a530();

void FUN_142ae82b0()
{
	void* pResult = FUN_141a6a540();
	DAT_145b0afb0 = DAT_142dde9c0;
	DAT_145b0afb8 = DAT_142dff510;
	DAT_145b0afc0 = FUN_141a6a510;
	DAT_145b0afc8 = FUN_141a6a530;
	DAT_145b0afd0 = pResult;
	DAT_145b0afd8 = 0x50;
}
}   // namespace f4m_142ae82b0

// @f4 0x142ae8310
namespace f4m_142ae8310 {
extern char DAT_142dff570[];
extern char DAT_145b0afe0[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbBlendCurveUtils (FUN_1414ff350).
void FUN_142ae8310()
{
    FUN_1414ff350(DAT_145b0afe0, "hkbBlendCurveUtils", 0, 1, 0, 0, DAT_142dff570, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8310

// @f4 0x142ae8370
namespace f4m_142ae8370 {
extern uint64_t DAT_14383e640;
extern uint64_t DAT_14383e8e0;

void FUN_142ae8370()
{
    DAT_14383e8e0 = DAT_14383e640;
}
}   // namespace f4m_142ae8370

// @f4 0x142ae8380
namespace f4m_142ae8380 {
extern unsigned char DAT_142dff740[];
extern unsigned char DAT_14383e9a0[];
extern unsigned char DAT_145b0b080[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae8380()
{
    FUN_1414ff350(DAT_145b0b080, "hknpBodyCinfo", 0, 96, 0, 0, 0, 0, DAT_14383e9a0, 14, DAT_142dff740, 0, 0, 2);
}
}   // namespace f4m_142ae8380

// @f4 0x142ae83f0
namespace f4m_142ae83f0 {
extern uint64_t DAT_14383e640;
extern uint64_t DAT_14383eb90;

void FUN_142ae83f0()
{
    DAT_14383eb90 = DAT_14383e640;
}
}   // namespace f4m_142ae83f0

// @f4 0x142ae8400
namespace f4m_142ae8400 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass DAT_145b0b030;             // hknpBodyClass
extern const hkClassEnum DAT_142dff6a0[]; // hknpBody enums
extern hkClassMember DAT_14383e650[];     // hknpBody members
extern const char DAT_142dff6f0[];        // hknpBody defaults

// src: STRING "hknpBody" (static construction of its reflection class)
void InitHknpBodyClass()
{
    FUN_1414ff350(&DAT_145b0b030, "hknpBody", 0, 0x90, 0, 0, DAT_142dff6a0, 2, DAT_14383e650, 0x14, DAT_142dff6f0, 0,
                  0, 1);
}
}   // namespace f4m_142ae8400

// @f4 0x142ae8480
namespace f4m_142ae8480 {
extern unsigned char DAT_14383ec00[];
extern unsigned char DAT_145b0b0d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae8480()
{
    FUN_1414ff350(DAT_145b0b0d0, "hknpConstraintCinfo", 0, 24, 0, 0, 0, 0, DAT_14383ec00, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142ae8480

// @f4 0x142ae84f0
namespace f4m_142ae84f0 {
extern uint64_t DAT_14383f710;
extern uint64_t DAT_14383ec88;

void FUN_142ae84f0()
{
    DAT_14383ec88 = DAT_14383f710;
}
}   // namespace f4m_142ae84f0

// @f4 0x142ae8500
namespace f4m_142ae8500 {
extern unsigned char DAT_142dff9a0[];
extern unsigned char DAT_142dffb60[];
extern unsigned char DAT_145b0b120[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae8500()
{
    FUN_1414ff350(DAT_145b0b120, "hknpMotionCinfo", 0, 112, 0, 0, 0, 0, DAT_142dff9a0, 11, DAT_142dffb60, 0, 0, 1);
}
}   // namespace f4m_142ae8500

// @f4 0x142ae8570
namespace f4m_142ae8570 {
extern unsigned char DAT_142dffd38[];
extern unsigned char DAT_142dffd50[];
extern unsigned char DAT_145b0b170[];
extern unsigned char DAT_145b0b200[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae8570()
{
    FUN_1414ff350(DAT_145b0b170, "hkbBlenderGeneratorChild", DAT_145b0b200, 80, 0, 0, 0, 0, DAT_142dffd50, 4, DAT_142dffd38, 0, 0, 2);
}
}   // namespace f4m_142ae8570

// @f4 0x142ae85e0
namespace f4m_142ae85e0 {
extern const void* DAT_145b0b1c0;
extern const void* DAT_145b0b1c8;
extern void (*DAT_145b0b1d0)();
extern void (*DAT_145b0b1d8)();
extern void* DAT_145b0b1e0;
extern unsigned __int64 DAT_145b0b1e8;
extern char DAT_142dde4a0[];
extern char DAT_142dffdf0[];
void* FUN_141a6b6f0();
void FUN_141a6b6b0();
void FUN_141a6b6e0();

void FUN_142ae85e0()
{
	void* pResult = FUN_141a6b6f0();
	DAT_145b0b1c0 = DAT_142dde4a0;
	DAT_145b0b1c8 = DAT_142dffdf0;
	DAT_145b0b1d0 = FUN_141a6b6b0;
	DAT_145b0b1d8 = FUN_141a6b6e0;
	DAT_145b0b1e0 = pResult;
	DAT_145b0b1e8 = 0x50;
}
}   // namespace f4m_142ae85e0

// @f4 0x142ae8640
namespace f4m_142ae8640 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b200;
extern const hkClass DAT_145b06e30;
extern hkClassMember const DAT_142e00500[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBindable"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBindable()
{
    FUN_1414ff350(&DAT_145b0b200, "hkbBindable", &DAT_145b06e30, 0x30, 0, 0, 0, 0, DAT_142e00500, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8640

// @f4 0x142ae8710
namespace f4m_142ae8710 {
extern unsigned char DAT_142e00b88[];
extern unsigned char DAT_145b0b290[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8710()
{
    FUN_1414ff350(DAT_145b0b290, "hkUFloat8", 0, 1, 0, 0, 0, 0, DAT_142e00b88, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8710

// @f4 0x142ae8770
namespace f4m_142ae8770 {
extern char DAT_142e00bf0[];
extern char DAT_145b06e30[];
extern char DAT_145b0b2e0[];
void FUN_1414ff350(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hknpSurfaceVelocity (FUN_1414ff350).
void FUN_142ae8770()
{
    FUN_1414ff350(DAT_145b0b2e0, "hknpSurfaceVelocity", DAT_145b06e30, 0x10, 0, 0, DAT_142e00bf0, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8770

// @f4 0x142ae87d0
namespace f4m_142ae87d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b0b330[];
extern const char DAT_142e00ea8[];
extern unsigned char DAT_145b0b470[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae87d0()
{
    FUN_1414ff350(DAT_145b0b330, DAT_142e00ea8, DAT_145b0b470, 0x18,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae87d0

// @f4 0x142ae8830
namespace f4m_142ae8830 {
extern unsigned char DAT_145b0b380[];
extern unsigned char DAT_145b0b4c0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae8830()
{
    FUN_1414ff350(DAT_145b0b380, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16", DAT_145b0b4c0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8830

// @f4 0x142ae8890
namespace f4m_142ae8890 {
extern unsigned char DAT_145b0b3d0[];
extern unsigned char DAT_145b0b510[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae8890()
{
    FUN_1414ff350(DAT_145b0b3d0, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint", DAT_145b0b510, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8890

// @f4 0x142ae88f0
namespace f4m_142ae88f0 {
extern unsigned char DAT_145b0b420[];
extern unsigned char DAT_145b0b560[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae88f0()
{
    FUN_1414ff350(DAT_145b0b420, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong", DAT_145b0b560, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae88f0

// @f4 0x142ae8950
namespace f4m_142ae8950 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142e00d60[];
extern unsigned char DAT_142e01100[];
extern unsigned char DAT_145b0b470[];
extern unsigned char DAT_145b0bf60[];

void FUN_1414ff350(void* registry, void* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae8950()
{
    FUN_1414ff350(DAT_145b0b470, DAT_142e01100, DAT_145b0bf60, 24,
                  0, 0, 0, 0, DAT_142e00d60, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8950

// @f4 0x142ae89c0
namespace f4m_142ae89c0 {
// Static initializer of the Havok class description for the 16-bit-codec anisotropic dynamic tree storage
// (24 bytes, two members, derived from the class at DAT_145b0bf60).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void FUN_1414ff350(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t unk00;  // 00
};

extern hkClass DAT_145b0b4c0;
extern const hkClass DAT_145b0bf60;            // parent class
extern const hkClassMember DAT_142e00db0[2];   // declared members

void FUN_142ae89c0()
{
	DAT_145b0b4c0.FUN_1414ff350("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16",
	                            &DAT_145b0bf60, 0x18, 0, 0, 0, 0, DAT_142e00db0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae89c0

// @f4 0x142ae8a30
namespace f4m_142ae8a30 {
extern unsigned char DAT_142e00e00[];
extern unsigned char DAT_145b0b510[];
extern unsigned char DAT_145b0bf60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8a30()
{
    FUN_1414ff350(DAT_145b0b510, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint", DAT_145b0bf60, 24, 0, 0, 0, 0, DAT_142e00e00, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8a30

// @f4 0x142ae8aa0
namespace f4m_142ae8aa0 {
extern unsigned char DAT_142e00e50[];
extern unsigned char DAT_145b0b560[];
extern unsigned char DAT_145b0bf60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8aa0()
{
    FUN_1414ff350(DAT_145b0b560, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong", DAT_145b0bf60, 24, 0, 0, 0, 0, DAT_142e00e50, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8aa0

// @f4 0x142ae8b10
namespace f4m_142ae8b10 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b5b0;
extern const hkClass DAT_145b0b330;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage16()
{
    FUN_1414ff350(&DAT_145b0b5b0, "hkcdDynamicTreeDynamicStorage16", &DAT_145b0b330, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8b10

// @f4 0x142ae8b70
namespace f4m_142ae8b70 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b600;
extern const hkClass DAT_145b0b3d0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage32()
{
    FUN_1414ff350(&DAT_145b0b600, "hkcdDynamicTreeDynamicStorage32", &DAT_145b0b3d0, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8b70

// @f4 0x142ae8bd0
namespace f4m_142ae8bd0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b650;
extern const hkClass DAT_145b0b380;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorageInt16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorageInt16()
{
    FUN_1414ff350(&DAT_145b0b650, "hkcdDynamicTreeDynamicStorageInt16", &DAT_145b0b380, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8bd0

// @f4 0x142ae8c30
namespace f4m_142ae8c30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void FUN_1414ff350(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass DAT_145b0b6a0; // hkcdDynamicTreeDynamicStoragePtrClass
extern hkClass DAT_145b0b420; // its parent class

// src: STRING "hkcdDynamicTreeDynamicStoragePtr" (static construction of its reflection class)
void InitHkcdDynamicTreeDynamicStoragePtrClass()
{
    FUN_1414ff350(&DAT_145b0b6a0, "hkcdDynamicTreeDynamicStoragePtr", &DAT_145b0b420, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                  0);
}
}   // namespace f4m_142ae8c30

// @f4 0x142ae8c90
namespace f4m_142ae8c90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b6f0;
extern const hkClass DAT_145b0b920;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage32()
{
    FUN_1414ff350(&DAT_145b0b6f0, "hkcdStaticTreeDynamicStorage32", &DAT_145b0b920, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8c90

// @f4 0x142ae8cf0
namespace f4m_142ae8cf0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b740;
extern const hkClass DAT_145b0b830;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage4()
{
    FUN_1414ff350(&DAT_145b0b740, "hkcdStaticTreeDynamicStorage4", &DAT_145b0b830, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8cf0

// @f4 0x142ae8d50
namespace f4m_142ae8d50 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b790;
extern const hkClass DAT_145b0b880;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage5()
{
    FUN_1414ff350(&DAT_145b0b790, "hkcdStaticTreeDynamicStorage5", &DAT_145b0b880, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8d50

// @f4 0x142ae8db0
namespace f4m_142ae8db0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0b7e0;
extern const hkClass DAT_145b0b8d0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage6()
{
    FUN_1414ff350(&DAT_145b0b7e0, "hkcdStaticTreeDynamicStorage6", &DAT_145b0b8d0, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8db0

// @f4 0x142ae8e10
namespace f4m_142ae8e10 {
extern unsigned char DAT_142e01660[];
extern unsigned char DAT_145b0b830[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8e10()
{
    FUN_1414ff350(DAT_145b0b830, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4", 0, 16, 0, 0, 0, 0, DAT_142e01660, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8e10

// @f4 0x142ae8e70
namespace f4m_142ae8e70 {
extern unsigned char DAT_142e01688[];
extern unsigned char DAT_145b0b880[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8e70()
{
    FUN_1414ff350(DAT_145b0b880, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5", 0, 16, 0, 0, 0, 0, DAT_142e01688, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8e70

// @f4 0x142ae8ed0
namespace f4m_142ae8ed0 {
// FUN_142ae8ed0: static initialiser for the reflection class record of DAT_142e01920.

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char DAT_142e016b0[];
extern const char DAT_142e01920[];
extern hkClassRecord DAT_145b0b8d0;

void FUN_1414ff350(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void FUN_142ae8ed0()
{
    FUN_1414ff350(&DAT_145b0b8d0, DAT_142e01920, 0, 0x10, 0, 0, 0, 0, DAT_142e016b0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8ed0

// @f4 0x142ae8f30
namespace f4m_142ae8f30 {
extern unsigned char DAT_142e016d8[];
extern unsigned char DAT_145b0b920[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae8f30()
{
    FUN_1414ff350(DAT_145b0b920, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw", 0, 16, 0, 0, 0, 0, DAT_142e016d8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8f30

// @f4 0x142ae8f90
namespace f4m_142ae8f90 {
extern unsigned char DAT_142e01b60[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0b980[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae8f90()
{
    FUN_1414ff350(DAT_145b0b980, "hkxMeshSection", DAT_145b06e30, 112, 0, 0, 0, 0, DAT_142e01b60, 7, 0, 0, 0, 5);
}
}   // namespace f4m_142ae8f90
