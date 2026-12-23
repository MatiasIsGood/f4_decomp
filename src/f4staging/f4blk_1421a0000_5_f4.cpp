// src/f4staging/f4blk_1421a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x1421a5270
namespace f4m_1421a5270 {
// Minimal private layouts; the shared headers do not define Scaleform types yet.
namespace Scaleform { namespace GFx {

struct ASStringNode {
    const char* pData;
    void*       pManager;
    void*       pLower;
    unsigned    RefCount;
    unsigned    Size;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
};

struct FSCommandHandler {
    virtual void unused0();
    virtual void Callback(void* movie, const char* command, const char* args) = 0;
};

struct MovieImpl {
    char             fill[0x230];
    FSCommandHandler* pFSCommandHandler;
};

struct MovieHolder { char fill[0x10]; MovieImpl* pMovie; };

struct StringManagerRef { ASStringNode* emptyNode; };

struct RootNode {
    char fill0[0x10];
    StringManagerRef* strings;
    char fill1[0x2d0 - 0x18];
    MovieHolder* holder;
};

struct VMRef { char fill[0x80]; RootNode* root; };

namespace AS3 {

struct Value {
    unsigned Flags;
    unsigned pad;
    char     bonus[8];
    ASStringNode* pNode;
    void*    extra;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class GlobalObjectCPP {
public:
    char   fill[0x28];
    VMRef* pVM;
    void fscommand(Value& result, unsigned argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421a5270
void GlobalObjectCPP::fscommand(Value& result, unsigned argc, const Value* const argv)
{
    RootNode* root = pVM->root;
    MovieImpl* movie = root->holder->pMovie;
    FSCommandHandler* handler = movie->pFSCommandHandler;
    if (handler && argc != 0) {
        ASString command = argv[0].pNode;
        ASString args = argc > 1 ? ASString(argv[1].pNode)
                                 : ASString(pVM->root->strings->emptyNode);
        handler->Callback(movie, command.ToCStr(), args.ToCStr());
    }
}

}}}}}
}   // namespace f4m_1421a5270

// @f4 0x1421a5440
namespace f4m_1421a5440 {
// src: PC_PDB_2019 0x1421a5440 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            class Class;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operators, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = (Object*)0;
                }

                void Assign(Class* v);
                Value& operator=(Class* v)
                {
                    Assign(v);
                    return *this;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, members, GetVM, GetConstructor)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                Class& FUN_1420a3b70();   // Traits::GetConstructor (src: PDB 1.10.155)

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (GetClassTrait)
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const Multiname& mn);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, getClass)
                    class Domain : public Object
                    {
                    public:
                        void getClass(Value& result, const ASString& name);

                        uint8_t unknown030[0x10];
                        SPtr<VMAppDomain> VMDomain;
                    };

                    void Domain::getClass(Value& result, const ASString& name)
                    {
                        // the class registered under the name in this domain, or null
                        ClassTraits::Traits** traits = VMDomain->GetClassTrait(Multiname(GetVM(), name.GetBuffer()));
                        result.SetNull();
                        if (traits != 0)
                        {
                            result = &(*traits)->GetInstanceTraits().FUN_1420a3b70();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a5440

// @f4 0x1421a55d0
namespace f4m_1421a55d0 {
namespace Scaleform {

class StringDataPtr
{
public:
    StringDataPtr(const char* str) throw() : pStr(str), Size(str ? strlen(str) : 0) {}
    const char* pStr;
    size_t Size;
};

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    ASStringNode* pNode;
};

namespace AS3 {

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Swap(Value& other) throw();

private:
    void ReleaseWeakRef() throw();

public:
    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

class VMAppDomain;

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const;
    bool GetClassUnsafe(const StringDataPtr& name, VMAppDomain& appDomain, Value& value);
};

class TraitsHolder
{
public:
    char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl {

class GlobalObjectCPP
{
public:
    char pad[0x28];
    TraitsHolder* pTraits;
    void getDefinitionByName(Value& result, const ASString& name);
};

// src: PC_PDB_2019 0x1421a55d0
void GlobalObjectCPP::getDefinitionByName(Value& result, const ASString& name)
{
    Value _class;
    StringDataPtr sname(name.ToCStr());
    VM& vm = *pTraits->pVM;
    if (vm.GetClassUnsafe(sname, vm.GetFrameAppDomain(), _class))
        _class.Swap(result);
}

} }

} } }
}   // namespace f4m_1421a55d0

// @f4 0x1421a56e0
namespace f4m_1421a56e0 {
// src: symbol map (?getQualifiedClassName@GlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@QEAAXAEAVASString@56@AEBVValue@456@@Z)

namespace Scaleform {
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
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;
class VM;

class Traits {
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual ASString GetQualifiedName(QNameFormat f) const;

    VM& GetVM() const { return *pVM; }

    char unk08[0x80 - 0x08];
    VM* pVM;   // 80
};

}
}
}

Scaleform::GFx::AS3::Traits& FUN_1420a7400(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::Value& v);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM {
public:
    Traits& GetValueTraits(const Value& v) { return FUN_1420a7400(*this, v); }
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    VM& GetVM() const { return pTraits->GetVM(); }
    void getQualifiedClassName(ASString& result, const Value& value);

    char unk00[0x28];
    Traits* pTraits;   // 28
};

void GlobalObjectCPP::getQualifiedClassName(ASString& result, const Value& value)
{
    result = GetVM().GetValueTraits(value).GetQualifiedName(Traits::qnfWithColons);
}

}
}
}
}
}
}   // namespace f4m_1421a56e0

// @f4 0x1421a5ad0
namespace f4m_1421a5ad0 {
extern unsigned short DAT_142eb53a0[], DAT_142eb5a40[];
namespace Scaleform {
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager, *pLower;
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  unsigned long GetCharAt(unsigned) const;
  unsigned GetLength() const;
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &n) {
    pNode = n;
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class CheckResult {
  bool ok;

public:
  CheckResult(bool b) : ok(b) {}
  operator bool() const { return ok; }
};
class Value {
public:
  unsigned Flags;
  void *bonus;
  void *obj;
  CheckResult Convert2String(ASString &) const;
  bool isNullOrUndefined() const {
    unsigned k = Flags & 31;
    return !k || ((k - 12 <= 3 || k == 10) && !obj);
  }
};
class VM {
public:
  char state[16];
  struct StringManager {
    char builtins[0x208];
    struct Nodes {
      char header[64];
      ASStringNode empty;
    } *nodes;
  } *strings;
  enum ErrorID { InvalidArgument = 1050 };
  struct Error {
    ErrorID id;
    ASString message;
    Error(ErrorID, VM &);
  };
  void FUN_1420d83e0(const Error &);
};
namespace Instances {
namespace fl {
class GlobalObjectCPP {
  char header[40];
  struct Traits {
    char header[128];
    VM *vm;
  } *traits;
  static int inTable(unsigned short ch, const unsigned short *table) {
    unsigned index = table[size_t(ch) >> 8];
    if (!index)
      return false;
    if (index == 1)
      return true;
    return (table[index + ((ch >> 4) & 15)] & (1u << (ch & 15))) != 0;
  }

public:
  void isXMLName(bool &, const Value &);
};
// src: PC_PDB_2019 0x1421a5ad0
void GlobalObjectCPP::isXMLName(bool &result, const Value &str) {
  if (str.isNullOrUndefined()) {
    result = false;
    return;
  }
  ASString name(&traits->vm->strings->nodes->empty);
  if (!str.Convert2String(name)) {
    VM &vm = *traits->vm;
    vm.FUN_1420d83e0(VM::Error(VM::InvalidArgument, vm));
  }
  if (!name.pNode->Size) {
    result = false;
    return;
  }
  unsigned short ch = (unsigned short)name.GetCharAt(0);
  if (!inTable(ch, DAT_142eb53a0) && ch != '_') {
    result = false;
    return;
  }
  for (unsigned i = 1; i < name.GetLength(); ++i) {
    ch = (unsigned short)name.GetCharAt(i);
    if (!inTable(ch, DAT_142eb5a40) && !inTable(ch, DAT_142eb53a0) &&
        ch != '-' && ch != '.' && ch != '_') {
      result = false;
      return;
    }
  }
  result = true;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a5ad0
