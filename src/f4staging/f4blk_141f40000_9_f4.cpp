// src/f4staging/f4blk_141f40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f49a00
namespace f4m_141f49a00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    const char* m_stringAndFlag;
};

class hkbCustomTestGeneratorHiddenTypes_FUN_141f49940
{
public:
    hkbCustomTestGeneratorHiddenTypes_FUN_141f49940(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorHiddenTypes_FUN_141f49940();
    char pad08[0x98 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes_FUN_141f49940
{
public:
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    char pad98[0xb8 - 0x98];
    hkStringPtr m_simpleTypeHkStringPtr;    // 0xb8
    char padc0[0x100 - 0xc0];
};

// src: PC_PDB_2019 0x141f49a00
hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorHiddenTypes_FUN_141f49940(flag), m_simpleTypeHkStringPtr(flag)
{
}
}   // namespace f4m_141f49a00

// @f4 0x141f49b10
namespace f4m_141f49b10 {
// A behavior graph node that produces a pose.  src: PC_PDB_2019 (class name)
class hkbGenerator : public hkReferencedObject {
};
// A behavior graph node that changes a pose.  src: PC_PDB_2019 (class name)
class hkbModifier : public hkReferencedObject {
};
// A custom id selector of the behavior tools.  src: PC_PDB_2019 (class name)
class hkbCustomIdSelector : public hkReferencedObject {
};
// A test generator with members of many Havok types.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorComplexTypes : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes& gen);
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkUint8 m_complexTypes[0x170];
};

// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name, field names and types of 0x141f49b10)
struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    // src: PC_PDB_2019 0x141f49b10
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;                                                            // +180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;                                                // +188
    hkbModifier* m_nestedTypeHkbModifierPtr;                                                              // +190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;                                                  // +198
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;                                              // +1A0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;                                  // +1A8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;                                        // +1B0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;                                    // +1C0
    hkArray<const char*, hkContainerHeapAllocator> m_nestedTypeArrayCString;                              // +1D0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;                          // +1E0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;                               // +1F0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;                                    // +200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;                                      // +210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;                            // +220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;                          // +230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;                            // +240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;                                     // +250
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;                    // +260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;        // +270
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;                      // +280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;          // +290
    hkArray<hkbCustomIdSelector*, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;      // +2A0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // +2B0
};

// src: PC_PDB_2019 0x141f49b10
hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(
    const hkbCustomTestGeneratorNestedTypesBase& gen) :
    hkbCustomTestGeneratorComplexTypes(gen), m_nestedTypeHkbGeneratorPtr(gen.m_nestedTypeHkbGeneratorPtr),
    m_nestedTypeHkbGeneratorRefPtr(gen.m_nestedTypeHkbGeneratorRefPtr),
    m_nestedTypeHkbModifierPtr(gen.m_nestedTypeHkbModifierPtr),
    m_nestedTypeHkbModifierRefPtr(gen.m_nestedTypeHkbModifierRefPtr),
    m_nestedTypeHkbCustomIdSelectorPtr(gen.m_nestedTypeHkbCustomIdSelectorPtr),
    m_nestedTypeHkbCustomIdSelectorRefPtr(gen.m_nestedTypeHkbCustomIdSelectorRefPtr)
{
    m_nestedTypeArrayBool = gen.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = gen.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = gen.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = gen.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = gen.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = gen.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = gen.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = gen.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = gen.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = gen.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = gen.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = gen.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = gen.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = gen.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = gen.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
}
}   // namespace f4m_141f49b10
