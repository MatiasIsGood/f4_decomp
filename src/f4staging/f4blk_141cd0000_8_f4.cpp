// src/f4staging/f4blk_141cd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cd8430
namespace f4m_141cd8430 {
// src: PC_PDB_2019 0x141cd8430

class BSMultiBoundNode;
class NiCloningProcess;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class BSMultiBoundNode;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiObject {
public:
    virtual ~NiObject();
};

class BSNiNode : public NiObject {
public:
    BSNiNode();
    uint8_t unk008[0x140 - 0x008];
};

class BSMultiBound;

class BSMultiBoundNode : public BSNiNode {
public:
    BSMultiBoundNode() : spMultiBound(0), uiCullingMode(0), fLastAccumTime(0.0f) {}

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void*) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSMultiBoundNode* apDest, NiCloningProcess& arCloneData);

    BSMultiBound* spMultiBound;
    unsigned int uiCullingMode;
    float fLastAccumTime;
};

// Makes an empty multibound node and copies this node into it.
NiObject* BSMultiBoundNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSMultiBoundNode* pClone = new BSMultiBoundNode;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141cd8430
