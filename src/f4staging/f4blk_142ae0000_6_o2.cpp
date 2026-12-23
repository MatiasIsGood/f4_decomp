// src/f4staging/f4blk_142ae0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae6010
namespace f4m_142ae6010 {
extern const char* DAT_145b09be0;
extern const char* DAT_145b09be8;
extern void* DAT_145b09bf0;
extern void* DAT_145b09bf8;
extern void* DAT_145b09c00;
extern unsigned __int64 DAT_145b09c08;
void* FUN_1419cbe90();
void FUN_1419cbe60(void* apObject);
void FUN_1419cbe80(void* apObject);

void FUN_142ae6010()
{
	void* pType = FUN_1419cbe90();
	DAT_145b09be0 = "hkbNode";
	DAT_145b09be8 = "!hkbNode";
	DAT_145b09bf0 = FUN_1419cbe60;
	DAT_145b09bf8 = FUN_1419cbe80;
	DAT_145b09c00 = pType;
	DAT_145b09c08 = 0x50;
}
}   // namespace f4m_142ae6010

// @f4 0x142ae6070
namespace f4m_142ae6070 {
extern unsigned char DAT_142dee8a0[];
extern unsigned char DAT_142dee8e8[];
extern unsigned char DAT_142dee940[];
extern unsigned char DAT_145b09c60[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae6070()
{
    FUN_1414ff350(DAT_145b09c60, "hkbEventBase", 0, 16, 0, 0, DAT_142dee8e8, 1, DAT_142dee940, 2, DAT_142dee8a0, 0, 0, 0);
}
}   // namespace f4m_142ae6070

// @f4 0x142ae60e0
namespace f4m_142ae60e0 {
extern unsigned char DAT_142dee8b0[];
extern unsigned char DAT_145b09c10[];
extern unsigned char DAT_145b09c60[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142ae60e0()
{
    FUN_1414ff350(DAT_145b09c10, "hkbEvent", DAT_145b09c60, 24, 0, 0, 0, 0, DAT_142dee8b0, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142ae60e0

// @f4 0x142ae6150
namespace f4m_142ae6150 {
extern unsigned char DAT_145b09c60[];
extern unsigned char DAT_145b09cb0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void FUN_142ae6150()
{
    FUN_1414ff350(DAT_145b09cb0, "hkbEventProperty", DAT_145b09c60, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142ae6150

// @f4 0x142ae61b0
namespace f4m_142ae61b0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09d50;
extern const hkClass DAT_145b0a040;
extern hkClassMember const DAT_142deec20[];
extern unsigned char const DAT_142deec70[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoolVariableSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoolVariableSequencedData()
{
    FUN_1414ff350(&DAT_145b09d50, "hkbBoolVariableSequencedData", &DAT_145b0a040, 0x28, 0, 0,
                  0, 0, DAT_142deec20, 2, DAT_142deec70, 0, 0, 0);
}
}   // namespace f4m_142ae61b0

// @f4 0x142ae6220
namespace f4m_142ae6220 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142deeb48[];
extern unsigned char DAT_142deeb50[];
extern unsigned char DAT_145b09d00[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae6220()
{
    FUN_1414ff350(DAT_145b09d00, "hkbBoolVariableSequencedDataSample", 0, 8,
                  0, 0, 0, 0, DAT_142deeb50, 2, DAT_142deeb48, 0, 0, 0);
}
}   // namespace f4m_142ae6220

// @f4 0x142ae6290
namespace f4m_142ae6290 {
extern uint64_t DAT_145b09dc8;
extern const char* DAT_145b09da0;
extern void* DAT_145b09dc0;
extern const char* DAT_145b09da8;
extern void (*DAT_145b09db0)();
extern void (*DAT_145b09db8)();

void* FUN_1419cc0b0();
void FUN_1419cc080();
void FUN_1419cc0a0();

// Fills a global class descriptor record.
void FUN_142ae6290()
{
    void* parent = FUN_1419cc0b0();
    DAT_145b09dc8 = 0x28;
    DAT_145b09da0 = "hkbBoolVariableSequencedData";
    DAT_145b09da8 = "!hkbBoolVariableSequencedData";
    DAT_145b09db0 = FUN_1419cc080;
    DAT_145b09db8 = FUN_1419cc0a0;
    DAT_145b09dc0 = parent;
}
}   // namespace f4m_142ae6290

// @f4 0x142ae62f0
namespace f4m_142ae62f0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09e20;
extern const hkClass DAT_145b0a040;
extern hkClassMember const DAT_142deed90[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventSequencedData()
{
    FUN_1414ff350(&DAT_145b09e20, "hkbEventSequencedData", &DAT_145b0a040, 0x20, 0, 0,
                  0, 0, DAT_142deed90, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae62f0

// @f4 0x142ae6360
namespace f4m_142ae6360 {
extern unsigned char DAT_142deed08[];
extern unsigned char DAT_142deed10[];
extern unsigned char DAT_145b09dd0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae6360()
{
    FUN_1414ff350(DAT_145b09dd0, "hkbEventSequencedDataSequencedEvent", 0, 32, 0, 0, 0, 0, DAT_142deed10, 2, DAT_142deed08, 0, 0, 0);
}
}   // namespace f4m_142ae6360

// @f4 0x142ae63d0
namespace f4m_142ae63d0 {
extern const char* DAT_145b09e70;
extern const char* DAT_145b09e78;
extern void* DAT_145b09e80;
extern void* DAT_145b09e88;
extern void* DAT_145b09e90;
extern unsigned __int64 DAT_145b09e98;
void* FUN_1419cc110();
void FUN_1419cc0e0(void* apObject);
void FUN_1419cc100(void* apObject);

void FUN_142ae63d0()
{
	void* pType = FUN_1419cc110();
	DAT_145b09e70 = "hkbEventSequencedData";
	DAT_145b09e78 = "!hkbEventSequencedData";
	DAT_145b09e80 = FUN_1419cc0e0;
	DAT_145b09e88 = FUN_1419cc100;
	DAT_145b09e90 = pType;
	DAT_145b09e98 = 0x20;
}
}   // namespace f4m_142ae63d0

// @f4 0x142ae6430
namespace f4m_142ae6430 {
// Havok reflection types used by the hkClass constructor (forward declarations only).
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const unsigned char DAT_142deef20[];
extern const unsigned char DAT_142deef70[];
extern const char DAT_142def3e0[]; // "hkbIntVariableSequencedData"
extern unsigned char DAT_145b09ef0[];
extern unsigned char DAT_145b0a040[];

// hkClass::hkClass  // src: PDB 1.10.155
extern "C" hkClass* FUN_1414ff350(
    hkClass* pThis,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    unsigned int flags,
    unsigned int version);

// Constructs the hkbIntVariableSequencedData reflection descriptor.  // src: PDB 1.10.155
hkClass* FUN_142ae6430()
{
    return FUN_1414ff350(
        (hkClass*)DAT_145b09ef0,
        DAT_142def3e0,
        (const hkClass*)DAT_145b0a040,
        40,
        nullptr,
        0,
        nullptr,
        0,
        (const hkClassMember*)DAT_142deef20,
        2,
        DAT_142deef70,
        nullptr,
        0u,
        0u);
}
}   // namespace f4m_142ae6430

// @f4 0x142ae64a0
namespace f4m_142ae64a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09ea0;
extern const hkClassMember DAT_142deee50[];
extern const unsigned char DAT_142deee48[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntVariableSequencedDataSample"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntVariableSequencedDataSample()
{
    FUN_1414ff350(&DAT_145b09ea0, "hkbIntVariableSequencedDataSample", 0, 8, 0, 0, 0, 0, DAT_142deee50, 2,
                  DAT_142deee48, 0, 0, 0);
}
}   // namespace f4m_142ae64a0

// @f4 0x142ae6510
namespace f4m_142ae6510 {

extern uint64_t DAT_145b09f68;
extern const char* DAT_145b09f40;
extern void* DAT_145b09f60;
extern const char* DAT_145b09f48;
extern void (*DAT_145b09f50)();
extern void (*DAT_145b09f58)();

void* FUN_1419cc160();
void FUN_1419cc130();
void FUN_1419cc150();

// Fills a global class descriptor record.
void FUN_142ae6510()
{
    void* parent = FUN_1419cc160();
    DAT_145b09f68 = 0x28;
    DAT_145b09f40 = "hkbIntVariableSequencedData";
    DAT_145b09f48 = "!hkbIntVariableSequencedData";
    DAT_145b09f50 = FUN_1419cc130;
    DAT_145b09f58 = FUN_1419cc150;
    DAT_145b09f60 = parent;
}

}   // namespace f4m_142ae6510

// @f4 0x142ae6570
namespace f4m_142ae6570 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09fc0;
extern const hkClass DAT_145b0a040;
extern hkClassMember const DAT_142deea60[];
extern unsigned char const DAT_142deeab0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealVariableSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealVariableSequencedData()
{
    FUN_1414ff350(&DAT_145b09fc0, "hkbRealVariableSequencedData", &DAT_145b0a040, 0x28, 0, 0,
                  0, 0, DAT_142deea60, 2, DAT_142deeab0, 0, 0, 0);
}
}   // namespace f4m_142ae6570

// @f4 0x142ae65e0
namespace f4m_142ae65e0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b09f70;
extern hkClassMember const DAT_142def010[];
extern unsigned char const DAT_142def008[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealVariableSequencedDataSample"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealVariableSequencedDataSample()
{
    FUN_1414ff350(&DAT_145b09f70, "hkbRealVariableSequencedDataSample", 0, 8, 0, 0,
                  0, 0, DAT_142def010, 2, DAT_142def008, 0, 0, 0);
}
}   // namespace f4m_142ae65e0

// @f4 0x142ae6650
namespace f4m_142ae6650 {

extern uint64_t DAT_145b0a038;
extern const char* DAT_145b0a010;
extern void* DAT_145b0a030;
extern const char* DAT_145b0a018;
extern void (*DAT_145b0a020)();
extern void (*DAT_145b0a028)();

void* FUN_1419cc1c0();
void FUN_1419cc190();
void FUN_1419cc1b0();

// Fills a global class descriptor record.
void FUN_142ae6650()
{
    void* parent = FUN_1419cc1c0();
    DAT_145b0a038 = 0x28;
    DAT_145b0a010 = "hkbRealVariableSequencedData";
    DAT_145b0a018 = "!hkbRealVariableSequencedData";
    DAT_145b0a020 = FUN_1419cc190;
    DAT_145b0a028 = FUN_1419cc1b0;
    DAT_145b0a030 = parent;
}

}   // namespace f4m_142ae6650

// @f4 0x142ae66b0
namespace f4m_142ae66b0 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0a040[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142ae66b0()
{
    FUN_1414ff350(DAT_145b0a040, "hkbSequencedData", DAT_145b06e30, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae66b0

// @f4 0x142ae6710
namespace f4m_142ae6710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_142def4d0[];
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0a090[];

void FUN_1414ff350(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void FUN_142ae6710()
{
    FUN_1414ff350(DAT_145b0a090, "hkbSequenceStringData", DAT_145b06e30, 48,
                  0, 0, 0, 0, DAT_142def4d0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6710

// @f4 0x142ae6780
namespace f4m_142ae6780 {
extern const char* DAT_145b0a0e0;
extern const char* DAT_145b0a0e8;
extern void* DAT_145b0a0f0;
extern void* DAT_145b0a0f8;
extern void* DAT_145b0a100;
extern unsigned __int64 DAT_145b0a108;
void* FUN_1419ccee0();
void FUN_1419cceb0(void* apObject);
void FUN_1419cced0(void* apObject);

void FUN_142ae6780()
{
	void* pType = FUN_1419ccee0();
	DAT_145b0a0e0 = "hkbSequenceStringData";
	DAT_145b0a0e8 = "!hkbSequenceStringData";
	DAT_145b0a0f0 = FUN_1419cceb0;
	DAT_145b0a0f8 = FUN_1419cced0;
	DAT_145b0a100 = pType;
	DAT_145b0a108 = 0x30;
}
}   // namespace f4m_142ae6780

// @f4 0x142ae67e0
namespace f4m_142ae67e0 {
extern unsigned char DAT_142def740[];
extern unsigned char DAT_142def7c0[];
extern unsigned char DAT_145b09b90[];
extern unsigned char DAT_145b0a110[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void FUN_142ae67e0()
{
    FUN_1414ff350(DAT_145b0a110, "hkbModifier", DAT_145b09b90, 88, 0, 0, 0, 0, DAT_142def740, 2, DAT_142def7c0, 0, 0, 0);
}
}   // namespace f4m_142ae67e0

// @f4 0x142ae6850
namespace f4m_142ae6850 {
extern const char* DAT_145b0a160;
extern const char* DAT_145b0a168;
extern void* DAT_145b0a170;
extern void* DAT_145b0a178;
extern void* DAT_145b0a180;
extern unsigned __int64 DAT_145b0a188;
void* FUN_1419cefc0();
void FUN_1419cef80(void* apObject);
void FUN_1419cefb0(void* apObject);

void FUN_142ae6850()
{
	void* pType = FUN_1419cefc0();
	DAT_145b0a160 = "hkbModifier";
	DAT_145b0a168 = "!hkbModifier";
	DAT_145b0a170 = FUN_1419cef80;
	DAT_145b0a178 = FUN_1419cefb0;
	DAT_145b0a180 = pType;
	DAT_145b0a188 = 0x58;
}
}   // namespace f4m_142ae6850

// @f4 0x142ae68b0
namespace f4m_142ae68b0 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_14383ae90;
    extern float DAT_14383ae80;
}

void FUN_142ae68b0() {
    void* temp = DAT_145b06c80;
    DAT_14383ae90 = temp;
    DAT_145b06c80 = (void*)&DAT_14383ae80;
}
}   // namespace f4m_142ae68b0

// @f4 0x142ae68d0
namespace f4m_142ae68d0 {
extern unsigned char DAT_142df03f0[];
extern unsigned char DAT_145b0a1b0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae68d0()
{
    FUN_1414ff350(DAT_145b0a1b0, "hkCustomAttributesAttribute", 0, 24, 0, 0, 0, 0, DAT_142df03f0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae68d0

// @f4 0x142ae6930
namespace f4m_142ae6930 {
extern unsigned char DAT_142df03c0[];
extern unsigned char DAT_145b0a200[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae6930()
{
    FUN_1414ff350(DAT_145b0a200, "hkCustomAttributes", 0, 16, 0, 0, 0, 0, DAT_142df03c0, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6930

// @f4 0x142ae6990
namespace f4m_142ae6990 {
extern void* DAT_14383b008;
extern void* DAT_14383b010;
extern void* DAT_14383b1f8;
extern void* DAT_14383b220;
extern void* DAT_14383b270;

void* FUN_142ae6990()
{
    DAT_14383b1f8 = DAT_14383b008;
    DAT_14383b220 = DAT_14383b008;
    DAT_14383b270 = DAT_14383b010;
    return DAT_14383b010;
}
}   // namespace f4m_142ae6990

// @f4 0x142ae69c0
namespace f4m_142ae69c0 {
extern uint64_t DAT_14383b028;
extern uint64_t DAT_14383b430;

void FUN_142ae69c0()
{
    DAT_14383b430 = DAT_14383b028;
}
}   // namespace f4m_142ae69c0

// @f4 0x142ae69d0
namespace f4m_142ae69d0 {
extern unsigned char DAT_142df06a0[];
extern unsigned char DAT_145b0a340[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae69d0()
{
    FUN_1414ff350(DAT_145b0a340, "hkClassEnumItem", 0, 16, 0, 0, 0, 0, DAT_142df06a0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae69d0

// @f4 0x142ae6a30
namespace f4m_142ae6a30 {
extern unsigned char DAT_142df0650[];
extern unsigned char DAT_145b0a390[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae6a30()
{
    FUN_1414ff350(DAT_145b0a390, "hkClassEnum", 0, 24, 0, 0, 0, 0, DAT_142df0650, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6a30

// @f4 0x142ae6a90
namespace f4m_142ae6a90 {
extern unsigned char DAT_142df09d0[];
extern unsigned char DAT_14383b030[];
extern unsigned char DAT_145b0a2f0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae6a90()
{
    FUN_1414ff350(DAT_145b0a2f0, "hkClassMember", 0, 32, 0, 0, DAT_142df09d0, 3, DAT_14383b030, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6a90

// @f4 0x142ae6b00
namespace f4m_142ae6b00 {
extern void* DAT_14383aff0;
extern void* DAT_14383b0b8;
extern void* DAT_14383b0e0;

void* FUN_142ae6b00()
{
    DAT_14383b0b8 = DAT_14383aff0;
    DAT_14383b0e0 = DAT_14383aff0;
    return DAT_14383aff0;
}
}   // namespace f4m_142ae6b00

// @f4 0x142ae6b20
namespace f4m_142ae6b20 {
extern unsigned char DAT_142df0d30[];
extern unsigned char DAT_14383b170[];
extern unsigned char DAT_145b0a3e0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae6b20()
{
    FUN_1414ff350(DAT_145b0a3e0, "hkClassMember", 0, 40, 0, 0, DAT_142df0d30, 3, DAT_14383b170, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6b20

// @f4 0x142ae6b90
namespace f4m_142ae6b90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0a250;
extern hkClassMember const DAT_142df0e30[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkClass()
{
    FUN_1414ff350(&DAT_145b0a250, "hkClass", 0, 0x40, 0, 0, 0, 0, DAT_142df0e30, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6b90

// @f4 0x142ae6bf0
namespace f4m_142ae6bf0 {
// Havok reflection types used by the hkClass constructor (forward declarations only).
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char DAT_142dc7788[];       // "hkClass"
extern const unsigned char DAT_142df0f50[];
extern unsigned char DAT_145b0a2a0[];

// hkClass::hkClass  // src: PDB 1.10.155
extern "C" hkClass* FUN_1414ff350(
    hkClass* pThis,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    unsigned int flags,
    unsigned int version);

// Dynamic initializer for hkClassVersion2Class  // src: PDB 1.10.155
void FUN_142ae6bf0()
{
    FUN_1414ff350(
        (hkClass*)DAT_145b0a2a0,
        DAT_142dc7788,
        nullptr,
        64,
        nullptr,
        0,
        nullptr,
        0,
        (const hkClassMember*)DAT_142df0f50,
        7,
        nullptr,
        nullptr,
        0u,
        0u);
}
}   // namespace f4m_142ae6bf0

// @f4 0x142ae6c50
namespace f4m_142ae6c50 {
extern unsigned char DAT_142df0de0[];
extern unsigned char DAT_14383b2e0[];
extern unsigned char DAT_145b0a430[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142ae6c50()
{
    FUN_1414ff350(DAT_145b0a430, "hkClass", 0, 80, 0, 0, DAT_142df0de0, 2, DAT_14383b2e0, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6c50

// @f4 0x142ae6cc0
namespace f4m_142ae6cc0 {
struct LuaShortString {
    uint64_t header;
    uint64_t lengthAndFlags;
    uint32_t hash;
    char text[30];
};

extern LuaShortString DAT_14383b860[];
extern void FUN_141a05f20(char* buffer, size_t capacity, const char* text);

template<size_t N>
static void InitString(LuaShortString& entry, const char (&name)[N], uint32_t hash) {
    entry.lengthAndFlags = (uint64_t(1) << 63) | (N - 1);
    entry.hash = hash;
    FUN_141a05f20(entry.text, sizeof(entry.text), name);
}

void FUN_142ae6cc0() {
    FUN_141a05f20(DAT_14383b860[0].text, sizeof(DAT_14383b860[0].text), "__mode");
    InitString(DAT_14383b860[1], "__index", 0xf6fa1f49u);
    InitString(DAT_14383b860[2], "__newindex", 0xb62369cu);
    InitString(DAT_14383b860[3], "__add", 0x9d679cbfu);
    InitString(DAT_14383b860[4], "__sub", 0x33cd504bu);
    InitString(DAT_14383b860[5], "__mul", 0x146aac39u);
    InitString(DAT_14383b860[6], "__div", 0x65b334cu);
    InitString(DAT_14383b860[7], "__mod", 0x83fefdb8u);
    InitString(DAT_14383b860[8], "__pow", 0x613c2ca1u);
    InitString(DAT_14383b860[9], "__concat", 0x80a05bf3u);
    InitString(DAT_14383b860[10], "__len", 0xf20d5abdu);
    InitString(DAT_14383b860[11], "__unm", 0xfa71ddb8u);
    InitString(DAT_14383b860[12], "__le", 0xe0ca2e36u);
    InitString(DAT_14383b860[13], "__eq", 0xb3f92b90u);
    InitString(DAT_14383b860[14], "__lt", 0x9cbc9a2bu);
    InitString(DAT_14383b860[15], "__gc", 0xa9c1d5bcu);
    InitString(DAT_14383b860[16], "__call", 0xee42e51fu);
    InitString(DAT_14383b860[17], "__viz", 0x487a8256u);
    InitString(DAT_14383b860[18], "__self", 0x5ab21669u);
    InitString(DAT_14383b860[19], "arg", 0xa549bb93u);
    InitString(DAT_14383b860[20], "n", 0xd7939498u);
    InitString(DAT_14383b860[21], "Error: Out of memory.", 0xc8adcef2u);
    InitString(DAT_14383b860[22], "KoreInternal_GCFinalizerState", 0xb91a1df1u);
    InitString(DAT_14383b860[23], "__structmeta", 0xd22fc9c8u);
    InitString(DAT_14383b860[24], "__structbacking", 0xb1c83739u);
    InitString(DAT_14383b860[25], "__testdummy", 0xecd42f88u);
    InitString(DAT_14383b860[26], "no value", 0x55e3312du);
    InitString(DAT_14383b860[27], "nil", 0x6b8ba168u);
    InitString(DAT_14383b860[28], "boolean", 0x2c3ac6u);
    InitString(DAT_14383b860[29], "userdata", 0xcbd10a3fu);
    InitString(DAT_14383b860[30], "number", 0xcf453f2u);
    InitString(DAT_14383b860[31], "string", 0xc536ee64u);
    InitString(DAT_14383b860[32], "table", 0x419d59b7u);
    InitString(DAT_14383b860[33], "function", 0x1accfe46u);
    InitString(DAT_14383b860[34], "userdata", 0xcbd10a3fu);
    InitString(DAT_14383b860[35], "thread", 0xa15d5cdau);
    InitString(DAT_14383b860[36], "function", 0x1accfe46u);
    InitString(DAT_14383b860[37], "function", 0x1accfe46u);
    InitString(DAT_14383b860[38], "ui64", 0x39022129u);
    InitString(DAT_14383b860[39], "struct", 0xde375174u);
    InitString(DAT_14383b860[40], "__isUsedForReffing", 0xc5a886b4u);
}
}   // namespace f4m_142ae6cc0
