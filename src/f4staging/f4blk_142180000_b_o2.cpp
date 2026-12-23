// src/f4staging/f4blk_142180000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218b050
namespace f4m_14218b050 {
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

struct ThunkInfo_14218b050 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b050 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b050 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b050 DAT_14657d7e0;

struct UnboxArg_14218b050 {
    VM_14218b050* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b050(VM_14218b050& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b050
void FUN_14218b050(
    const void*,
    VM_14218b050& vm,
    const ThunkInfo_14218b050& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b050 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d7e0.adj;
        DAT_14657d7e0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b050

// @f4 0x14218b0e0
namespace f4m_14218b0e0 {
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

struct ThunkInfo_14218b0e0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b0e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b0e0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b0e0 DAT_14657d800;

struct UnboxArg_14218b0e0 {
    VM_14218b0e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b0e0(VM_14218b0e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b0e0
void FUN_14218b0e0(
    const void*,
    VM_14218b0e0& vm,
    const ThunkInfo_14218b0e0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b0e0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d800.adj;
        DAT_14657d800.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b0e0

// @f4 0x14218b170
namespace f4m_14218b170 {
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

struct ThunkInfo_14218b170 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b170 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b170 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b170 DAT_14657d820;

struct UnboxArg_14218b170 {
    VM_14218b170* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b170(VM_14218b170& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b170
void FUN_14218b170(
    const void*,
    VM_14218b170& vm,
    const ThunkInfo_14218b170& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b170 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d820.adj;
        DAT_14657d820.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b170

// @f4 0x14218b200
namespace f4m_14218b200 {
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

struct ThunkInfo_14218b200 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b200 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b200 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b200 DAT_14657d840;

struct UnboxArg_14218b200 {
    VM_14218b200* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b200(VM_14218b200& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b200
void FUN_14218b200(
    const void*,
    VM_14218b200& vm,
    const ThunkInfo_14218b200& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b200 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d840.adj;
        DAT_14657d840.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b200

// @f4 0x14218b290
namespace f4m_14218b290 {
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

struct ThunkInfo_14218b290 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b290 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b290 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b290 DAT_14657d860;

struct UnboxArg_14218b290 {
    VM_14218b290* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b290(VM_14218b290& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b290
void FUN_14218b290(
    const void*,
    VM_14218b290& vm,
    const ThunkInfo_14218b290& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b290 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d860.adj;
        DAT_14657d860.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b290

// @f4 0x14218b320
namespace f4m_14218b320 {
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

struct ThunkInfo_14218b320 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b320 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b320 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b320 DAT_14657d880;

struct UnboxArg_14218b320 {
    VM_14218b320* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b320(VM_14218b320& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b320
void FUN_14218b320(
    const void*,
    VM_14218b320& vm,
    const ThunkInfo_14218b320& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b320 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d880.adj;
        DAT_14657d880.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b320

// @f4 0x14218b3b0
namespace f4m_14218b3b0 {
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

struct ThunkInfo_14218b3b0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b3b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b3b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b3b0 DAT_14657d8a0;

struct UnboxArg_14218b3b0 {
    VM_14218b3b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b3b0(VM_14218b3b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b3b0
void FUN_14218b3b0(
    const void*,
    VM_14218b3b0& vm,
    const ThunkInfo_14218b3b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b3b0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d8a0.adj;
        DAT_14657d8a0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b3b0

// @f4 0x14218b440
namespace f4m_14218b440 {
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

struct ThunkInfo_14218b440 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b440 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b440 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b440 DAT_14657d8c0;

struct UnboxArg_14218b440 {
    VM_14218b440* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b440(VM_14218b440& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b440
void FUN_14218b440(
    const void*,
    VM_14218b440& vm,
    const ThunkInfo_14218b440& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b440 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d8c0.adj;
        DAT_14657d8c0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b440

// @f4 0x14218b4d0
namespace f4m_14218b4d0 {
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

struct ThunkInfo_14218b4d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b4d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b4d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b4d0 DAT_14657d8e0;

struct UnboxArg_14218b4d0 {
    VM_14218b4d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b4d0(VM_14218b4d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b4d0
void FUN_14218b4d0(
    const void*,
    VM_14218b4d0& vm,
    const ThunkInfo_14218b4d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b4d0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d8e0.adj;
        DAT_14657d8e0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b4d0

// @f4 0x14218b560
namespace f4m_14218b560 {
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

struct ThunkInfo_14218b560 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b560 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14218b560 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14218b560 DAT_14657d900;

struct UnboxArg_14218b560 {
    VM_14218b560* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14218b560(VM_14218b560& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b560
void FUN_14218b560(
    const void*,
    VM_14218b560& vm,
    const ThunkInfo_14218b560& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14218b560 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657d900.adj;
        DAT_14657d900.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14218b560
