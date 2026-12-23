// src/f4staging/f4blk_142150000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421594f0
namespace f4m_1421594f0 {
// src: PC_PDB_2019 0x1421594f0
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo;
class Object;

class Class
{
public:
    Object& GetPrototype();
};

namespace Classes { namespace fl { class int_; class uint; } }

struct StringManagerHolder_1421594f0
{
    char pad[0x78];
    ASString Builtin; // +0x78
};

class VM
{
public:
    void* vtbl;
    void* pad08;
    StringManagerHolder_1421594f0* pStrings; // +0x10
    Classes::fl::uint& GetClassUInt() const;
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { switch (GetKind()) { case 12: case 13: case 14: case 15: return true; default: break; } return false; }
    Object* GetObject() const { return pObj; }
    void Assign(const ASString& v);
};

namespace InstanceTraits { namespace fl {
class uint
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void uint::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &((Class&)vm.GetClassUInt()).GetPrototype())
        result.Assign(vm.pStrings->Builtin);
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace f4m_1421594f0

// @f4 0x142159590
namespace f4m_142159590 {
void FUN_1421594f0();

void FUN_142159590(void)
{
    FUN_1421594f0();
    return;
}
}   // namespace f4m_142159590

// @f4 0x1421595a0
namespace f4m_1421595a0 {
// src: PC_PDB_2019 0x1421595a0

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned long m_pad[6];
    unsigned long m_refcount;
    void ReleaseNode();
    void Release() { if (--m_refcount == 0) ReleaseNode(); }
};

namespace AS3 {

struct ThunkInfo { char pad[48]; };

class Value {
public:
    enum { kindMask = 0x1f };
    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long Bonus;
    union { unsigned long long q[2]; } value;

    unsigned int GetKind() const { return Flags & kindMask; }
    bool IsNullish() const {
        unsigned int k = GetKind();
        return k == 0 || (((k - 12) <= 3 || k == 10) && value.q[0] == 0);
    }
    void SetBool(bool b);
};

class Object {};
class Traits;
class Class {
public:
    Object& GetPrototype();
};
class Traits {
public:
    Class& GetConstructor();
    Traits* GetParent() const { return pParent; }
    char pad0[0x90];
    Traits* pParent;
};

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 1009,
        eWrongArgumentCountError = 1063
    };
    class Error {
    public:
        int ID;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { m_node->Release(); }
    };
    Traits& GetValueTraits(Value const& v) const throw();
    void ThrowUninitializedError(Error const& e) throw();
};

extern "C" Class* FUN_1420a3bb0(Traits* tr) throw();
extern "C" void FUN_1420d83e0(VM* vm, VM::Error const& e) throw();

namespace Instances {
namespace fl {

class Object {
public:
    static void AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                                 Value& result, unsigned int argc, Value const* argv);
};

void Object::AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                              Value& result, unsigned int argc, Value const* argv)
{
    (void)ti;
    if (_this.IsNullish()) {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, vm));
        return;
    }
    if (argc < 1) {
        FUN_1420d83e0(&vm, VM::Error(VM::eWrongArgumentCountError, vm));
        return;
    }
    Value const& arg = argv[0];
    if (arg.IsNullish()) {
        result.SetBool(false);
        return;
    }
    void* proto = (void*)_this.value.q[0];
    Traits* tr = &vm.GetValueTraits(arg);
    for (;;) {
        if (!tr) {
            result.SetBool(false);
            return;
        }
        Class* cls = FUN_1420a3bb0(tr);
        if ((void*)&cls->GetPrototype() == proto) {
            result.SetBool(true);
            return;
        }
        tr = tr->GetParent();
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421595a0

// @f4 0x1421596d0
namespace f4m_1421596d0 {
// src: PC_PDB_2019 0x1421596d0

extern "C" void FUN_1420c6890(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Object;
class Class;

extern "C" Class* FUN_1420a3800(VM*);

class Value {
public:
    enum { kindMask = 0x1f };

    unsigned int Flags;              // +0x00
    unsigned char pad04[4];
    unsigned long long Bonus;        // +0x08
    union VU {
        unsigned int UInt;
        unsigned long long q[2];
    } value;                         // +0x10, 16 bytes

    void Release() {
        int kind = (int)(Flags & kindMask);
        if (kind > 9) {
            unsigned int hi = Flags >> 9;
            unsigned char bit = (unsigned char)(hi & 1);
            if (bit != 0) ReleaseWeakRef();
            else FUN_1420c6890(this);
        }
    }

private:
    void ReleaseWeakRef();  // ?ReleaseWeakRef@Value@AS3@GFx@Scaleform@@AEAAXXZ
};

class Class {
public:
    Object& GetPrototype();  // ?GetPrototype@Class@AS3@GFx@Scaleform@@QEAAAEAVObject@234@XZ
};

namespace InstanceTraits {
namespace fl {

class uint {
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self,
                             Value& result, unsigned int argc, const Value* argv);
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& self,
                           Value& result, unsigned int argc, const Value* argv);
};

void uint::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self,
                        Value& result, unsigned int argc, const Value* argv)
{
    unsigned int kind = self.Flags & 0x1f;
    switch (kind) {
    case 12: case 13: case 14: case 15: break;
    default: goto fallback;
    }
    {
        unsigned long long proto = self.value.q[0];
        if (proto != (unsigned long long)&FUN_1420a3800(&vm)->GetPrototype())
            goto fallback;
    }
    result.Release();
    result.Flags = (result.Flags & ~0x1fu) | 3u;
    {
        Value::VU v;
        v.UInt = 0;
        result.value = v;
    }
    return;
fallback:
    AS3valueOf(ti, vm, self, result, argc, argv);
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421596d0

// @f4 0x1421597a0
namespace f4m_1421597a0 {
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo { char data[0x30]; };

class Object;

class Class
{
public:
    Object& GetPrototype();
};

class StringManager
{
public:
    char pad00[0x78];
    ASString NumberString;      // 0x78
};

class Value
{
public:
    void Assign(const ASString& str);

    uint32_t Flags;             // 0x00
    char pad04[0xc];
    Object* pObject;            // 0x10
    char pad18[8];
};

class VM
{
public:
    virtual ~VM();
    char pad08[8];
    StringManager* StringManagerRef;    // 0x10
};

extern Class* FUN_1420a32e0(VM* vm);

namespace InstanceTraits { namespace fl {

class Number
{
public:
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421597a0
void Number::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int kind = _this.Flags & 0x1f;
    if (kind >= 12 && kind <= 15) {
        Object* obj = _this.pObject;
        if (obj == &FUN_1420a32e0(&vm)->GetPrototype()) {
            result.Assign(vm.StringManagerRef->NumberString);
            return;
        }
    }
    AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace f4m_1421597a0

// @f4 0x142159970
namespace f4m_142159970 {
void FUN_1421597a0();

void FUN_142159970(void)
{
    FUN_1421597a0();
    return;
}
}   // namespace f4m_142159970

// @f4 0x142159ca0
namespace f4m_142159ca0 {
void FUN_142175930();

void FUN_142159ca0(void)
{
    FUN_142175930();
    return;
}
}   // namespace f4m_142159ca0

// @f4 0x142159f00
namespace f4m_142159f00 {
void FUN_142178420();

void FUN_142159f00(void)
{
    FUN_142178420();
    return;
}
}   // namespace f4m_142159f00
