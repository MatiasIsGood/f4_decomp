#include "f4_common.h"

struct CheckResult_14217d980 {
    bool Result;
};

struct ASStringNode_14217d980 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217d980 {
    ASStringNode_14217d980* pNode;
    __forceinline ASString_14217d980(ASStringNode_14217d980* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217d980();
};

struct VMError_14217d980 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217d980* pMessageNode;
    __forceinline ~VMError_14217d980();
};

struct StringDataPtr_14217d980 {
    const char* pStr;
    size_t Size;
};

struct Value_14217d980 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217d980 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217d980 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217d980* pStringManagerHolder;
};

struct DoubleFormatter_14217d980 {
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

    __forceinline DoubleFormatter_14217d980(double v);
    __forceinline ~DoubleFormatter_14217d980();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217d980* __fastcall FUN_142088350(const Value_14217d980* self, CheckResult_14217d980* ret, uint32_t* out);
void __fastcall FUN_1421b5420(DoubleFormatter_14217d980* self, double v);
StringDataPtr_14217d980* __fastcall FUN_1421b8630(const DoubleFormatter_14217d980* self, StringDataPtr_14217d980* ret);
size_t __fastcall FUN_1421b8710(const DoubleFormatter_14217d980* self);
ASStringNode_14217d980* __fastcall FUN_1421ac390(void* mgr, const char* str, size_t len);
void __fastcall FUN_1420810c0(Value_14217d980* dst, const ASString_14217d980* str);
void __fastcall FUN_1421aca00(ASStringNode_14217d980* node);
void __fastcall FUN_1421b6120(DoubleFormatter_14217d980* self);
VMError_14217d980* __fastcall FUN_14205fb80(VMError_14217d980* err, int32_t id, VM_14217d980* vm);
void __fastcall FUN_1420d87c0(VM_14217d980* vm, const VMError_14217d980* err);
}

__forceinline ASString_14217d980::~ASString_14217d980() {
    ASStringNode_14217d980* n = pNode;
    if (--n->RefCount == 0) {
        FUN_1421aca00(n);
    }
}

__forceinline VMError_14217d980::~VMError_14217d980() {
    ASStringNode_14217d980* n = pMessageNode;
    if (--n->RefCount == 0) {
        FUN_1421aca00(n);
    }
}

__forceinline DoubleFormatter_14217d980::DoubleFormatter_14217d980(double v) {
    FUN_1421b5420(this, v);
}

__forceinline DoubleFormatter_14217d980::~DoubleFormatter_14217d980() {
    numericVtable = DAT_142eaf310;
    FUN_1421b6120(this);
}

// Formats a signed 32-bit integer AS3 value using DoubleFormatter for toFixed and assigns the resulting string.
// src: PC_PDB_2019 0x14217d980
void AS3toFixed_int_14217d980(const void* ti, VM_14217d980* vm, const Value_14217d980* _this, Value_14217d980* result, uint32_t argc, const Value_14217d980* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217d980 cr;
        if (!FUN_142088350(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_14217d980 f((double)_this->VInt);
        f.Type = 0;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217d980 res;
        StringDataPtr_14217d980* r = FUN_1421b8630(&f, &res);
        StringManagerHolder_14217d980* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = FUN_1421b8710(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217d980* node = FUN_1421ac390(mgr, pStr, len);
        ASString_14217d980 str(node);
        FUN_1420810c0(result, &str);
    } else {
        VMError_14217d980 err;
        FUN_1420d87c0(vm, FUN_14205fb80(&err, 0x3ea, vm));
    }
}


