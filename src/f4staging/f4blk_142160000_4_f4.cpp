// src/f4staging/f4blk_142160000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1421640d0
namespace f4m_1421640d0 {
double FUN_1421ae900();   // Scaleform::GFx::NumberUtil::POSITIVE_INFINITY

namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    const char* pData;            // 00
    ASStringManager* pManager;    // 08
    uint64_t unk10;
    int RefCount;                 // 18
    int unk1c;
    uint64_t unk20;
};
class ASString {
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASStringNode* pNode;
};
class ASStringManager {
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;   // 40
    ASStringNode NullStringNode;    // 68
};

namespace AS3 {
class VM;
class CheckResult { public: bool Result; };
class Value {
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsObjectKind() const { return (GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNull() const { return IsObjectKind() && value.p1 == 0; }
    CheckResult Convert2String(ASString& result) const;
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    struct { void* p1; void* p2; } value;   // 10
};
template <class T> struct DefArgs1;
template <>
struct DefArgs1<const ASString&> {
    ASString a0;
};
template <class R, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<double, const ASString&> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da);
    VM& vm;          // 00
    Value& result;   // 08
    double r;        // 10
    ASString a0;     // 18
};
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421640d0
UnboxArgV1<double, const ASString&>::UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
    : vm(_vm), result(_result), r(FUN_1421ae900()), a0(da.a0) {
    if (argc > 0) {
        if (argv[0].IsNull())
            a0.AssignNode(a0.GetManager()->GetNullStringNode());
        else
            argv[0].Convert2String(a0);
    }
}
}   // namespace f4m_1421640d0

// @f4 0x1421642a0
namespace f4m_1421642a0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    SPtr<Class> res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1421642a0
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<SPtr<Class>, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421642a0

// @f4 0x142164460
namespace f4m_142164460 {
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    const char* pData;            // 00
    ASStringManager* pManager;    // 08
    uint64_t unk10;
    int RefCount;                 // 18
    int unk1c;
    uint64_t unk20;
};
class ASString {
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASStringNode* pNode;
};
class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;   // 40
    ASStringNode NullStringNode;    // 68
};
namespace AS3 {
class StringManager {
public:
    ASStringManager* GetStringManager() const { return pStringManager; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    ASStringManager* pStringManager;   // 208
};
class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    uint64_t unk00;
    uint64_t unk08;
    StringManager* StringManagerRef;   // 10
};
class CheckResult { public: bool Result; };
class Value {
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsObjectKind() const { return (GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNull() const { return IsObjectKind() && value.p1 == 0; }
    CheckResult Convert2String(ASString& result) const;
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    struct { void* p1; void* p2; } value;   // 10
};
template <class T> struct DefArgs1;
template <>
struct DefArgs1<const ASString&> {
    ASString a0;
};
template <class R, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<ASString, const ASString&> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da);
    VM& vm;          // 00
    Value& result;   // 08
    ASString r;      // 10
    ASString a0;     // 18
};
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142164460
UnboxArgV1<ASString, const ASString&>::UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
    : vm(_vm), result(_result), r(vm.GetStringManager().GetStringManager()->CreateEmptyString()), a0(da.a0) {
    if (argc > 0) {
        if (argv[0].IsNull())
            a0.AssignNode(a0.GetManager()->GetNullStringNode());
        else
            argv[0].Convert2String(a0);
    }
}
}   // namespace f4m_142164460

// @f4 0x1421645e0
namespace f4m_1421645e0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1421645e0
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<Value, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421645e0

// @f4 0x142164680
namespace f4m_142164680 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    bool res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res(false) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x142164680
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<bool, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142164680

// @f4 0x142164d40
namespace f4m_142164d40 {
// src: PC_PDB_2019 0x142164d40 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)

// The vtable of Scaleform::GFx::AS3::InstanceTraits::Activation.
extern const void* DAT_142ebf4a0[];
// "activation@"
extern const char DAT_142ec2cc8[];

namespace Scaleform {

// src: PC_PDB_2019 (Scaleform::Pickable<T>)
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    template <class S> Pickable(const S& sp) : pV(sp.GetPtr()) { if (pV) pV->AddRef(); }

    T* pV;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
    ASString CreateConstString(const char* pstr, unsigned __int64 length) { return ASString(CreateConstStringNode(pstr, length, 0)); }
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::RefCountBaseGC<Stat>)
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    char unk00[0x20];
    unsigned int RefCount;   // 20
};

class Traits;
class VMAbcFile;

namespace Instances { namespace fl {
class Namespace : public RefCountBaseGC<328> {
};
} }

template <typename T>
class SPtr {
public:
    T* GetPtr() const { return pObject; }
    T* pObject;
};

class StringManagerRef {
public:
    char unk00[0x208];
    ASStringManager* pStringManager;   // 208
};

class VM {
public:
    ASStringManager& GetStringManager() const { return *pStringManagerRef->pStringManager; }
    const SPtr<Instances::fl::Namespace>& GetPublicNamespace() const { return PublicNamespace; }

    char unk00[0x10];
    StringManagerRef* pStringManagerRef;   // 10
    char unk18[0x1a8 - 0x18];
    SPtr<Instances::fl::Namespace> PublicNamespace;   // 1a8
};

namespace Abc {
class HasTraits;
class MethodBodyInfo;
}

class CheckResult {
public:
    bool Result;
};

class Traits {
public:
    CheckResult AddSlots(const Abc::HasTraits& t, VMAbcFile& file, unsigned firstFixedSlotInd);
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

class RTraits;

class RTraits : public Traits {
public:
    RTraits(VM& vm, const ASString& name, Pickable<Instances::fl::Namespace> ns, const Traits* pt, bool isDynamic, bool isFinal);

    char unk00[0x78];
    unsigned TraitsType;   // 78
    char unk7c[0xd8 - 0x7c];
};

class Activation : public RTraits {
public:
    Activation(VMAbcFile& file, VM& vm, const Abc::MethodBodyInfo& mbi);
};

Activation::Activation(VMAbcFile& file, VM& vm, const Abc::MethodBodyInfo& mbi)
    : RTraits(vm, vm.GetStringManager().CreateConstString(DAT_142ec2cc8, 11), Pickable<Instances::fl::Namespace>(vm.GetPublicNamespace()), 0, true, true)
{
    *reinterpret_cast<const void**>(this) = DAT_142ebf4a0;
    TraitsType = 15;
    AddSlots(reinterpret_cast<const Abc::HasTraits&>(mbi), file, 0x40);
}

}
}
}
}
}   // namespace f4m_142164d40
