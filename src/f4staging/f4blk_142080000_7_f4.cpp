// src/f4staging/f4blk_142080000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x142087060
namespace f4m_142087060 {
namespace Scaleform {
class MemoryHeap {
public:
  struct Operations {
    void *earlier[12];
    void (*Free)(MemoryHeap *, void *);
  } *ops;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *DAT_146577eb0;
extern void FUN_1420c6890(void *);
namespace Scaleform {
namespace GFx {
struct ASStringNode;
class ASString {
public:
  ASStringNode *pNode;
};
namespace AS3 {
class Value;
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};
class Object;
class WeakProxy {
public:
  unsigned long RefCount;
};
struct NamespaceValue {
  char state[56];
  ASString Uri;
};
class Value {
public:
  typedef int Kind;
  Kind GetKind() const { return Kind(Flags & 31); }
  bool IsRefCounted() const { return GetKind() > 9; }
  enum Hint { hintNone, hintNumber, hintString };
  unsigned long Flags;
  union Extra {
    WeakProxy *pWeakProxy;
    Extra(WeakProxy *p = 0) : pWeakProxy(p) {}
  } Bonus;
  union V1U {
    double bits;
    Object *VObj;
    ASStringNode *VStr;
    NamespaceValue *VNs;
  };
  union V2U {
    double bits;
    Object *VObj;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
    double VNumber;
    long VInt;
    bool VBoolean;
    VStruct VS;
    VU() {}
    VU(double n) : VNumber(n) {}

  } value;
  Value() : Flags(0), Bonus(0) {}
  ~Value() { Release(); }
  void Assign(const Value &);
  void Assign(const ASString &);
  void Release() {
    const unsigned long flags = Flags;
    if (IsRefCounted()) {
      if (static_cast<unsigned char>(flags >> 9) & 1) {
        WeakProxy *const proxy = Bonus.pWeakProxy;
        if (--proxy->RefCount == 0)
          DAT_146577eb0->ops->Free(DAT_146577eb0, proxy);
        Bonus.pWeakProxy = 0;
        Flags = flags & ~(0x200u | 31u);
        value.VS._1.VObj = value.VS._2.VObj = 0;
      } else
        FUN_1420c6890(this);
    }
  }
  void SetNumber(double number) {
    Flags = (Flags & ~31u) | 4;
    value = VU(number);
  }
  __forceinline CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value &) const;
  CheckResult Convert2Int32(long &result) const;
  CheckResult Convert2NumberInline(double &result) const;
  CheckResult Convert2Number(double &n) const {
    return Convert2NumberInline(n);
  }
};
class Object {
public:
  CheckResult GetDefaultValueUnsafe(Value &, Value::Hint);
};
__forceinline CheckResult
Value::Convert2PrimitiveValueUnsafeHintNumber(Value &v) const {
  Kind kind = GetKind();
  if (kind <= 4 || kind == 10)
    v.Assign(*this);
  else
    switch (kind) {
    case 11:
      v.Assign(value.VS._1.VNs->Uri);
      break;
    default:
      if (value.VS._1.VObj) {
        if (!value.VS._1.VObj->GetDefaultValueUnsafe(v, hintNumber))
          return false;
      } else
        v.SetNumber(0.0);
      break;
    case 5:
    case 7:
    case 16:
    case 17:
      v.Release();
      v.SetNumber(0.0);
      break;
    }

  return true;
}
int ConvertDouble2SInt32(double);

// src: PC_PDB_2019 0x142087060
CheckResult Value::Convert2Int32(long &result) const {
  Kind kind = GetKind();
  switch (kind) {
  case 0:
  case 5:
  case 15:
    result = 0;
    break;
  case 2:
  case 3:
  case 7:
    result = value.VInt;
    break;
  case 1:
    result = value.VBoolean ? 1 : 0;
    break;
  case 4:
    result = ConvertDouble2SInt32(value.VNumber);
    break;
  case 10: {
    if (!value.VS._1.VStr) {
      result = 0;
      break;
    }
    double n;
    if (!Convert2Number(n))
      return false;
    result = ConvertDouble2SInt32(n);
    break;
  }
  default: {
    if (((kind >= 12 && kind <= 15) || kind == 10) && !value.VS._1.VObj) {
      result = 0;
      break;
    }
    Value v;
    if (!Convert2PrimitiveValueUnsafeHintNumber(v))
      return false;
    if (!v.Convert2Int32(result))
      return false;
    break;
  }
  }
  return true;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142087060

// @f4 0x1420873d0
namespace f4m_1420873d0 {
// src: PC_PDB_2019 0x1420873d0 (function name, parameter names, the locals offset and v)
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


            // src: PC_PDB_2019 0x1420b42e0 (kept copy)
            // A number value that is not a number (the library's own force-inline marker)
            __forceinline bool Value::IsNaN() const
            {
                return NumberUtil::IsNaN(value.VNumber);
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

            // src: PC_PDB_2019 0x1420872e0 (function name, parameter name)
            // @f4-second-body 0x1420872e0
            CheckResult Value::Convert2Number(double& result) const
            {
                return Convert2NumberInline(result);
            }

            // src: PC_PDB_2019 0x1420873d0 (function name, parameter names, the locals offset and v)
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

        }
    }
}
}   // namespace f4m_1420873d0
