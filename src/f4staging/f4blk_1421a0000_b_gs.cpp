// src/f4staging/f4blk_1421a0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421abc40
namespace f4m_1421abc40 {
// Scaleform UTF8 encoding and string-node allocation used by the AS string pool.
void FUN_14211d690(char* pbuff, unsigned __int64* pindex, unsigned int ch);

// src: PDB 1.10.155
namespace Scaleform
{
namespace GFx
{
struct ASStringManager;

struct ASStringNode
{
    const char* pData;          // 0x00
    ASStringManager* pManager;  // 0x08
    ASStringNode* pLower;       // 0x10, also the allocator chain link
    unsigned long RefCount;     // 0x18
    unsigned long HashFlags;    // 0x1c
    unsigned int Size;          // 0x20
};

struct ASStringManager
{
    ASStringNode* CreateStringNode(const char* pdata, unsigned __int64 size,
                                   const char* pbuff, unsigned __int64 length);
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;        // 0x00
};

class ASConstString : public ASStringNodeHolder
{
public:
    ASStringNode* AppendCharNode(unsigned long ch) const;  // src: PC_PDB_2019 0x1421abc40
};
}
}

// src: PC_PDB_2019 0x1421abc40
Scaleform::GFx::ASStringNode* Scaleform::GFx::ASConstString::AppendCharNode(unsigned long ch) const
{
    unsigned __int64 index = 0;
    char buff[8];

    FUN_14211d690(buff, &index, ch);
    Scaleform::GFx::ASStringManager* manager = this->pNode->pManager;
    Scaleform::GFx::ASStringNode* result = manager->CreateStringNode(
        this->pNode->pData, this->pNode->Size, buff, index);
    if ((this->pNode->HashFlags & 0x8000000) != 0 && ch < 0x80)
        result->HashFlags |= 0x8000000;
    return result;
}
}   // namespace f4m_1421abc40
