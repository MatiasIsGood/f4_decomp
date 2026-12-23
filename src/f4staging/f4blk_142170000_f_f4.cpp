// src/f4staging/f4blk_142170000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x14217f3b0
namespace f4m_14217f3b0 {
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint64_t a, b, c; unsigned RefCount; };
class ASString { public: ~ASString() { pNode->Release(); } ASStringNode* pNode; };
namespace AS3 {
struct ThunkInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsBool() const { return GetKind() == kBoolean; }
    void Assign(const Value& other);
    uint32_t Flags;
    void* Bonus;
    void* v[2];
};
class VM {
public:
    enum ErrorID { eInvokeOnIncompatibleObjectError = 1004 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};
namespace InstanceTraits { namespace fl {
class Boolean {
public:
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};
}}
}
}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14217f3b0
void InstanceTraits::fl::Boolean::AS3valueOf(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    if (!_this.IsBool()) {
        vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}
}   // namespace f4m_14217f3b0

// @f4 0x14217f420
namespace f4m_14217f420 {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;      // 00
            void* pManager;         // 08
            ASStringNode* pNext;    // 10
            unsigned int RefCount;  // 18
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3 {
            class VM;

            // src: PC_PDB_2019 (struct name)
            struct ThunkInfo;

            // src: PC_PDB_2019 (class and member names, layout)
            class Value {
            public:
                enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber };
                enum { kKindMask = 0x1F };

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsNumber() const { return GetKind() == kNumber; }

                void Assign(const Value& other);

                unsigned long Flags;  // 00
                void* Bonus;          // 08
                double value;         // 10
                void* pad18;          // 18
            };

            // src: PC_PDB_2019 (class and member names)
            class VM {
            public:
                enum ErrorID { eInvokeOnIncompatibleObjectError = 1004 };

                class Error {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;            // 00
                    ASString Message;  // 08
                };

                void ThrowUninitializedError(const Error& e);
            };

            namespace InstanceTraits {
                namespace fl {
                    // src: PC_PDB_2019 (class name)
                    class Number {
                    public:
                        static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                               unsigned int argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x14217f420
                    void Number::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                            unsigned int argc, const Value* argv)
                    {
                        if (!_this.IsNumber()) {
                            return vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
                        }
                        result.Assign(_this);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217f420

// @f4 0x14217f890
namespace f4m_14217f890 {
// src: PC_PDB_2019 0x14217f890 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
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

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        class ASString;

        // src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* pstr);
        };

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        inline ASString ASStringManager::CreateConstString(const char* pstr)
        {
            return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
        }

        // src: PDB 1.10.155 (class template, member pStringManager, CreateConstString); the built-in string nodes before
        // it are one gap
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            // a string for a literal that lives as long as the program
            ASString CreateConstString(const char* pstr) const
            {
                return pStringManager->CreateConstString(pstr);
            }

            unsigned char unknown000[0x208];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member Attribute, the enumerators)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };
            };

            // src: PDB 1.10.155 (struct, members Method, ArgType and Name)
            struct ThunkInfo
            {
                void* Method;
                const void* ArgType;
                const char* Name;
                unsigned char unknown018[0x20];
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the thunk constructor, the destructor, the
            // kind enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kThunk = 5,
                    kClassTraits = 9
                };

                explicit Value(const ThunkInfo& f)
                    : Flags(kThunk)
                    , Bonus()
                    , value(f)
                {
                }

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor from a thunk)
                union V1U
                {
                    long VInt;
                    void* VObj;
                };

                union V2U
                {
                    void* VObj;
                    const void* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    explicit VU(const ThunkInfo& v) { VThunk = &v; }

                    const ThunkInfo* VThunk;
                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseWeakRef();
                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager); the members around it are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class, member pVM, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, member pTraits, GetVM, AddDynamicSlotValuePair, AddDynamicFunc)
            class Object
            {
            public:
                void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);

            protected:
                void AddDynamicFunc(const ThunkInfo& func);

            private:
                VM& GetVM() const { return pTraits->GetVM(); }

                unsigned char unknown000[0x28];
                Traits* pTraits;
            };

            // The native method becomes a hidden property of the object, named after the method
            // src: PC_PDB_2019 0x14217f890 (function name)
            // written after the Scaleform GFx 4.3 source
            void Object::AddDynamicFunc(const ThunkInfo& func)
            {
                AddDynamicSlotValuePair(GetVM().GetStringManager().CreateConstString(func.Name), Value(func), SlotInfo::aDontEnum);
            }
        }
    }
}
}   // namespace f4m_14217f890

// @f4 0x14217f950
namespace f4m_14217f950 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {}
};

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class SlotInfo;

class Value {
public:
    enum KindType {
        kUndefined = 0
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    void* VObj1;
    void* VObj2;

    Value() {}

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace ClassTraits {

class Traits {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ASString GetName() const; // +0x20
};

}

class Class {
public:
    char pad00[0x28];
    ClassTraits::Traits* pTraits;
};

namespace Instances {
namespace fl {

class Namespace;

class GlobalObjectCPP {
public:
    const SlotInfo& AddFixedSlotValuePair(
        const ASString& prop_name,
        Pickable<const Namespace> ns,
        const ClassTraits::Traits* ctr,
        const Value& v,
        unsigned __int64& index);

    const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, unsigned __int64& index);
};

}
}
}
}
}

extern "C" Scaleform::GFx::AS3::Value* FUN_142065d20(Scaleform::GFx::AS3::Value* dst, Scaleform::GFx::AS3::Class* cl);

const Scaleform::GFx::AS3::SlotInfo& Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::AddFixedSlot(
    Scaleform::GFx::AS3::Class& cl,
    Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
    unsigned __int64& index) {
    const ClassTraits::Traits* ct = cl.pTraits;
    Value v;
    ASString name = ct->GetName();
    const Value* pv = FUN_142065d20(&v, &cl);
    return AddFixedSlotValuePair(name, ns, ct, *pv, index);
}
}   // namespace f4m_14217f950

// @f4 0x14217fa10
namespace f4m_14217fa10 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
        T& operator*() const { return *pV; }

        T* pV;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void PushBack(const T& val);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class AllocatorType, class ArrayDataType>
    class ArrayBase
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataType Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s);
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Class;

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
                enum KindType { kUndefined = 0 };
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                Value& FUN_142065d20(Class* v);

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                UInt32 Flags;
                void* Bonus;
                void* value[2];
            };

            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }

                void* unk08[3];
                mutable unsigned RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                    class GlobalObjectCPP;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value
                };
            };

            class Slots
            {
            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                void* VArray;
                UPInt VArraySize;
                UPInt VArrayPolicy;
                void* Set;
            };

            class VM;

            class Traits : public GASRefCountBase, public Slots
            {
                friend class Instances::fl::GlobalObjectCPP;

            public:
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual ASString GetName() const;

                VM& GetVM() const { return *pVM; }

            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_ = false);

            public:
                AbsoluteIndex FirstOwnSlotInd;
                UPInt FixedValueSlotNumber;
                unsigned MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            class VMAppDomain
            {
            public:
                void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* tr);
            };

            class VM
            {
            public:
                VMAppDomain& GetFrameAppDomain() const { return *CurrentDomain; }
                const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                Pickable<const Instances::fl::Namespace> GetPublicNamespacePickable() const
                {
                    if (PublicNamespace)
                        PublicNamespace->AddRef();
                    return Pickable<const Instances::fl::Namespace>(PublicNamespace);
                }

                char pad00[0x1a0];
                VMAppDomain* CurrentDomain;
                Instances::fl::Namespace* PublicNamespace;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    public:
                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }
            }

            class Class : public Instances::fl::Object
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
            };
        }
    }
}

// Scaleform::GFx::AS3::Value::Value(Class*)
Scaleform::GFx::AS3::Value FUN_142065d20(Scaleform::GFx::AS3::Class* v);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void AddFixedSlot(Class& cl);

                        char pad40[0xb0 - 0x40];
                        ArrayLH<Value> Values;
                    };

                    // src: PC_PDB_2019 0x14217fa10
                    void GlobalObjectCPP::AddFixedSlot(Class& cl)
                    {
                        const ASString name = cl.GetClassTraits().GetName();
                        const ClassTraits::Traits* ctr = &cl.GetClassTraits();
                        Pickable<const Namespace> pns(GetVM().PublicNamespace);
                        if (pns.GetPtr())
                            pns->AddRef();
                        Value v;
                        Values.PushBack(v.FUN_142065d20(&cl));
                        Traits& tr = GetTraits();
                        tr.AddSlotCPP(name, pns, ctr, SlotInfo::BT_Value, AbsoluteIndex(tr.FixedValueSlotNumber++));
                        GetVM().GetFrameAppDomain().AddClassTrait(name, *pns, const_cast<ClassTraits::Traits*>(ctr));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217fa10

// @f4 0x14217fc10
namespace f4m_14217fc10 {
namespace Scaleform {
template <class T> class Pickable {
  T *ptr;

public:
  Pickable(T *p) : ptr(p) {}
  Pickable(const Pickable &p) : ptr(p.ptr) {}
  T *GetPtr() const { return ptr; }
};
namespace GFx {
struct ASStringNode {
  char links[24];
  unsigned refs, hash, size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *node;
  explicit ASString(ASStringNode *value) : node(value) { ++node->refs; }
  ASString(const ASString &other) : node(other.node) { ++node->refs; }
  ~ASString() {
    ASStringNode *value = node;
    unsigned remaining = --value->refs;
    if (remaining == 0)
      value->ReleaseNode();
  }
};
class ASStringManager {
public:
  char state[64];
  ASStringNode empty;
};
namespace AS3 {
class StringManager {
public:
  char builtins[0x208];
  ASStringManager *manager;
};
class VM;
class Traits {
public:
  char state[0x70];
  unsigned char flags;
  char attributes[7];
  unsigned type;
  VM *vm;
  VM &GetVM() const { return *vm; }
};
class Object {
public:
  virtual ~Object();
  char instanceData[24];
  unsigned refs;
  Traits *traits;
  Traits &GetTraits() const { return *traits; }
  VM &GetVM() const { return GetTraits().GetVM(); }
};
class Value {
public:
  unsigned flags;
  char typeData[12];
  union {
    ASStringNode *str;
    Object *obj;
  };
  unsigned kind() const { return flags & 31; }
  void Assign(const Value &);
  static const Value &GetUndefined();
};
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
namespace Abc {
enum NamespaceKind { NS_Public = 0 };
}
class VM {
public:
  Pickable<Instances::fl::Namespace>
  MakeNamespace(Abc::NamespaceKind, const ASString &, const Value &) const;
  char system[16];
  StringManager *strings;
};

bool StrictEqual(const Value &, const Value &);
void FUN_1420c6790(Object *);
namespace Instances {
namespace fl {
class Namespace : public Object {
public:
  char gcData[8];
  ASString uri;
  char namespaceKind[8];
  Value prefix;
  void AddRef() { refs = (refs + 1) & 0x8fbfffff; }
  void Release() {
    if (!(reinterpret_cast<size_t>(this) & 1) && (refs & 0x3fffff)) {
      --refs;
      FUN_1420c6790(this);
    }
  }
};
template <class T> struct SPtr {
  T *ptr;
  explicit SPtr(Pickable<T> value) : ptr(value.GetPtr()) {}
  ~SPtr() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
class XMLNode {
public:
  struct Operations {
    void *base[34];
    Namespace *(*getNamespace)(XMLNode *);
  } *operations;
};
template <class T> struct Array {
  T *data;
  size_t size, capacity;
};
extern void FUN_14219b340(Array<Namespace *> *, size_t);
extern void FUN_1420cb640(Array<Namespace *> *, const void *, size_t);
class XMLElement : public Object {
public:
  char xmlState[0x20];
  Namespace *name;
  Array<Namespace *> namespaces;
  Array<XMLNode *> attributes;
  virtual void AddInScopeNamespace(const Namespace &ns);
};

// src: PC_PDB_2019 0x14217fc10
void XMLElement::AddInScopeNamespace(const Namespace &ns) {
  const Value &prefix = ns.prefix;
  if (prefix.kind() == 0)
    return;
  ASString text(prefix.kind() == 10
                    ? ASString(prefix.str)
                    : ASString(&GetVM().strings->manager->empty));
  if (!text.node->size && !name->uri.node->size)
    return;
  size_t existing = size_t(-1);
  const size_t count = namespaces.size;
  for (size_t i = 0; i < count; ++i) {
    if (StrictEqual(prefix, namespaces.data[i]->prefix)) {
      existing = i;
      break;
    }
  }
  SPtr<Namespace> copy(GetVM().MakeNamespace(Abc::NS_Public, ns.uri, prefix));
  if (existing != size_t(-1) &&
      namespaces.data[existing]->uri.node != ns.uri.node)
    FUN_14219b340(&namespaces, existing);
  FUN_1420cb640(&namespaces, &namespaces, namespaces.size + 1);
  Namespace **slot = namespaces.data + namespaces.size - 1;
  if (slot) {
    *slot = copy;
    if (copy)
      copy->AddRef();
  }
  if (StrictEqual(name->prefix, prefix)) {
    Namespace *current = name;
    current->prefix.Assign(Value::GetUndefined());
  }
  const size_t attributeCount = attributes.size;
  for (size_t i = 0; i < attributeCount; ++i) {
    XMLNode *attr = attributes.data[i];
    Namespace *space = attr->operations->getNamespace(attr);
    if (StrictEqual(space->prefix, prefix))
      space->prefix.Assign(Value::GetUndefined());
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217fc10

// @f4 0x14217fe60
namespace f4m_14217fe60 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14217fe60
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct ConstIterator
    {
    };
private:
    struct TableType
    {
    };
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
};
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    ~Value()
    {
        Release();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind
{
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
class Multiname
{
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
public:
    const Multiname& GetMultiname(UPInt ind) const
    {
        return const_multiname[ind];
    }
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
    ObjectTraits obj_traits;
};
class HasCode : public HasTraits
{
private:
    SInd    method_info_ind;
};
class Instance : public HasCode
{
public:
    class Interfaces : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    public:
        UPInt GetSize() const
        {
            return info.GetSize();
        }
        const Multiname& GetName(const ConstPool& cp, AbsoluteIndex ind) const;
    private:
        ArrayLH_POD<int, StatMV_VM_AbcFile_Mem> info;
    };
public:
    const Interfaces& GetInterfaces() const
    {
        return implemented_interfaces;
    }
private:
    UInt8       flags;
    SInd        name_ind;
    SInd        super_name_ind;
    Interfaces  implemented_interfaces;
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }
private:
    Instance    inst_info;
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyInfo : public HasTraits
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
};
inline
const Multiname& Instance::Interfaces::GetName(const ConstPool& cp, AbsoluteIndex ind) const
{
    return cp.GetMultiname(info[ind.Get()]);
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VMFile;
class NamespaceSet : public GASRefCountBase
{
};
class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectCPP;
    }
}
namespace InstanceTraits
{
    class UserDefined;
}
class Object : public GASRefCountBase
{
};
const ClassTraits::Traits* FindGOTraits(VM& vm, const TGlobalObjects& go, const Multiname& mn, VMAppDomain& appDomain);
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
        bool IsValid() const
        {
            return ITraits.GetPtr() != 0;
        }
    private:
        SPtr<InstanceTraits::Traits> ITraits;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
        friend class InstanceTraits::UserDefined;
    private:
        void AddInterfaceSlots(VMAbcFile* file_ptr, Traits& itr);
    private:
        SPtr<Instances::fl::Namespace> Ns;
    };
    class CTraits : public Traits
    {
    };
    class RTraits : public Traits
    {
    private:
        ASString Name;
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const
    {
        return *AppDomain;
    }
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
    TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool&       GetConstPool() const  { return File->GetConstPool(); }
private:
    Ptr<Abc::File>  File;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    typedef ValueStack OpStackType;
public:
    const TGlobalObjects& GetGlobalObjects() const
    {
        return GlobalObjects;
    }
public:
    void FUN_1420d8830(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
    Value               ExceptionObj;
    TGlobalObjects      GlobalObjects;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template <typename T, size_t N, typename R, typename A0>
struct ThunkFunc1
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class UserDefined : public RTraits
    {
    public:
        VMAbcFile& GetFile() const;
        bool HasScriptSetUp() const
        {
            return (Script.GetPtr() != 0);
        }
    private:
        virtual void AddInterfaceSlots2This(VMAbcFile* file_ptr, InstanceTraits::Traits& This);
    private:
        SPtr<Instances::fl::GlobalObjectScript> Script;
        const Abc::ClassInfo& class_info;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    void UserDefined::AddInterfaceSlots2This(VMAbcFile* file_ptr, InstanceTraits::Traits& This)
    {
        VMAbcFile* file = HasScriptSetUp() ? &GetFile() : file_ptr;
        const Abc::Instance& instance = class_info.GetInstanceInfo();
        const Abc::Instance::Interfaces& interfaces = instance.GetInterfaces();
        VM& vm = GetVM();
        for (UPInt i = 0; i < interfaces.GetSize(); ++i)
        {
            const Multiname interfaceMN(*file, interfaces.GetName(file->GetConstPool(), AbsoluteIndex(i)));
            const ClassTraits::Traits* ctr = vm.GetRegisteredClassTraits(interfaceMN, file->GetAppDomain());
            if (!ctr)
                ctr = AS3::FindGOTraits(GetVM(), GetVM().GetGlobalObjects(), interfaceMN, file->GetAppDomain());
            if (!ctr || !ctr->IsValid())
                return GetVM().FUN_1420d8830(VM::Error(VM::eClassNotFoundError, GetVM()
                ));
            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
            This.AddInterfaceSlots(file, itr);
        }
    }
}
}}}
}   // namespace f4m_14217fe60
