// src/f4staging/f4blk_141d10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d120f0
namespace f4m_141d120f0 {
struct BinaryStream { void* implementation; };
struct ShaderFile { void* owner; BinaryStream stream; };
struct ShaderManager;
struct Shader;
struct Buffer;
struct BufferDescription {
    unsigned byteWidth, usage, bindFlags, cpuAccess, miscFlags, stride;
};
struct Device {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
    virtual long CreateBuffer(const BufferDescription*, const void*, Buffer**) = 0;
};

extern Device* DAT_14609bf88;
extern ShaderManager DAT_1461e0900;
extern Shader *DAT_1461ddbf0, *DAT_1461ddbf8, *DAT_1461ddc00, *DAT_1461ddc40, *DAT_1461ddc48, *DAT_1461ddc50, *DAT_1461ddc08, *DAT_1461ddc10, *DAT_1461ddc18;
extern Buffer *DAT_1461ddc20, *DAT_1461ddc30, *DAT_1461ddc38;
extern void FUN_141cc5a20(BinaryStream*, void*, unsigned);
extern Shader* FUN_141d10580(ShaderManager*, ShaderFile*);
extern Shader* FUN_141d10d40(ShaderManager*, ShaderFile*);


static inline void CreateConstants(unsigned byteWidth, Buffer** result)
{
    BufferDescription desc;
    desc.usage = 2;
    desc.bindFlags = 4;
    desc.cpuAccess = 0x10000;
    desc.miscFlags = 0;
    desc.stride = 0;
    desc.byteWidth = byteWidth;
    DAT_14609bf88->CreateBuffer(&desc, 0, result);
}

void FUN_141d120f0(ShaderManager*, ShaderFile* file)
{
    unsigned version = 0, major = 0, minor = 0, stage = 0, flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        DAT_1461ddbf0 = FUN_141d10580(&DAT_1461e0900, file);
    } else {
        DAT_1461ddbf0 = 0;
    }
    CreateConstants(80, &DAT_1461ddc20);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        DAT_1461ddbf8 = FUN_141d10580(&DAT_1461e0900, file);
        DAT_1461ddc00 = FUN_141d10d40(&DAT_1461e0900, file);
    } else {
        DAT_1461ddbf8 = 0;
    }
    CreateConstants(16, &DAT_1461ddc30);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        DAT_1461ddc40 = FUN_141d10580(&DAT_1461e0900, file);
    } else {
        DAT_1461ddc40 = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        DAT_1461ddc48 = FUN_141d10580(&DAT_1461e0900, file);
        DAT_1461ddc50 = FUN_141d10d40(&DAT_1461e0900, file);
    } else {
        DAT_1461ddc48 = 0;
        DAT_1461ddc50 = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        DAT_1461ddc08 = FUN_141d10580(&DAT_1461e0900, file);
    }
    CreateConstants(112, &DAT_1461ddc38);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    FUN_141cc5a20(&file->stream, &version, sizeof(version));
    FUN_141cc5a20(&file->stream, &major, sizeof(major));
    FUN_141cc5a20(&file->stream, &minor, sizeof(minor));
    FUN_141cc5a20(&file->stream, &stage, sizeof(stage));
    FUN_141cc5a20(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        DAT_1461ddc10 = FUN_141d10580(&DAT_1461e0900, file);
        DAT_1461ddc18 = FUN_141d10d40(&DAT_1461e0900, file);
    } else {
        DAT_1461ddc10 = 0;
        DAT_1461ddc18 = 0;
    }

}
}   // namespace f4m_141d120f0

// @f4 0x141d125e0
namespace f4m_141d125e0 {
extern int DAT_14609dbd8;
extern int DAT_14609dbdc;
extern int DAT_14609dbe0;
extern int DAT_14609dbe4;
extern int DAT_14609dbe8;
extern int DAT_14609dbec;

int FUN_141d125e0()
{
    DAT_14609dbd8 = 0;
    DAT_14609dbdc = 0;
    DAT_14609dbe0 = 0;
    DAT_14609dbe4 = 0;
    DAT_14609dbe8 = 0;
    DAT_14609dbec = 0;
    return 0;
}
}   // namespace f4m_141d125e0

// @f4 0x141d12610
namespace f4m_141d12610 {
extern std::atomic<uint32_t> DAT_14609dbd8;
extern unsigned char DAT_140000000[];
extern std::atomic<uint32_t> DAT_14609dbdc;

void FUN_141d12610(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint32_t atomicValue1 = static_cast<uint32_t>((&DAT_14609dbdc)->fetch_add(1));
        if (!(atomicValue1 >= 0x4000)) {
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dbf8) = arg5;
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dbf0) = arg3;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
            *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc08) = static_cast<uint32_t>(arg4);
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc00) = arg7;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
            return;
        }
        return;
    }
    const uint32_t atomicValue1 = static_cast<uint32_t>((&DAT_14609dbd8)->fetch_add(1));
    if (!(atomicValue1 >= 0x4000)) {
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dbf8) = arg5;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dbf0) = arg3;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc08) = static_cast<uint32_t>(arg4);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc00) = arg7;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
        return;
    }
    return;
}
}   // namespace f4m_141d12610

// @f4 0x141d126f0
namespace f4m_141d126f0 {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x141d126f0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_140000000[];
extern uint8_t DAT_14609dbe0[];
extern uint8_t DAT_14609dbe4[];

void FUN_141d126f0(uint8_t* self, bool a1, uint8_t* a2, uint32_t a3, uint8_t* a4, uint16_t a5, uint8_t* a6, uint8_t* a7, uint8_t* a8, uint32_t a9, uint16_t a10, uint8_t* a11)
{
    uint32_t v0;
    uint32_t r0;
    uint32_t r1;
    if (((uint8_t)a1 != (uint8_t)0x0)) {
        r0 = _InterlockedExchangeAdd((long*)DAT_14609dbe4, 1);
        if (((uint32_t)r0 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630531e) = (uint16_t)a10;
            return;
        } else {
            return;
        }
    } else {
        r1 = _InterlockedExchangeAdd((long*)DAT_14609dbe0, 1);
        if (((uint32_t)r1 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e531e) = (uint16_t)a10;
            v0 = (uint32_t)a10;
        } else {
            v0 = (uint32_t)r1;
        }
        return;
    }
}
}   // namespace f4m_141d126f0

// @f4 0x141d128a0
namespace f4m_141d128a0 {
extern std::atomic<uint32_t> DAT_14609dbe8;
extern unsigned char DAT_14619dbf0[];

void FUN_141d128a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&DAT_14609dbe8)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uintptr_t>(DAT_14619dbf0) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8)) = arg2;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(DAT_14619dbf0) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xc) = static_cast<uint16_t>(arg4);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(DAT_14619dbf0) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(DAT_14619dbf0) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0x8) = static_cast<uint32_t>(arg3);
    return;
}
}   // namespace f4m_141d128a0

// @f4 0x141d128f0
namespace f4m_141d128f0 {
extern std::atomic<uint32_t> DAT_14609dbec;
extern unsigned char DAT_146425300[];

void FUN_141d128f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8, uint64_t arg9)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&DAT_14609dbec)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300)) = arg2;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x18) = arg5;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x10) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg9);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x20) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg9 + 0x4);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg9 + 0x8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x28) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg9 + 0xc);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x8) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x2c) = value11;
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0xc) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0x30) = static_cast<uint32_t>(arg7);
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(DAT_146425300) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
    return;
}
}   // namespace f4m_141d128f0

// @f4 0x141d12980
namespace f4m_141d12980 {
// Direct3D 11 layouts (public API facts: vtable slot order and struct fields).
struct BufferDesc
{
    uint32_t byteWidth;
    uint32_t usage;
    uint32_t bindFlags;
    uint32_t cpuAccessFlags;
    uint32_t miscFlags;
    uint32_t structureByteStride;
};

struct MappedSubresource
{
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

class GraphicsBuffer
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(BufferDesc* desc);
};

class DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void PSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void PSSetSamplers(uint32_t slot, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void DrawIndexed();
    virtual void Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual void Map(GraphicsBuffer* resource, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedSubresource* mapped);
    virtual void Unmap(GraphicsBuffer* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void IASetInputLayout(void* layout);
    virtual void IASetVertexBuffers(uint32_t slot, uint32_t count, void* const* buffers, const uint32_t* strides, const uint32_t* offsets);
    virtual void IASetIndexBuffer(void* buffer, uint32_t format, uint32_t offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology);
    virtual void VSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state);
};

struct ShaderObject
{
    void* unk00;
    void* shader;
};

struct ShadowState
{
    uint32_t flags;          // 000
    uint32_t unk004;         // 004
    uint32_t unk008[3];      // 008
    uint32_t unk014;         // 014
    uint32_t unk018;         // 018
    uint32_t unk01C[39];     // 01C
    int32_t unk0B8;          // 0B8
    uint32_t unk0BC[2];      // 0BC
    int32_t unk0C4;          // 0C4
    uint32_t unk0C8[346];    // 0C8
    GraphicsBuffer* vertexConstants2;   // 630
    void* unk638[2];         // 638
    GraphicsBuffer* pixelConstants2;    // 648
    void* unk650[6];         // 650
    int64_t unk680;          // 680
    ShaderObject* vertexShader;   // 688
    void* unk690[2];         // 690
    ShaderObject* pixelShader;    // 6A0
    uint32_t topology;       // 6A8
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;       // 1B70
};

struct StreamedTexture
{
    void* unk00[3];          // 00
    void* view;              // 18
    void* unk20;             // 20
    void** event;            // 28
    uint32_t unk30[5];       // 30
    uint32_t pending;        // 44
    uint8_t unk48[6];        // 48
    volatile uint8_t busy;   // 4E
};

struct StreamedBuffer
{
    void* unk00;             // 00
    void* view;              // 08
    void* unk10[3];          // 10
    void** event;            // 28
    uint32_t pending;        // 30
};

struct TexturePair
{
    void* unk00;             // 00
    StreamedTexture* first;  // 08
    StreamedTexture* second; // 10
};

struct DrawObject
{
    uint8_t unk000[0x70];
    __m128 rotate[3];        // 070
    __m128 translate;        // 0A0
    uint8_t unk0B0[0x98];
    TexturePair* textures;   // 148
    uint8_t unk150[0x20];
    StreamedBuffer* buffer;  // 170
    StreamedTexture* texture;// 178
    uint32_t unk180[8];      // 180
};

struct BatchA { uint64_t unk00[4]; };
struct BatchB { uint64_t unk00[9]; };

struct BatchC
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
};

struct SurfaceInfo
{
    void* view;              // 00
    uint8_t unk08[0x34];
    uint8_t samplerMode;     // 3C
};

struct LayerInfo
{
    uint8_t unk00[0x2A];
    uint8_t level;           // 2A
};

struct BatchD
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
    SurfaceInfo* surface;    // 10
    LayerInfo* layer;        // 18
    uint32_t color[4];       // 20
    uint32_t sampler;        // 30
};

struct ConstantsC
{
    __m128 world[4];         // 00
    uint32_t extra[8];       // 40
};

struct ConstantsD
{
    __m128 world[4];         // 00
    uint32_t color[4];       // 40
    uint32_t extra[8];       // 50
};

struct PixelConstantsD
{
    float level;
    float range;
};

struct LoaderOwner
{
    void* unk00;
    void* loader;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern __declspec(thread) DeviceContext* DAT_146a8cb18;
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

extern uint32_t DAT_14609dbd8;
extern uint32_t DAT_14609dbdc;
extern uint32_t DAT_14609dbe0;
extern uint32_t DAT_14609dbe4;
extern uint32_t DAT_14609dbe8;
extern uint32_t DAT_14609dbec;

extern ShaderObject* DAT_1461ddbf0;
extern ShaderObject* DAT_1461ddbf8;
extern ShaderObject* DAT_1461ddc00;
extern ShaderObject* DAT_1461ddc08;
extern ShaderObject* DAT_1461ddc10;
extern ShaderObject* DAT_1461ddc18;
extern GraphicsBuffer* DAT_1461ddc20;
extern GraphicsBuffer* DAT_1461ddc30;
extern GraphicsBuffer* DAT_1461ddc38;

extern BatchA DAT_14609dbf0[];
extern BatchA DAT_14611dbf0[];
extern BatchC DAT_14619dbf0[];
extern BatchB DAT_1461e5300[];
extern BatchB DAT_146305300[];
extern BatchD DAT_146425300[];

extern void* DAT_14609c8c0[][3][9][2];
extern void* DAT_14609d350[][80];
extern LoaderOwner* DAT_14609bf80;
extern uint8_t DAT_146541ef0;
extern const __m128 DAT_142c49380;
extern const __m128i DAT_142c48f50;

void FUN_141d16c00(int a, int b);
void FUN_141d215c0(void* target, void* source, bool flag, float a, float b);
__declspec(noalias) void FUN_141d1b730(ShadowState* state, BatchA* batch, uint64_t* last, uint16_t* fill, uint16_t* cull);
__declspec(noalias) void FUN_141d1bb00(ShadowState* state, BatchB* batch, uint64_t* last, uint16_t* fill, uint16_t* cull, uint64_t* lastTexture);
void FUN_141d48fb0(void* loader, void* resource, int flag);
void FUN_141d49f40(void* loader, DeviceContext* context);

static inline void WaitForTexture(StreamedTexture* texture, DeviceContext* context)
{
    if (texture)
    {
        if (texture->pending > 0)
            FUN_141d48fb0(DAT_14609bf80->loader, texture, 0);
        while (texture->busy)
            FUN_141d49f40(DAT_14609bf80->loader, context);
        if (texture->pending > 0)
            WaitForSingleObjectEx(*texture->event, 0xFFFFFFFF, 0);
    }
}

static inline void WaitForBuffer(StreamedBuffer* buffer)
{
    if (buffer->pending > 0)
    {
        FUN_141d48fb0(DAT_14609bf80->loader, buffer, 1);
        if (buffer->pending > 0)
            WaitForSingleObjectEx(*buffer->event, 0xFFFFFFFF, 0);
    }
}

struct Matrix
{
    __m128 r[4];
};

static inline Matrix Transpose(const Matrix& m)
{
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xEE);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xEE);
    Matrix result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xDD);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xDD);
    return result;
}

static inline void StoreWorld(__m128* out, const DrawObject* object)
{
    __m128 t = object->translate;
    Matrix m;
    m.r[3] = DAT_142c49380;
    __m128 scale = _mm_shuffle_ps(t, t, 0xFF);
    m.r[3] = _mm_and_ps(m.r[3], t);
    m.r[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(m.r[3]), DAT_142c48f50));
    m.r[0] = _mm_mul_ps(object->rotate[0], scale);
    m.r[2] = _mm_mul_ps(object->rotate[2], scale);
    m.r[1] = _mm_mul_ps(object->rotate[1], scale);
    *(Matrix*)out = Transpose(m);
}

static inline ShadowState* GetState()
{
    RenderContext* rc = DAT_146a8cb20;
    return rc ? &rc->state : &DAT_1461ddc68->state;
}

void FUN_141d12980(void* unused, void* firstTarget, void* secondTarget, float a4, float a5, float a6, float a7)
{
    uint64_t last1, last2, lastTexture2, last3, last4, lastTexture4;
    BufferDesc desc5, desc6;
    MappedSubresource mapped5, mapped6;
    void* views5[4];
    void* views6[4];
    if (DAT_14609dbd8 + DAT_14609dbdc + DAT_14609dbe0 + DAT_14609dbe4 + DAT_14609dbe8 + DAT_14609dbec == 0)
        return;

    ShadowState* state = GetState();
    state->flags &= ~0x20;
    FUN_141d16c00(0, 0);
    if (state->topology != 4)
    {
        state->topology = 4;
        DAT_146a8cb18->IASetPrimitiveTopology(4);
    }

    uint16_t fill = 0xFFFF;
    uint16_t cull = 0xFFFF;

    if (DAT_14609dbe4 + DAT_14609dbdc != 0)
    {
        if (firstTarget)
        {
            FUN_141d215c0(&DAT_146541ef0, firstTarget, true, a4, a5);
            FUN_141d16c00(0, 0);
        }
        if (DAT_1461ddbf8)
        {
            if (DAT_14609dbdc)
            {
                DAT_146a8cb18->VSSetShader(DAT_1461ddbf0->shader, 0, 0);
                state->vertexShader = DAT_1461ddbf0;
                DAT_146a8cb18->PSSetShader(0, 0, 0);
                state->pixelShader = 0;
                DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc20);
                state->vertexConstants2 = DAT_1461ddc20;
                last1 = 0;
                uint32_t count = DAT_14609dbdc < 0x4000 ? DAT_14609dbdc : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    FUN_141d1b730(state, &DAT_14611dbf0[i], &last1, &fill, &cull);
            }
            if (DAT_1461ddbf8 && DAT_1461ddc00 && DAT_14609dbe4 > 0)
            {
                DAT_146a8cb18->VSSetShader(DAT_1461ddbf8->shader, 0, 0);
                state->vertexShader = DAT_1461ddbf8;
                DAT_146a8cb18->PSSetShader(DAT_1461ddc00->shader, 0, 0);
                state->pixelShader = DAT_1461ddc00;
                DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc20);
                state->vertexConstants2 = DAT_1461ddc20;
                DAT_146a8cb18->PSSetConstantBuffers(2, 1, &DAT_1461ddc30);
                state->pixelConstants2 = DAT_1461ddc30;
                last2 = 0;
                lastTexture2 = 0;
                uint32_t count = DAT_14609dbe4 < 0x4000 ? DAT_14609dbe4 : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    FUN_141d1bb00(state, &DAT_146305300[i], &last2, &fill, &cull, &lastTexture2);
                state->unk018 |= 1;
                state->unk014 |= 1;
            }
        }
    }

    if (secondTarget)
    {
        FUN_141d215c0(&DAT_146541ef0, secondTarget, true, a6, a7);
        FUN_141d16c00(0, 0);
    }

    if (DAT_1461ddbf0 && DAT_14609dbd8 > 0)
    {
        DAT_146a8cb18->VSSetShader(DAT_1461ddbf0->shader, 0, 0);
        state->vertexShader = DAT_1461ddbf0;
        DAT_146a8cb18->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc20);
        state->vertexConstants2 = DAT_1461ddc20;
        last3 = 0;
        uint32_t count = DAT_14609dbd8 < 0x4000 ? DAT_14609dbd8 : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            FUN_141d1b730(state, &DAT_14609dbf0[i], &last3, &fill, &cull);
    }

    if (DAT_1461ddbf8 && DAT_1461ddc00 && DAT_14609dbe0 > 0)
    {
        DAT_146a8cb18->VSSetShader(DAT_1461ddbf8->shader, 0, 0);
        state->vertexShader = DAT_1461ddbf8;
        DAT_146a8cb18->PSSetShader(DAT_1461ddc00->shader, 0, 0);
        state->pixelShader = DAT_1461ddc00;
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc20);
        state->vertexConstants2 = DAT_1461ddc20;
        DAT_146a8cb18->PSSetConstantBuffers(2, 1, &DAT_1461ddc30);
        state->pixelConstants2 = DAT_1461ddc30;
        last4 = 0;
        lastTexture4 = 0;
        uint32_t count = DAT_14609dbe0 < 0x4000 ? DAT_14609dbe0 : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            FUN_141d1bb00(state, &DAT_1461e5300[i], &last4, &fill, &cull, &lastTexture4);
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    if (DAT_1461ddc08 && DAT_14609dbe8 > 0)
    {
        DAT_1461ddc38->GetDesc(&desc5);
        DAT_146a8cb18->VSSetShader(DAT_1461ddc08->shader, 0, 0);
        state->vertexShader = DAT_1461ddc08;
        DAT_146a8cb18->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc38);
        state->vertexConstants2 = DAT_1461ddc38;
        DAT_146a8cb18->IASetInputLayout(0);
        DAT_146a8cb18->IASetIndexBuffer(0, 0, 0);
        DAT_146a8cb18->IASetVertexBuffers(0, 0, 0, 0, 0);
        uint32_t count = DAT_14609dbe8 < 0x4000 ? DAT_14609dbe8 : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = DAT_14619dbf0[i].object;
            DAT_146a8cb18->Map(DAT_1461ddc38, 0, 4, 0, &mapped5);
            ConstantsC* constants = static_cast<ConstantsC*>(mapped5.data);
            StoreWorld(constants->world, object);
            memcpy_s(static_cast<ConstantsC*>(mapped5.data)->extra, desc5.byteWidth, object->unk180, 0x20);
            DAT_146a8cb18->Unmap(DAT_1461ddc38, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, DAT_146a8cb18);
            views5[0] = pair->first->view;
            WaitForTexture(pair->second, DAT_146a8cb18);
            views5[1] = pair->second->view;
            WaitForTexture(object->texture, DAT_146a8cb18);
            views5[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views5[3] = object->buffer->view;
            DAT_146a8cb18->VSSetShaderResources(4, 4, views5);
            if (fill != DAT_14619dbf0[i].fill || cull != DAT_14619dbf0[i].cull)
            {
                fill = DAT_14619dbf0[i].fill;
                cull = DAT_14619dbf0[i].cull;
                DAT_146a8cb18->RSSetState(DAT_14609c8c0[state->unk0B8][fill][cull][state->unk0C4]);
            }
            DAT_146a8cb18->Draw(DAT_14619dbf0[i].vertexCount, 0);
        }
        state->unk004 &= 0xFFFFFF0F;
    }

    if (DAT_1461ddc10 && DAT_1461ddc18 && DAT_14609dbec > 0)
    {
        DAT_146a8cb18->VSSetShader(DAT_1461ddc10->shader, 0, 0);
        state->vertexShader = DAT_1461ddc10;
        DAT_146a8cb18->PSSetShader(DAT_1461ddc18->shader, 0, 0);
        state->pixelShader = DAT_1461ddc18;
        DAT_146a8cb18->VSSetConstantBuffers(2, 1, &DAT_1461ddc38);
        state->vertexConstants2 = DAT_1461ddc38;
        DAT_146a8cb18->PSSetConstantBuffers(2, 1, &DAT_1461ddc30);
        state->pixelConstants2 = DAT_1461ddc30;
        DAT_1461ddc38->GetDesc(&desc6);
        void* lastSampler = 0;
        uint32_t count = DAT_14609dbec < 0x4000 ? DAT_14609dbec : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = DAT_146425300[i].object;
            LayerInfo* layer = DAT_146425300[i].layer;
            SurfaceInfo* surface = DAT_146425300[i].surface;
            DAT_146a8cb18->Map(DAT_1461ddc38, 0, 4, 0, &mapped6);
            StoreWorld(static_cast<ConstantsD*>(mapped6.data)->world, object);
            ConstantsD* constants = static_cast<ConstantsD*>(mapped6.data);
            constants->color[0] = DAT_146425300[i].color[0];
            constants->color[1] = DAT_146425300[i].color[1];
            constants->color[2] = DAT_146425300[i].color[2];
            constants->color[3] = DAT_146425300[i].color[3];
            memcpy_s(static_cast<ConstantsD*>(mapped6.data)->extra, desc6.byteWidth, object->unk180, 0x20);
            DAT_146a8cb18->Unmap(DAT_1461ddc38, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, DAT_146a8cb18);
            views6[0] = pair->first->view;
            WaitForTexture(pair->second, DAT_146a8cb18);
            views6[1] = pair->second->view;
            WaitForTexture(object->texture, DAT_146a8cb18);
            views6[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views6[3] = object->buffer->view;
            DAT_146a8cb18->VSSetShaderResources(4, 4, views6);
            bool fixed = object->unk180[3] != 0;
            DAT_146a8cb18->Map(DAT_1461ddc30, 0, 4, 0, &mapped6);
            static_cast<PixelConstantsD*>(mapped6.data)->level = (float)layer->level * 0.00392156886f + 0.00392152928f;
            static_cast<PixelConstantsD*>(mapped6.data)->range = fixed ? 0.0f : 10000.0f;
            DAT_146a8cb18->Unmap(DAT_1461ddc30, 0);
            DAT_146a8cb18->PSSetShaderResources(0, 1, &surface->view);
            void* sampler = DAT_14609d350[DAT_146425300[i].sampler][surface->samplerMode];
            if (lastSampler != sampler)
            {
                lastSampler = sampler;
                DAT_146a8cb18->PSSetSamplers(0, 1, &sampler);
            }
            if (fill != DAT_146425300[i].fill || cull != DAT_146425300[i].cull)
            {
                fill = DAT_146425300[i].fill;
                cull = DAT_146425300[i].cull;
                DAT_146a8cb18->RSSetState(DAT_14609c8c0[state->unk0B8][fill][cull][state->unk0C4]);
            }
            DAT_146a8cb18->Draw(DAT_146425300[i].vertexCount, 0);
        }
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    state->flags |= 8;
    state->unk680 = -1;
}
}   // namespace f4m_141d12980
