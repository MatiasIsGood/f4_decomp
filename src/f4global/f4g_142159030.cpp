#include "f4_common.h"

struct CheckResult_142159030 {
    bool Result;
};

struct ASStringNode_142159030 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142159030 {
    ASStringNode_142159030* pNode;
    __forceinline ASString_142159030(ASStringNode_142159030* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142159030();
};

struct VMError_142159030 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142159030* pMessageNode;
    __forceinline ~VMError_142159030();
};

struct StringDataPtr_142159030 {
    const char* pStr;
    size_t Size;
};

struct Value_142159030 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142159030 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142159030 {
    uint8_t pad00[0x10];
    StringManagerHolder_142159030* pStringManagerHolder;
};

struct DoubleFormatter_142159030 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_142159030(double v);
    __forceinline ~DoubleFormatter_142159030();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_142159030* __fastcall FUN_142088350(const Value_142159030* self, CheckResult_142159030* ret, uint32_t* out);
void __fastcall FUN_1421b5420(DoubleFormatter_142159030* self, double v);
StringDataPtr_142159030* __fastcall FUN_1421b8630(const DoubleFormatter_142159030* self, StringDataPtr_142159030* ret);
size_t __fastcall FUN_1421b8710(const DoubleFormatter_142159030* self);
ASStringNode_142159030* __fastcall FUN_1421ac390(void* mgr, const char* str, size_t len);
void __fastcall FUN_1420810c0(Value_142159030* dst, const ASString_142159030* str);
void __fastcall FUN_1421aca00(ASStringNode_142159030* node);
void __fastcall FUN_1421b6120(DoubleFormatter_142159030* self);
VMError_142159030* __fastcall FUN_14205fb80(VMError_142159030* err, int32_t id, VM_142159030* vm);
void __fastcall FUN_1420d87c0(VM_142159030* vm, const VMError_142159030* err);
}

__forceinline ASString_142159030::~ASString_142159030() {
    ASStringNode_142159030* n = pNode;
    if (--n->RefCount == 0) {
        FUN_1421aca00(n);
    }
}

__forceinline VMError_142159030::~VMError_142159030() {
    ASStringNode_142159030* n = pMessageNode;
    if (--n->RefCount == 0) {
        FUN_1421aca00(n);
    }
}

__forceinline DoubleFormatter_142159030::DoubleFormatter_142159030(double v) {
    FUN_1421b5420(this, v);
}

__forceinline DoubleFormatter_142159030::~DoubleFormatter_142159030() {
    numericVtable = DAT_142eaf310;
    FUN_1421b6120(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142159030
void AS3toExponential_Number_142159030(const void* ti, VM_142159030* vm, const Value_142159030* _this, Value_142159030* result, uint32_t argc, const Value_142159030* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142159030 cr;
        if (!FUN_142088350(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142159030 f(_this->VNumber);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142159030 res;
        StringDataPtr_142159030* r = FUN_1421b8630(&f, &res);
        StringManagerHolder_142159030* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = FUN_1421b8710(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142159030* node = FUN_1421ac390(mgr, pStr, len);
        ASString_142159030 str(node);
        FUN_1420810c0(result, &str);
    } else {
        VMError_142159030 err;
        FUN_1420d87c0(vm, FUN_14205fb80(&err, 0x3ea, vm));
    }
}


