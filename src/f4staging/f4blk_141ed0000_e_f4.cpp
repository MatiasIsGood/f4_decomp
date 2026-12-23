// src/f4staging/f4blk_141ed0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ede050
namespace f4m_141ede050 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_58[0x58 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbGetHandleOnBoneModifier : public hkbModifier
{
public:
    hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding58_60[0x60 - 0x58];
    hkStringPtr m_localFrameName;
};

// src: PC_PDB_2019 0x141ede050
hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_localFrameName(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x5e;
    }
}
}   // namespace f4m_141ede050
