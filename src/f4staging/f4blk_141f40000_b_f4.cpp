// src/f4staging/f4blk_141f40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f4b3f0
namespace f4m_141f4b3f0 {
// src: PC_PDB_2019 0x141f4b3f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag);
    virtual ~hkbCustomTestGeneratorBoneTypes();
    uint8_t pad08[0x5b8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag);

    void* m_annotatedTypeCStringFilename;   // 5C0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrFilename;   // 5C8
    void* m_annotatedTypeCStringScript;   // 5D0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrScript;   // 5D8
    void* m_annotatedTypeCStringBoneAttachment;   // 5E0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrBoneAttachment;   // 5E8
    void* m_annotatedTypeCStringLocalFrame;   // 5F0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrLocalFrame;   // 5F8
    bool m_annotatedHiddenTypeCopyStart;   // 600
    int m_annotatedTypeHkInt32EventID;   // 604
    int m_annotatedTypeHkInt32VariableIndex;   // 608
    int m_annotatedTypeHkInt32AttributeIndex;   // 60C
    float m_annotatedTypeHkRealTime;   // 610
    bool m_annotatedTypeBoolNoVar;   // 614
    uint8_t m_annotatedTypeHkBoolNoVar[0x1];   // 615 hkBool
    char m_annotatedTypeHkInt8NoVar;   // 616
    short m_annotatedTypeHkInt16NoVar;   // 618
    int m_annotatedTypeHkInt32NoVar;   // 61C
    unsigned char m_annotatedTypeHkUint8NoVar;   // 620
    unsigned short m_annotatedTypeHkUint16NoVar;   // 622
    unsigned int m_annotatedTypeHkUint32NoVar;   // 624
    float m_annotatedTypeHkRealNoVar;   // 628
    bool m_annotatedTypeBoolOutput;   // 62C
    uint8_t m_annotatedTypeHkBoolOutput[0x1];   // 62D hkBool
    char m_annotatedTypeHkInt8Output;   // 62E
    short m_annotatedTypeHkInt16Output;   // 630
    int m_annotatedTypeHkInt32Output;   // 634
    unsigned char m_annotatedTypeHkUint8Output;   // 638
    unsigned short m_annotatedTypeHkUint16Output;   // 63A
    unsigned int m_annotatedTypeHkUint32Output;   // 63C
    float m_annotatedTypeHkRealOutput;   // 640
    bool m_annotatedHiddenTypeBool;   // 644
    uint8_t m_annotatedHiddenTypeHkBool[0x3];   // 645 hkBool
    void* m_annotatedHiddenTypeCString1;   // 648 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr1;   // 650
    void* m_annotatedHiddenTypeCString2;   // 658 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr2;   // 660
    char m_annotatedHiddenTypeHkInt8;   // 668
    short m_annotatedHiddenTypeHkInt16;   // 66A
    int m_annotatedHiddenTypeHkInt32;   // 66C
    unsigned char m_annotatedHiddenTypeHkUint8;   // 670
    unsigned short m_annotatedHiddenTypeHkUint16;   // 672
    unsigned int m_annotatedHiddenTypeHkUint32;   // 674
    bool m_annotatedHiddenTypeCopyEnd;   // 678
};

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorBoneTypes(flag), m_annotatedTypeHkStringPtrFilename(flag), m_annotatedTypeHkStringPtrScript(flag), m_annotatedTypeHkStringPtrBoneAttachment(flag), m_annotatedTypeHkStringPtrLocalFrame(flag), m_annotatedHiddenTypeHkStringPtr1(flag), m_annotatedHiddenTypeHkStringPtr2(flag)
{
}
}   // namespace f4m_141f4b3f0
