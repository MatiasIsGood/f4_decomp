#include "f4_common.h"

// FUN_1420ea5a0: per-opcode step of a bytecode pass (reasoned name kept as the address).
// One switch over the opcode; most cases read the operands and hand over to a per-opcode routine.

struct VM;
struct Tracer;
struct StrNode { char pad[0x18]; int RefCount; };
struct ClassInfo { char pad[0x28]; VM* vm; };
struct FileInfo { char pad[0x28]; ClassInfo* cls; };
struct CodeOwner {
    char pad0[0x20];
    FileInfo* file;
    char pad1[0x20];
    const unsigned char* code;
};

void FUN_1421aca00(StrNode*);
struct Error {
    int id;
    StrNode* msg;
    ~Error() {
        StrNode* n = msg;
        if (--n->RefCount == 0)
            FUN_1421aca00(n);
    }
};
Error FUN_14205fb80(int, VM*);
void FUN_1420d8400(VM*, const Error&, void*);
extern char DAT_142ebe2d0;

struct ScopeTimer;
void FUN_142122f90(ScopeTimer*, void*);
void FUN_142123710(ScopeTimer*);
extern void* DAT_146577eb0;
struct ScopeTimer {
    char data[0x30];
    ScopeTimer(void* id) { FUN_142122f90(this, id); }
    ~ScopeTimer() { FUN_142123710(this); }
};

struct PlaceTag {};
inline void* operator new(size_t, void* p, PlaceTag) { return p; }
inline void operator delete(void*, void*, PlaceTag) {}

struct Value {
    unsigned Flags;
    void* Bonus;
    union VU {
        struct {
            union { bool VBool; int VInt; double VNumber; void* VObj; } _1;
            union { void* VObj; double VNum; } _2;
        } VS;
    } value;
    Value(bool v) : Flags(1), Bonus(0) { value.VS._1.VBool = v; }
    Value(double v) : Flags(4), Bonus(0) { value.VS._1.VNumber = v; }
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus), value(o.value) {}
    unsigned GetKind() const { return Flags & 0x1f; }
};

struct ValueArray;
void FUN_1420cbf50(ValueArray*, void*, size_t);
struct ValueArray {
    Value* Data;
    size_t Size;
    size_t Policy;
    void* pHeap;
    void PushBack(const Value& v) {
        FUN_1420cbf50(this, pHeap, Size + 1);
        new (&Data[Size - 1], PlaceTag()) Value(v);
    }
    Value& Back() { return Data[Size - 1]; }
};

struct OpInfo {
    signed char operands : 4;
    unsigned char rest;
};
extern const OpInfo DAT_142ec3b20[];

int FUN_1421a88e0(const unsigned char*, size_t*);
void FUN_1420c2b00(CodeOwner*, int);
void FUN_1420c2bf0(CodeOwner*, int, size_t, size_t);
void FUN_1420c2d80(CodeOwner*, int, size_t);
void FUN_1420c2ec0(CodeOwner*, size_t);
void FUN_14207ad30(CodeOwner*, Tracer*, size_t, int, bool);
void FUN_1420beb20(Tracer*, int);
void FUN_1420eb750(Tracer*, unsigned);
void FUN_1420ee0b0(Tracer*, size_t);
void* FUN_1420a95a0();
void FUN_1420c31f0(Tracer*, void*);
void FUN_1420e5e10(Tracer*, int, int);
double FUN_1421ae900();
void FUN_1420d7e90(Tracer*);
void FUN_1420dc4e0(Tracer*);
void FUN_1420dc580(Tracer*);
void FUN_1420dc620(Tracer*);
void FUN_1420dc6c0(Tracer*);
void FUN_1420dc7b0(Tracer*);
void FUN_1420dc8a0(Tracer*);
void FUN_1420dc990(Tracer*);
void FUN_1420dcb10(Tracer*);
void FUN_1420dcc70(Tracer*);
void FUN_1420dcdf0(Tracer*, int);
void FUN_1420dd160(Tracer*, int);
void FUN_1420dd7e0(Tracer*, int);
void FUN_1420e0db0(Tracer*, int);
void FUN_1420e1800(Tracer*, int);
void FUN_1420e1ad0(Tracer*);
void FUN_1420e1bf0(Tracer*);
void FUN_1420e1d40(Tracer*);
void FUN_1420e2110(Tracer*);
void FUN_1420e2280(Tracer*, int);
void FUN_1420e23e0(Tracer*, int);
void FUN_1420e24f0(Tracer*);
void FUN_1420e2580(Tracer*, int);
void FUN_1420e28b0(Tracer*);
void FUN_1420e2a30(Tracer*);
void FUN_1420e2ca0(Tracer*, int);
void FUN_1420e2e10(Tracer*);
void FUN_1420e3240(Tracer*);
void FUN_1420e3400(Tracer*);
void FUN_1420e3520(Tracer*, int);
void FUN_1420e3930(Tracer*, int);
void FUN_1420e4020(Tracer*, int);
void FUN_1420e43f0(Tracer*, int);
void FUN_1420e4610(Tracer*, int);
void FUN_1420e4830(Tracer*, int);
void FUN_1420e4c60(Tracer*);
void FUN_1420e4d40(Tracer*);
void FUN_1420e4e20(Tracer*);
void FUN_1420e4f00(Tracer*);
void FUN_1420e4fe0(Tracer*, int);
void FUN_1420e53a0(Tracer*, int);
void FUN_1420e54d0(Tracer*, int, int);
void FUN_1420e6330(Tracer*);
void FUN_1420e6520(Tracer*, size_t*, int);
void FUN_1420e67f0(Tracer*, size_t*, int);
void FUN_1420e7890(Tracer*, int);
void FUN_1420e79f0(Tracer*, int);
void FUN_1420e7b00(Tracer*);
void FUN_1420e80b0(Tracer*, int);
void FUN_1420e8320(Tracer*, size_t*);
void FUN_1420e8570(Tracer*);
void FUN_1420e85c0(Tracer*);
void FUN_1420e8620(Tracer*);
void FUN_1420e8670(Tracer*);
void FUN_1420e86c0(Tracer*);
void FUN_1420e89f0(Tracer*);
void FUN_1420e8be0(Tracer*);
void FUN_1420e8d60(Tracer*);
void FUN_1420e8de0(Tracer*);
void FUN_1420e8e80(Tracer*);
void FUN_1420e8fc0(Tracer*, int);
void FUN_1420e91a0(Tracer*, int);
void FUN_1420e9350(Tracer*, int);
void FUN_1420e9950(Tracer*, int);
void FUN_1420e9ba0(Tracer*, int);
void FUN_1420e9fd0(Tracer*);
void FUN_1420ea2f0(Tracer*);
void FUN_1420ea530(Tracer*);
void FUN_1420eb4d0(Tracer*);
void FUN_1420eb660(Tracer*);
void FUN_1420eb810(Tracer*, int);
void FUN_1420eb930(Tracer*, int);
void FUN_1420eba00(Tracer*, int);
void FUN_1420ebb70(Tracer*);
void FUN_1420ebe60(Tracer*, int);
void FUN_1420ebf20(Tracer*, int);
void FUN_1420ec1c0(Tracer*, int);
void FUN_1420ec290(Tracer*);
void FUN_1420ec3c0(Tracer*);
void FUN_1420ecb90(Tracer*, int);
void FUN_1420ecd50(Tracer*);
void FUN_1420ece20(Tracer*);
void FUN_1420ecef0(Tracer*);
void FUN_1420ecfc0(Tracer*);
void FUN_1420ed090(Tracer*, int);
void FUN_1420ed360(Tracer*, int, int);
void FUN_1420ed7c0(Tracer*);
void FUN_1420ed820(Tracer*);
void FUN_1420ed880(Tracer*);
void FUN_1420ed8e0(Tracer*);
void FUN_1420ed940(Tracer*);
void FUN_1420eda50(Tracer*);
void FUN_1420edc40(Tracer*);
void FUN_1420ede60(Tracer*, size_t*);
void FUN_1420edf90(Tracer*);
void FUN_1420edff0(Tracer*);
void FUN_1420ee050(Tracer*);

struct Tracer {
    CodeOwner* owner;
    void* unk08;
    size_t curOffset;
    char pad18[0x20];
    ValueArray opStack;

    void FUN_1420ea5a0(int op, size_t* cp);
};

void Tracer::FUN_1420ea5a0(int op, size_t* cp)
{
    ScopeTimer timer(DAT_146577eb0);
    CodeOwner* tr = owner;
    const unsigned char* code = tr->code;
    curOffset = *cp - 1;

    switch (op) {
    case 0x03:
        FUN_1420ee0b0(this, *cp);
        break;
    case 0x06:
        FUN_1420e2ca0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x07:
        FUN_1420e2e10(this);
        break;
    case 0x09:
        FUN_14207ad30(tr, this, *cp - 1, 0, true);
        break;
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        FUN_1420e6520(this, cp, op);
        break;
    case 0x11:
    case 0x12:
        FUN_1420e67f0(this, cp, op);
        break;
    case 0x10:
        FUN_1420e8320(this, cp);
        break;
    case 0x1b:
        FUN_1420ede60(this, cp);
        break;
    case 0x1c:
        FUN_1420ec3c0(this);
        break;
    case 0x1d:
        FUN_1420eb660(this);
        break;
    case 0x1e:
        FUN_1420e9fd0(this);
        break;
    case 0x1f:
        FUN_1420e6330(this);
        break;
    case 0x20:
        FUN_1420c2b00(tr, 0x20);
        FUN_1420c31f0(this, FUN_1420a95a0());
        break;
    case 0x21:
        FUN_1420ec290(this);
        break;
    case 0x23:
        FUN_1420ea2f0(this);
        break;
    case 0x24:
        FUN_1420eb750(this, code[(*cp)++]);
        break;
    case 0x25:
        FUN_1420ebe60(this, FUN_1421a88e0(code, cp));
        break;
    case 0x26:
        FUN_1420c2b00(tr, 0x26);
        opStack.PushBack(Value(true));
        break;
    case 0x27:
        FUN_1420c2b00(tr, 0x27);
        opStack.PushBack(Value(false));
        break;
    case 0x28:
        FUN_1420c2b00(tr, 0x28);
        opStack.PushBack(Value(FUN_1421ae900()));
        break;
    case 0x29:
        FUN_1420eb4d0(this);
        break;
    case 0x2a:
        FUN_1420e2a30(this);
        break;
    case 0x2b:
        FUN_1420c2b00(tr, 0x2b);
        FUN_1420d7e90(this);
        break;
    case 0x2c:
        FUN_1420ebf20(this, FUN_1421a88e0(code, cp));
        break;
    case 0x2d:
        FUN_1420eb930(this, FUN_1421a88e0(code, cp));
        break;
    case 0x2e:
        FUN_1420ec1c0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x2f:
        FUN_1420eb810(this, FUN_1421a88e0(code, cp));
        break;
    case 0x30:
        FUN_1420ebb70(this);
        break;
    case 0x31:
        FUN_1420eba00(this, FUN_1421a88e0(code, cp));
        break;
    case 0x32:
        {
            int a = FUN_1421a88e0(code, cp);
            int b = FUN_1421a88e0(code, cp);
            FUN_1420e5e10(this, a, b);
        }
        break;
    case 0x35:
        FUN_1420e86c0(this);
        break;
    case 0x36:
        FUN_1420e8620(this);
        break;
    case 0x37:
        FUN_1420e8670(this);
        break;
    case 0x38:
        FUN_1420e8570(this);
        break;
    case 0x39:
        FUN_1420e85c0(this);
        break;
    case 0x3a:
        FUN_1420ed940(this);
        break;
    case 0x3b:
        FUN_1420ed880(this);
        break;
    case 0x3c:
        FUN_1420ed8e0(this);
        break;
    case 0x3d:
        FUN_1420ed7c0(this);
        break;
    case 0x3e:
        FUN_1420ed820(this);
        break;
    case 0x40:
        FUN_1420e9950(this, FUN_1421a88e0(code, cp));
        break;
    case 0x41:
        FUN_1420dd7e0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x42:
        FUN_1420e0db0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x43:
    case 0x44:
        {
            VM* vm = tr->file->cls->vm;
            FUN_1420d8400(vm, FUN_14205fb80(1001, vm), &DAT_142ebe2d0);
        }
        break;
    case 0x48:
        FUN_1420c2b00(tr, 0x48);
        FUN_1420beb20(this, 1);
        FUN_14207ad30(tr, this, *cp, 1, true);
        break;
    case 0x47:
        FUN_1420c2b00(tr, 0x47);
        FUN_14207ad30(tr, this, *cp, 1, true);
        break;
    case 0x49:
        FUN_1420e1800(this, FUN_1421a88e0(code, cp));
        break;
    case 0x50:
        FUN_1420edff0(this);
        break;
    case 0x51:
        FUN_1420ee050(this);
        break;
    case 0x52:
        FUN_1420edf90(this);
        break;
    case 0x53:
        FUN_1420dcdf0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x55:
        FUN_1420e9ba0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x56:
        FUN_1420e8fc0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x57:
        FUN_1420e8e80(this);
        break;
    case 0x58:
        FUN_1420e9350(this, FUN_1421a88e0(code, cp));
        break;
    case 0x59:
        FUN_1420e4020(this, FUN_1421a88e0(code, cp));
        break;
    case 0x5a:
        FUN_1420e91a0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x5d:
        FUN_1420e3930(this, FUN_1421a88e0(code, cp));
        break;
    case 0x5e:
        FUN_1420e3520(this, FUN_1421a88e0(code, cp));
        break;
    case 0x60:
        FUN_1420e4830(this, FUN_1421a88e0(code, cp));
        break;
    case 0x63:
        FUN_1420ed090(this, FUN_1421a88e0(code, cp));
        break;
    case 0x64:
        FUN_1420e43f0(this, 0);
        break;
    case 0x65:
        FUN_1420e53a0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x6a:
        FUN_1420e2580(this, FUN_1421a88e0(code, cp));
        break;
    case 0x6c:
        FUN_1420e54d0(this, FUN_1421a88e0(code, cp), 0);
        break;
    case 0x6d:
        FUN_1420ed360(this, FUN_1421a88e0(code, cp), 0);
        break;
    case 0x6e:
        FUN_1420e4610(this, FUN_1421a88e0(code, cp));
        break;
    case 0x6f:
        FUN_1420ecb90(this, FUN_1421a88e0(code, cp));
        break;
    case 0x70:
        FUN_1420c2b00(tr, 0x70);
        FUN_1420dc620(this);
        break;
    case 0x71:
        FUN_1420e3400(this);
        break;
    case 0x72:
        FUN_1420e3240(this);
        break;
    case 0x73:
        FUN_1420e1d40(this);
        break;
    case 0x74:
        FUN_1420e2110(this);
        break;
    case 0x75:
        FUN_1420e1bf0(this);
        break;
    case 0x76:
        FUN_1420e1ad0(this);
        break;
    case 0x77:
        FUN_1420c2b00(tr, 0x77);
        break;
    case 0x78:
        FUN_1420c2b00(tr, 0x78);
        break;
    case 0x85:
        FUN_1420c2b00(tr, 0x85);
        if (opStack.Back().GetKind() != 10)
            FUN_1420dc620(this);
        break;
    case 0x86:
        FUN_1420dd160(this, FUN_1421a88e0(code, cp));
        break;
    case 0x90:
        FUN_1420e8d60(this);
        break;
    case 0x91:
        FUN_1420c2b00(tr, 0x91);
        FUN_1420dc4e0(this);
        break;
    case 0x92:
        FUN_1420e7890(this, FUN_1421a88e0(code, cp));
        break;
    case 0x93:
        FUN_1420c2b00(tr, 0x93);
        FUN_1420dc4e0(this);
        break;
    case 0x94:
        FUN_1420e2280(this, FUN_1421a88e0(code, cp));
        break;
    case 0x95:
        FUN_1420c2b00(tr, 0x95);
        FUN_1420dc620(this);
        break;
    case 0x96:
        FUN_1420ea530(this);
        break;
    case 0x97:
        FUN_1420c2b00(tr, 0x97);
        FUN_1420dc580(this);
        break;
    case 0x9b:
        FUN_1420dcb10(this);
        break;
    case 0xa1:
        FUN_1420eda50(this);
        break;
    case 0xa2:
        FUN_1420e89f0(this);
        break;
    case 0xa3:
        FUN_1420e28b0(this);
        break;
    case 0xa4:
        FUN_1420c2b00(tr, 0xa4);
        FUN_1420dc7b0(this);
        break;
    case 0xa5:
        FUN_1420c2b00(tr, 0xa5);
        FUN_1420dc8a0(this);
        break;
    case 0xa6:
        FUN_1420c2b00(tr, 0xa6);
        FUN_1420dc8a0(this);
        break;
    case 0xa7:
        FUN_1420c2b00(tr, 0xa7);
        FUN_1420dc990(this);
        break;
    case 0xa8:
        FUN_1420c2b00(tr, 0xa8);
        FUN_1420dc8a0(this);
        break;
    case 0xa9:
        FUN_1420c2b00(tr, 0xa9);
        FUN_1420dc8a0(this);
        break;
    case 0xaa:
        FUN_1420c2b00(tr, 0xaa);
        FUN_1420dc8a0(this);
        break;
    case 0xab:
        FUN_1420c2b00(tr, 0xab);
        FUN_1420dc6c0(this);
        break;
    case 0xac:
        FUN_1420c2b00(tr, 0xac);
        FUN_1420dc6c0(this);
        break;
    case 0xad:
        FUN_1420c2b00(tr, 0xad);
        FUN_1420dc6c0(this);
        break;
    case 0xae:
        FUN_1420c2b00(tr, 0xae);
        FUN_1420dc6c0(this);
        break;
    case 0xaf:
        FUN_1420c2b00(tr, 0xaf);
        FUN_1420dc6c0(this);
        break;
    case 0xb0:
        FUN_1420c2b00(tr, 0xb0);
        FUN_1420dc6c0(this);
        break;
    case 0xb3:
        FUN_1420c2b00(tr, 0xb3);
        FUN_1420dc6c0(this);
        break;
    case 0xb1:
        FUN_1420c2b00(tr, 0xb1);
        FUN_1420dc6c0(this);
        break;
    case 0xb2:
        FUN_1420e80b0(this, FUN_1421a88e0(code, cp));
        break;
    case 0xb4:
        FUN_1420c2b00(tr, 0xb4);
        FUN_1420dc6c0(this);
        break;
    case 0xc0:
        FUN_1420e7b00(this);
        break;
    case 0xc1:
        FUN_1420e24f0(this);
        break;
    case 0xc4:
        FUN_1420e8de0(this);
        break;
    case 0xc5:
        FUN_1420dcc70(this);
        break;
    case 0xc6:
        FUN_1420edc40(this);
        break;
    case 0xc7:
        FUN_1420e8be0(this);
        break;
    case 0xc2:
        FUN_1420e79f0(this, FUN_1421a88e0(code, cp));
        break;
    case 0xc3:
        FUN_1420e23e0(this, FUN_1421a88e0(code, cp));
        break;
    case 0x62:
        FUN_1420e4fe0(this, FUN_1421a88e0(code, cp));
        break;
    case 0xd0:
        FUN_1420e4c60(this);
        break;
    case 0xd1:
        FUN_1420e4d40(this);
        break;
    case 0xd2:
        FUN_1420e4e20(this);
        break;
    case 0xd3:
        FUN_1420e4f00(this);
        break;
    case 0xd4:
        FUN_1420ecd50(this);
        break;
    case 0xd5:
        FUN_1420ece20(this);
        break;
    case 0xd6:
        FUN_1420ecef0(this);
        break;
    case 0xd7:
        FUN_1420ecfc0(this);
        break;
    case 0xef:
        FUN_1420c2b00(tr, 0xef);
        FUN_1420c2ec0(tr, code[(*cp)++]);
        FUN_1420c2ec0(tr, FUN_1421a88e0(code, cp));
        FUN_1420c2ec0(tr, code[(*cp)++]);
        FUN_1420c2ec0(tr, FUN_1421a88e0(code, cp));
        break;
    case 0xf0:
        FUN_1420c2b00(tr, 0xf0);
        FUN_1420c2ec0(tr, FUN_1421a88e0(code, cp));
        break;
    case 0xf1:
        FUN_1420c2b00(tr, 0xf1);
        FUN_1420c2ec0(tr, FUN_1421a88e0(code, cp));
        break;
    case 0xf2:
        FUN_1421a88e0(code, cp);
        break;
    case 0x04:
    case 0x05:
    case 0x08:
    case 0x45:
    case 0x46:
    case 0x4a:
    case 0x4c:
    case 0x4e:
    case 0x4f:
    case 0x61:
    case 0x66:
    case 0x68:
    case 0x80:
    case 0x82:
    case 0x87:
    case 0xa0:
        
        break;

    default:
        switch (DAT_142ec3b20[op].operands) {
        case 0:
            FUN_1420c2b00(tr, op);
            break;
        case 1:
            FUN_1420c2d80(tr, op, FUN_1421a88e0(code, cp));
            break;
        case 2: {
            int a = FUN_1421a88e0(code, cp);
            int b = FUN_1421a88e0(code, cp);
            FUN_1420c2bf0(tr, op, a, b);
            break;
        }
        default: {
            VM* vm = tr->file->cls->vm;
            FUN_1420d8400(vm, FUN_14205fb80(1001, vm), &DAT_142ebe2d0);
            break;
        }
        }
        break;
    }
}
