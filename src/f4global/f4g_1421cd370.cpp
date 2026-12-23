#include "f4_common.h"

namespace Scaleform {
namespace Render {
class TreeNode;
namespace ContextImpl {
class Entry;
class EntryData;
}
}
}
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Entry {
    friend class ::Scaleform::Render::TreeNode;
protected:
    ::Scaleform::Render::ContextImpl::EntryData * getWritableData(unsigned int);
};
}
class TreeNode {
public:
    void Clear3D();
};
}
}

extern uint32_t DAT_1458d0810;
extern uint32_t DAT_1458d0814;
extern uint32_t DAT_1458d0818;
extern uint32_t DAT_1458d081c;
extern uint32_t DAT_1458d0820;
extern uint32_t DAT_1458d0824;
extern uint32_t DAT_1458d0828;
extern uint32_t DAT_1458d082c;
extern uint32_t DAT_1458d0830;
extern uint32_t DAT_1458d0834;
extern uint32_t DAT_1458d0838;
extern uint32_t DAT_1458d083c;

// src: PC_PDB_2019 0x1421cd370
void Scaleform::Render::TreeNode::Clear3D()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    v2 = 1;
    if (((uint8_t)((uint16_t)*(uint16_t *)(*(int64_t *)(*(int64_t *)(((uint64_t)self & 0xfffffffffffff000) + 0x20) + 0x28 + ((int64_t)(self + (-0x38 - ((uint64_t)self & 0xfffffffffffff000))) / 0x38 & 0xffffffffU) * 8) + 10) >> 9) & 1) != 0) {
        v2 = 0x2001;
    }
    v1 = ((uint8_t *)(((::Scaleform::Render::ContextImpl::Entry *)((uint8_t *)self))->getWritableData(v2)));
    *(uint32_t *)(v1 + 0x10) = DAT_1458d0810;
    *(uint32_t *)(v1 + 0x14) = DAT_1458d0814;
    *(uint32_t *)(v1 + 0x18) = DAT_1458d0818;
    *(uint32_t *)(v1 + 0x1c) = DAT_1458d081c;
    *(uint32_t *)(v1 + 0x20) = DAT_1458d0820;
    *(uint32_t *)(v1 + 0x24) = DAT_1458d0824;
    *(uint32_t *)(v1 + 0x28) = DAT_1458d0828;
    *(uint32_t *)(v1 + 0x2c) = DAT_1458d082c;
    *(uint32_t *)(v1 + 0x30) = DAT_1458d0830;
    *(uint32_t *)(v1 + 0x34) = DAT_1458d0834;
    *(uint32_t *)(v1 + 0x38) = DAT_1458d0838;
    *(uint32_t *)(v1 + 0x3c) = DAT_1458d083c;
    *(uint16_t *)(v1 + 10) = *(uint16_t *)(v1 + 10) & 0xfdff;
    return;
}
