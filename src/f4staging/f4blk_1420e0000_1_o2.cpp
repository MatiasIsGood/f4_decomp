// src/f4staging/f4blk_1420e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1420e1bc0
namespace f4m_1420e1bc0 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
};

unsigned char FUN_142086f10(unsigned __int64);
void FUN_1420ce7d0(unsigned __int64, unsigned int);

void FUN_1420e1bc0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u40;
	unsigned char r0 = FUN_142086f10(v0);
	FUN_1420ce7d0(v0, (unsigned char)r0);
}
}   // namespace f4m_1420e1bc0

// @f4 0x1420e1d00
namespace f4m_1420e1d00 {
uint64_t FUN_142087300(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420d0e90(uint64_t, double);

uint64_t FUN_1420e1d00(uint64_t arg1)
{
    uint8_t outputValue1;
    double outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult1 = FUN_142087300(value1, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value3 = outputValue1;
    if (value3 == 0) {
        return callResult1;
    }
    const double value4 = outputValue2;
    const uint64_t callResult2 = FUN_1420d0e90(value1, value4);
    return callResult2;
}
}   // namespace f4m_1420e1d00

// @f4 0x1420e1e40
namespace f4m_1420e1e40 {
extern uint64_t FUN_142087060(uint64_t, uint64_t, uint64_t);
extern void FUN_1420d21f0(uint64_t, uint64_t);

void FUN_1420e1e40(int64_t argument1)
{
  uint64_t value1;
  char *value2;
  uint8_t buffer8 [4];
  uint32_t buffer10 [2];

  value1 = *(uint64_t *)(argument1 + 0x40);
  value2 = (char *)FUN_142087060((uint64_t)(value1), (uint64_t)(buffer8), (uint64_t)(buffer10));
  if (*value2 != '\0') {
    FUN_1420d21f0((uint64_t)(value1), (uint64_t)(buffer10[0]));
  }
  return;
}
}   // namespace f4m_1420e1e40

// @f4 0x1420e1e90
namespace f4m_1420e1e90 {
// An engine object whose reference count is the word at +0x18.  src: reasoned name
struct RefCounted {
    char reserved[0x18];
    long refCount;
};

// Describes a resource kind; the low five bits hold the kind code.  src: reasoned name
struct ResourceKind {
    uint32_t flags;
    char reserved[0xc];
    void* owner;
};

// The object this routine inspects.  src: reasoned name
struct ResourceOwner {
    char reserved[0x40];
    ResourceKind* kind;
};

extern "C" void FUN_1421aca00(RefCounted* object);

// An error code paired with a counted detail record.  src: reasoned name
struct ErrorRecord {
    uint32_t code;
    uint32_t reserved;
    RefCounted* detail;

    ~ErrorRecord()
    {
        RefCounted* held = detail;
        if (--held->refCount == 0)
            FUN_1421aca00(held);
    }
};

ErrorRecord FUN_14205fb80(uint32_t code, ResourceOwner* owner);
extern "C" void FUN_1420d8400(ResourceOwner* owner, ErrorRecord* record, void* name);
extern char DAT_142ebdf70[];

// FUN_1420e1e90: reports an error when the owner's kind code is unset, or is
// one of the standalone kinds (10, 12-15) without an owner.
void FUN_1420e1e90(ResourceOwner* self)
{
    ResourceKind* kind = self->kind;
    uint32_t code = kind->flags & 0x1f;
    if (code == 0 || (((code >= 12 && code <= 15) || code == 10) && kind->owner == nullptr)) {
        FUN_1420d8400(self, &FUN_14205fb80(0x3f1, self), DAT_142ebdf70);
    }
}
}   // namespace f4m_1420e1e90
