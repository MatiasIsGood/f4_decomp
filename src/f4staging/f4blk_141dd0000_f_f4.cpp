// src/f4staging/f4blk_141dd0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141ddfdc0
namespace f4m_141ddfdc0 {
// src: REASONED 0x141ddfdc0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbNodeInternalStateInfo
{
public:
    virtual ~hkbNodeInternalStateInfo();

    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbNodeInternalStateInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141ddfdc0

// @f4 0x141ddfef0
namespace f4m_141ddfef0 {
// src: PC_PDB_2019 0x141ddfef0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag);

    uint8_t m_syncInfo[0x8];   // 10 hkRefPtr<hkbReferencedGeneratorSyncInfo>
    hkStringPtr m_name;   // 18
    uint8_t m_internalState[0x8];   // 20 hkRefPtr<hkReferencedObject>
    unsigned short m_nodeId;   // 28
    uint8_t m_hasActivateBeenCalled[0x1];   // 2A hkBool
    uint8_t m_isModifierEnabled[0x5];   // 2B hkBool
};

hkbNodeInternalStateInfo::hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace f4m_141ddfef0
