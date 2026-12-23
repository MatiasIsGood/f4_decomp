// src/f4staging/f4blk_142070000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207a290
namespace f4m_14207a290 {
// src: PC_PDB_2019 0x14207a290 (function name, parameter names)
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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetEmptyStringNode, GetNullStringNode,
        // CreateEmptyString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            ASString CreateEmptyString();
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 len, unsigned long flags);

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

            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }

            ASString operator+(const ASString& str) const;
        };

        // The empty string, with a reference taken
        inline ASString ASStringManager::CreateEmptyString()
        {
            return ASString(GetEmptyStringNode());
        }

        // src: PDB 1.10.155 (class template, member pStringManager, CreateEmptyString); the built-in string nodes before
        // it are one gap
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
            ASStringManager* GetStringManager() const { return pStringManager; }

            unsigned char unknown000[0x208];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XML;
                    class XMLList;
                    class QName;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the reference
            // count and state word follows a gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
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

            // src: PDB 1.10.155 (class template, member pObject, the default constructor, SetPtr, the assignment from a
            // pointer, GetPtr, operator*, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                operator T*() const { return pObject; }

                T* pObject;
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                void DoNotCheck() const {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class StringManager;
            class VSBase;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, the kind enumerators, GetKind,
            // IsNumeric, IsString, IsObject, GetObjectA, the weak-reference and kind helpers, Release, ReleaseWeakRef,
            // ReleaseInternal, SetKind, AddRefString, the default constructor, operator=, Assign, Convert2String,
            // ToStringValue)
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

                Value() : Flags(0), Bonus() {}
                explicit Value(VSBase& stack);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                typedef double Number;

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                static bool IsNumeric(const KindType k) { return k > kBoolean && k < kThunk; }
                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const Value& other);
                void Assign(const ASString& v);

                CheckResult Convert2String(ASString& result) const;
                void AssignUnsafe(ASStringNode* node);
                CheckResult Convert2NumberInline(Number& result) const;
                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint = hintNone) const;

                void SetNumber(Number v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                void SetNumberUnsafe(Number v)
                {
                    SetKind(kNumber);
                    value = v;
                }

                Instances::fl::Namespace& AsNamespace() const { return *reinterpret_cast<Instances::fl::Namespace*>(value.VS._1.VObj); }

                CheckResult ToStringValue(StringManager& sm);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                    VU(ASStringNode* v) { VS._1.VStr = v; }
                    VU(double v) { VNumber = v; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseInternal();

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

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
            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Top0, Release0)
            class VSBase
            {
                friend class Value;

            public:
                Value& Top0() const { return *pCurrent; }
                void Release0() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (constructor from the stack: takes the top value and drops it from the stack)
            inline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }


            // src: PDB 1.10.155 (class, base, the member pVM and GetVM); the members between are gaps
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, the member pTraits, GetVM, GetDefaultValueUnsafe)
            class Object : public GASRefCountBase
            {
            public:
                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint = Value::hintNone);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the virtual slots up to Add)
            class XMLSupport : public GASRefCountBase
            {
            public:
                virtual CheckResult EqualsXML(bool& result, bool& isxml, Instances::fl::XML& xml, const Value& other) const;
                virtual CheckResult EqualsXML(bool& result, Instances::fl::XML& left, Instances::fl::XML& right) const;
                virtual CheckResult EqualsXMLList(bool& result, Instances::fl::XMLList& list, const Value& other) const;
                virtual CheckResult EqualsQName(bool& result, Instances::fl::QName& left, Instances::fl::QName& right) const;
                virtual bool Add(Value& result, Object& l, Object& r) const;

                bool Enabled;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, XMLSupport_ and OpStack, GetStringManager,
            // GetXMLSupport, exec_add); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }

                void exec_add();

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x20];
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                unsigned char unknown060[0x270];
            };

            // src: PC_PDB_2019 0x1420876e0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            // @f4-second-body 0x1420876e0
            CheckResult Value::Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const
            {
                if (IsPrimitive())
                {
                    result = *this;
                }
                else
                {
                    // a namespace gives its uri; the lazily bound kinds give zero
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

                    Object* obj = GetObjectA();
                    if (obj)
                    {
                        if (!obj->GetDefaultValueUnsafe(result, hint))
                            return false;
                    }
                    else
                    {
                        // a null reference: zero for a number, the text null for a string
                        switch (hint)
                        {
                        case hintNone:
                        case hintNumber:
                            result.SetNumberUnsafe(0.0);
                            break;
                        case hintString:
                            result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                            break;
                        }
                    }
                }

                return true;
            }

            // The addition operator of the VM (ECMA-262 11.6.1): XML objects add through the XML support; if either side
            // is a string both are converted and joined; two primitives add as numbers; anything else is first reduced to
            // primitives and added again
            // src: PC_PDB_2019 0x14207a290 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r)
            {
                if (l.IsObject() && r.IsObject() && l.GetObjectA() && r.GetObjectA())
                {
                    Object* obj = l.GetObjectA();
                    const XMLSupport& xmls = obj->GetVM().GetXMLSupport();

                    if (xmls.Add(result, *l.GetObjectA(), *r.GetObjectA()))
                        return true;
                }

                if (l.IsString() || r.IsString())
                {
                    ASString left(sm.CreateEmptyString());
                    ASString right(sm.CreateEmptyString());

                    if (l.Convert2String(left) && r.Convert2String(right))
                    {
                        result = left + right;
                        return true;
                    }

                    return false;
                }

                if (l.IsPrimitive() && r.IsPrimitive())
                {
                    Value::Number l_num = 0.0;
                    Value::Number r_num = 0.0;

                    if (l.Convert2NumberInline(l_num) && r.Convert2NumberInline(r_num))
                    {
                        result.SetNumber(l_num + r_num);
                        return true;
                    }

                    return false;
                }

                Value l_prim;
                Value r_prim;
                ASStringManager* sm_ptr = sm.GetStringManager();

                if (l.Convert2PrimitiveValueUnsafe(*sm_ptr, l_prim) && r.Convert2PrimitiveValueUnsafe(*sm_ptr, r_prim))
                    return Add(sm, result, l_prim, r_prim);

                return false;
            }
        }
    }
}
}   // namespace f4m_14207a290

// @f4 0x14207a720
namespace f4m_14207a720 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template<class T, int SID>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    SizePolicy Policy;
};

void FUN_1420cb0a0(void* array, const void* pheapAddr, size_t newSize);

template<class T, int SID, class SizePolicy>
struct ArrayLH
{
    ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }

    void PushBack(size_t newSize, const T& value)
    {
        FUN_1420cb0a0(&Data, &Data, newSize);
        new (&Data.Data[Data.Size - 1]) T(value);
    }

    T& operator[](size_t index) { return Data.Data[index]; }
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASConstString
{
public:
    ASStringNode* pNode;

    ASStringNode* GetNode() const { return pNode; }
};

class ASString : public ASConstString
{
public:
    ASString(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        if (node)
            node->AddRef();
        pNode = node;
    }
    ~ASString()
    {
        if (pNode)
            pNode->Release();
    }
};

namespace AS3 {

class SlotInfo
{
public:
    int32_t Flags;
    int32_t Padding01;
    void* pNs;
    void* CTraits;
    void* File;
    const void* TI;

    SlotInfo(const SlotInfo& other);
    ~SlotInfo();
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(int64_t index) : Index(index) {}

    int64_t Index;
};

struct KVEntry
{
    int64_t NextInChain;
    ASStringNode* First;
    int64_t Second;
};

struct KVTable
{
    size_t EntryCount;
    size_t SizeMask;
    KVEntry Entries[1];
};

struct KVNodeRef
{
    ASStringNode* const* pFirst;
    const int64_t* pSecond;
};

} // namespace AS3
} // namespace GFx

void FUN_142056570(void* pset, void* pheapAddr, const GFx::AS3::KVNodeRef& key, size_t hashValue);

namespace GFx {
namespace AS3 {

struct KVHashSet
{
    KVTable* pTable;

    struct Iterator
    {
        KVHashSet* pHash;
        int64_t Index;

        Iterator(KVHashSet* hash, int64_t index) : pHash(hash), Index(index) {}

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 || Index > (int64_t)pHash->pTable->SizeMask;
        }
        KVEntry* operator->() const { return &pHash->pTable->Entries[Index]; }
    };

    int64_t findIndex(ASStringNode* const& key) const
    {
        if (!pTable)
            return -1;
        size_t hashValue = key->HashFlags & pTable->SizeMask;
        size_t index = hashValue;
        const KVEntry* e = &pTable->Entries[index];
        if (e->NextInChain == -2 || (e->First->HashFlags & pTable->SizeMask) != index)
            return -1;
        for (;;)
        {
            if ((e->First->HashFlags & pTable->SizeMask) == hashValue && e->First == key)
                return index;
            index = e->NextInChain;
            if (index == (size_t)-1)
                break;
            e = &pTable->Entries[index];
        }
        return -1;
    }

    Iterator Find(ASStringNode* const& key)
    {
        int64_t index = findIndex(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

    void Add(ASStringNode* const& key, const int64_t& value)
    {
        size_t hashValue = key->HashFlags;
        KVNodeRef e = { &key, &value };
        FUN_142056570(this, this, e, hashValue);
    }
};

class SlotContainerType
{
public:
    struct SlotPair
    {
        SlotPair(const ASString& name, const SlotInfo& value) : Name(name), Prev(-1), Value(value) {}

        ASString Name;
        int64_t Prev;
        SlotInfo Value;
    };

    size_t Size;
    ArrayLH<SlotPair, 332, ArrayDefaultPolicy> VArray;
    KVHashSet KVHashSet;

    AbsoluteIndex Add(const ASString& k, const SlotInfo& v);
};

// src: PC_PDB_2019 0x14207a720
AbsoluteIndex SlotContainerType::Add(const ASString& k, const SlotInfo& v)
{
    const int64_t index = VArray.GetSize();
    VArray.PushBack(VArray.GetSize() + 1, SlotPair(ASString(k), v));
    ++Size;

    ASStringNode* node = k.GetNode();
    int64_t slot = index;
    KVHashSet::Iterator it = KVHashSet.Find(node);
    if (!it.IsEnd())
    {
        VArray[index].Prev = it->Second;
        it->Second = slot;
    }
    else
    {
        KVHashSet.Add(node, slot);
        VArray[slot].Prev = -1;
    }
    return AbsoluteIndex(index);
}

}
}
}
}   // namespace f4m_14207a720

// @f4 0x14207a930
namespace f4m_14207a930 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr& o)
        {
            C* p = o.pObject;
            if (p)
                p->AddRef();
            pObject = p;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        bool operator==(const Ptr& o) const { return pObject == o.pObject; }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class C, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const C& source) { ::new (p) C(source); }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashF()(*pFirst); }
        };

        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
            UPInt operator()(const C& data) const { return HashF()(data); }
            UPInt operator()(const NodeRef& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            UPInt operator()(const C& data) const { return HashF()(data); }
        };

        bool operator==(const C& key) const { return First == key; }

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        struct Iterator
        {
            SelfType* pHash;
            SPInt Index;

            Iterator(SelfType* h, SPInt i) : pHash(h), Index(i) {}

            C* operator->() const { return &pHash->E(Index).Value; }
            bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }
        };

        template <class K>
        Iterator Find(const K& key)
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return Iterator(this, index);
            return Iterator(0, 0);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

    private:
        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            for (;;)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        template <class, class, class, class, class, class>
        friend class Hash;

    public:
        TableType* pTable;
    };

    template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry>
    class Hash
    {
    public:
        typedef HashSetBase<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, Allocator, Entry> Container;
        typedef typename Container::Iterator Iterator;

        Iterator Find(const C& key) { return mHash.Find(key); }
        void Add(const C& key, const U& value)
        {
            UPInt hashValue = HashF()(key);
            typename HashNodeT::NodeRef e(key, value);
            mHash.add(this, e, hashValue);
        }

        Container mHash;
    };

    template <class C, class U, class HashF, int SID>
    class HashUncachedLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode<C, U, HashF>, HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> >
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class T, class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void PushBack(const T& val) { Data.PushBack(val); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayDataType Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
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
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& p) const { return p->HashFlags; }
            };

            class SlotInfo
            {
            public:
                SlotInfo(const SlotInfo& o);
                ~SlotInfo();

                char data[0x28];
            };

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const Ptr<ASStringNode>& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    Ptr<ASStringNode> First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, 333> SetType;

            protected:
                AbsoluteIndex Add(const ASString& k, const SlotInfo& v);

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetType Set;
            };

            // src: PC_PDB_2019 0x14207a930
            AbsoluteIndex Slots::Add(const ASString& k, const SlotInfo& v)
            {
                const UPInt size = VArray.GetSize();
                VArray.PushBack(Pair(k.GetNode(), v));
                ASStringNode* node = k.GetNode();
                SetType::Iterator it = Set.Find(node);
                if (!it.IsEnd())
                {
                    VArray[size].Prev = it->Second;
                    it->Second = (UInt32)(FirstOwnSlotNum + size);
                }
                else
                {
                    Set.Add(node, (UInt32)(FirstOwnSlotNum + size));
                    VArray[size].Prev = -1;
                }
                return AbsoluteIndex(FirstOwnSlotNum + size);
            }
        }
    }
}
}   // namespace f4m_14207a930

// @f4 0x14207ad30
namespace f4m_14207ad30 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned int UInt32;

class AllocInfo;

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

template <int Stat>
class NewOverrideBase
{
public:
    void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size); }
    void operator delete(void* p, MemoryHeap* heap);
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
};

template <class T>
class ListNode
{
public:
    __forceinline void InsertNodeAfter(T* p)
    {
        pPrev = p->pNext->pPrev;
        pNext = p->pNext;
        p->pNext->pPrev = static_cast<T*>(this);
        p->pNext = static_cast<T*>(this);
    }

    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    T* GetLast() const { return static_cast<T*>(Root.pPrev); }

    ListNode<B> Root;
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int Stat>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    __forceinline void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, int Stat, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, SizePolicy>
{
public:
    __forceinline void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        AllocatorDH<T, Stat>::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class T, int Stat, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayDH<T, Stat, SizePolicy>
{
};

namespace GFx {
namespace AS3 {

class Tracer;

namespace TR {

class State : public NewOverrideBase<2>
{
public:
    State(const State& other) throw();

    Tracer* pTracer;
    UPInt BCP;
    UPInt OpcodeCP;
    UByte Registers[0x20];
    UByte OpStack[0x20];
    UByte ScopeStack[0x20];
    UByte RegistersAlive[0x10];
};

class Block : public NewOverrideBase<341>, public ListNode<Block>
{
public:
    enum EType
    {
        tUnknown,
        tCatch
    };

    Block(EType type, State* st, UPInt from)
        : Type(type), pState(st), From(from), CurOpStackSize(0)
    {
        IsInitialized = true;
    }

    unsigned long IsInitialized : 1;
    unsigned long Type;
    State* pState;
    UPInt From;
    UPInt CurOpStackSize;
};

}

class FlashUI
{
public:
    virtual ~FlashUI();

    UByte Pad08[8];
};

class Tracer : public FlashUI
{
    TR::Block* AddBlock(const TR::State& st, UPInt from, TR::Block::EType type, bool checkOpCode);

    bool Done;
    MemoryHeap* Heap;
    const void* CF;
    void* MI;
    UPInt CurrOffset;
    UByte BCode[0x10];
    const UByte* pCode;
    const UPInt CodeEnd;
    UPInt PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<UPInt, 328> OrigOpcodePos;
    ArrayDH_POD<UPInt, 328> NewOpcodePos;
    UByte PosToRecalculate[0x20];
    ArrayDH_POD<UPInt, 328> Orig2newPosMap;
    ArrayDH<TR::State*, 328> States;
    List<TR::Block> Blocks;
};

// src: PC_PDB_2019 0x14207ad30
TR::Block* Tracer::AddBlock(const TR::State& st, UPInt from, TR::Block::EType type, bool checkOpCode)
{
    if (from >= CodeEnd)
        return 0;

    TR::Block* b = Blocks.GetLast();
    bool isCatch = (type == TR::Block::tCatch);
    while (b && from < b->From)
        b = b->pPrev;

    bool reuse = false;
    if (b && from == b->From)
    {
        if (b->pState)
            return b;
        reuse = true;
    }

    if (checkOpCode)
    {
        const int opcode = pCode[from];
        if (opcode == 0x09 || (opcode >= 0xef && opcode <= 0xf1))
            isCatch = false;
    }

    TR::State* newState = new (Heap) TR::State(st);
    States.PushBack(newState);

    if (type == TR::Block::tCatch && !isCatch)
        type = TR::Block::tUnknown;

    TR::Block* result;
    if (reuse)
    {
        b->Type |= type;
        result = b;
        b->pState = newState;
    }
    else
    {
        result = new (Heap) TR::Block(type, newState, from);
        result->InsertNodeAfter(b);
        if (type == TR::Block::tCatch)
            result->IsInitialized = false;
        if (CurrBlock)
            result->CurOpStackSize = CurrBlock->CurOpStackSize;
    }
    return result;
}

}
}
}
}   // namespace f4m_14207ad30
