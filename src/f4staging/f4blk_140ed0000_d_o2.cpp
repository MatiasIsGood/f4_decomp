// src/f4staging/f4blk_140ed0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140eddd80
namespace f4m_140eddd80 {
void FUN_140ef5360(void*);

int FUN_140eddd80(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140ef5360(v1);
    return 1;
}
}   // namespace f4m_140eddd80

// @f4 0x140eddda0
namespace f4m_140eddda0 {
// The object that owns the scrap array and the dirty flag.  src: reasoned name
struct ScrapOwner
{
    void* m_pScrapArray;  // 0x00
    uint8_t m_bDirty;     // 0x08
};

// The scrap entry being added.  src: reasoned name
struct ScrapEntry;

extern "C" void FUN_140ec9e20(void* scrapArray, ScrapEntry* entry);

// Adds the entry to the owner's scrap array when one was given.
// src: reasoned name
int32_t FUN_140eddda0(ScrapOwner* self, ScrapEntry** entry)
{
    ScrapEntry* value = *entry;

    if (value != NULL)
    {
        FUN_140ec9e20(self->m_pScrapArray, value);
        self->m_bDirty = 1;
    }

    return 1;
}
}   // namespace f4m_140eddda0

// @f4 0x140edddd0
namespace f4m_140edddd0 {
uint64_t FUN_140ec9ea0(uint64_t, uint64_t);

uint32_t FUN_140edddd0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_140ec9ea0(value2, value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
    return 1;
}
}   // namespace f4m_140edddd0

// @f4 0x140edde00
namespace f4m_140edde00 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int FUN_140edde00(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(obj) + 0x10);
        FUN_141b11250(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_140edde00

// @f4 0x140edde70
namespace f4m_140edde70 {
extern "C" void* DAT_142d45088;
extern "C" void* DAT_145b02e50;
extern "C" void* FUN_1416269a0(void* obj);
extern "C" void FUN_14172aff0(void* a, void* b, void* functor);

struct Cls_140edde70 {
    void* unk00;
};

extern "C" int FUN_140edde70(Cls_140edde70* self, void** other)
{
    void* p = *other;
    if (p != nullptr) {
        void* r = FUN_1416269a0(p);
        if (*static_cast<void**>(r) == DAT_145b02e50) {
            void* a = *other;
            void* b = self->unk00;
            struct {
                void* vtable;
            } functor;
            functor.vtable = &DAT_142d45088;
            FUN_14172aff0(b, static_cast<uint8_t*>(a) + 0x1C8, &functor);
        }
    }
    return 1;
}
}   // namespace f4m_140edde70

// @f4 0x140edded0
namespace f4m_140edded0 {
class hkBool {
public:
    hkBool(bool value) { m_bool = static_cast<char>(value); }
    char m_bool;
};

class hkbFootIkDriver {
public:
    void setDisabled(hkBool disable);
};

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

struct BShkbAnimationGraph {
    char pad0[0x220];
    hkbFootIkDriver* footIkDriver;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FootIkDisableFunctor {
    bool* disable;
};

extern BSFixedString DAT_145b02e50;
const BSFixedString& FUN_1416269a0(BShkbAnimationGraph* graph);

BSContainer::ForEachResult FUN_140edded0(FootIkDisableFunctor* functor, BShkbAnimationGraph** graph)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (*graph && FUN_1416269a0(*graph) == DAT_145b02e50) {
        if ((*graph)->footIkDriver)
            (*graph)->footIkDriver->setDisabled(*functor->disable);
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace f4m_140edded0

// @f4 0x140eddf40
namespace f4m_140eddf40 {
void FUN_140c539f0(void*, void*);

bool FUN_140eddf40(void* object, void* object2)
{
    if (object2 != 0) {
        FUN_140c539f0(object2, object);
    }
    return true;
}
}   // namespace f4m_140eddf40

// @f4 0x140eddfa0
namespace f4m_140eddfa0 {
struct Item_FUN_1405fb3c0 {
    uint8_t unk00[8];
};

struct ItemArray_FUN_140eddfa0 {
    Item_FUN_1405fb3c0** begin() { return size == 0 ? 0 : data; }
    Item_FUN_1405fb3c0** end() { return size == 0 ? 0 : data + size; }

    Item_FUN_1405fb3c0** data;  // +0x00
    uint64_t capacity;
    uint32_t size;              // +0x10
};

struct Owner_FUN_140eddfa0 {
    void* context;     // +0x00
    uint32_t result;   // +0x08
    uint32_t pad0c;
    uint8_t part[8];   // +0x10
};

void FUN_14072a820(void* part);
void FUN_1405fb3c0(Item_FUN_1405fb3c0* item, void* context);

uint32_t FUN_140eddfa0(Owner_FUN_140eddfa0* owner, void* unused, ItemArray_FUN_140eddfa0* items)
{
    FUN_14072a820(owner->part);
    Item_FUN_1405fb3c0** it = items->begin();
    Item_FUN_1405fb3c0** last = items->end();
    for (; it != last; ++it) {
        Item_FUN_1405fb3c0* item = *it;
        if (item)
            FUN_1405fb3c0(item, owner->context);
    }
    return owner->result;
}
}   // namespace f4m_140eddfa0
