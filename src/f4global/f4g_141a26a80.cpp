#include "f4_common.h"

namespace hkbInternal {
namespace hks {
enum AllocTypes {};
class MemoryManager;
}
}
void FUN_141a26a80(uint8_t *self);
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void release(void *, unsigned __int64, ::hkbInternal::hks::AllocTypes);
};
}
}

void FUN_141a49880(uint8_t *);
void FUN_141a49a80(uint8_t *);
void FUN_141a49c20(uint8_t *);
void FUN_141a49cf0(uint8_t *);
void FUN_141a49dc0(uint8_t *);
void FUN_141a49f80(uint8_t *);
void FUN_141a4a020(uint8_t *);
void FUN_141a4a130(uint8_t *);
void FUN_141a4a260(uint8_t *);
void FUN_141a4a400(uint8_t *);
void FUN_141a4a7b0(uint8_t *);

void FUN_141a26a80(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *v2;

    v2 = *(uint8_t **)(*(int64_t *)(self + 0x1de8) + 0x68);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x68);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0x1d68) + 0x10)))->release((void *)(v2), 0x78, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    FUN_141a49dc0 ((uint8_t *)(self + 0x17c0));
    FUN_141a49f80 ((uint8_t *)(self + 0x1708));
    FUN_141a49cf0 ((uint8_t *)(self + 0x1340));
    FUN_141a49c20 ((uint8_t *)(self + 0x1138));
    FUN_141a4a7b0 ((uint8_t *)(self + 0xf70));
    FUN_141a4a020 ((uint8_t *)(self + 0xe90));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xe60) + 0x28);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x28);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xe20) + 0x10)))->release((void *)(v2), 0x38, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    FUN_141a49880 ((uint8_t *)(self + 0xcd8));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xcb0) + 0x48);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x48);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xc50) + 0x10)))->release((void *)(v2), 0x58, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    FUN_141a4a130((uint8_t *)(self + 0x7f0));
    FUN_141a4a400 ((uint8_t *)(self + 0x3a8));
    FUN_141a49a80 ((uint8_t *)(self + 0x260));
    FUN_141a4a260 ((uint8_t *)(self + 0x18));
    return;
}
