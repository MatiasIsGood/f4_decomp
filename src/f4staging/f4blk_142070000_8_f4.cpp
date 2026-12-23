// src/f4staging/f4blk_142070000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x142078190
namespace f4m_142078190 {
extern void FUN_14210ec90(void *);
namespace Scaleform {
class MemoryHeap {
public:
  struct Dispatch {
    void *beforeAlloc[10];
    void *(*Alloc)(MemoryHeap *, size_t, const void *);
  } *ops;
};
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager, *pNext;
  unsigned RefCount;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  unsigned GetLength() const;
};
class ASString : public ASConstString {
public:
  explicit ASString(const ASString &other) {
    pNode = other.pNode;
    ++pNode->RefCount;
  }
  explicit ASString(ASStringNode *p) {
    pNode = p;
    ++p->RefCount;
  }
  ~ASString() {
    ASStringNode *const node = pNode;
    if (!--node->RefCount)
      node->ReleaseNode();
  }
};
namespace AS3 {
class MovieRoot;
}
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectAddRef(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  enum ValueType {
    Undefined,
    Null,
    Boolean,
    Int,
    UInt,
    Number,
    String,
    StringW,
    Object,
    Array,
    DisplayObject,
    Closure
  };
  unsigned Type;
  bool IsManaged() const { return static_cast<unsigned char>(Type >> 6) & 1; }
  union {
    bool boolean;
    long sint;
    unsigned long uint;
    double number;
    void *data;
  } mValue;
  size_t DataAux;
  friend class AS3::MovieRoot;

protected:
  void ReleaseManagedValue();
};
namespace NumberUtil {
double POSITIVE_INFINITY();
}
class MovieImpl {
public:
  char movieState[56];
  Value::ObjectInterface *pObjectInterface;
  MemoryHeap *pHeap;
  class WideStringStorage {
  public:
    char refBase[16];
    ASStringNode *pNode;
    wchar_t pData[1];
    explicit WideStringStorage(ASStringNode *);
  };
};
namespace AS3 {
class CheckResult {
public:
  bool Result;
  explicit CheckResult(bool r) : Result(r) {}
  operator bool() const { return Result; }
};
class Traits {
public:
  char slotInfo[112];
  size_t Flags;
  unsigned TraitsType;
  bool IsInstance() const { return !((Flags >> 5) & 1); }
};
class Object {
public:
  char objectState[40];
  Traits *pTraits;
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  union {
    struct {
      void *V1, *V2;
    };
    Object *pObject;
    bool boolean;
    int methodIndex;
    size_t aux;
  } value;
  int GetKind() const { return Flags & 31; }
  CheckResult Convert2Int32(long &) const;
  CheckResult Convert2UInt32(unsigned long &) const;
  CheckResult Convert2NumberInline(double &) const;
  CheckResult Convert2Number(double &out) const {
    return Convert2NumberInline(out);
  }
  CheckResult Convert2String(ASString &) const;
};
class VM {
public:
  char flags[16];
  struct StringManager {
    ASString pEmpty;
  } *StringManagerRef;
  void OutputAndIgnoreException();
};
class MovieRoot {
  char movieRootState[16];
  MovieImpl *pMovieImpl;
  char movieContext[48];
  VM *pAVM;

public:
  void ASValue2GFxValue(const Value &, GFx::Value *) const;
};
// src: PC_PDB_2019 0x142078190
void MovieRoot::ASValue2GFxValue(const Value &value,
                                 GFx::Value *pdestVal) const {
  typedef GFx::Value V;
  V::ValueType type;
  int methodClosure = 0;
  V::ValueType objectType = V::Object;
  if (pdestVal->Type & 128)
    type = static_cast<V::ValueType>(pdestVal->Type & 15);
  else {
    int kind = value.GetKind();
    switch (kind) {
    case 0:
      type = V::Undefined;
      break;
    case 1:
      type = V::Boolean;
      break;
    case 2:
      type = V::Int;
      break;
    case 3:
      type = V::UInt;
      break;
    case 4:
      type = V::Number;
      break;
    case 12:
    case 13:
    case 14:
    case 15:
      type = value.value.V1 ? objectType : V::Null;
      break;
    case 16:
      type = value.value.V2 ? V::Closure : V::Null;
      break;
    case 17:
      methodClosure = 1;
      type = value.value.V2 ? V::Closure : V::Null;
      break;
    default:
      type = V::String;
      break;
    }
    if (((value.GetKind() >= 12 && value.GetKind() <= 15) ||
         value.GetKind() == 10) &&
        !value.value.V1)
      type = V::Null;
  }
  if (pdestVal->IsManaged())
    pdestVal->ReleaseManagedValue();
  switch (type) {
  case V::Undefined:
  case V::Null:
    pdestVal->Type = type;
    break;
  case V::Boolean:
    pdestVal->Type = V::Boolean;
    pdestVal->mValue.boolean = value.value.boolean;
    break;
  case V::Int:
    pdestVal->Type = V::Int;
    if (!value.Convert2Int32(pdestVal->mValue.sint)) {
      pAVM->OutputAndIgnoreException();
      pdestVal->mValue.number = NumberUtil::POSITIVE_INFINITY();
    }
    break;
  case V::UInt:
    pdestVal->Type = V::UInt;
    if (!value.Convert2UInt32(pdestVal->mValue.uint)) {
      pAVM->OutputAndIgnoreException();
      pdestVal->mValue.number = NumberUtil::POSITIVE_INFINITY();
    }
    break;
  case V::Number: {
    double v;
    pdestVal->Type = V::Number;
    if (value.Convert2Number(v))
      pdestVal->mValue.number = v;
    else {
      pAVM->OutputAndIgnoreException();
      pdestVal->mValue.number = NumberUtil::POSITIVE_INFINITY();
    }
    break;
  }
  case V::String: {
    ASString str(pAVM->StringManagerRef->pEmpty);
    if (!value.Convert2String(str))
      pAVM->OutputAndIgnoreException();
    pdestVal->Type = V::String | 64;
    pdestVal->mValue.data = &str.pNode->pData;
    pdestVal->pObjectInterface = pMovieImpl->pObjectInterface;
    pMovieImpl->pObjectInterface->ObjectAddRef(pdestVal, pdestVal->mValue.data);
    break;
  }
  case V::StringW: {
    ASString str(pAVM->StringManagerRef->pEmpty);
    if (!value.Convert2String(str))
      pAVM->OutputAndIgnoreException();
    ASStringNode *node = str.pNode;
    unsigned length = str.GetLength();
    MemoryHeap *heap = pMovieImpl->pHeap;
    void *storage = heap->ops->Alloc(heap,
                                     sizeof(MovieImpl::WideStringStorage) - 1 +
                                         (length + 1) * sizeof(wchar_t),
                                     0);
    pdestVal->Type = V::StringW | 64;
    MovieImpl::WideStringStorage *ws =
        storage ? new (storage) MovieImpl::WideStringStorage(node) : 0;
    pdestVal->mValue.data = ws->pData;
    pdestVal->pObjectInterface = pMovieImpl->pObjectInterface;
    pMovieImpl->pObjectInterface->ObjectAddRef(pdestVal, pdestVal->mValue.data);
    if (ws)
      FUN_14210ec90(ws);
    break;
  }
  case V::Object: {
    Object *object = value.value.pObject;
    Traits *traits = object->pTraits;
    if (traits->TraitsType - 17 < 12 && traits->IsInstance())
      objectType = V::DisplayObject;
    else if (traits->TraitsType == 7 && traits->IsInstance())
      objectType = V::Array;
    pdestVal->Type = objectType | 64;
    pdestVal->mValue.data = object;
    pdestVal->pObjectInterface = pMovieImpl->pObjectInterface;
    pMovieImpl->pObjectInterface->ObjectAddRef(pdestVal, object);
    break;
  }
  case V::Closure: {
    void *target = value.value.V2;
    pdestVal->Type = V::Closure | 64;
    void *closure = reinterpret_cast<void *>(reinterpret_cast<size_t>(target) |
                                             (methodClosure ? 2 : 0));
    pdestVal->mValue.data = closure;
    pdestVal->DataAux =
        methodClosure ? size_t(value.value.methodIndex) : value.value.aux;
    pdestVal->pObjectInterface = pMovieImpl->pObjectInterface;
    pMovieImpl->pObjectInterface->ObjectAddRef(pdestVal, closure);
    break;
  }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142078190

// @f4 0x142078590
namespace f4m_142078590 {
// src: PC_PDB_2019 0x142078590 (function name, parameter names, the locals stop and v)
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

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* block) { Memory::Free(block); }
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode, GetManager)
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

            ASStringManager* GetManager() const { return pManager; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        class ASString;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class and members)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class and members)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            // the same interned node
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }
        };
        // src: PDB 1.10.155 (class and members); its members are one gap
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char*, unsigned __int64, unsigned long);
        };

        // src: PDB 1.10.155 (class template and members); the built-in node holders come first
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASStringManager* GetStringManager() const { return pStringManager; }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class StringManager;
            class XMLSupport;
            struct ThunkInfo;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots); the members after the virtual table
            // pointer are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            private:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class and members); the members before Kind are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        // the same URI node and the same kind
                        bool operator==(const Namespace& compared) const
                        {
                            return (Uri == compared.Uri) && (Kind == compared.Kind);
                        }

                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }


            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class and members)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined), Bonus() {}
                // a number value (the library's own force-inline marker)
                __forceinline explicit Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsInt(const KindType k) { return k == kInt || k == kUInt; }
                static bool IsBool(const KindType k) { return k == kBoolean; }
                static bool IsNumber(const KindType k) { return k == kNumber; }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }
                bool AsBool() const { return value; }
                double AsNumber() const { return value; }
                ASStringNode* AsStringNode() const { return value; }
                Instances::fl::Namespace* GetNamespace() const { return value.VS._1.VNs; }
                Object* GetClosure() const { return value.VS._2.VObj; }
                const ThunkInfo& AsThunk() const { return value; }
                // the library's own force-inline marker
                __forceinline const Traits& GetTraits() const { return value.GetTraits(); }
                long GetVTableInd() const { return value; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();

                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                Value& operator=(const ASString& text)
                {
                    Assign(text);
                    return *this;
                }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference (the library's own force-inline marker)
                __forceinline void SetNumberUnsafe(double v)
                {
                    SetKind(kNumber);
                    value = VU(v);
                }

                // a number over any value, the held reference let go
                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = VU(v);
                }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint = hintNone) const;

                // Can throw exceptions: false when a script method of the object threw. The cheap kinds are converted on
                // the spot, any other kind by the out-of-line part
                CheckResult Convert2NumberInline(double& result) const;

                long AsInt() const { return value; }
                unsigned long AsUInt() const { return value.operator unsigned long(); }

                // a string node over a value that holds no reference; a null node or the null string gives a null object
                void AssignUnsafe(ASStringNode* node);

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                // the library's own force-inline marker
                __forceinline void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion operators)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    const ThunkInfo* VThunk;
                    Instances::fl::Namespace* VNs;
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
                    VU() {}
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(double number) : VNumber(number) {}

                    operator bool() const { return VS._1.VBool; }
                    operator long() const { return VS._1.VInt; }
                    operator unsigned long() const { return VS._1.VUInt; }
                    operator double() const { return VNumber; }
                    operator ASStringNode*() const { return VS._1.VStr; }
                    operator const ThunkInfo&() const { return *VS._1.VThunk; }

                    const Traits& GetTraits() const { return *VS._2.pTraits; }

                    double VNumber;
                    VStruct VS;
                };

                // the library's own force-inline marker
                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                // the library's own force-inline marker
                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void Release()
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

            // src: PDB 1.10.155 (enumeration and the enumerators of the qualified-name, XML and XML list types)
            enum BuiltinTraitsType
            {
                Traits_QName = 12,
                Traits_XML = 13,
                Traits_XMLList = 14
            };

            // src: PDB 1.10.155 (class and members); the members before Flags and after pVM are gaps; the class-traits flag
            // is bit 5 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class and members); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const;

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class and base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (classes and bases)
                    class Object : public Instance
                    {
                    };

                    class XML : public Object
                    {
                    };

                    class XMLList : public Object
                    {
                    };

                    class QName : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base and virtual slots); the overloads of EqualsXML take their slots in reverse
            // order of declaration, as the compiler lays them out
            class XMLSupport : public GASRefCountBase
            {
            public:
                virtual ~XMLSupport();

                virtual CheckResult EqualsXML(bool&, Instances::fl::XML&, Instances::fl::XML&) const;
                virtual CheckResult EqualsXML(bool&, bool&, Instances::fl::XML&, const Value&) const;
                virtual CheckResult EqualsXMLList(bool&, Instances::fl::XMLList&, const Value&) const;
                virtual CheckResult EqualsQName(bool&, Instances::fl::QName&, Instances::fl::QName&) const;
            };

            // src: PDB 1.10.155 (enumeration and its first enumerator)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class and base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class and members); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x20];
                SPtr<XMLSupport> XMLSupport_;
                unsigned char unknown040[0x290];
            };

            // src: PDB 1.10.155 (function name)
            // The string manager of the object's VM (the library's own force-inline marker)
            __forceinline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            bool IsQNameObject(const Value& v);

            bool IsXMLObject(Object* obj);

            // src: PC_PDB_2019 0x1420b5fa0 (kept copy)
            // An XML instance held as an object value
            inline bool IsXMLObject(const Value& v) { return v.IsObject() && IsXMLObject(v.GetObjectA()); }

            bool IsXMLListObject(Object* obj);

            // src: PC_PDB_2019 0x1420b5f30 (kept copy)
            // An XML list instance held as an object value
            inline bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObjectA()); }


            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420876e0 (function name, parameter names)
            // @f4-second-body 0x1420876e0
            // The primitive value of a value (ECMA-262 9.1): a primitive is copied, a namespace gives its URI, the thunk kinds
            // give 0, an object is asked for its default value with the hint, and a null one gives 0 for a number hint and
            // the string "null" for the string hint
            CheckResult Value::Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const
            {
                if (IsPrimitive())
                    result = *this;
                else
                {
                    switch (GetKind())
                    {
                    case kNamespace:
                        result = AsNamespace().GetUri();
                        return true;

                    case kThunk:
                    case kThunkClosure:
                    case kVTableInd:
                    case kVTableIndClosure:
                        result.SetNumber(0.0);
                        return true;

                    default:
                        break;
                    }

                    Object* target = GetObjectA();

                    if (target)
                    {
                        if (!target->GetDefaultValueUnsafe(result, hint))
                            return false;
                    }
                    else
                    {
                        switch (hint)
                        {
                        case hintNone:
                        case hintNumber:
                            result.SetNumberUnsafe(0.0);
                            break;

                        case hintString:
                            result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                            break;

                        default:
                            break;
                        }
                    }
                }

                return true;
            }

            // src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
            // @f4-second-body 0x1420b5180
            // A qualified-name instance (not its class) held as an object value
            bool IsQNameObject(const Value& v)
            {
                bool isQName = false;

                if (v.IsObject() && v.GetObjectA())
                {
                    Traits& traits = v.GetObjectA()->GetTraits();

                    if (traits.GetTraitsType() == Traits_QName && traits.IsInstanceTraits())
                        isQName = true;
                }

                return isQName;
            }

            // src: PC_PDB_2019 0x1420b5fe0 (function name, parameter name)
            // @f4-second-body 0x1420b5fe0
            // An XML instance (not its class)
            bool IsXMLObject(Object* obj)
            {
                bool isXml = false;

                if (obj)
                {
                    Traits& traits = obj->GetTraits();

                    if (traits.GetTraitsType() == Traits_XML && traits.IsInstanceTraits())
                        isXml = true;
                }

                return isXml;
            }

            // src: PC_PDB_2019 0x1420b5f70 (function name, parameter name)
            // @f4-second-body 0x1420b5f70
            // An XML list instance (not its class)
            bool IsXMLListObject(Object* obj)
            {
                bool isXmlList = false;

                if (obj)
                {
                    Traits& traits = obj->GetTraits();

                    if (traits.GetTraitsType() == Traits_XMLList && traits.IsInstanceTraits())
                        isXmlList = true;
                }

                return isXmlList;
            }

            // src: PC_PDB_2019 0x142078590 (function name, parameter names, the locals stop and v)
            // written after the Scaleform GFx 4.3 source
            // The loose equality of two values (ECMA-262 11.9.3 with the XML rules of ECMA-357 11.5.1): an XML list on
            // either side, and two XML or two qualified-name objects, are compared by the VM's XML support; values of the
            // same kind by their contents (objects by identity); mixed kinds through their number or primitive forms, by
            // calling itself again. False only when a conversion threw
            CheckResult AbstractEqual(bool& result, const Value& l, const Value& r)
            {
                // an XML list on the left
                if (IsXMLListObject(l))
                {
                    Object* listObject = l.GetObjectA();
                    const XMLSupport& xmlSupport = listObject->GetVM().GetXMLSupport();

                    return xmlSupport.EqualsXMLList(result, static_cast<Instances::fl::XMLList&>(*listObject), r);
                }
                // an XML list on the right
                else if (IsXMLListObject(r))
                {
                    Object* listObject = r.GetObjectA();
                    const XMLSupport& xmlSupport = listObject->GetVM().GetXMLSupport();

                    return xmlSupport.EqualsXMLList(result, static_cast<Instances::fl::XMLList&>(*listObject), l);
                }

                Value::KindType leftKind = l.GetKind();
                Value::KindType rightKind = r.GetKind();

                // the object, class, function and thunk-function kinds all count as an object
                {
                    if (l.IsObject())
                        leftKind = Value::kObject;

                    if (r.IsObject())
                        rightKind = Value::kObject;
                }

                if (leftKind == rightKind)
                {
                    switch (leftKind)
                    {
                    case Value::kUndefined:
                        result = true;
                        return true;
                    case Value::kNumber:
                        result = l.AsNumber() == r.AsNumber();
                        return true;
                    case Value::kString:
                        result = l.AsStringNode() == r.AsStringNode();
                        return true;
                    case Value::kNamespace:
                        {
                            Instances::fl::Namespace* leftNs = l.GetNamespace();
                            Instances::fl::Namespace* rightNs = r.GetNamespace();

                            if (leftNs == 0 || rightNs == 0)
                                result = false;
                            else
                                result = (*leftNs == *rightNs);
                        }
                        return true;
                    case Value::kBoolean:
                        {
                            // the two flags compared as integers
                            const int leftFlag = static_cast<int>(l.AsBool());
                            const int rightFlag = static_cast<int>(r.AsBool());
                            const bool same((leftFlag == 0 && rightFlag == 0) || (leftFlag != 0 && rightFlag != 0));
                            result = same;
                        }
                        return true;
                    case Value::kInt:
                        result = l.AsInt() == r.AsInt();
                        return true;
                    case Value::kUInt:
                        result = l.AsUInt() == r.AsUInt();
                        return true;
                    case Value::kThunk:
                        result = &l.AsThunk() == &r.AsThunk();
                        return true;
                    case Value::kVTableInd:
                        result = l.GetVTableInd() == r.GetVTableInd() && &l.GetTraits() == &r.GetTraits();
                        return true;
                    case Value::kThunkClosure:
                        result = l.GetClosure() == r.GetClosure() && &l.AsThunk() == &r.AsThunk();
                        return true;
                    case Value::kVTableIndClosure:
                        result = l.GetClosure() == r.GetClosure() && l.GetVTableInd() == r.GetVTableInd();
                        return true;
                    default:
                        break;
                    }

                    // objects: the same object
                    result = (l.GetObjectA() == r.GetObjectA());

                    if (result == false)
                    {
                        // two XML instances
                        if (IsXMLObject(l) && IsXMLObject(r))
                        {
                            Object* rightObject = r.GetObjectA();
                            const XMLSupport& xmlSupport = rightObject->GetVM().GetXMLSupport();

                            Instances::fl::XML& leftXml = static_cast<Instances::fl::XML&>(*l.GetObjectA());
                            Instances::fl::XML& rightXml = static_cast<Instances::fl::XML&>(*r.GetObjectA());

                            return xmlSupport.EqualsXML(result, leftXml, rightXml);
                        }
                        // two qualified names
                        else if (IsQNameObject(l) && IsQNameObject(r))
                        {
                            Object* rightObject = r.GetObjectA();
                            const XMLSupport& xmlSupport = rightObject->GetVM().GetXMLSupport();

                            Instances::fl::QName& leftName = static_cast<Instances::fl::QName&>(*l.GetObjectA());
                            Instances::fl::QName& rightName = static_cast<Instances::fl::QName&>(*r.GetObjectA());

                            return xmlSupport.EqualsQName(result, leftName, rightName);
                        }
                    }
                }
                else
                {
                    // an XML instance on one side: the XML support may decide
                    if (IsXMLObject(l))
                    {
                        Object* xmlObject = l.GetObjectA();
                        const XMLSupport& xmlSupport = xmlObject->GetVM().GetXMLSupport();
                        Instances::fl::XML& leftXml = static_cast<Instances::fl::XML&>(*xmlObject);
                        bool stop = true;

                        if (!xmlSupport.EqualsXML(stop, result, leftXml, r))
                            // it threw
                            return false;

                        if (stop)
                            return true;
                    }
                    else if (IsXMLObject(r))
                    {
                        Object* xmlObject = r.GetObjectA();
                        const XMLSupport& xmlSupport = xmlObject->GetVM().GetXMLSupport();
                        Instances::fl::XML& rightXml = static_cast<Instances::fl::XML&>(*xmlObject);
                        bool stop = true;

                        if (!xmlSupport.EqualsXML(stop, result, rightXml, l))
                            // it threw
                            return false;

                        if (stop)
                            return true;
                    }

                    const bool rightIsNull = r.IsNull();
                    const bool leftIsNull = l.IsNull();

                    // undefined against an object: equal when the object is null
                    {
                        if (Value::IsUndefined(leftKind) && Value::IsObject(rightKind))
                        {
                            result = rightIsNull;
                            return true;
                        }

                        if (Value::IsObject(leftKind) && Value::IsUndefined(rightKind))
                        {
                            result = leftIsNull;
                            return true;
                        }
                    }

                    // a number against a string: the string's number
                    {
                        if (Value::IsNumber(leftKind) && Value::IsString(rightKind))
                        {
                            double v;
                            if (!r.Convert2NumberInline(v))
                                // it threw
                                return false;

                            result = (l.AsNumber() == v);
                            return true;
                        }

                        if (Value::IsString(leftKind) && Value::IsNumber(rightKind))
                        {
                            double v;
                            if (!l.Convert2NumberInline(v))
                                // it threw
                                return false;

                            result = (v == r.AsNumber());
                            return true;
                        }
                    }

                    // a Boolean or an integer on one side: compared again as a number
                    {
                        if (Value::IsBool(leftKind) || Value::IsInt(leftKind))
                        {
                            double v;
                            if (!l.Convert2NumberInline(v))
                                return false;

                            return AbstractEqual(result, Value(v), r);
                        }

                        if (Value::IsBool(rightKind) || Value::IsInt(rightKind))
                        {
                            double v;
                            if (!r.Convert2NumberInline(v))
                                return false;

                            return AbstractEqual(result, l, Value(v));
                        }
                    }

                    // a number or a string against an object: compared again with the object's primitive value
                    {
                        if ((Value::IsString(leftKind) || Value::IsNumber(leftKind)) && Value::IsObject(rightKind))
                        {
                            if (rightIsNull)
                            {
                                result = false;
                                return true;
                            }

                            Value v;
                            if (!r.Convert2PrimitiveValueUnsafe(*r.GetObjectA()->GetStringManager().GetStringManager(), v))
                                // it threw
                                return false;

                            return AbstractEqual(result, l, v);
                        }

                        if (Value::IsObject(leftKind) && (Value::IsString(rightKind) || Value::IsNumber(rightKind)))
                        {
                            if (leftIsNull)
                            {
                                result = false;
                                return true;
                            }

                            Value v;
                            if (!l.Convert2PrimitiveValueUnsafe(*l.GetObjectA()->GetStringManager().GetStringManager(), v))
                                // it threw
                                return false;

                            return AbstractEqual(result, v, r);
                        }
                    }

                    // any other pair is not equal
                    result = false;
                }

                // nothing threw
                return true;
            }
        }
    }
}
}   // namespace f4m_142078590

// @f4 0x142078dc0
namespace f4m_142078dc0 {
// src: PC_PDB_2019 0x142078dc0 (function name, parameter names, the locals _1, _2, str1 and str2)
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

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    template <class T>
    class Pickable;

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

            unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFULL; }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        // a string with a copy of the text (the library defines it in its .cpp)
        String(const char* data);
        ~String() { GetData()->Release(); }

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (namespace UTF8Util, GetByteIndex)
    namespace UTF8Util
    {
        // the byte offset of a character index in a UTF-8 text
        __int64 GetByteIndex(__int64, const char*, __int64);
    }

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* p, int offset)
                {
                    _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class T>
                static void PrefetchObj(const T* obj)
                {
                    switch ((sizeof(T) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * 32);
                    case 6:
                        Prefetch(obj, 6 * 32);
                    case 5:
                        Prefetch(obj, 5 * 32);
                    case 4:
                        Prefetch(obj, 4 * 32);
                    case 3:
                        Prefetch(obj, 3 * 32);
                    case 2:
                        Prefetch(obj, 2 * 32);
                    case 1:
                        Prefetch(obj, 1 * 32);
                    case 0:
                        Prefetch(obj, 0);
                    }
                }
            };
        }

        // the default instruction set (our name: the PDB has no typedef records)
        typedef SSE::InstructionSet ActiveSet;
    }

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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            char operator[](unsigned int index) const { return pNode->pData[index]; }

            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            // the order of the two texts (the original's own comparison, called)
            bool operator<(const ASString& other) const;

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };


        // src: PDB 1.10.155 (namespace NumberUtil, IsNaN, POSITIVE_ZERO, StringToInt, StringToDouble)
        namespace NumberUtil
        {
            // a double's bit pattern read as a 64-bit integer: every exponent bit set and a fraction is not a number
            inline bool IsNaN(double number)
            {
                union
                {
                    unsigned __int64 asBits;
                    double asDouble;
                } pattern;

                pattern.asDouble = number;
                return ((pattern.asBits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (pattern.asBits & 0xFFFFFFFFFFFFFULL));
            }

            double POSITIVE_ZERO();
            double StringToInt(const char*, unsigned long, long, unsigned long*);
            double StringToDouble(const char*, unsigned long, unsigned long*);
        }

        // src: PDB 1.10.155 (NumberUtil::NaN, at this address; the shared map names it otherwise)
        // not a number
        double FUN_1421ae900();

        // src: PDB 1.10.155 (namespace ASUtils, SkipWhiteSpace)
        namespace ASUtils
        {
            // the character index of the first character of a text that is not white space
            unsigned long SkipWhiteSpace(const String&);
        }

        namespace AS3
        {
            class Object;
            class Value;
            class Traits;
            class VM;
            class StringManager;
            class Multiname;
            class AbsoluteIndex;

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
            // one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member Uri, GetUri); the members before it are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        unsigned char unknown028[0x10];
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class and members)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }

                // the string a string value holds, with a reference taken
                operator ASString() const { return ASString(value); }

                long& AsInt() { return value; }
                long AsInt() const { return value; }
                unsigned long& AsUInt() { return value; }
                unsigned long AsUInt() const { return value.operator unsigned long(); }
                double& AsNumber() { return value; }
                double AsNumber() const { return value; }
                ASStringNode* AsStringNode() const { return value; }
                ASStringNode* GetStringNode() const { return value; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();

                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                // exchanges every field of two values; no reference is taken or let go
                void Swap(Value& other);

                Value& operator=(const ASString& text)
                {
                    Assign(text);
                    return *this;
                }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference (the library's own force-inline marker)
                __forceinline void SetNumberUnsafe(double number)
                {
                    SetKind(kNumber);
                    value = VU(number);
                }

                // a number over any value, the held reference let go
                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = VU(number);
                }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value& result) const;

                // Can throw exceptions: false when a script method of the object threw. The cheap kinds are converted on
                // the spot, any other kind by the out-of-line part
                inline CheckResult Convert2NumberInline(double& result) const
                {
                    KindType valueKind = GetKind();

                    switch (valueKind)
                    {
                    case kNumber:
                        result = value.VNumber;
                        break;
                    case kUndefined:
                        result = FUN_1421ae900();
                        break;
                    case kBoolean:
                        result = value.VS._1.VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
                        break;
                    case kInt:
                        result = static_cast<double>(value.VS._1.VInt);
                        break;
                    case kUInt:
                        result = static_cast<double>(value.VS._1.VUInt);
                        break;
                    default:
                        return Convert2NumberInternal(result, valueKind);
                    }

                    return true;
                }
                CheckResult Convert2Number(double& result) const;

                // the value replaced by its number; left as it is when the conversion threw (the library's own
                // force-inline marker)
                __forceinline CheckResult ToNumberValueInline()
                {
                    CheckResult status = true;
                    double number;

                    if (Convert2NumberInline(number))
                        SetNumber(number);
                    else
                        status = false;

                    return status;
                }

                bool IsNaN() const;

                // a copy of another value over one that holds no reference, with the copy's reference taken
                void AssignUnsafe(const Value& other);

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                // the library's own force-inline marker
                __forceinline void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion operators)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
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
                    VU() {}
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(double number) : VNumber(number) {}

                    operator long&() { return VS._1.VInt; }
                    operator long() const { return VS._1.VInt; }
                    operator unsigned long&() { return VS._1.VUInt; }
                    operator unsigned long() const { return VS._1.VUInt; }
                    operator double&() { return VNumber; }
                    operator double() const { return VNumber; }
                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the library's own force-inline marker
                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                // the library's own force-inline marker
                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();
                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                // the library's own force-inline marker
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                CheckResult Convert2NumberInternal(double& result, KindType kind) const;

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (enumeration and the enumerators of the date, qualified-name, XML and XML list types)
            enum BuiltinTraitsType
            {
                Traits_Date = 8,
                Traits_QName = 12,
                Traits_XML = 13,
                Traits_XMLList = 14
            };

            // src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsInstanceTraits, GetVM);
            // the members between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
            // GetStringManager, GetDefaultValueUnsafe); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const;

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members LocalName and Ns, GetLocalName)
                    class QName : public Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }

                        ASString LocalName;
                        SPtr<Namespace> Ns;
                    };
                }
            }

            // The object a value holds, with a reference taken
            // src: PC_PDB_2019 0x14207db20 (function name)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            // src: PC_PDB_2019 0x14207dac0 (function name)
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }

            bool IsQNameObject(const Value& v);

            namespace Abc
            {
                // src: PDB 1.10.155 (enumerations and enumerators)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerators of the built-in strings "toString" and "valueOf")
            enum BuiltinType
            {
                AS3Builtin_toString = 24,
                AS3Builtin_valueOf = 25
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager,
            // GetPublicNamespace); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (function name)
            // The string manager of the object's VM (the library's own force-inline marker)
            __forceinline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name, the
            // destructor, GetKind, setKind, SetAttr, SetRTNameUnsafe, SetFromQName, PostProcessName)
            class Multiname
            {
            public:
                // a qualified name in the given namespace
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                ~Multiname() {}

                Abc::MultinameKind GetKind() const { return Kind; }

                void SetAttr(bool attribute = true)
                {
                    Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(attribute) & Abc::MN_Attr));
                }

            protected:
                // The run-time name: a qualified-name object's name and namespace, any other value as the name
                void SetRTNameUnsafe(const Value& nameVal);

            private:
                // The name and the namespace of a qualified-name object; the kind becomes a qualified name
                void SetFromQName(const Value& nameVal);

                // A name starting with '@' (unless it came from a qualified-name object) is an attribute name without the '@'
                void PostProcessName(const bool fromQName);

                void setKind(Abc::MultinameKind kind) { Kind = kind; }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum Boolean3
            {
                undefined3 = 0,
                true3 = 1,
                false3 = 2
            };

            // src: PC_PDB_2019 0x1420b42e0 (kept copy)
            // A number value that is not a number (the library's own force-inline marker)
            __forceinline bool Value::IsNaN() const
            {
                return NumberUtil::IsNaN(value.VNumber);
            }

            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
            {
                switch (GetKind())
                {
                case kString:
                    AddRefString();
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    AddRefObject();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    AddRefClosure();
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go and the value cleared to undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();
                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;
                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x142087840 (function name, parameter name)
            // @f4-second-body 0x142087840
            // The primitive value of a value for a number context (ECMA-262 9.1): a primitive is copied, a namespace gives its
            // URI, the thunk kinds give 0, an object is asked for its default value with the number hint and a null one
            // gives 0
            CheckResult Value::Convert2PrimitiveValueUnsafeHintNumber(Value& result) const
            {
                if (IsPrimitive())
                    result = *this;
                else
                {
                    switch (GetKind())
                    {
                    case kNamespace:
                        result = AsNamespace().GetUri();
                        return true;

                    case kThunk:
                    case kThunkClosure:
                    case kVTableInd:
                    case kVTableIndClosure:
                        result.SetNumber(0.0);
                        return true;

                    default:
                        break;
                    }

                    Object* target = GetObjectA();

                    if (target)
                    {
                        if (!target->GetDefaultValueUnsafe(result, hintNumber))
                            return false;
                    }
                    else
                        result.SetNumberUnsafe(0.0);
                }

                return true;
            }

            // src: PC_PDB_2019 0x142061100 (function name, parameter names)
            // @f4-second-body 0x142061100
            Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name) : Kind(Abc::MN_QName), Obj(&ns)
            {
                SetRTNameUnsafe(name);
            }

            // src: PC_PDB_2019 0x1420cfcc0 (function name, parameter name)
            // @f4-second-body 0x1420cfcc0
            void Multiname::SetFromQName(const Value& nameVal)
            {
                Instances::fl::QName* qname = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());

                Name = qname->GetLocalName();
                PostProcessName(true);

                Obj = qname->Ns;

                setKind(static_cast<Abc::MultinameKind>(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
            }

            // src: PC_PDB_2019 0x1420d1dc0 (function name, parameter name)
            // @f4-second-body 0x1420d1dc0
            void Multiname::SetRTNameUnsafe(const Value& nameVal)
            {
                if (IsQNameObject(nameVal))
                    SetFromQName(nameVal);
                else
                {
                    Name.AssignUnsafe(nameVal);
                    PostProcessName(false);
                }
            }

            // src: PC_PDB_2019 0x1420bee50 (function name, parameter name)
            // @f4-second-body 0x1420bee50
            void Multiname::PostProcessName(const bool fromQName)
            {
                if (Name.IsString() && !fromQName)
                {
                    const ASString text = Name.AsString();

                    if (!text.IsEmpty() && text[0] == '@')
                    {
                        SetAttr();
                        Name = text.Substring(1, text.GetSize());
                    }
                }
            }

            // src: PC_PDB_2019 0x1420a4460 (function name, parameter names, the locals value and v)
            // @f4-second-body 0x1420a4460
            // written after the Scaleform GFx 4.3 source
            CheckResult Object::GetDefaultValueUnsafe(Value& result, Value::Hint hint)
            {
                StringManager& strings = GetStringManager();
                VM& machine = GetVM();
                Instances::fl::Namespace& publicNs = machine.GetPublicNamespace();
                BuiltinTraitsType traitsType = GetTraits().GetTraitsType();

                // XML and XMLList always give a string and ignore the hint
                if (traitsType == Traits_XML || traitsType == Traits_XMLList)
                    hint = Value::hintString;

                if (hint == Value::hintNone)
                {
                    if (traitsType == Traits_Date)
                        hint = Value::hintString;
                    else
                        hint = Value::hintNumber;
                }

                Value value;

                if (hint == Value::hintString)
                {
                    {
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), v, 0, 0))
                            return false;

                        result.Swap(v);
                    }
                }
                else
                {
                    {
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), v, 0, 0))
                            return false;

                        result.Swap(v);
                    }
                }

                return true;
            }

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            Value::Value(const ASString& v) : Flags(kString), value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
            // @f4-second-body 0x142080fd0
            // written after the Scaleform GFx 4.3 source
            // The other value copied in, the old one let go first
            void Value::Assign(const Value& other)
            {
                if (&other != this)
                {
                    Release();
                    SIMD::ActiveSet::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x142081400 (function name, parameter name)
            // @f4-second-body 0x142081400
            void Value::AssignUnsafe(const Value& other)
            {
                if (&other != this)
                {
                    SIMD::ActiveSet::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x1420810c0 (function name, parameter name)
            // @f4-second-body 0x1420810c0
            void Value::Assign(const ASString& v)
            {
                Release();
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                {
                    SetKind(kString);
                    value = v.GetNode();
                    AddRefString();
                }
            }

            // src: PC_PDB_2019 0x1420d7cb0 (function name, parameter name)
            // @f4-second-body 0x1420d7cb0
            void Value::Swap(Value& other)
            {
                const unsigned long savedFlags = other.Flags;
                const Extra savedBonus = other.Bonus;
                const VU savedValue = other.value;

                other.Flags = Flags;
                other.Bonus = Bonus;
                other.value = value;

                Flags = savedFlags;
                Bonus = savedBonus;
                value = savedValue;
            }

            // src: PC_PDB_2019 0x1420872e0 (function name, parameter name)
            // @f4-second-body 0x1420872e0
            CheckResult Value::Convert2Number(double& result) const
            {
                return Convert2NumberInline(result);
            }

            // src: PC_PDB_2019 0x1420873d0 (function name, parameter names, the locals offset and v)
            // @f4-second-body 0x1420873d0
            // written after the Scaleform GFx 4.3 source
            // The number of a value the inline part leaves (ECMA-262 9.3): a string's text read as a decimal number, and
            // where that gives 0 or not-a-number without reaching the end, as an integer; only white space may follow the
            // number, else not-a-number. A null or empty string and a null object give 0, any other value the number of
            // its primitive value. False when a conversion threw
            CheckResult Value::Convert2NumberInternal(double& result, KindType kind) const
            {
                if (kind == kString)
                {
                    const ASStringNode* node = value.VS._1.VStr;
                    if (node)
                    {
                        const unsigned long length = node->Size;
                        if (length)
                        {
                            unsigned long offset;
                            const char* text = node->pData;
                            double number = NumberUtil::StringToDouble(text, length, &offset);
                            if (NumberUtil::IsNaN(number) || number == 0.0)
                            {
                                if (offset == length)
                                {
                                    // nothing but the number's text: an empty number reads as 0
                                    result = NumberUtil::POSITIVE_ZERO();
                                    return true;
                                }
                                else
                                {
                                    if (number == 0.0)
                                    {
                                        // only white space after the zero
                                        const unsigned long tail = static_cast<unsigned long>(UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(text + offset), text + offset, length - offset));
                                        if (tail + offset >= length)
                                        {
                                            result = number;
                                            return true;
                                        }
                                    }

                                    number = NumberUtil::StringToInt(text, length, 0, &offset);
                                }
                            }

                            // only white space after the number
                            const unsigned long tail = static_cast<unsigned long>(UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(text + offset), text + offset, length - offset));
                            if (tail + offset >= length)
                            {
                                result = number;
                                return true;
                            }
                        }
                        else
                        {
                            result = NumberUtil::POSITIVE_ZERO();
                            return true;
                        }

                        result = FUN_1421ae900();
                    }
                    else
                        // a null string
                        result = NumberUtil::POSITIVE_ZERO();
                } else
                {
                    if (IsNull())
                        result = NumberUtil::POSITIVE_ZERO();
                    else
                    {
                        Value v;

                        // the number of the primitive value (ECMA-262 9.3, an object's steps 1 to 3)
                        if (!Convert2PrimitiveValueUnsafeHintNumber(v))
                            return false;

                        if (!v.Convert2Number(result))
                            return false;
                    }
                }

                return true;
            }

            // src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
            // @f4-second-body 0x1420b5180
            // A qualified-name instance (not its class) held as an object value
            bool IsQNameObject(const Value& v)
            {
                bool isQName = false;

                if (v.IsObject() && v.GetObjectA())
                {
                    Traits& traits = v.GetObjectA()->GetTraits();

                    if (traits.GetTraitsType() == Traits_QName && traits.IsInstanceTraits())
                        isQName = true;
                }

                return isQName;
            }

            // src: PC_PDB_2019 0x142078dc0 (function name, parameter names, the locals _1, _2, str1 and str2)
            // written after the Scaleform GFx 4.3 source
            // The abstract relational comparison l < r (ECMA-262 11.8.5): both sides turned into primitives with the number
            // hint; two integers or two unsigned integers compared as they are, two non-null strings by their text, anything
            // else as numbers, where not-a-number on either side gives undefined. False only when a conversion threw
            CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r)
            {
                Value _1;
                Value _2;

                if (!l.Convert2PrimitiveValueUnsafeHintNumber(_1))
                    return false;

                if (!r.Convert2PrimitiveValueUnsafeHintNumber(_2))
                    return false;

                Value::KindType firstKind = _1.GetKind();
                Value::KindType secondKind = _2.GetKind();

                if (firstKind == Value::kInt && secondKind == Value::kInt)
                {
                    result = _1.AsInt() < _2.AsInt() ? true3 : false3;
                    return true;
                }

                if (firstKind == Value::kUInt && secondKind == Value::kUInt)
                {
                    result = _1.AsUInt() < _2.AsUInt() ? true3 : false3;
                    return true;
                }

                if (firstKind == Value::kString && secondKind == Value::kString &&
                    _1.GetStringNode() != 0 && _2.AsStringNode() != 0)
                {
                    const ASString str1 = _1;
                    const ASString str2 = _2;

                    // the strings' own order (ECMA-262 11.8.5 steps 16 to 20); a byte compare would stop at a zero
                    result = str1 < str2 ? true3 : false3;
                    return true;
                }

                // (ECMA-262 11.8.5 step 4)
                if (!_1.ToNumberValueInline())
                    return false;
                // (ECMA-262 11.8.5 step 5)
                if (!_2.ToNumberValueInline())
                    return false;

                // (ECMA-262 11.8.5 steps 6 and 7)
                if (_1.IsNaN() || _2.IsNaN())
                {
                    result = undefined3;
                    return true;
                }

                result = _1.AsNumber() < _2.AsNumber() ? true3 : false3;

                return true;
            }
        }
    }
}
}   // namespace f4m_142078dc0
