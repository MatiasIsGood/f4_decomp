// src/f4staging/f4blk_1413e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413e5ea0
namespace f4m_1413e5ea0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_1413e5d70();
void* FUN_1413e6370(void* obj, const char* fnName, const char* clsName, void (*cb)(), void* vmHolder);
extern void* DAT_142da32e8[];
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~AutoTag() { DAT_146a8c9c0 = prev; }
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t lo;
    };
    explicit TypeInfo(uint32_t kind) : raw(0) { lo = kind; }
};

struct ParamEntry {
    uint64_t name;
    TypeInfo type;
};

struct NativeFn {
    void* vtbl;
    uint8_t pad08[0x20];
    TypeInfo retType;
    ParamEntry* params;
    uint8_t pad38[0x0a];
    uint8_t isLatent;
    uint8_t pad43[0x0d];
    void (*callback)();
};

struct IVirtualMachine {
    virtual void Pad0() = 0; virtual void Pad1() = 0; virtual void Pad2() = 0; virtual void Pad3() = 0;
    virtual void Pad4() = 0; virtual void Pad5() = 0; virtual void Pad6() = 0; virtual void Pad7() = 0;
    virtual void Pad8() = 0; virtual void Pad9() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void RegisterFunction(NativeFn* fn) = 0;
    virtual void Pad28() = 0;
    virtual void SetFunctionFlag(const char* clsName, const char* fnName, bool flag) = 0;
};

struct VMHolder {
    IVirtualMachine* vm;
};

// Registers ScrollItem native functions with the Papyrus virtual machine.
// src: PC_PDB_2019 0x1413e5ea0
void BindScrollItemToScript_1413e5ea0(VMHolder* holder) {
    AutoTag guard(0x17);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NativeFn* obj0 = reinterpret_cast<NativeFn*>(FUN_141b0efd0(DAT_1438cc980, 0x58, 0, false));
    if (obj0) {
        FUN_1413e6370(obj0, "Cast", "Scroll", &FUN_1413e5d70, holder);
        obj0->vtbl = DAT_142da32e8;
        obj0->retType = TypeInfo(0);
        obj0->isLatent = 1;
    } else {
        obj0 = 0;
    }
    holder->vm->RegisterFunction(obj0);
    holder->vm->SetFunctionFlag("Scroll", "Cast", true);
}
}   // namespace f4m_1413e5ea0
