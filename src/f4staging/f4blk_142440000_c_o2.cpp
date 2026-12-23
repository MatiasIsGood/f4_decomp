// src/f4staging/f4blk_142440000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14244c230
namespace f4m_14244c230 {
extern char DAT_143028610;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14244c230() const;
};

const void* BGSProcedureRangeExecState::FUN_14244c230() const
{
    return &DAT_143028610;
}
}   // namespace f4m_14244c230

// @f4 0x14244c240
namespace f4m_14244c240 {
extern char DAT_143029570;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14244c240() const;
};

const void* BGSProcedureRangeExecState::FUN_14244c240() const
{
    return &DAT_143029570;
}
}   // namespace f4m_14244c240

// @f4 0x14244c250
namespace f4m_14244c250 {
extern unsigned char DAT_143028f68[];

void FUN_14244c030(void*, void*, int, void*, void*, void*);

void FUN_14244c250(void* object, void* object2, void* object3, void* object4)
{
    FUN_14244c030(DAT_143028f68, object, 0, object2, object3, object4);
}
}   // namespace f4m_14244c250

// @f4 0x14244c280
namespace f4m_14244c280 {
extern unsigned char DAT_143028f68[];

void FUN_14244c030(void*, void*, uint32_t, void*, void*, void*);

void FUN_14244c280(void* object, void* object2, void* object3, void* object4)
{
    FUN_14244c030(DAT_143028f68, object, 1, object2, object3, object4);
}
}   // namespace f4m_14244c280

// @f4 0x14244c2b0
namespace f4m_14244c2b0 {
extern "C" int32_t FUN_14244bfc0(void* self);
extern "C" void FUN_14244c250();
extern "C" void FUN_14244c280();
extern "C" void FUN_14244b300();

struct Target_14244c2b0 {
    void* vtable0;
    void* vtable8;
    uint8_t unk10[0x58];
    void* field68;
    uint8_t unk70[0x1d];
    uint8_t field8d;
    uint8_t unk8e[2];
    void* field90;
};

extern "C" int32_t FUN_14244c2b0(Target_14244c2b0* self, void* param_rdx, void* param_r8)
{
    int32_t result = FUN_14244bfc0(param_r8);
    if (result == -1) {
        return 0;
    }
    self->field8d = static_cast<uint8_t>(result);
    self->field90 = param_rdx;
    self->vtable0 = reinterpret_cast<void*>(&FUN_14244c250);
    self->vtable8 = reinterpret_cast<void*>(&FUN_14244c280);
    self->field68 = reinterpret_cast<void*>(&FUN_14244b300);
    *reinterpret_cast<void**>(param_rdx) = self;
    return 1;
}
}   // namespace f4m_14244c2b0

// @f4 0x14244c3f0
namespace f4m_14244c3f0 {
struct XmlEncoding;

typedef const XmlEncoding* (*FindEncoding)(const XmlEncoding*, const char*, const char*);

const XmlEncoding* FUN_14244c320(const XmlEncoding* encoding, const char* name, const char* nameEnd);
int FUN_14244b5b0(FindEncoding findEncoding, int isTextDeclaration,
                  const XmlEncoding* encoding, const char* begin, const char* end,
                  const char** errorPosition, const char** version, const char** versionEnd,
                  const char** encodingName, const XmlEncoding** declaredEncoding, int* standalone);

int FUN_14244c3f0(int isTextDeclaration, const XmlEncoding* encoding, const char* begin,
                  const char* end, const char** errorPosition, const char** version,
                  const char** versionEnd, const char** encodingName,
                  const XmlEncoding** declaredEncoding, int* standalone)
{
    return FUN_14244b5b0(FUN_14244c320, isTextDeclaration, encoding, begin, end,
                         errorPosition, version, versionEnd, encodingName, declaredEncoding,
                         standalone);
}
}   // namespace f4m_14244c3f0

// @f4 0x14244c460
namespace f4m_14244c460 {
extern char DAT_143028430;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14244c460() const;
};

const void* BGSProcedureRangeExecState::FUN_14244c460() const
{
    return &DAT_143028430;
}
}   // namespace f4m_14244c460

// @f4 0x14244c470
namespace f4m_14244c470 {
extern char DAT_143029390;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14244c470() const;
};

const void* BGSProcedureRangeExecState::FUN_14244c470() const
{
    return &DAT_143029390;
}
}   // namespace f4m_14244c470

// @f4 0x14244c480
namespace f4m_14244c480 {
extern unsigned char DAT_143029178[];

void FUN_14244c030(void*, void*, int, void*, void*, void*);

void FUN_14244c480(void* object, void* object2, void* object3, void* object4)
{
    FUN_14244c030(DAT_143029178, object, 0, object2, object3, object4);
}
}   // namespace f4m_14244c480

// @f4 0x14244c4b0
namespace f4m_14244c4b0 {
extern unsigned char DAT_143029178[];

void FUN_14244c030(void*, void*, uint32_t, void*, void*, void*);

void FUN_14244c4b0(void* object, void* object2, void* object3, void* object4)
{
    FUN_14244c030(DAT_143029178, object, 1, object2, object3, object4);
}
}   // namespace f4m_14244c4b0

// @f4 0x14244c4e0
namespace f4m_14244c4e0 {
extern "C" int32_t FUN_14244bfc0(void* self);
extern "C" void FUN_14244c480();
extern "C" void FUN_14244c4b0();
extern "C" void FUN_14244b300();

struct Target_14244c2b0 {
    void* vtable0;
    void* vtable8;
    uint8_t unk10[0x58];
    void* field68;
    uint8_t unk70[0x1d];
    uint8_t field8d;
    uint8_t unk8e[2];
    void* field90;
};

extern "C" int32_t FUN_14244c4e0(Target_14244c2b0* self, void* param_rdx, void* param_r8)
{
    int32_t result = FUN_14244bfc0(param_r8);
    if (result == -1) {
        return 0;
    }
    self->field8d = static_cast<uint8_t>(result);
    self->field90 = param_rdx;
    self->vtable0 = reinterpret_cast<void*>(&FUN_14244c480);
    self->vtable8 = reinterpret_cast<void*>(&FUN_14244c4b0);
    self->field68 = reinterpret_cast<void*>(&FUN_14244b300);
    *reinterpret_cast<void**>(param_rdx) = self;
    return 1;
}
}   // namespace f4m_14244c4e0

// @f4 0x14244c620
namespace f4m_14244c620 {
void FUN_14244c550(unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth);

void FUN_14244b5b0(void* object, unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth);

void FUN_14244c620(unsigned int first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth)
{
    FUN_14244b5b0(&FUN_14244c550, first, second, third, fourth, fifth, sixth, seventh, eighth, ninth, tenth);
}
}   // namespace f4m_14244c620

// @f4 0x14244c690
namespace f4m_14244c690 {
struct UnkStruct_14244bce0 {
    uint8_t unk00[0xca];
    uint8_t unkca;
};

extern "C" UnkStruct_14244bce0* FUN_14244bce0();

void FUN_14244c690()
{
    UnkStruct_14244bce0* ptr = FUN_14244bce0();

    if (ptr != nullptr)
    {
        ptr->unkca = 0x17;
    }
}
}   // namespace f4m_14244c690

// @f4 0x14244c9d0
namespace f4m_14244c9d0 {
int FUN_14244c9d0()
{
    return 0;
}
}   // namespace f4m_14244c9d0

// @f4 0x14244c9e0
namespace f4m_14244c9e0 {
extern unsigned char DAT_14244c9d0[];

uint32_t FUN_14244c9e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!(value1 != 0)) {
        if (!(static_cast<uint32_t>(arg2) != 0x1c)) {
            return 0x3b;
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14244c9d0);
        return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14244c9d0)) | 0xffffffffu);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14244c9d0);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14244c9d0)) | 0xffffffffu);
}
}   // namespace f4m_14244c9e0
