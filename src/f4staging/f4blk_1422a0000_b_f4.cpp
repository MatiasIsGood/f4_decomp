// src/f4staging/f4blk_1422a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422ab3f0
namespace f4m_1422ab3f0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const char* pstr);
    void Append(const ASString& str);

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString Builtins[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
};

class VM
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;

    StringManager& GetStringManager() { return *pStringManager; }
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }

    void manufacturerGet(ASString& result);
};

// src: PC_PDB_2019 0x1422ab3f0
void Capabilities::manufacturerGet(ASString& result)
{
    result = "Scaleform ";
    ASString os = GetVM().GetStringManager().CreateEmptyString();
    os = "Windows";
    result.Append(os);
}

} // namespace fl_system
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ab3f0

// @f4 0x1422ab830
namespace f4m_1422ab830 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            const char* ToCStr() const { return pNode->pData; }
            UPInt GetSize() const { return pNode->Size; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace ASUtils
        {
            void Unescape(const char* psrc, UPInt length, String* pescapedStr);

            namespace AS3
            {
                bool Unescape(const char* psrc, UPInt length, String& unescapedStr, bool useUtf8);
            }
        }

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            class Value
            {
            public:
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                bool IsRefCounted() const { return (int)(Flags & 0x1F) > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class VM;
            class VMAppDomain;
            class Class;

            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits
            {
            public:
                // GetConstructor: unnamed in the symbol map
                Class& FUN_1420a3bb0() const;
                Class& GetConstructor() const { return FUN_1420a3bb0(); }
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    bool IsValid() const { return ITraits != 0; }

                    void* unk00[25];
                    void* ITraits;
                };
            }

            class Class
            {
            public:
                void* unk00[10];
                bool useCodePage;
            };

            class StringManager
            {
            public:
                __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[49];
                VMAppDomain* CurrentDomain;
            };

            // src: PC_PDB_2019 0x1422ab830
            void unescapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
            {
                bool useSystemCodePage = false;
                Multiname mn(vm, StringDataPtr("flash.utils.System", 18));
                const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
                if (ctr && ctr->IsValid())
                    useSystemCodePage = ctr->GetConstructor().useCodePage;

                String unescapedStr;
                if (useSystemCodePage)
                    ASUtils::Unescape(value.ToCStr(), value.GetSize(), &unescapedStr);
                else if (!ASUtils::AS3::Unescape(value.ToCStr(), value.GetSize(), unescapedStr, false))
                    return;
                result = vm.GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
            }
        }
    }
}
}   // namespace f4m_1422ab830

// @f4 0x1422ab9c0
namespace f4m_1422ab9c0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*DAT_1465815a0)(ASString& result);

// src: PC_PDB_2019 0x1422ab9c0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465815a0)(args.r);
}
}   // namespace f4m_1422ab9c0

// @f4 0x1422aba30
namespace f4m_1422aba30 {
struct VU_1422aba30 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422aba30(uint32_t u) : VUInt(u) {}
};

struct Value_1422aba30 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422aba30 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422aba30(u);
    }
};

struct VM_1422aba30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422aba30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422aba30 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422aba30 DAT_1465816d0;

struct UnboxResult_1422aba30 {
    VM_1422aba30* vm;
    Value_1422aba30* result;
    uint32_t val;
    UnboxResult_1422aba30(VM_1422aba30& v, Value_1422aba30& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422aba30() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422aba30
void FUN_1422aba30(
    const void*,
    VM_1422aba30& vm,
    const ThunkInfo_1422aba30& ti,
    Value_1422aba30& result
) {
    UnboxResult_1422aba30 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465816d0.adj;
    DAT_1465816d0.fn(self, ur.val);
}
}   // namespace f4m_1422aba30

// @f4 0x1422abb70
namespace f4m_1422abb70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_146581700)(bool& result);

// src: PC_PDB_2019 0x1422abb70
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject())->*DAT_146581700)(args.r);
}
}   // namespace f4m_1422abb70

// @f4 0x1422abbe0
namespace f4m_1422abbe0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_146581710)(ASString& result);

// src: PC_PDB_2019 0x1422abbe0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581710)(args.r);
}
}   // namespace f4m_1422abbe0

// @f4 0x1422abc50
namespace f4m_1422abc50 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kUInt = 3 };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetUInt32(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*DAT_146581840)(unsigned long& result);   // Method

// src: PC_PDB_2019 0x1422abc50
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 0, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (self->*DAT_146581840)(args.r);
}
}   // namespace f4m_1422abc50

// @f4 0x1422abe80
namespace f4m_1422abe80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value {
public:
    enum { kBoolean = 1, kKindMask = 0x1f };
    union VU {
        VU() {}
        VU(bool v) { VB = v; }
        bool VB;
        Object* VObj;
        struct {
            void* p0;
            void* p1;
        } VPair;
    };
    Object* GetObject() const { return value.VObj; }
    void SetKind(unsigned k) { Flags = (Flags & ~static_cast<unsigned>(kKindMask)) | k; }
    void SetBool(bool v) {
        SetKind(kBoolean);
        value = VU(v);
    }
    unsigned Flags;   // 00
    void* Bonus;      // 08
    VU value;         // 10
};

class VM {
public:
    bool IsException() const { return HandleException; }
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
    bool HandleException;   // a8
};

struct ThunkInfo;

template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& v, Value& res) : vm(v), result(res), r() {}
    ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    R r;
};

namespace Instances { namespace fl_vec {
class VectorBase {
public:
    virtual ~VectorBase();
};
class VectorStringData {
public:
    void* pData;
};
class Vector_String : public VectorBase, public VectorStringData {
};
}}

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*);
};

}}}

extern void (Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::*DAT_146581870)(bool&);   // ThunkFunc0<Vector_String,3,bool>::Method

// src: PC_PDB_2019 0x1422abe80
template <>
void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String, 3, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* obj = reinterpret_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (obj->*DAT_146581870)(args.r);
}
}   // namespace f4m_1422abe80

// @f4 0x1422abef0
namespace f4m_1422abef0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*DAT_146581880)(ASString& result);

// src: PC_PDB_2019 0x1422abef0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581880)(args.r);
}
}   // namespace f4m_1422abef0

// @f4 0x1422abf60
namespace f4m_1422abf60 {
struct VU_1422abf60 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422abf60(uint32_t u) : VUInt(u) {}
};

struct Value_1422abf60 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422abf60 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422abf60(u);
    }
};

struct VM_1422abf60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422abf60 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422abf60 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422abf60 DAT_146581280;

struct UnboxResult_1422abf60 {
    VM_1422abf60* vm;
    Value_1422abf60* result;
    uint32_t val;
    UnboxResult_1422abf60(VM_1422abf60& v, Value_1422abf60& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422abf60() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422abf60
void FUN_1422abf60(
    const void*,
    VM_1422abf60& vm,
    const ThunkInfo_1422abf60& ti,
    Value_1422abf60& result
) {
    UnboxResult_1422abf60 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581280.adj;
    DAT_146581280.fn(self, ur.val);
}
}   // namespace f4m_1422abf60
