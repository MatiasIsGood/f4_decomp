// src/f4staging/f4blk_142ae0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3010
namespace f4m_142ae3010 {
extern unsigned char DAT_145b07b60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae3010()
{
    FUN_1414ff350(DAT_145b07b60, "hkArrayStreamWriter", 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3010

// @f4 0x142ae3070
namespace f4m_142ae3070 {
extern unsigned char DAT_143833a60[];
extern bool DAT_143833a88;

void FUN_142936bcc(void (*)());
void FUN_142bfcaf0();
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142ae3070()
{
    InitializeCriticalSection(DAT_143833a60);
    DAT_143833a88 = true;
    FUN_142936bcc(FUN_142bfcaf0);
}
}   // namespace f4m_142ae3070

// @f4 0x142ae30a0
namespace f4m_142ae30a0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143833b30;
    extern float DAT_143833b20;
}

void FUN_142ae30a0() {
    void* temp = DAT_145b06c80;
    DAT_143833b30 = temp;
    DAT_145b06c80 = (void*)&DAT_143833b20;
}
}   // namespace f4m_142ae30a0

// @f4 0x142ae30c0
namespace f4m_142ae30c0 {
extern uint32_t DAT_145b07bd4;
extern uint32_t DAT_142bfcb10;

void FUN_142936bcc(uint32_t* key);

void FUN_142ae30c0()
{
    uint32_t key = TlsAlloc();
    DAT_145b07bd4 = key;
    FUN_142936bcc(&DAT_142bfcb10);
}
}   // namespace f4m_142ae30c0

// @f4 0x142ae30e0
namespace f4m_142ae30e0 {
extern unsigned char DAT_145b07be0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae30e0()
{
    FUN_1414ff350(DAT_145b07be0, "hkBaseObject", 0, 8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae30e0

// @f4 0x142ae3140
namespace f4m_142ae3140 {
extern unsigned char DAT_142dd72b0[];
extern unsigned char DAT_145b07c30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae3140()
{
    FUN_1414ff350(DAT_145b07c30, "hknpSparseCompactMapunsignedshort", 0, 40, 0, 0, 0, 0, DAT_142dd72b0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3140

// @f4 0x142ae31a0
namespace f4m_142ae31a0 {
extern void* DAT_143834510;
extern void* DAT_143834518;
extern void* DAT_1438345b8;
extern void* DAT_1438345e0;
extern void* DAT_143834630;

void* FUN_142ae31a0()
{
    DAT_1438345b8 = DAT_143834518;
    DAT_1438345e0 = DAT_143834518;
    DAT_143834630 = DAT_143834510;
    return DAT_143834510;
}
}   // namespace f4m_142ae31a0

// @f4 0x142ae31d0
namespace f4m_142ae31d0 {
extern unsigned char DAT_142dd78b0[];
extern unsigned char DAT_143834530[];
extern unsigned char DAT_145b07c80[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae31d0()
{
    FUN_1414ff350(DAT_145b07c80, "hkClassMember", 0, 40, 0, 0, DAT_142dd78b0, 3, DAT_143834530, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142ae31d0

// @f4 0x142ae3240
namespace f4m_142ae3240 {
extern uint64_t DAT_1438346d0;
extern uint64_t DAT_143834768;

void FUN_142ae3240()
{
    DAT_143834768 = DAT_1438346d0;
}
}   // namespace f4m_142ae3240

// @f4 0x142ae3250
namespace f4m_142ae3250 {
extern unsigned char DAT_142dd7d70[];
extern unsigned char DAT_1438346e0[];
extern unsigned char DAT_145b07d20[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae3250()
{
    FUN_1414ff350(DAT_145b07d20, "hkClassEnum", 0, 40, 0, 0, DAT_142dd7d70, 1, DAT_1438346e0, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3250

// @f4 0x142ae32c0
namespace f4m_142ae32c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dd7d10[];
extern unsigned char DAT_145b07cd0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae32c0()
{
    FUN_1414ff350(DAT_145b07cd0, "hkClassEnumItem", 0, 16,
                  0, 0, 0, 0, DAT_142dd7d10, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae32c0

// @f4 0x142ae3320
namespace f4m_142ae3320 {
extern uint64_t DAT_1438347e0;
extern uint64_t DAT_143834940;

void FUN_142ae3320()
{
    DAT_143834940 = DAT_1438347e0;
}
}   // namespace f4m_142ae3320

// @f4 0x142ae3330
namespace f4m_142ae3330 {
extern unsigned char DAT_142dd7e20[];
extern unsigned char DAT_1438347f0[];
extern unsigned char DAT_145b07d70[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae3330()
{
    FUN_1414ff350(DAT_145b07d70, "hkClass", 0, 80, 0, 0, DAT_142dd7e20, 2, DAT_1438347f0, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142ae3330

// @f4 0x142ae33a0
namespace f4m_142ae33a0 {
extern unsigned char DAT_142dd80a0[];
extern unsigned char DAT_145b07dc0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae33a0()
{
    FUN_1414ff350(DAT_145b07dc0, "hkPackfileHeader", 0, 64, 0, 0, 0, 0, DAT_142dd80a0, 13, 0, 0, 0, 2);
}
}   // namespace f4m_142ae33a0

// @f4 0x142ae3410
namespace f4m_142ae3410 {
extern unsigned char DAT_142dd83c0[];
extern unsigned char DAT_145b07e10[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae3410()
{
    FUN_1414ff350(DAT_145b07e10, "hkPackfileSectionHeader", 0, 64, 0, 0, 0, 0, DAT_142dd83c0, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142ae3410

// @f4 0x142ae3480
namespace f4m_142ae3480 {
void DAT_142bfcb20();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1438382d0 is statically initialised with the IConvexOverlapImpl vtable)
// Registers the exit-time destructor of that IConvexOverlapImpl object.
int RegisterExitDestructor_IConvexOverlapImpl()
{
    return FUN_142936bcc(DAT_142bfcb20);
}
}   // namespace f4m_142ae3480

// @f4 0x142ae3490
namespace f4m_142ae3490 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b07eb0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae3490()
{
    FUN_1414ff350(DAT_145b07eb0, "hkbEventPayload", DAT_145b06e30, 16,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3490

// @f4 0x142ae34f0
namespace f4m_142ae34f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b07f30;
extern const hkClass DAT_145b07eb0;
extern hkClassMember const DAT_142de1988[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventPayloadList"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventPayloadList()
{
    FUN_1414ff350(&DAT_145b07f30, "hkbEventPayloadList", &DAT_145b07eb0, 0x20, 0, 0,
                  0, 0, DAT_142de1988, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae34f0

// @f4 0x142ae3560
namespace f4m_142ae3560 {
extern const char* DAT_145b07f80;
extern const char* DAT_145b07f88;
extern void* DAT_145b07f90;
extern void* DAT_145b07f98;
extern void* DAT_145b07fa0;
extern unsigned __int64 DAT_145b07fa8;
void* FUN_141986150();
void FUN_141986120(void* apObject);
void FUN_141986140(void* apObject);

void FUN_142ae3560()
{
	void* pType = FUN_141986150();
	DAT_145b07f80 = "hkbEventPayloadList";
	DAT_145b07f88 = "!hkbEventPayloadList";
	DAT_145b07f90 = FUN_141986120;
	DAT_145b07f98 = FUN_141986140;
	DAT_145b07fa0 = pType;
	DAT_145b07fa8 = 0x20;
}
}   // namespace f4m_142ae3560

// @f4 0x142ae35c0
namespace f4m_142ae35c0 {
void FUN_141986100(void* object);
void FUN_1419860e0(void* object);
void* FUN_141986110();

struct TypeInfo_142ae35c0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142ae35c0 DAT_145b07f00;

// Registers the Havok type info for hkbEventPayload (src: STRING "hkbEventPayload").
void FUN_142ae35c0()
{
    void* classInfo = FUN_141986110();
    DAT_145b07f00.name = "hkbEventPayload";
    DAT_145b07f00.scopedName = "!hkbEventPayload";
    DAT_145b07f00.finishLoaded = FUN_1419860e0;
    DAT_145b07f00.cleanupLoaded = FUN_141986100;
    DAT_145b07f00.classInfo = classInfo;
    DAT_145b07f00.size = 0x10;
}
}   // namespace f4m_142ae35c0

// @f4 0x142ae3620
namespace f4m_142ae3620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b07fb0;
extern const hkClass DAT_145b07eb0;
extern hkClassMember const DAT_142de19e0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntEventPayload()
{
    FUN_1414ff350(&DAT_145b07fb0, "hkbIntEventPayload", &DAT_145b07eb0, 0x18, 0, 0,
                  0, 0, DAT_142de19e0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3620

// @f4 0x142ae3690
namespace f4m_142ae3690 {
extern const char* DAT_145b08000;
extern const char* DAT_145b08008;
extern void* DAT_145b08010;
extern void* DAT_145b08018;
extern void* DAT_145b08020;
extern unsigned __int64 DAT_145b08028;
void* FUN_141986190();
void FUN_141986160(void* apObject);
void FUN_141986180(void* apObject);

void FUN_142ae3690()
{
	void* pType = FUN_141986190();
	DAT_145b08000 = "hkbIntEventPayload";
	DAT_145b08008 = "!hkbIntEventPayload";
	DAT_145b08010 = FUN_141986160;
	DAT_145b08018 = FUN_141986180;
	DAT_145b08020 = pType;
	DAT_145b08028 = 0x18;
}
}   // namespace f4m_142ae3690

// @f4 0x142ae36f0
namespace f4m_142ae36f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08030;
extern const hkClass DAT_145b07eb0;
extern hkClassMember const DAT_142de1a38[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedEventPayload()
{
    FUN_1414ff350(&DAT_145b08030, "hkbNamedEventPayload", &DAT_145b07eb0, 0x18, 0, 0,
                  0, 0, DAT_142de1a38, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae36f0

// @f4 0x142ae3760
namespace f4m_142ae3760 {
struct hkbNamedEventPayload
{
    const void* vtable;
    uint16_t memorySizeAndFlags;
    int16_t referenceCount;
    const char* name;
};


const void* FUN_1419861e0();
void FUN_1419861a0(hkbNamedEventPayload* payload, int finishing);
void FUN_1419861d0(hkbNamedEventPayload* payload);

extern const char* DAT_145b08080;
extern const char* DAT_145b08088;
extern void (*DAT_145b08090)(hkbNamedEventPayload*, int);
extern void (*DAT_145b08098)(hkbNamedEventPayload*);
extern const void* DAT_145b080a0;
extern size_t DAT_145b080a8;

void FUN_142ae3760()
{
    const void* payloadVtable = FUN_1419861e0();
    DAT_145b08080 = "hkbNamedEventPayload";
    DAT_145b08088 = "!hkbNamedEventPayload";
    DAT_145b08090 = FUN_1419861a0;
    DAT_145b08098 = FUN_1419861d0;
    DAT_145b080a0 = payloadVtable;
    DAT_145b080a8 = sizeof(hkbNamedEventPayload);
}
}   // namespace f4m_142ae3760

// @f4 0x142ae37c0
namespace f4m_142ae37c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b080b0;
extern const hkClass DAT_145b08030;
extern hkClassMember const DAT_142de1a90[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedIntEventPayload()
{
    FUN_1414ff350(&DAT_145b080b0, "hkbNamedIntEventPayload", &DAT_145b08030, 0x20, 0, 0,
                  0, 0, DAT_142de1a90, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae37c0

// @f4 0x142ae3830
namespace f4m_142ae3830 {
extern const char* DAT_145b08100;
extern const char* DAT_145b08108;
extern void* DAT_145b08110;
extern void* DAT_145b08118;
extern void* DAT_145b08120;
extern unsigned __int64 DAT_145b08128;
void* FUN_141986260();
void FUN_141986210(void* apObject);
void FUN_141986250(void* apObject);

void FUN_142ae3830()
{
	void* pType = FUN_141986260();
	DAT_145b08100 = "hkbNamedIntEventPayload";
	DAT_145b08108 = "!hkbNamedIntEventPayload";
	DAT_145b08110 = FUN_141986210;
	DAT_145b08118 = FUN_141986250;
	DAT_145b08120 = pType;
	DAT_145b08128 = 0x20;
}
}   // namespace f4m_142ae3830

// @f4 0x142ae3890
namespace f4m_142ae3890 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08130;
extern const hkClass DAT_145b08030;
extern hkClassMember const DAT_142de1ae8[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedRealEventPayload()
{
    FUN_1414ff350(&DAT_145b08130, "hkbNamedRealEventPayload", &DAT_145b08030, 0x20, 0, 0,
                  0, 0, DAT_142de1ae8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3890

// @f4 0x142ae3900
namespace f4m_142ae3900 {
extern const char* DAT_145b08180;
extern const char* DAT_145b08188;
extern void* DAT_145b08190;
extern void* DAT_145b08198;
extern void* DAT_145b081a0;
extern unsigned __int64 DAT_145b081a8;
void* FUN_1419862e0();
void FUN_141986290(void* apObject);
void FUN_1419862d0(void* apObject);

void FUN_142ae3900()
{
	void* pType = FUN_1419862e0();
	DAT_145b08180 = "hkbNamedRealEventPayload";
	DAT_145b08188 = "!hkbNamedRealEventPayload";
	DAT_145b08190 = FUN_141986290;
	DAT_145b08198 = FUN_1419862d0;
	DAT_145b081a0 = pType;
	DAT_145b081a8 = 0x20;
}
}   // namespace f4m_142ae3900

// @f4 0x142ae3960
namespace f4m_142ae3960 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b081b0;
extern const hkClass DAT_145b08030;
extern hkClassMember const DAT_142de1880[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedStringEventPayload()
{
    FUN_1414ff350(&DAT_145b081b0, "hkbNamedStringEventPayload", &DAT_145b08030, 0x20, 0, 0,
                  0, 0, DAT_142de1880, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3960

// @f4 0x142ae39d0
namespace f4m_142ae39d0 {
extern const char* DAT_145b08200;
extern const char* DAT_145b08208;
extern void* DAT_145b08210;
extern void* DAT_145b08218;
extern void* DAT_145b08220;
extern unsigned __int64 DAT_145b08228;
void* FUN_141986370();
void FUN_141986310(void* apObject);
void FUN_141986360(void* apObject);

void FUN_142ae39d0()
{
	void* pType = FUN_141986370();
	DAT_145b08200 = "hkbNamedStringEventPayload";
	DAT_145b08208 = "!hkbNamedStringEventPayload";
	DAT_145b08210 = FUN_141986310;
	DAT_145b08218 = FUN_141986360;
	DAT_145b08220 = pType;
	DAT_145b08228 = 0x20;
}
}   // namespace f4m_142ae39d0

// @f4 0x142ae3a30
namespace f4m_142ae3a30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08230;
extern const hkClass DAT_145b07eb0;
extern hkClassMember const DAT_142de18d8[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealEventPayload()
{
    FUN_1414ff350(&DAT_145b08230, "hkbRealEventPayload", &DAT_145b07eb0, 0x18, 0, 0,
                  0, 0, DAT_142de18d8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3a30

// @f4 0x142ae3aa0
namespace f4m_142ae3aa0 {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry DAT_145b08280;
// Returns the hkClass of hkbRealEventPayload.
void* FUN_1419863f0();
void DAT_1419863c0(void* object);
void DAT_1419863e0(void* object);

// src: string "hkbRealEventPayload" - static initializer of its class entry.
void FUN_142ae3aa0()
{
    void* classInfo = FUN_1419863f0();
    DAT_145b08280.name = "hkbRealEventPayload";
    DAT_145b08280.scopedName = "!hkbRealEventPayload";
    DAT_145b08280.finishFunction = DAT_1419863c0;
    DAT_145b08280.cleanupFunction = DAT_1419863e0;
    DAT_145b08280.classInfo = classInfo;
    DAT_145b08280.size = 0x18;
}
}   // namespace f4m_142ae3aa0

// @f4 0x142ae3b00
namespace f4m_142ae3b00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b082b0;
extern const hkClass DAT_145b07eb0;
extern hkClassMember const DAT_142de1930[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStringEventPayload()
{
    FUN_1414ff350(&DAT_145b082b0, "hkbStringEventPayload", &DAT_145b07eb0, 0x18, 0, 0,
                  0, 0, DAT_142de1930, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3b00

// @f4 0x142ae3b70
namespace f4m_142ae3b70 {
extern const char* DAT_145b08300;
extern const char* DAT_145b08308;
extern void* DAT_145b08310;
extern void* DAT_145b08318;
extern void* DAT_145b08320;
extern unsigned __int64 DAT_145b08328;
void* FUN_141986440();
void FUN_141986400(void* apObject);
void FUN_141986430(void* apObject);

void FUN_142ae3b70()
{
	void* pType = FUN_141986440();
	DAT_145b08300 = "hkbStringEventPayload";
	DAT_145b08308 = "!hkbStringEventPayload";
	DAT_145b08310 = FUN_141986400;
	DAT_145b08318 = FUN_141986430;
	DAT_145b08320 = pType;
	DAT_145b08328 = 0x18;
}
}   // namespace f4m_142ae3b70

// @f4 0x142ae3bd0
namespace f4m_142ae3bd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de2510[];
extern unsigned char DAT_145b08330[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae3bd0()
{
    FUN_1414ff350(DAT_145b08330, "hkAabb", 0, 32,
                  0, 0, 0, 0, DAT_142de2510, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3bd0

// @f4 0x142ae3c30
namespace f4m_142ae3c30 {
extern unsigned char DAT_142de2560[];
extern unsigned char DAT_145b08380[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae3c30()
{
    FUN_1414ff350(DAT_145b08380, "hkAabbUint32", 0, 32, 0, 0, 0, 0, DAT_142de2560, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3c30

// @f4 0x142ae3c90
namespace f4m_142ae3c90 {
extern unsigned char DAT_142de26f0[];
extern unsigned char DAT_142de2720[];
extern unsigned char DAT_145b083d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae3c90()
{
    FUN_1414ff350(DAT_145b083d0, "hknpShapeSignals", 0, 16, 0, 0, DAT_142de26f0, 1, DAT_142de2720, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3c90

// @f4 0x142ae3d00
namespace f4m_142ae3d00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de2840[];
extern char DAT_142de2950[];
extern unsigned char DAT_145b08420[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae3d00()
{
    FUN_1414ff350(DAT_145b08420, DAT_142de2950, 0, 24,
                  0, 0, 0, 0, DAT_142de2840, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3d00

// @f4 0x142ae3d60
namespace f4m_142ae3d60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08470;
extern hkClassMember const DAT_142de2900[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations"); named like the bound hkClassInit_ siblings
void hkClassInit_hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations()
{
    FUN_1414ff350(&DAT_145b08470, "hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations", 0, 24, 0, 0, 0, 0, DAT_142de2900, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3d60

// @f4 0x142ae3dc0
namespace f4m_142ae3dc0 {
extern char DAT_145b084c0;
extern char DAT_142de2ae0;
extern char DAT_142de2890;

extern void FUN_1414ff350(
    void*, void*, int, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void FUN_142ae3dc0()
{
    FUN_1414ff350(
        &DAT_145b084c0,
        &DAT_142de2ae0,
        0,
        0x18,
        0,
        0,
        0,
        0,
        &DAT_142de2890,
        2,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142ae3dc0

// @f4 0x142ae3e20
namespace f4m_142ae3e20 {
extern unsigned char DAT_145b08510[];
extern unsigned char DAT_145b07be0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae3e20()
{
    FUN_1414ff350(DAT_145b08510, "hknpShapeKeyMask", DAT_145b07be0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3e20

// @f4 0x142ae3e80
namespace f4m_142ae3e80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142de2c10[];
extern unsigned char DAT_143838d00[];
extern unsigned char DAT_145b08560[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae3e80()
{
    FUN_1414ff350(DAT_145b08560, "hkArrayTypeAttribute", 0, 1,
                  0, 0, DAT_142de2c10, 1, DAT_143838d00, 1,
                  0, 0, 0, 0);
}
}   // namespace f4m_142ae3e80

// @f4 0x142ae3ef0
namespace f4m_142ae3ef0 {
extern uint64_t DAT_143838cd0;
extern uint64_t DAT_143838d10;

void FUN_142ae3ef0()
{
    DAT_143838d10 = DAT_143838cd0;
}
}   // namespace f4m_142ae3ef0

// @f4 0x142ae3f00
namespace f4m_142ae3f00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern char DAT_145b085b0[];             // hkDataObjectTypeAttributeClass
extern const hkClassMember DAT_142de2c38[]; // hkDataObjectTypeAttribute class members

void FUN_1414ff350(void* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, int describedVersion);

// src: STRING "hkDataObjectTypeAttribute" (dynamic initializer of its hkClass reflection object)
void InitHkDataObjectTypeAttributeClass()
{
    FUN_1414ff350(DAT_145b085b0, "hkDataObjectTypeAttribute", 0, 8, 0, 0, 0, 0, DAT_142de2c38, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3f00

// @f4 0x142ae3f60
namespace f4m_142ae3f60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08600;
extern hkClassMember const DAT_142de2c60[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDescriptionAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDescriptionAttribute()
{
    FUN_1414ff350(&DAT_145b08600, "hkDescriptionAttribute", 0, 8, 0, 0, 0, 0, DAT_142de2c60, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3f60

// @f4 0x142ae3fc0
namespace f4m_142ae3fc0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b08650;
extern hkClassMember const DAT_142de2c88[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDocumentationAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDocumentationAttribute()
{
    FUN_1414ff350(&DAT_145b08650, "hkDocumentationAttribute", 0, 8, 0, 0, 0, 0, DAT_142de2c88, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3fc0
