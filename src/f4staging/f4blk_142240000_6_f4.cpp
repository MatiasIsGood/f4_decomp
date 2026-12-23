// src/f4staging/f4blk_142240000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142246070
namespace f4m_142246070 {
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

template <class A1, class A2, class A3>
struct DefArgs3 {
    A1 a1;
    A2 a2;
    A3 a3;
};

template <class A1, class A2, class A3, class A4>
struct DefArgs4 : public DefArgs3<A1, A2, A3> {
    ASString a4;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    A2 a2;
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    A3 a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs3<A1, A2, A3>& def);
};

template <class R, class A1, class A2, class A3, class A4>
struct UnboxArgV4 : public UnboxArgV3<R, A1, A2, A3> {
    ASString a4;

    UnboxArgV4(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs4<A1, A2, A3, A4>& def);
};

// src: PC_PDB_2019 0x142246070
template <class R, class A1, class A2, class A3, class A4>
UnboxArgV4<R, A1, A2, A3, A4>::UnboxArgV4(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs4<A1, A2, A3, A4>& def)
    : UnboxArgV3<R, A1, A2, A3>(v, r, argc, argv, def), a4(def.a4) {
    if (!v.IsException() && argc > 3) {
        if (argv[3].IsNull()) {
            a4.AssignNode(&a4.pNode->pManager->NullNode);
        } else {
            argv[3].Convert2String(a4);
        }
    }
}

template UnboxArgV4<
    const Value,
    Instances::fl::Object*,
    Instances::fl_geom::Matrix*,
    Instances::fl_geom::ColorTransform*,
    const ASString&>::UnboxArgV4(
    VM&,
    Value&,
    unsigned int,
    const Value*,
    const DefArgs4<Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142246070
