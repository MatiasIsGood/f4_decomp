// src/f4staging/f4blk_142180000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218a750
namespace f4m_14218a750 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e088;
extern void (*DAT_14657e080)(uint64_t, void*, Object*, void*);

void FUN_14218a750(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e080(DAT_14657e088 + object->unknown010, value, object, value);
}
}   // namespace f4m_14218a750

// @f4 0x14218ad80
namespace f4m_14218ad80 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14218ad80 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218ad80 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218ad80 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218ad80 DAT_14657d740;

struct UnboxArg_14218ad80 {
    VM_14218ad80* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218ad80(VM_14218ad80& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ad80
void FUN_14218ad80(
    const void*,
    VM_14218ad80& vm,
    const ThunkInfo_14218ad80& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218ad80 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d740.adj;
        DAT_14657d740.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218ad80

// @f4 0x14218ae10
namespace f4m_14218ae10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14218ae10 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218ae10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218ae10 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218ae10 DAT_14657d760;

struct UnboxArg_14218ae10 {
    VM_14218ae10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218ae10(VM_14218ae10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ae10
void FUN_14218ae10(
    const void*,
    VM_14218ae10& vm,
    const ThunkInfo_14218ae10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218ae10 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d760.adj;
        DAT_14657d760.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218ae10

// @f4 0x14218aea0
namespace f4m_14218aea0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14218aea0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218aea0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218aea0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218aea0 DAT_14657d780;

struct UnboxArg_14218aea0 {
    VM_14218aea0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218aea0(VM_14218aea0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218aea0
void FUN_14218aea0(
    const void*,
    VM_14218aea0& vm,
    const ThunkInfo_14218aea0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218aea0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d780.adj;
        DAT_14657d780.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218aea0

// @f4 0x14218af30
namespace f4m_14218af30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14218af30 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218af30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218af30 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218af30 DAT_14657d7a0;

struct UnboxArg_14218af30 {
    VM_14218af30* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218af30(VM_14218af30& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218af30
void FUN_14218af30(
    const void*,
    VM_14218af30& vm,
    const ThunkInfo_14218af30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218af30 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d7a0.adj;
        DAT_14657d7a0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218af30

// @f4 0x14218afc0
namespace f4m_14218afc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14218afc0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218afc0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218afc0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218afc0 DAT_14657d7c0;

struct UnboxArg_14218afc0 {
    VM_14218afc0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218afc0(VM_14218afc0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218afc0
void FUN_14218afc0(
    const void*,
    VM_14218afc0& vm,
    const ThunkInfo_14218afc0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218afc0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d7c0.adj;
        DAT_14657d7c0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218afc0
