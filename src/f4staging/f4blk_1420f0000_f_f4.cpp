// src/f4staging/f4blk_1420f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ff370
namespace f4m_1420ff370 {
namespace Scaleform {

class MsgFormat {
public:
    class Sink {
    public:
        int Type;
        char* pBuffer;
        size_t BufferSize;
    };
    MsgFormat(Sink const& sink);
    void Parse(char const* format);
    template <class T> void FormatD1(T const& value);
    void FinishFormatD();
    virtual ~MsgFormat();
private:
    char reserved[0x400 - 8];
};

namespace GFx {

struct ASStringNode {
    char reserved[0x18];
    unsigned int RefCount;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(char const* text);
};

class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++node->RefCount; }
    ASString(ASString const& other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() {}
};

struct ManagerTable {
    char reserved[0x1e0];
    ASStringManager* (*GetManager)(void* self);
};

struct MovieRoot {
    ManagerTable* pTable;
};

class MovieImpl {
    char reserved0[0x18];
    MovieRoot* pRoot;
    char reserved1[0x28c0 - 0x20];
public:
    unsigned long InstanceNameCount;
    ASString CreateNewInstanceName();
};

// src: PC_PDB_2019 0x1420ff370
ASString MovieImpl::CreateNewInstanceName()
{
    ++InstanceNameCount;
    char pbuffer[48] = {0};
    MsgFormat::Sink sink;
    sink.Type = 2;
    sink.BufferSize = sizeof(pbuffer);
    sink.pBuffer = pbuffer;
    {
        MsgFormat format(sink);
        format.Parse("instance{0}");
        format.FormatD1<unsigned long>(InstanceNameCount);
        format.FinishFormatD();
    }
    ASStringManager* manager = pRoot->pTable->GetManager(pRoot);
    return ASString(manager->CreateStringNode(pbuffer));
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ff370
