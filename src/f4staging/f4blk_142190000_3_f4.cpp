// src/f4staging/f4blk_142190000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142193280
namespace f4m_142193280 {
extern const char DAT_142eb42ac[];

namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ASStringNode* pNode;

    ASString(ASStringNode* pnode)
        : pNode(pnode)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        pNode->Release();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0)
    {
        return ASString(CreateConstStringNode(pstr, length, strFlags));
    }
};

namespace AS3
{

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    void Assign(const ASString& val);
};

class StringManagerHolder
{
public:
    uint64_t unk00[0x208 / 8];
    ASStringManager* pStringManager;
};

class VM
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManagerHolder* pHolder;

    ASStringManager& GetStringManager() const
    {
        return *pHolder->pStringManager;
    }
};

namespace Instances
{
namespace fl
{

class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    VM& VMRef;

    void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x142193280
void Namespace::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    VM& vm = VMRef;
    switch (ind.Index)
    {
    case 1:
        name.Assign(ASString(vm.GetStringManager().CreateConstStringNode(DAT_142eb42ac, 3, 0)));
        break;
    case 2:
        name.Assign(ASString(vm.GetStringManager().CreateConstStringNode("prefix", 6, 0)));
        break;
    default:
        break;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142193280
