// src/f4staging/f4blk_142ae0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7400
namespace f4m_142ae7400 {
extern unsigned char DAT_145b0a4b0[];
void FUN_141a02d80(void*);

void FUN_142ae7400()
{
    FUN_141a02d80(DAT_145b0a4b0);
}
}   // namespace f4m_142ae7400

// @f4 0x142ae7410
namespace f4m_142ae7410 {
extern void* DAT_14383d760;
extern void* DAT_14383d768;
extern void* DAT_14383d770;
extern void* DAT_14383d808;
extern void* DAT_14383d8d0;
extern void* DAT_14383d8f8;
extern void* DAT_14383d998;

void* FUN_142ae7410()
{
    DAT_14383d808 = DAT_14383d770;
    DAT_14383d8d0 = DAT_14383d760;
    DAT_14383d8f8 = DAT_14383d760;
    DAT_14383d998 = DAT_14383d768;
    return DAT_14383d768;
}
}   // namespace f4m_142ae7410

// @f4 0x142ae7450
namespace f4m_142ae7450 {
extern unsigned char DAT_142dfce50[];
extern unsigned char DAT_14383d780[];
extern unsigned char DAT_145b0a510[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae7450()
{
    FUN_1414ff350(DAT_145b0a510, "hknpMaterial", 0, 80, 0, 0, DAT_142dfce50, 3, DAT_14383d780, 22, 0, 0, 0, 1);
}
}   // namespace f4m_142ae7450

// @f4 0x142ae74c0
namespace f4m_142ae74c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a560;
extern hkClassMember const DAT_142dfcef0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hknpMaterialDescriptor"); named like the bound hkClassInit_ siblings
void hkClassInit_hknpMaterialDescriptor()
{
    FUN_1414ff350(&DAT_145b0a560, "hknpMaterialDescriptor", 0, 0x18, 0, 0, 0, 0, DAT_142dfcef0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae74c0

// @f4 0x142ae7520
namespace f4m_142ae7520 {
extern unsigned char DAT_142dfcec8[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0a5b0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae7520()
{
    FUN_1414ff350(DAT_145b0a5b0, "hknpRefMaterial", DAT_145b06e30, 96, 0, 0, 0, 0, DAT_142dfcec8, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7520

// @f4 0x142ae7590
namespace f4m_142ae7590 {
extern const char* DAT_145b0a600;
extern const char* DAT_145b0a608;
extern void* DAT_145b0a610;
extern void* DAT_145b0a618;
extern void* DAT_145b0a620;
extern unsigned __int64 DAT_145b0a628;
void* FUN_141a5e560();
void FUN_141a5e530(void* apObject);
void FUN_141a5e550(void* apObject);

void FUN_142ae7590()
{
	void* pType = FUN_141a5e560();
	DAT_145b0a600 = "hknpRefMaterial";
	DAT_145b0a608 = "!hknpRefMaterial";
	DAT_145b0a610 = FUN_141a5e530;
	DAT_145b0a618 = FUN_141a5e550;
	DAT_145b0a620 = pType;
	DAT_145b0a628 = 0x60;
}
}   // namespace f4m_142ae7590

// @f4 0x142ae75f0
namespace f4m_142ae75f0 {
extern unsigned char DAT_142dfd380[];
extern unsigned char DAT_142dfd400[];
extern unsigned char DAT_14383db70[];
extern unsigned char DAT_145b0a630[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void FUN_142ae75f0()
{
    FUN_1414ff350(DAT_145b0a630, "hknpMotionProperties", 0, 64, 0, 0, DAT_142dfd380, 3, DAT_14383db70, 20, DAT_142dfd400, 0, 0, 3);
}
}   // namespace f4m_142ae75f0

// @f4 0x142ae7670
namespace f4m_142ae7670 {
extern uint64_t DAT_14383db50;
extern uint64_t DAT_14383dba8;

void FUN_142ae7670()
{
    DAT_14383dba8 = DAT_14383db50;
}
}   // namespace f4m_142ae7670

// @f4 0x142ae7680
namespace f4m_142ae7680 {
extern unsigned char DAT_142dfd7e0[];
extern unsigned char DAT_142dfd940[];
extern unsigned char DAT_145b0a680[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae7680()
{
    FUN_1414ff350(DAT_145b0a680, "hknpShapeInstance", 0, 128, 0, 0, DAT_142dfd940, 1, DAT_142dfd7e0, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142ae7680

// @f4 0x142ae76f0
namespace f4m_142ae76f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a6d0;
extern const hkClass DAT_145b0a810;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree32Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree32Storage()
{
    FUN_1414ff350(&DAT_145b0a6d0, "hkcdDynamicTreeDefaultTree32Storage", &DAT_145b0a810, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae76f0

// @f4 0x142ae7750
namespace f4m_142ae7750 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a720;
extern const hkClass DAT_145b0a860;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree48Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree48Storage()
{
    FUN_1414ff350(&DAT_145b0a720, "hkcdDynamicTreeDefaultTree48Storage", &DAT_145b0a860, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7750

// @f4 0x142ae77b0
namespace f4m_142ae77b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a770;
extern const hkClass DAT_145b0a8b0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreeInt16Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreeInt16Storage()
{
    FUN_1414ff350(&DAT_145b0a770, "hkcdDynamicTreeDefaultTreeInt16Storage", &DAT_145b0a8b0, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae77b0

// @f4 0x142ae7810
namespace f4m_142ae7810 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a7c0;
extern const hkClass DAT_145b0a900;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreePtrStorage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreePtrStorage()
{
    FUN_1414ff350(&DAT_145b0a7c0, "hkcdDynamicTreeDefaultTreePtrStorage", &DAT_145b0a900, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7810

// @f4 0x142ae7870
namespace f4m_142ae7870 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b0a810[];
extern const char DAT_142dfdf38[];
extern unsigned char DAT_145b0b5b0[];
extern unsigned char DAT_142dfdb80[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae7870()
{
    FUN_1414ff350(DAT_145b0a810, DAT_142dfdf38, DAT_145b0b5b0, 40,
                  0, 0, 0, 0, DAT_142dfdb80, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7870

// @f4 0x142ae78e0
namespace f4m_142ae78e0 {
extern unsigned char DAT_142dfdc00[];
extern unsigned char DAT_145b0a860[];
extern unsigned char DAT_145b0b600[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae78e0()
{
    FUN_1414ff350(DAT_145b0a860, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32", DAT_145b0b600, 40, 0, 0, 0, 0, DAT_142dfdc00, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae78e0

// @f4 0x142ae7950
namespace f4m_142ae7950 {
extern unsigned char DAT_142dfdc80[];
extern unsigned char DAT_145b0a8b0[];
extern unsigned char DAT_145b0b650[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae7950()
{
    FUN_1414ff350(DAT_145b0a8b0, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16", DAT_145b0b650, 40, 0, 0, 0, 0, DAT_142dfdc80, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7950

// @f4 0x142ae79c0
namespace f4m_142ae79c0 {
extern unsigned char DAT_142dfdd00[];
extern unsigned char DAT_145b0a900[];
extern unsigned char DAT_145b0b6a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae79c0()
{
    FUN_1414ff350(DAT_145b0a900, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr", DAT_145b0b6a0, 40, 0, 0, 0, 0, DAT_142dfdd00, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae79c0

// @f4 0x142ae7a30
namespace f4m_142ae7a30 {
// Class-descriptor constructor: (this, name, parent, objectSize, interfaces, numInterfaces,
// enums, numEnums, members, numMembers, defaults, attributes, flags, version).
void FUN_1414ff350(void* self, const char* name, void* parent, int objectSize,
                   const void* interfaces, int numInterfaces,
                   const void* enums, int numEnums,
                   const void* members, int numMembers,
                   const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

extern uint8_t DAT_145b0a950[];
extern uint8_t DAT_145b0aa90[];

// src: reasoned name unknown; kept as the placeholder.
// Static initializer for the hkcdStaticTreeDefaultTreeStorage32 class descriptor.
void FUN_142ae7a30()
{
    FUN_1414ff350(DAT_145b0a950, "hkcdStaticTreeDefaultTreeStorage32", DAT_145b0aa90, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7a30

// @f4 0x142ae7a90
namespace f4m_142ae7a90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a9a0;
extern const hkClass DAT_145b0aae0;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage4()
{
    FUN_1414ff350(&DAT_145b0a9a0, "hkcdStaticTreeDefaultTreeStorage4", &DAT_145b0aae0, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7a90

// @f4 0x142ae7af0
namespace f4m_142ae7af0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a9f0;
extern const hkClass DAT_145b0ab30;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage5()
{
    FUN_1414ff350(&DAT_145b0a9f0, "hkcdStaticTreeDefaultTreeStorage5", &DAT_145b0ab30, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7af0

// @f4 0x142ae7b50
namespace f4m_142ae7b50 {
extern "C" char DAT_145b0aa40[];
extern "C" char DAT_145b0ab80[];

void FUN_1414ff350(void* object, const char* name, const void* parent, int objectSize,
                   const void* p5, int p6, const void* p7, int p8, const void* p9, int p10,
                   const void* p11, const void* p12, int p13, int p14);

// src: reasoned name — the class registration string "hkcdStaticTreeDefaultTreeStorage6"
// and the name/parent/object-size fields FUN_1414ff350 stores.
void hkClassInit_hkcdStaticTreeDefaultTreeStorage6()
{
    FUN_1414ff350(DAT_145b0aa40, "hkcdStaticTreeDefaultTreeStorage6", DAT_145b0ab80, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7b50

// @f4 0x142ae7bb0
namespace f4m_142ae7bb0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0aa90;
extern hkClass DAT_145b0b6f0;
extern const hkClassMember DAT_142dfe220[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32"); named like the bound
// hkClassInit_ siblings (hkClassInit_hkcdStaticTreeDefaultTreeStorage6 just before it)
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32()
{
    FUN_1414ff350(&DAT_145b0aa90, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32", &DAT_145b0b6f0, 0x30,
                  0, 0, 0, 0, DAT_142dfe220, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7bb0

// @f4 0x142ae7c20
namespace f4m_142ae7c20 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0aae0;
extern const hkClass DAT_145b0b740;
extern hkClassMember const DAT_142dfe248[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4()
{
    FUN_1414ff350(&DAT_145b0aae0, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4", &DAT_145b0b740, 0x30, 0, 0,
                  0, 0, DAT_142dfe248, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7c20

// @f4 0x142ae7c90
namespace f4m_142ae7c90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ab30;
extern const hkClass DAT_145b0b790;
extern hkClassMember const DAT_142dfe270[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5()
{
    FUN_1414ff350(&DAT_145b0ab30, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5", &DAT_145b0b790, 0x30, 0, 0,
                  0, 0, DAT_142dfe270, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7c90

// @f4 0x142ae7d00
namespace f4m_142ae7d00 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ab80;
extern const hkClass DAT_145b0b7e0;
extern hkClassMember const DAT_142dfe298[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6()
{
    FUN_1414ff350(&DAT_145b0ab80, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6", &DAT_145b0b7e0, 0x30, 0, 0,
                  0, 0, DAT_142dfe298, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7d00

// @f4 0x142ae7d70
namespace f4m_142ae7d70 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0abe0;
extern const hkClass DAT_145b06e30;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbCondition"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbCondition()
{
    FUN_1414ff350(&DAT_145b0abe0, "hkbCondition", &DAT_145b06e30, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7d70

// @f4 0x142ae7dd0
namespace f4m_142ae7dd0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ac30;
extern hkClassMember const DAT_142dfefa0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrackAnnotation"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrackAnnotation()
{
    FUN_1414ff350(&DAT_145b0ac30, "hkaAnnotationTrackAnnotation", 0, 0x10, 0, 0, 0, 0, DAT_142dfefa0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7dd0

// @f4 0x142ae7e30
namespace f4m_142ae7e30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ac80;
extern hkClassMember const DAT_142dfeff0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrack"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrack()
{
    FUN_1414ff350(&DAT_145b0ac80, "hkaAnnotationTrack", 0, 0x18, 0, 0, 0, 0, DAT_142dfeff0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7e30

// @f4 0x142ae7e90
namespace f4m_142ae7e90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_145b0acd0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_142dff0a8[];
extern unsigned char DAT_142dff0d0[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae7e90()
{
    FUN_1414ff350(DAT_145b0acd0, "hkaAnimatedReferenceFrame", DAT_145b06e30, 24,
                  0, 0, DAT_142dff0a8, 1, DAT_142dff0d0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7e90

// @f4 0x142ae7f00
namespace f4m_142ae7f00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142dff1d0[];
extern unsigned char DAT_145b0ada0[];
extern unsigned char DAT_145b06e30[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae7f00()
{
    FUN_1414ff350(DAT_145b0ada0, "hkxMesh", DAT_145b06e30, 48,
                  0, 0, 0, 0, DAT_142dff1d0, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae7f00

// @f4 0x142ae7f70
namespace f4m_142ae7f70 {
// Havok runtime type information for a reflected class (hkTypeInfo layout).
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;      // 0x08
    void (*m_finishLoadedObjectFunction)();   // 0x10
    void (*m_cleanupLoadedObjectFunction)();  // 0x18
    const void* m_vtable;          // 0x20
    size_t m_size;                 // 0x28
};

extern hkTypeInfo DAT_145b0adf0;

const void* FUN_141a68f30();
void DAT_141a68f00();
void DAT_141a68f20();

// Static initializer: fills in the type information of hkxMesh.
void FUN_142ae7f70()
{
    const void* vtable = FUN_141a68f30();
    DAT_145b0adf0.m_typeName = "hkxMesh";
    DAT_145b0adf0.m_scopedName = "!hkxMesh";
    DAT_145b0adf0.m_finishLoadedObjectFunction = DAT_141a68f00;
    DAT_145b0adf0.m_cleanupLoadedObjectFunction = DAT_141a68f20;
    DAT_145b0adf0.m_vtable = vtable;
    DAT_145b0adf0.m_size = 0x30;
}
}   // namespace f4m_142ae7f70

// @f4 0x142ae7fd0
namespace f4m_142ae7fd0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0ad20;
extern const hkClass DAT_145b0ba00;
extern hkClassMember const DAT_142dff180[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkxMeshUserChannelInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkxMeshUserChannelInfo()
{
    FUN_1414ff350(&DAT_145b0ad20, "hkxMeshUserChannelInfo", &DAT_145b0ba00, 0x30, 0, 0,
                  0, 0, DAT_142dff180, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7fd0
