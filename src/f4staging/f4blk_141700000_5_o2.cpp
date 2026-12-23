// src/f4staging/f4blk_141700000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141705380
namespace f4m_141705380 {
struct IndexList_141705380 {
    char unk00[0x18];
    int16_t* indices;   
    int32_t count;      
};

bool FUN_141705380(IndexList_141705380* list, int16_t* result)
{
    bool foundDuplicate = false;
    *result = -1;
    for (int i = 0; i < list->count; ++i) {
        if (foundDuplicate)
            break;
        if (list->indices[i] == -1) {
            if (*result == -1)
                *result = (int16_t)i;
            else
                foundDuplicate = true;
        }
    }
    if (!foundDuplicate && *result != -1)
        return true;
    return false;
}
}   // namespace f4m_141705380

// @f4 0x1417053e0
namespace f4m_1417053e0 {
extern "C" void* FUN_141b97e00(void* self, const void* key);
extern "C" void FUN_141b97c30(void* self, void* entry);
extern "C" void* DAT_145c0a960;

extern "C" void* FUN_1417053e0(void* self, void* obj)
{
    void* entry = FUN_141b97e00(obj, &DAT_145c0a960);
    while (entry != nullptr) {
        FUN_141b97c30(obj, entry);
        entry = FUN_141b97e00(obj, &DAT_145c0a960);
    }
    return nullptr;
}
}   // namespace f4m_1417053e0

// @f4 0x141705bc0
namespace f4m_141705bc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
};

struct Object2
{
    char pad0[48];
    Object3* volatile m30;
    int32_t m38;
};

struct Object3
{
    void* m0;
};

extern unsigned char DAT_145b07370[];
void* FUN_1414ff3b0(void*, Object*);
Object2* FUN_141748eb0(void*, void*, int);

uint32_t FUN_141705bc0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    uint32_t ret_p2;
    {
      Object2* result2 = (Object2*)(FUN_141748eb0(apArg1, (FUN_1414ff3b0(DAT_145b07370, apArg2)), 0));
    if (result2 != 0)
    {
        if (result2->m38 > 0)
        {
            apArg2->m0 = result2->m30->m0;
        }
        ret_p2 = (((result2->m38))); goto exit_p2;
    }
    
}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141705bc0

// @f4 0x141705c30
namespace f4m_141705c30 {
extern "C" void FUN_141b13830(void* self);
extern "C" void* FUN_141b138a0(void* self, uint32_t size);
extern "C" void* FUN_14170ea10(void* self);
extern "C" void FUN_14170f4d0(void* self, void* a, void* b);

struct Cls_141705c30 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint8_t unk3c[4];
    uint8_t unk40[8];
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    uint32_t unk60;
};

extern "C" Cls_141705c30* FUN_141705c30(Cls_141705c30* self, uint32_t arg2, void* arg3)
{
    FUN_141b13830(self);
    self->unk08 = nullptr;
    self->unk10 = &self->unk08;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    FUN_141b13830(&self->unk40);
    self->unk48 = 0;
    self->unk4c = 6;
    self->unk50 = nullptr;
    self->unk58 = nullptr;
    void* rax = FUN_141b138a0(&self->unk40, 0x80);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x68) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30) = nullptr;
    self->unk50 = rax;
    self->unk60 = arg2;
    if (arg3 != nullptr) {
        void* p = FUN_14170ea10(self);
        if (p != nullptr) {
            *reinterpret_cast<void**>(p) = arg3;
        }
        FUN_14170f4d0(&self->unk40, &arg3, &arg3);
    }
    return self;
}
}   // namespace f4m_141705c30

// @f4 0x141705d00
namespace f4m_141705d00 {
extern bool FUN_14170f3b0(void *collection, void **first, void **last);
extern void **FUN_14170ea10(void *owner);

// src: reasoned transfer of an accepted pointer into the next available slot.
uint32_t TransferAcceptedPointer(void *owner, void *value) {
  bool accepted = FUN_14170f3b0(static_cast<uint8_t *>(owner) + 0x40,
                               &value, &value);
  if (accepted) {
    void **slot = FUN_14170ea10(owner);
    if (slot)
      *slot = value;
  }
  return accepted;
}
}   // namespace f4m_141705d00

// @f4 0x141705fa0
namespace f4m_141705fa0 {
// String pointer whose lowest bit is an ownership flag.
struct TaggedString {
    uintptr_t stringAndFlag;

    const char* c_str() const { return reinterpret_cast<const char*>(stringAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Behavior graph node: reference-counted header, bindings, user data and name.
struct GraphNode {
    const void* const* vtable;    // 0x00
    uint32_t refCount;            // 0x08
    void* bindingSet;             // 0x10
    void* bindablesData;          // 0x18
    int32_t bindablesSize;        // 0x20
    int32_t bindablesCapacity;    // 0x24
    bool bindablesCached;         // 0x28
    bool enableChanged;           // 0x29
    uint64_t userData;            // 0x30
    TaggedString name;            // 0x38
};

// Fixed-capacity path text buffer.
struct PathText {
    void FUN_14003b0a0(const char* text, size_t length);   // Set
    void FUN_1400395c0(const char* text);                  // Append
};

// Builds "<parent name>/<name>", or just the name when there is no parent.
void FUN_141705fa0(const GraphNode* parent, const TaggedString& name, PathText& path)
{
    path.FUN_14003b0a0("", 0);
    if (parent) {
        path.FUN_1400395c0(parent->name.c_str());
        path.FUN_1400395c0("/");
    }
    path.FUN_1400395c0(name.c_str());
}
}   // namespace f4m_141705fa0
