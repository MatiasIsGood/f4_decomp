// src/f4staging/f4blk_142050000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>

// @f4 0x14205b030
namespace f4m_14205b030 {
uint64_t FUN_14205b030(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    if (value5 == 0) {
        return arg1;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = ((value7 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_14205b030

// @f4 0x14205b060
namespace f4m_14205b060 {
struct SourceA_14205b060
{
    uint64_t unk00;
    uint64_t unk08;
};

struct SourceB_14205b060
{
    uint64_t unk00;
};

struct Target_14205b060
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Flagged_14205b060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;   
};

struct SourcePair_14205b060
{
    SourceA_14205b060* first;
    SourceB_14205b060* second;
};

Target_14205b060* FUN_14205b060(Target_14205b060* out, SourcePair_14205b060* source)
{
    SourceA_14205b060* a = source->first;
    out->unk00 = a->unk00;
    out->unk08 = a->unk08;

    Flagged_14205b060* flagged = (Flagged_14205b060*)source->second->unk00;
    out->unk10 = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->flags;
        flags = (flags + 1) & 0x8fbfffff;
        flagged->flags = flags;
    }
    return out;
}
}   // namespace f4m_14205b060

// @f4 0x14205b0a0
namespace f4m_14205b0a0 {
struct A_14205b0a0
{
    char pad00[0x18];
    uint32_t refCount;      // 0x18
};

struct B_14205b0a0
{
    char pad00[0x20];
    uint32_t flags;         // 0x20
};

struct Handle_14205b0a0
{
    A_14205b0a0* first;     // 0x00
    B_14205b0a0* second;    // 0x08
    void* third;            // 0x10

    Handle_14205b0a0* FUN_14205b0a0(const Handle_14205b0a0* other);
};

Handle_14205b0a0* Handle_14205b0a0::FUN_14205b0a0(const Handle_14205b0a0* other)
{
    first = other->first;
    ++first->refCount;
    second = other->second;
    if (second)
        second->flags = (second->flags + 1) & 0x8fbfffff;
    third = other->third;
    return this;
}
}   // namespace f4m_14205b0a0

// @f4 0x14205b0e0
namespace f4m_14205b0e0 {
struct Inner_14205b0e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Mid_14205b0e0 {
    Inner_14205b0e0* unk00;
    Inner_14205b0e0* unk08;
};

struct Src_14205b0e0 {
    Mid_14205b0e0* unk00;
    void* unk08;
};

struct Out_14205b0e0 {
    Inner_14205b0e0* unk00;
    Inner_14205b0e0* unk08;
    void* unk10;
};

extern "C" Out_14205b0e0* FUN_14205b0e0(Out_14205b0e0* self, Src_14205b0e0* src)
{
    Mid_14205b0e0* mid = src->unk00;
    Inner_14205b0e0* a = mid->unk00;
    self->unk00 = a;
    ++a->unk18;
    Inner_14205b0e0* b = mid->unk08;
    self->unk08 = b;
    if (b != nullptr) {
        uint32_t v = b->unk20;
        ++v;
        v &= 0x8FBFFFFF;
        b->unk20 = v;
    }
    Mid_14205b0e0* mid2 = static_cast<Mid_14205b0e0*>(src->unk08);
    self->unk10 = mid2->unk00;
    return self;
}
}   // namespace f4m_14205b0e0

// @f4 0x14205b120
namespace f4m_14205b120 {
uint64_t FUN_14205b120(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    if (value4 == 0) {
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        return arg1;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value4 + 0x20);
    *reinterpret_cast<uint32_t*>(value4 + 0x20) = ((value6 + 1) & 0x8fbfffffu);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return arg1;
}
}   // namespace f4m_14205b120

// @f4 0x14205b150
namespace f4m_14205b150 {
// Reference-counted object stored in the source block.  src: reasoned name
struct RefObject {
    char pad000[0x18];
    uint32_t refCount;  // +0x18
};

// Flags object linked from the source block.  src: reasoned name
struct FlagsObject {
    char pad000[0x20];
    uint32_t flags;     // +0x20
};

// Two pointers selected by the source.  src: reasoned name
struct SourceBlock {
    RefObject* object;  // +0
    FlagsObject* flags; // +8
};

// Source of the copy.  src: reasoned name
struct CopySource {
    SourceBlock* block; // +0
    uint8_t* mode;      // +8
};

// Result of the copy.  src: reasoned name
struct CopyResult {
    RefObject* object;  // +0
    FlagsObject* flags; // +8
    uint8_t mode;       // +0x10
};

// Copies the selected object, its flags and the mode byte.  src: reasoned name
CopyResult* FUN_14205b150(CopyResult* dst, CopySource* src)
{
    SourceBlock* block = src->block;
    RefObject* object = block->object;
    dst->object = object;
    ++object->refCount;

    FlagsObject* flags = block->flags;
    dst->flags = flags;
    if (flags) {
        uint32_t value = flags->flags;
        value = (value + 1) & 0x8fbfffff;
        flags->flags = value;
    }

    dst->mode = *src->mode;
    return dst;
}
}   // namespace f4m_14205b150

// @f4 0x14205b190
namespace f4m_14205b190 {
struct FUN_14205b190_Src {
    uint64_t unk00;
    uint32_t unk08;
};

struct FUN_14205b190_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" FUN_14205b190_Src* FUN_14205b190(FUN_14205b190_Src* self, FUN_14205b190_Src* src)
{
    uint64_t ptr = src->unk00;
    if (ptr != 0)
    {
        FUN_14205b190_Ref* ref = reinterpret_cast<FUN_14205b190_Ref*>(ptr);
        ++ref->unk18;
    }

    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    return self;
}
}   // namespace f4m_14205b190

// @f4 0x14205b1b0
namespace f4m_14205b1b0 {
// src: PC_PDB_2019 0x14205b1b0
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNode
{
public:
    uint8_t pad[0x18];
    volatile uint32_t refCount;   // 0x18
    void AddRef() { ++refCount; }
};
class Ptr
{
public:
    ASStringNode* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& o)
    {
        if (o.pObject)
            o.pObject->AddRef();
        pObject = o.pObject;
    }
};
}}}

struct NodeRef
{
    const Scaleform::GFx::AS3::Ptr* pFirst;   // 0x00
    const uint32_t* pSecond;                  // 0x08
};
struct HashNode
{
    Scaleform::GFx::AS3::Ptr First;  // 0x00
    uint32_t Second;                 // 0x08
    HashNode(const NodeRef& src);
};

HashNode::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}
}   // namespace f4m_14205b1b0

// @f4 0x14205b1e0
namespace f4m_14205b1e0 {
struct FUN_14205b1e0_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// Reasoned: a handle (a counted reference and an owner); the copy constructor.
struct FUN_14205b1e0_Handle
{
    FUN_14205b1e0_Handle* FUN_14205b1e0(const FUN_14205b1e0_Handle& other);

    FUN_14205b1e0_Shared* shared; // 0x00
    void*                 owner;  // 0x08
};

FUN_14205b1e0_Handle* FUN_14205b1e0_Handle::FUN_14205b1e0(const FUN_14205b1e0_Handle& other)
{
    shared = other.shared;
    ++shared->refCount;
    owner = other.owner;
    return this;
}
}   // namespace f4m_14205b1e0

// @f4 0x14205b200
namespace f4m_14205b200 {
struct RefCounted {
  uint64_t data0;
  uint64_t data1;
  uint64_t data2;
  uint32_t references;
};

struct InputPair {
  RefCounted **first;
  RefCounted **second;
};

struct OutputPair {
  RefCounted *first;
  RefCounted *second;
};

OutputPair *FUN_14205b200(OutputPair *output, InputPair *input) {
  output->first = *input->first;
  ++output->first->references;
  output->second = *input->second;
  return output;
}
}   // namespace f4m_14205b200

// @f4 0x14205b220
namespace f4m_14205b220 {
struct ObservedLayout2 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

uint64_t FUN_14205b220(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    typed1->field0 = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint32_t value121 = typed2->field8;
    typed1->field8 = value121;
    const uint64_t value181 = typed2->field10;
    typed1->field10 = value181;
    const uint64_t value261 = typed2->field18;
    typed1->field18 = value261;
    const uint64_t value341 = typed2->field20;
    typed1->field20 = value341;
    const uint32_t value421 = typed2->field8;
    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value421 >> 9)) & 1) == 0)) {
            const uint64_t value631 = typed2->field10;
            *reinterpret_cast<uint32_t*>(value631) = (*reinterpret_cast<const uint32_t*>(value631) + 1);
        } else {
            if (!((value421 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value421 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value901 = typed2->field20;
                            if (!(value901 == 0)) {
                                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value901 + 0x20);
                                *reinterpret_cast<uint32_t*>(value901 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value961 = typed2->field18;
                        if (!(value961 == 0)) {
                            const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                            *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1221 = typed2->field18;
                *reinterpret_cast<uint32_t*>(value1221 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1221 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_14205b220

// @f4 0x14205b2b0
namespace f4m_14205b2b0 {
struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

uint64_t FUN_14205b2b0(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(value1);
    typed1->field0 = value61;
    *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    const uint64_t value161 = typed2->field8;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value161);
    typed1->field8 = value201;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
    typed1->field10 = value261;
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
    typed1->field18 = value341;
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value161 + 0x18);
    typed1->field20 = value421;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(value161);
    if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value501 >> 9)) & 1) == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
            *reinterpret_cast<uint32_t*>(value711) = (*reinterpret_cast<const uint32_t*>(value711) + 1);
        } else {
            if (!((value501 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value501 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value981 = *reinterpret_cast<const uint64_t*>(value161 + 0x18);
                            if (!(value981 == 0)) {
                                const uint32_t value1131 = *reinterpret_cast<const uint32_t*>(value981 + 0x20);
                                *reinterpret_cast<uint32_t*>(value981 + 0x20) = ((value1131 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
                        if (!(value1041 == 0)) {
                            const uint32_t value1131 = *reinterpret_cast<const uint32_t*>(value1041 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1041 + 0x20) = ((value1131 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1301 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
                *reinterpret_cast<uint32_t*>(value1301 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1301 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_14205b2b0

// @f4 0x14205b340
namespace f4m_14205b340 {
uint64_t FUN_14205b340(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    if (value3 == 0) {
        return arg1;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3 + 0x20);
    *reinterpret_cast<uint32_t*>(value3 + 0x20) = ((value5 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_14205b340

// @f4 0x14205b370
namespace f4m_14205b370 {
uint64_t FUN_14205b370(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value5;
    if (value5 == 0) {
        return arg1;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = ((value7 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_14205b370

// @f4 0x14205b3a0
namespace f4m_14205b3a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3a0

// @f4 0x14205b3b0
namespace f4m_14205b3b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3b0

// @f4 0x14205b3c0
namespace f4m_14205b3c0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3c0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3c0

// @f4 0x14205b3d0
namespace f4m_14205b3d0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3d0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3d0

// @f4 0x14205b3e0
namespace f4m_14205b3e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3e0

// @f4 0x14205b3f0
namespace f4m_14205b3f0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b3f0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b3f0

// @f4 0x14205b400
namespace f4m_14205b400 {
struct FUN_14205b400_Object {
    void* data;
};

// Constructor: clears the single pointer member.
FUN_14205b400_Object* FUN_14205b400(FUN_14205b400_Object* object)
{
    object->data = 0;
    return object;
}
}   // namespace f4m_14205b400

// @f4 0x14205b410
namespace f4m_14205b410 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b410(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b410

// @f4 0x14205b420
namespace f4m_14205b420 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b420(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b420

// @f4 0x14205b430
namespace f4m_14205b430 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b430(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b430

// @f4 0x14205b440
namespace f4m_14205b440 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b440(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b440

// @f4 0x14205b450
namespace f4m_14205b450 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b450(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b450

// @f4 0x14205b460
namespace f4m_14205b460 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b460(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b460

// @f4 0x14205b470
namespace f4m_14205b470 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b470(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b470

// @f4 0x14205b480
namespace f4m_14205b480 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b480(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b480

// @f4 0x14205b490
namespace f4m_14205b490 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b490(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b490

// @f4 0x14205b4a0
namespace f4m_14205b4a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4a0

// @f4 0x14205b4b0
namespace f4m_14205b4b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4b0

// @f4 0x14205b4c0
namespace f4m_14205b4c0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4c0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4c0

// @f4 0x14205b4d0
namespace f4m_14205b4d0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4d0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4d0

// @f4 0x14205b4e0
namespace f4m_14205b4e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4e0

// @f4 0x14205b4f0
namespace f4m_14205b4f0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b4f0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b4f0

// @f4 0x14205b500
namespace f4m_14205b500 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b500(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b500

// @f4 0x14205b510
namespace f4m_14205b510 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b510(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b510

// @f4 0x14205b520
namespace f4m_14205b520 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b520(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b520

// @f4 0x14205b530
namespace f4m_14205b530 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b530(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b530

// @f4 0x14205b540
namespace f4m_14205b540 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b540(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b540

// @f4 0x14205b550
namespace f4m_14205b550 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b550(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b550

// @f4 0x14205b560
namespace f4m_14205b560 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b560(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b560

// @f4 0x14205b570
namespace f4m_14205b570 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b570(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b570

// @f4 0x14205b580
namespace f4m_14205b580 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b580(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b580

// @f4 0x14205b590
namespace f4m_14205b590 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b590(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b590

// @f4 0x14205b5a0
namespace f4m_14205b5a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b5a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b5a0

// @f4 0x14205b5b0
namespace f4m_14205b5b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b5b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b5b0

// @f4 0x14205b5c0
namespace f4m_14205b5c0 {
// A pair of an empty link and a value pointer.
struct LinkAndValue_14205b5c0
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue_14205b5c0* FUN_14205b5c0(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue_14205b5c0* LinkAndValue_14205b5c0::FUN_14205b5c0(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace f4m_14205b5c0

// @f4 0x14205b5d0
namespace f4m_14205b5d0 {
// A pair of an empty link and a value pointer.
struct LinkAndValue_14205b5d0
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue_14205b5d0* FUN_14205b5d0(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue_14205b5d0* LinkAndValue_14205b5d0::FUN_14205b5d0(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace f4m_14205b5d0

// @f4 0x14205b5e0
namespace f4m_14205b5e0 {
// A pair of an empty link and a value pointer.
struct LinkAndValue_14205b5e0
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue_14205b5e0* FUN_14205b5e0(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue_14205b5e0* LinkAndValue_14205b5e0::FUN_14205b5e0(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace f4m_14205b5e0

// @f4 0x14205b5f0
namespace f4m_14205b5f0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b5f0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b5f0

// @f4 0x14205b600
namespace f4m_14205b600 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b600(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b600

// @f4 0x14205b610
namespace f4m_14205b610 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b610(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b610

// @f4 0x14205b620
namespace f4m_14205b620 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b620(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b620

// @f4 0x14205b630
namespace f4m_14205b630 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b630(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b630

// @f4 0x14205b640
namespace f4m_14205b640 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b640(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b640

// @f4 0x14205b650
namespace f4m_14205b650 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b650(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b650

// @f4 0x14205b660
namespace f4m_14205b660 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b660(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b660

// @f4 0x14205b670
namespace f4m_14205b670 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b670(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b670

// @f4 0x14205b680
namespace f4m_14205b680 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14205b680(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14205b680

// @f4 0x14205b690
namespace f4m_14205b690 {
struct FUN_14205b690_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14205b690_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14205b690_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" FUN_14205b690_Target* FUN_14205b690(FUN_14205b690_Target* self, FUN_14205b690_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;

    uint64_t counter_ptr_raw = src->unk10;
    self->unk10 = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        FUN_14205b690_CounterObject* counter_obj = (FUN_14205b690_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace f4m_14205b690

// @f4 0x14205b6c0
namespace f4m_14205b6c0 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct Payload {
    char pad00[0x20];
    uint32_t flags;   // +0x20
};

// The object filled in here.  src: reasoned name
struct Holder {
    void* value;      // +0x00
    char pad08[0x08];
    Payload* payload; // +0x10
};

// Stores the value and the payload, taking the payload reference.  src: reasoned name
Holder* FUN_14205b6c0(Holder* self, Payload** source, void* value)
{
    self->value = value;

    Payload* payload = *source;
    self->payload = payload;
    if (payload != NULL) {
        payload->flags = (payload->flags + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace f4m_14205b6c0

// @f4 0x14205b6f0
namespace f4m_14205b6f0 {
struct FUN_14205b690_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14205b690_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14205b690_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" FUN_14205b690_Target* FUN_14205b6f0(FUN_14205b690_Target* self, FUN_14205b690_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;

    uint64_t counter_ptr_raw = src->unk10;
    self->unk10 = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        FUN_14205b690_CounterObject* counter_obj = (FUN_14205b690_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace f4m_14205b6f0

// @f4 0x14205b720
namespace f4m_14205b720 {
uint64_t FUN_14205b720(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    if (value2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2 + 0x20);
    *reinterpret_cast<uint32_t*>(value2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_14205b720

// @f4 0x14205b750
namespace f4m_14205b750 {
struct FUN_14205b750_Struct {
    uint64_t unk00;
    uint64_t unk08;
    struct FUN_14205b750_Target {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
    }* target;
};

extern "C" FUN_14205b750_Struct* FUN_14205b750(FUN_14205b750_Struct* self, FUN_14205b750_Struct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->target = source->target;
    self->target->unk18++;

    return self;
}
}   // namespace f4m_14205b750

// @f4 0x14205b770
namespace f4m_14205b770 {
// An object with a plain (non-atomic) reference count at 0x18.
struct FUN_14205b770_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// Reasoned: a handle holding an owner and a counted reference.
struct FUN_14205b770_Handle
{
    FUN_14205b770_Handle(FUN_14205b770_Shared* const& s, void* o) : owner(o), shared(s) { ++shared->refCount; }
    FUN_14205b770_Handle* FUN_14205b770(FUN_14205b770_Shared* const& shared, void* owner);

    void*                 owner;  // 0x00
    uint64_t              unk08;
    FUN_14205b770_Shared* shared; // 0x10
};

FUN_14205b770_Handle* FUN_14205b770_Handle::FUN_14205b770(FUN_14205b770_Shared* const& s, void* o)
{
    this->FUN_14205b770_Handle::FUN_14205b770_Handle(s, o);
    return this;
}
}   // namespace f4m_14205b770

// @f4 0x14205b790
namespace f4m_14205b790 {
struct Data
{
    uint32_t value;
    uint8_t unknown004[0x4];
    void* pointer;
};

struct Result
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t value;
    uint8_t unknown014[0x4];
    void* pointer;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Result* FUN_14205b790(Result* result, const Data* data, void* source)
{
    result->unknown000 = source;
    result->value = data->value;
    void* pointer = data->pointer;
    result->pointer = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace f4m_14205b790

// @f4 0x14205b7c0
namespace f4m_14205b7c0 {
struct Nested
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

struct Input
{
    uint32_t* unknown000;
    Nested** unknown008;
};

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
    uint8_t unknown014[0x4];
    Nested* unknown018;
};

Object* FUN_14205b7c0(Object* object, Input* input, void* value)
{
    object->unknown000 = value;
    object->unknown010 = *input->unknown000;
    Nested* nested = *input->unknown008;
    object->unknown018 = nested;
    if (nested != nullptr)
    {
        nested->unknown020 = (nested->unknown020 + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace f4m_14205b7c0

// @f4 0x14205b7f0
namespace f4m_14205b7f0 {
struct FUN_14205b7f0_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct FUN_14205b7f0_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct FUN_14205b7f0_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" FUN_14205b7f0_Target* FUN_14205b7f0(FUN_14205b7f0_Target* self, FUN_14205b7f0_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;

    uint64_t counter_ptr = src->unk18;
    self->unk18 = counter_ptr;

    if (counter_ptr != 0)
    {
        FUN_14205b7f0_CounterObject* counter_obj = (FUN_14205b7f0_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace f4m_14205b7f0

// @f4 0x14205b830
namespace f4m_14205b830 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* FUN_14205b830(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	return apThis;
}
}   // namespace f4m_14205b830

// @f4 0x14205b850
namespace f4m_14205b850 {
// src: REASONED initializes a value field and two fields read through the input pointers.
uintptr_t* InitializeWithIndirectQwordsAt0And10And18(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[2] = source[0][0];
    fields[3] = source[1][0];
    return fields;
}
}   // namespace f4m_14205b850

// @f4 0x14205b870
namespace f4m_14205b870 {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8And10To10And18To18(uint64_t* dest, const uint64_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
    return dest;
}
}   // namespace f4m_14205b870

// @f4 0x14205b8a0
namespace f4m_14205b8a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void FUN_14205af00(void*);

Object* FUN_14205b8a0(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	FUN_14205af00(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14205b8a0

// @f4 0x14205b8c0
namespace f4m_14205b8c0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void FUN_14205af90(void*);

Object* FUN_14205b8c0(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	FUN_14205af90(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14205b8c0

// @f4 0x14205b8e0
namespace f4m_14205b8e0 {
// FUN_14205af00 copies the embedded subobject (refcounted handle).  src: modding community
void FUN_14205af00(void* destination, const void* source);

struct Embedded {
    // Opaque subobject copied by FUN_14205af00.  src: modding community
};

struct Block {
    uint64_t first;
    uint64_t second;
    Embedded embedded;
};

// FUN_14205b8e0: copy one block into another, then copy the embedded handle.
// src: modding community (address-bound name; real name unknown)
Block* FUN_14205b8e0(Block* destination, const Block* source) {
    destination->first = source->first;
    destination->second = source->second;
    FUN_14205af00(&destination->embedded, &source->embedded);
    return destination;
}
}   // namespace f4m_14205b8e0

// @f4 0x14205ba50
namespace f4m_14205ba50 {
struct FUN_14205ba50_Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct FUN_14205ba50_Ref {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" FUN_14205ba50_Src* FUN_14205ba50(FUN_14205ba50_Src* self, FUN_14205ba50_Src* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    FUN_14205ba50_Ref* ref = reinterpret_cast<FUN_14205ba50_Ref*>(self->unk10);
    ++ref->unk18;
    self->unk18 = src->unk18;
    if (self->unk18 != 0) {
        FUN_14205ba50_Ref* ref2 = reinterpret_cast<FUN_14205ba50_Ref*>(self->unk18);
        ref2->unk20 = (ref2->unk20 + 1) & 0x8FBFFFFF;
    }
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_14205ba50

// @f4 0x14205baa0
namespace f4m_14205baa0 {
struct RefCounted_14205baa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;      
};

struct Flagged_14205baa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;    
};

struct Source_14205baa0
{
    RefCounted_14205baa0* ref;   
    Flagged_14205baa0* flagged;  
    uint8_t byte10;              
};

struct Dest_14205baa0
{
    void* unk00;                     
    uint64_t unk08;                  
    RefCounted_14205baa0* ref;       
    Flagged_14205baa0* flagged;      
    uint8_t byte20;                  
};

Dest_14205baa0* FUN_14205baa0(Dest_14205baa0* dest, Source_14205baa0* source, void* value)
{
    dest->unk00 = value;

    RefCounted_14205baa0* ref = source->ref;
    dest->ref = ref;
    ++ref->refCount;

    Flagged_14205baa0* flagged = source->flagged;
    dest->flagged = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->flags;
        ++flags;
        flags &= 0x8fbfffff;
        flagged->flags = flags;
    }

    dest->byte20 = source->byte10;
    return dest;
}
}   // namespace f4m_14205baa0

// @f4 0x14205bae0
namespace f4m_14205bae0 {
struct FUN_14205bae0_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct FUN_14205bae0_Outer {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    FUN_14205bae0_Inner* unk10;
    FUN_14205bae0_Inner* unk18;
    uint8_t unk20;
};

extern "C" FUN_14205bae0_Outer* FUN_14205bae0(FUN_14205bae0_Outer* self, void** src, void* value)
{
    self->unk00 = value;
    FUN_14205bae0_Inner** slot = (FUN_14205bae0_Inner**)*src;
    FUN_14205bae0_Inner* inner = *slot;
    self->unk10 = inner;
    inner->unk18++;
    FUN_14205bae0_Inner* other = slot[1];
    self->unk18 = other;
    if (other != nullptr) {
        other->unk20 = (other->unk20 + 1) & 0x8FBFFFFF;
    }
    uint8_t* flag = *(uint8_t**)((uint8_t*)src + 8);
    self->unk20 = *flag;
    return self;
}
}   // namespace f4m_14205bae0

// @f4 0x14205bb20
namespace f4m_14205bb20 {
// The reference-counted object behind the pointer at +0x10.  src: reasoned name
struct Inner {
    char pad00[0x18];
    uint32_t refCount;   // +0x18
};

// The object behind the pointer at +0x18.  src: reasoned name
struct FlagsObject {
    char pad00[0x20];
    uint32_t flags;      // +0x20
};

// The copied structure.  src: reasoned name
struct Copied {
    void* first;          // +0x00
    void* second;         // +0x08
    Inner* inner;         // +0x10
    FlagsObject* flags;   // +0x18
    uint8_t last;         // +0x20
};

// Copies the structure, taking the extra references.  src: reasoned name
Copied* FUN_14205bb20(Copied* dest, const Copied* source)
{
    dest->first = source->first;
    dest->second = source->second;
    dest->inner = source->inner;
    ++dest->inner->refCount;

    dest->flags = source->flags;
    if (dest->flags != NULL) {
        uint32_t flags = dest->flags->flags;
        flags = (flags + 1) & 0x8fbfffff;
        dest->flags->flags = flags;
    }

    dest->last = source->last;
    return dest;
}
}   // namespace f4m_14205bb20

// @f4 0x14205bb60
namespace f4m_14205bb60 {
struct Data
{
    uint32_t value;
    uint8_t unknown004[0x4];
    void* pointer;
};

struct Result
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t value;
    uint8_t unknown014[0x4];
    void* pointer;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Result* FUN_14205bb60(Result* result, const Data* data, void* source)
{
    result->unknown000 = source;
    result->value = data->value;
    void* pointer = data->pointer;
    result->pointer = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace f4m_14205bb60

// @f4 0x14205bb90
namespace f4m_14205bb90 {
struct Nested
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

struct Input
{
    uint32_t* unknown000;
    Nested** unknown008;
};

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
    uint8_t unknown014[0x4];
    Nested* unknown018;
};

Object* FUN_14205bb90(Object* object, Input* input, void* value)
{
    object->unknown000 = value;
    object->unknown010 = *input->unknown000;
    Nested* nested = *input->unknown008;
    object->unknown018 = nested;
    if (nested != nullptr)
    {
        nested->unknown020 = (nested->unknown020 + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace f4m_14205bb90

// @f4 0x14205bbc0
namespace f4m_14205bbc0 {
struct FUN_14205b7f0_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct FUN_14205b7f0_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct FUN_14205b7f0_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" FUN_14205b7f0_Target* FUN_14205bbc0(FUN_14205b7f0_Target* self, FUN_14205b7f0_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;

    uint64_t counter_ptr = src->unk18;
    self->unk18 = counter_ptr;

    if (counter_ptr != 0)
    {
        FUN_14205b7f0_CounterObject* counter_obj = (FUN_14205b7f0_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace f4m_14205bbc0

// @f4 0x14205bc00
namespace f4m_14205bc00 {
struct FUN_14205bc00_Src {
    uint64_t unk00;
    void* unk08;
};

struct FUN_14205bc00_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" FUN_14205bc00_Src* FUN_14205bc00(FUN_14205bc00_Src* self, FUN_14205bc00_Src* src)
{
    uint64_t val0 = src->unk00;
    self->unk00 = val0;
    void* ptr = src->unk08;
    if (ptr != nullptr)
    {
        FUN_14205bc00_Ref* ref = reinterpret_cast<FUN_14205bc00_Ref*>(ptr);
        ++ref->unk18;
    }
    ptr = src->unk08;
    self->unk08 = ptr;
    return self;
}
}   // namespace f4m_14205bc00

// @f4 0x14205bc20
namespace f4m_14205bc20 {
struct RenderContext;

struct SharedRenderData
{
    unsigned char dataState[0x18];
    uint32_t referenceCount;
};

struct RenderDataOwner
{
    RenderContext* context;
    SharedRenderData* data;

    RenderDataOwner* FUN_14205bc20(SharedRenderData* const& source, RenderContext* owner);
};

RenderDataOwner* RenderDataOwner::FUN_14205bc20(SharedRenderData* const& source, RenderContext* owner)
{
    context = owner;
    if (source)
        ++source->referenceCount;
    data = source;
    return this;
}
}   // namespace f4m_14205bc20

// @f4 0x14205bc40
namespace f4m_14205bc40 {
uint64_t * FUN_14205bc40(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)



{

  *argument1 = argument3;

  *(uint32_t *)(argument1 + 1) = *argument2;

  argument1[2] = 0;

  *(uint8_t *)(argument1 + 3) = *(uint8_t *)(argument2 + 4);

  *(uint8_t *)(argument2 + 4) = 0;

  argument1[2] = *(uint64_t *)(argument2 + 2);

  return argument1;

}
}   // namespace f4m_14205bc40

// @f4 0x14205bc70
namespace f4m_14205bc70 {
// Stand-in for the entry's handle member: a pointer adopted from the source node plus a
// one-byte counter that lives in the pointee. Assigning adopts the target, copies the
// counter and clears the source's counter.
struct NodeHandle
{
  uint64_t *target;
  uint8_t flags;

  NodeHandle& operator=(NodeHandle& other)
  {
    target = 0;
    flags = other.flags;
    uint64_t *adopted = other.target;
    other.flags = 0;
    target = adopted;
    return *this;
  }
};

uint64_t * FUN_14205bc70(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  NodeHandle *value1;
  NodeHandle &destHandle = *(NodeHandle *)&argument1[2];

  *argument1 = argument3;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)*argument2;
  value1 = (NodeHandle *)argument2[1];
  destHandle = *value1;
  return argument1;
}
}   // namespace f4m_14205bc70

// @f4 0x14205bca0
namespace f4m_14205bca0 {
struct FUN_14205bca0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" FUN_14205bca0_Struct* FUN_14205bca0(FUN_14205bca0_Struct* self, FUN_14205bca0_Struct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = 0;
    self->unk18 = source->unk18;
    source->unk18 = 0;
    self->unk10 = source->unk10;

    return self;
}
}   // namespace f4m_14205bca0

// @f4 0x14205bcd0
namespace f4m_14205bcd0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* FUN_14205bcd0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u8 = apArg1->u0;
	apThis->u10 = apArg1->u8;
	return apThis;
}
}   // namespace f4m_14205bcd0

// @f4 0x14205bcf0
namespace f4m_14205bcf0 {
// src: REASONED initializes a value field and two fields read through the input pointers.
uintptr_t* InitializeWithIndirectQwordsAt0And8And10(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[1] = source[0][0];
    fields[2] = source[1][0];
    return fields;
}
}   // namespace f4m_14205bcf0

// @f4 0x14205bd10
namespace f4m_14205bd10 {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8And10To10(uint64_t* dest, const uint64_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    return dest;
}
}   // namespace f4m_14205bd10

// @f4 0x14205bd30
namespace f4m_14205bd30 {
extern "C" void FUN_1421281b0(void* ptr);

struct Src_14205bd30 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Dst_14205bd30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" Dst_14205bd30* FUN_14205bd30(Dst_14205bd30* self, Src_14205bd30* src, uint64_t value)
{
    self->unk00 = value;
    self->unk08 = src->unk00;
    void* p = reinterpret_cast<void*>(src->unk08);
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
    return self;
}
}   // namespace f4m_14205bd30

// @f4 0x14205bd80
namespace f4m_14205bd80 {
extern "C" void FUN_1421281b0(void* self);

struct FUN_14205bd80_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" FUN_14205bd80_Struct* FUN_14205bd80(FUN_14205bd80_Struct* self, void** src, void* value)
{
    self->unk00 = value;
    void* p = *src;
    self->unk08 = *reinterpret_cast<void**>(p);
    void** q = reinterpret_cast<void**>(src[1]);
    void* r = *q;
    if (r != nullptr) {
        FUN_1421281b0(r);
    }
    self->unk10 = *q;
    self->unk18 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 8);
    return self;
}
}   // namespace f4m_14205bd80

// @f4 0x14205bdd0
namespace f4m_14205bdd0 {
extern "C" void FUN_1421281b0(void* ptr);

struct Src_14205bdd0 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" Src_14205bdd0* FUN_14205bdd0(Src_14205bdd0* self, Src_14205bdd0* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* p = src->unk10;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    return self;
}
}   // namespace f4m_14205bdd0

// @f4 0x14205bf00
namespace f4m_14205bf00 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void FUN_14205b220(void*);

Object* FUN_14205bf00(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	FUN_14205b220(&apThis->k8);
	return apThis;
}
}   // namespace f4m_14205bf00

// @f4 0x14205bf20
namespace f4m_14205bf20 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void FUN_14205b2b0(void*);

Object* FUN_14205bf20(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	FUN_14205b2b0(&apThis->k8);
	return apThis;
}
}   // namespace f4m_14205bf20

// @f4 0x14205bf40
namespace f4m_14205bf40 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_14205b220(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_14205bf40(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_14205b220(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_14205bf40
