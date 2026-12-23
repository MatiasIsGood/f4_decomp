// src/f4staging/f4blk_142400000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142406000
namespace f4m_142406000 {
// src: PC_PDB_2019 0x142406000 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrlen)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GestureMask values)
        class MultitouchInterface
        {
        public:
            enum GestureMask
            {
                MTG_Pan = 1,
                MTG_Zoom = 2,
                MTG_Rotate = 4,
                MTG_Swipe = 8
            };
        };

        // src: PDB 1.10.155 (GetSupportedGesturesMask)
        class MovieImpl
        {
        public:
            unsigned long GetSupportedGesturesMask() const;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor, GetNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, SFstrlen(str), 0)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<AS3::Traits>
            {
            public:
                AS3::Traits& operator*() const { return *pObject; }

                AS3::Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetITraitsVectorString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsVectorString() const;

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x2b8];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
            };

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String;
                }
            }

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, constructor, PushBack)
                    class Vector_String : public Object
                    {
                        friend class InstanceTraits::fl_vec::Vector_String;

                    public:
                        void PushBack(ASStringNode* node);

                    protected:
                        Vector_String(InstanceTraits::Traits& t);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class Vector_String : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& traits)
                        {
                            return Pickable<Instances::fl_vec::Vector_String>(new (traits.Alloc()) Instances::fl_vec::Vector_String(traits));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator->, operator=, Pick, Release)
            template <>
            class SPtr<Instances::fl_vec::Vector_String>
            {
            public:
                Instances::fl_vec::Vector_String* operator->() const { return pObject; }

                SPtr& operator=(Pickable<Instances::fl_vec::Vector_String> value) { return Pick(value); }

                SPtr& Pick(Pickable<Instances::fl_vec::Vector_String> value)
                {
                    if (value.GetPtr() != pObject)
                    {
                        Release();
                        pObject = value.GetPtr();
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_vec::Vector_String*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_vec::Vector_String* pObject;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    // src: PDB 1.10.155 (base, supportedGesturesGet)
                    class Multitouch : public Class
                    {
                    public:
                        void supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result);
                    };

                    void Multitouch::supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        unsigned long gestures = vm.GetMovieImpl()->GetSupportedGesturesMask();
                        InstanceTraits::fl_vec::Vector_String& traits = static_cast<InstanceTraits::fl_vec::Vector_String&>(vm.GetITraitsVectorString());

                        // one name per gesture the movie supports
                        result = traits.MakeInstance(traits);
                        if (gestures & MultitouchInterface::MTG_Pan)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("pan").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Rotate)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("rotate").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Swipe)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("swipe").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Zoom)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("zoom").GetNode());
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142406000

// @f4 0x142406230
namespace f4m_142406230 {
struct RefObj_142406230;
extern void FUN_1420c6790(RefObj_142406230* obj);
struct CheckResult_142406230 { bool result; };
struct Value_142406230;
extern CheckResult_142406230* FUN_142088350(const Value_142406230* val, CheckResult_142406230* cr, uint32_t& out);
extern bool FUN_142086f10(const Value_142406230* val);
extern void FUN_142081560(Value_142406230* val, RefObj_142406230* obj);

struct RefObj_142406230 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_142406230 {
    RefObj_142406230* pObject;

    __forceinline SPtr_142406230(RefObj_142406230* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_142406230(const SPtr_142406230& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_142406230() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_142406230* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_142406230 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_142406230 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142406230 value;
    __forceinline void AssignUnsafe(const SPtr_142406230& v) {
        SPtr_142406230 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_142406230 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_142406230 { uint64_t a; };
struct BaseB_142406230 { uint64_t b; };
struct Target_142406230 : BaseA_142406230, BaseB_142406230 {};

typedef void (Target_142406230::*MethodPtr_142406230)(SPtr_142406230&, bool, uint32_t);
extern MethodPtr_142406230 DAT_146593820;

struct UnboxBase_142406230 {
    VM_142406230* vm;
    Value_142406230* result;
    SPtr_142406230 r;

    __forceinline UnboxBase_142406230(VM_142406230& v, Value_142406230& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_142406230() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_142406230 : UnboxBase_142406230 {
    bool a1;

    __forceinline UnboxArgV1_142406230(VM_142406230& v, Value_142406230& res, uint32_t argc, const Value_142406230* argv, bool d1)
        : UnboxBase_142406230(v, res), a1(d1) {
        if (argc > 0) {
            a1 = FUN_142086f10(&argv[0]);
        }
    }
};
struct UnboxArgV2_142406230 : UnboxArgV1_142406230 {
    uint32_t a2;

    __forceinline UnboxArgV2_142406230(VM_142406230& v, Value_142406230& res, uint32_t argc, const Value_142406230* argv, bool d1, uint32_t d2)
        : UnboxArgV1_142406230(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142406230 cr; FUN_142088350(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_142406230 {};

struct ThunkFunc2_142406230 {
    static void Func(const ThunkInfo_142406230& ti, VM_142406230& vm, const Value_142406230& _this, Value_142406230& result, uint32_t argc, const Value_142406230* argv);
};

// src: PC_PDB_2019 0x142406230
void ThunkFunc2_142406230::Func(const ThunkInfo_142406230& ti, VM_142406230& vm, const Value_142406230& _this, Value_142406230& result, uint32_t argc, const Value_142406230* argv) {
    Target_142406230* obj = (Target_142406230*)_this.value.vptr.p1;
    UnboxArgV2_142406230 args(vm, result, argc, argv, false, 0u);
    if (!vm.handleException) {
        (obj->*DAT_146593820)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_142406230

// @f4 0x1424064b0
namespace f4m_1424064b0 {
struct ASStringNode_1424064b0;
extern void FUN_1421aca00(ASStringNode_1424064b0* node);
struct CheckResult_1424064b0 { bool result; };
struct Value_1424064b0;
struct ASString_1424064b0;
extern CheckResult_1424064b0* FUN_142088350(const Value_1424064b0* val, CheckResult_1424064b0* cr, uint32_t& out);
extern CheckResult_1424064b0* FUN_142087920(const Value_1424064b0* val, CheckResult_1424064b0* cr, ASString_1424064b0& out);

struct ASStringManager_1424064b0;
struct ASStringNode_1424064b0 {
    uint64_t unk00;
    ASStringManager_1424064b0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1424064b0 {
    uint8_t unk00[0x40];
    ASStringNode_1424064b0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1424064b0 nullNode;
};

struct ASString_1424064b0 {
    ASStringNode_1424064b0* pNode;

    __forceinline ASString_1424064b0(ASStringNode_1424064b0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1424064b0(const ASString_1424064b0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1424064b0() {
        ASStringNode_1424064b0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1424064b0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1424064b0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1424064b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_1424064b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1424064b0 value;

};

struct StringMgrHolder_1424064b0 {
    uint8_t unk00[0x208];
    ASStringManager_1424064b0* stringMgr;
};
struct VM_1424064b0 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1424064b0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1424064b0 { uint64_t a; };
struct BaseB_1424064b0 { uint64_t b; };
struct Target_1424064b0 : BaseA_1424064b0, BaseB_1424064b0 {};

typedef void (Target_1424064b0::*MethodPtr_1424064b0)(Value_1424064b0&, const ASString_1424064b0&, uint32_t);
extern MethodPtr_1424064b0 DAT_146593830;

struct UnboxBase_1424064b0 {
    VM_1424064b0* vm;
    Value_1424064b0* result;

    __forceinline UnboxBase_1424064b0(VM_1424064b0& v, Value_1424064b0& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_1424064b0 : UnboxBase_1424064b0 {
    ASString_1424064b0 a1;

    __forceinline UnboxArgV1_1424064b0(VM_1424064b0& v, Value_1424064b0& res, uint32_t argc, const Value_1424064b0* argv, const ASString_1424064b0& d1)
        : UnboxBase_1424064b0(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1424064b0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1424064b0 : UnboxArgV1_1424064b0 {
    uint32_t a2;

    __forceinline UnboxArgV2_1424064b0(VM_1424064b0& v, Value_1424064b0& res, uint32_t argc, const Value_1424064b0* argv, const ASString_1424064b0& d1, uint32_t d2)
        : UnboxArgV1_1424064b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1424064b0 cr; FUN_142088350(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1424064b0 {};

struct ThunkFunc2_1424064b0 {
    static void Func(const ThunkInfo_1424064b0& ti, VM_1424064b0& vm, const Value_1424064b0& _this, Value_1424064b0& result, uint32_t argc, const Value_1424064b0* argv);
};

// src: PC_PDB_2019 0x1424064b0
void ThunkFunc2_1424064b0::Func(const ThunkInfo_1424064b0& ti, VM_1424064b0& vm, const Value_1424064b0& _this, Value_1424064b0& result, uint32_t argc, const Value_1424064b0* argv) {
    Target_1424064b0* obj = (Target_1424064b0*)_this.value.vptr.p1;
    ASString_1424064b0 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1424064b0 args(vm, result, argc, argv, def1, 0u);
    if (!vm.handleException) {
        (obj->*DAT_146593830)(*args.result, args.a1, args.a2);
    }
}
}   // namespace f4m_1424064b0

// @f4 0x1424066e0
namespace f4m_1424066e0 {
extern void (*DAT_146593840)(void* self, void* out, unsigned long a0);
extern int DAT_146593848;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class CheckResult { public: bool b; };

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    CheckResult Convert2UInt32(unsigned long& v) const throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Classes { namespace fl_gfx { class Extensions; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV1_ASString_ulong
{
    UnboxArgV1_ASString_ulong(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }
    VM* vm;
    Value* result;
    ASString r;
    unsigned long a0;
};

// src: PC_PDB_2019 0x1424066e0
template <>
void ThunkFunc1<Classes::fl_gfx::Extensions, 7, ASString, unsigned long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV1_ASString_ulong a(vm, result, argc, args);
    if (!vm.HandleException)
        DAT_146593840((char*)self + DAT_146593848, &a.r, a.a0);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_1424066e0

// @f4 0x142406970
namespace f4m_142406970 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance Extensions;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetUInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed8680;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A DisplayObject argument: argv[0] coerced to a DisplayObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::DisplayObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed8680, value, argv[0]);
            a0 = static_cast<Instances::fl_display::DisplayObject*>(value.GetObject());
        }
    }

    Instances::fl_display::DisplayObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::Extensions::*DAT_146593850)(unsigned long& result, Instances::fl_display::DisplayObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::Extensions, 8, unsigned long, Instances::fl_display::DisplayObject*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::Extensions* object = static_cast<Classes::fl_gfx::Extensions*>(thisValue.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593850)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_142406970

// @f4 0x142406c20
namespace f4m_142406c20 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,6,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*,ulong>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x142407810); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed8680;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed8680, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].FUN_142088350(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_146593860)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void FUN_142406c20(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 6, Value, Instances::fl_display::InteractiveObject*, unsigned long>::FUN_142406c20(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593860)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace f4m_142406c20

// @f4 0x142406e60
namespace f4m_142406e60 {
namespace Scaleform
{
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                }
            }
        }
    }
}

// InteractiveObject's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed5d90;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return DAT_142ed5d90; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<T0, T1, T2, T3>& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3>
            struct ThunkFunc4
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 3
extern "C" const Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 3, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod DAT_146593710;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return DAT_146593710;
            }

            // src: PC_PDB_2019 0x142406e60
            template <>
            void ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs4<const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> da(vm.GetStringManager().CreateEmptyString(), 0, false, 0);
                UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3);
            }
        }
    }
}
}   // namespace f4m_142406e60
