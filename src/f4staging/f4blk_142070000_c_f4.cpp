// src/f4staging/f4blk_142070000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207c120
namespace f4m_14207c120 {
struct ASStringNode_14207c120
{
    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00();   // ReleaseNode

    char pad00[0x18];
    int32_t refCount;       // 0x18
    uint32_t hashFlags;     // 0x1c
};

struct ASString_14207c120
{
    ASString_14207c120(const ASString_14207c120& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString_14207c120() { pNode->Release(); }

    ASStringNode_14207c120* pNode;
};

struct Value_14207c120
{
    char data[0x20];
};

struct DynAttrsKey_14207c120
{
    DynAttrsKey_14207c120(const ASString_14207c120& n, bool isPublic) : ns(isPublic ? 1 : 0), name(n) {}
    uint32_t ns;
    ASString_14207c120 name;
};

struct NodeRef_14207c120
{
    NodeRef_14207c120(const DynAttrsKey_14207c120& k, const Value_14207c120& v) : pFirst(&k), pSecond(&v) {}
    const DynAttrsKey_14207c120* pFirst;
    const Value_14207c120* pSecond;
};

class HashSet_14207c120
{
public:
    void FUN_1420543a0(void* pmemAddr, const NodeRef_14207c120& key);   // Set
    void* pTable;
};

class Object_14207c120
{
public:
    void AddDynamicSlotValuePair(const ASString_14207c120& prop_name, const Value_14207c120& v, int a);

    char pad00[0x30];
    HashSet_14207c120 DynAttrs;     // 0x30
};

// src: PC_PDB_2019 0x14207c120
void Object_14207c120::AddDynamicSlotValuePair(const ASString_14207c120& prop_name, const Value_14207c120& v, int a)
{
    DynAttrsKey_14207c120 key(prop_name, a == 2);
    DynAttrs.FUN_1420543a0(&DynAttrs, NodeRef_14207c120(key, v));
}
}   // namespace f4m_14207c120

// @f4 0x14207c170
namespace f4m_14207c170 {
namespace Scaleform {

template<class K, class V, class Hash> struct HashNode {
    struct NodeHashF;
    struct NodeAltHashF;
    struct NodeRef {
        const K& key;
        const V& value;
        NodeRef(const K& k, const V& v) : key(k), value(v) {}
    };
};

template<class T, int Stat> struct AllocatorLH;
template<class Node, class Hash> class HashsetCachedNodeEntry;
template<class Node, class Hash, class AltHash, class Alloc, class Entry> class HashSetBase {
    void* pTable;
public:
    template<class Ref> void Set(void* allocAddr, const Ref& ref);
};

template<class K, class V, class Hash, int Stat> class HashLH {
    typedef HashNode<K, V, Hash> Node;
    typedef typename Node::NodeHashF NodeHash;
    HashSetBase<Node, NodeHash, typename Node::NodeAltHashF, AllocatorLH<K, Stat>,
                HashsetCachedNodeEntry<Node, NodeHash> > entries;
public:
    void Set(const K& key, const V& value) {
        entries.Set(this, typename Node::NodeRef(key, value));
    }
};

namespace GFx {

class ASStringNode {
    char storage[24];
    unsigned RefCount;
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager {
    char storage[64];
    ASStringNode EmptyStringNode;
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
};

namespace AS3 {

class StringManager {
    ASString builtins[65];
public:
    ASStringManager* pManager;
};
class VM {
    char storage[16];
public:
    StringManager* pStringManager;
};
class Traits {
    char storage[128];
public:
    VM* pVM;
};

class CheckResult {
    bool result;
public:
    operator bool() const { return result; }
};
class Value {
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
public:
    CheckResult Convert2String(ASString& name) const;
};
class SlotInfo {
public:
    enum Attribute { aNone = 0, aDontEnum = 2 };
};

class Object {
public:
    struct DynAttrsKey {
        struct HashFunctor;
        unsigned dontEnum;
        ASString name;
        DynAttrsKey(const ASString& n, bool hidden) : dontEnum(hidden), name(n) {}
    };
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotInfo::Attribute a);
private:
    char baseFields[32];
    Traits* pTraits;
    HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2> DynAttrs;
    class UserDataHolder* pUserDataHolder;
};

// src: PC_PDB_2019 0x14207c170
void Object::AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotInfo::Attribute a) {
    ASString name(pTraits->pVM->pStringManager->pManager->GetEmptyStringNode());
    if (prop_name.Convert2String(name))
        DynAttrs.Set(DynAttrsKey(name, a == SlotInfo::aDontEnum), v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207c170

// @f4 0x14207c2a0
namespace f4m_14207c2a0 {
namespace Scaleform {

typedef uint64_t UPInt;

template <class T>
class Ptr {
public:
    T* pObject;
};

template <int Stat>
class NewOverrideBase {
};

class MemoryHeap;

struct ArrayDefaultPolicy {
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    T* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
public:
    UPInt GetSize() const { return this->Data.Size; }
};

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
private:
    void allocatePage(UPInt nb);

public:
    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* pDest = Pages[nb] + (static_cast<unsigned int>(Size) & ((1u << PageShift) - 1u));
        if (pDest != NULL) {
            new (pDest) T(val);
        }
        ++Size;
    }

    UPInt GetSize() const { return Size; }

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageShift, int PtrPoolInc, int SID>
class ArrayPagedCC : public ArrayPagedBase<T, PageShift, PtrPoolInc, AllocatorPagedCC<T, SID> > {
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMAbcFile;
class Traits;
class CallFrame;

struct TypeInfo {
    uint64_t Info;
};

template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const {
        RefCount = (RefCount + 1u) & 0x8FBFFFFFu;
    }

    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    uint64_t Vtable;
    uint64_t GCNext;
    uint64_t GCPrev;
    uint64_t RCC;
    mutable unsigned int RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
};

template <class T>
class SPtr {
public:
    SPtr() {}
    explicit SPtr(T* p) : pObject(p) {}

    SPtr& SetPtr(T* p);

    void ReleasePtr() {
        if (pObject != NULL) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1u) != 0) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1u);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            ReleasePtr();
            pObject = other.pObject;
        }
        return *this;
    }

    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace : public GASRefCountBase {
};
}  // namespace fl
}  // namespace Instances

namespace Abc {

class MbiInd {
public:
    long Ind;
};

class MethodInfo {
public:
    uint64_t ParamTypes;
    uint64_t ReturnType;
    uint64_t Name;
};

class MethodBodyInfo {
public:
    uint64_t CodePtr;
    uint64_t ExceptionData;
    uint64_t TraitsData;
    int method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class File {
public:
    uint64_t ConstPoolAndMetadata[28];
    MethodInfo** Methods;
    uint64_t MetadataAndClasses[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

struct WeakProxy {
    unsigned int RefCount;
};

class Value {
public:
    enum Kind {
        kNumber = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kVTableIndClosure = 15,
        kThunkFunction = 16,
        kThunkClosure = 17
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    struct VClosurePair {
        void* Func;
        GASRefCountBase* Obj;
    };

    union VU {
        ASStringNode* VStr;
        GASRefCountBase* VObj;
        VClosurePair VClosure;
    };

    Value() {}

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
    }

    Value& operator=(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        return *this;
    }

    Kind GetKind() const {
        return static_cast<Kind>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return ((Flags >> 9) & 1u) != 0;
    }

    void AddRefWeakRef() const {
        ++Bonus.pWeakProxy->RefCount;
    }

    void AddRefString() const {
        ++value.VStr->RefCount;
    }

    void AddRefObject() const {
        GASRefCountBase* pObj = value.VObj;
        if (pObj != NULL) {
            pObj->AddRef();
        }
    }

    void AddRefClosure() const {
        GASRefCountBase* pObj = value.VClosure.Obj;
        if (pObj != NULL) {
            pObj->AddRef();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pReserved;
    uint64_t Pages;
    uint64_t PageInfo;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegisterState[5];
};

class VMAbcFile {
public:
    uint64_t RefCountHeader[5];
    VM* pVM;
    uint64_t FileTables[13];
    Ptr<Abc::File> File;
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    void AddFrame(
        const Value& invoker,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        const Value& _this,
        int arg_count,
        const Value* args,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits& ot);

public:
    uint64_t Vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    void* StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    MemoryHeap* MHeap;
    void* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    uint64_t GlobalObjects[3];
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    uint64_t BuiltinDomainsAndTraits[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
    friend class VM;

private:
    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

public:
    typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

    CallFrame(const CallFrame& other);
    ~CallFrame();

    CallFrame(
        const Value& invoker,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits& ot,
        VM& vm)
        : DiscardResult(discard_result)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , pHeap(vm.MHeap)
        , pFile(&file)
        , pSavedScope(&saved_scope)
        , OriginationTraits(&ot)
        , pScopeStack(&vm.ScopeStack) {
        ACopy = false;
        CP = NULL;
        pRegisterFile = &vm.RegisterFile;
        MBIInd = mbi_ind;
        DefXMLNamespace.pObject = NULL;
        Invoker = invoker;
    }

    void ReserveStacks(VMAbcFile& file, long mbi_ind, VM& vm) {
        ValueStack& opStack = file.pVM->OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pReserved;
        const Abc::MethodBodyInfo* pMbi = file.File.pObject->MethodBodies[mbi_ind];
        opStack.Reserve(static_cast<uint16_t>(pMbi->max_stack + 1u));
        vm.RegisterFile.Reserve(pMbi->local_count);
    }

    void TransferDefXMLNamespace(VMAbcFile& file) {
        SPtr<Instances::fl::Namespace>& vmDefXml = file.pVM->DefXMLNamespace;
        if (vmDefXml.pObject != NULL) {
            DefXMLNamespace.SetPtr(vmDefXml.pObject);
            vmDefXml = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const void* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern "C" {
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf10;
}

// src: PC_PDB_2019 0x14207c2a0
void Scaleform::GFx::AS3::VM::AddFrame(
    const Value& invoker,
    VMAbcFile& file,
    Abc::MbiInd mbi_ind,
    const Value& _this,
    int arg_count,
    const Value* args,
    bool discard_result,
    const ScopeStackType& saved_scope,
    const Traits& ot) {
    if (CallStack.GetSize() == 128) {
        ThrowErrorInternal(Error(eStackOverflowError, *this), DAT_142ebdf10);
        return;
    }

    VM& vm = *file.pVM;
    Abc::MbiInd mbi = mbi_ind;
    CallFrame cf(invoker, file, mbi, discard_result, saved_scope, ot, vm);
    Value::Kind kind = invoker.GetKind();
    if (kind > Value::kNumber) {
        if (invoker.IsWeakRef()) {
            invoker.AddRefWeakRef();
        } else {
            switch (kind) {
            case Value::kString:
                invoker.AddRefString();
                break;
            case Value::kFunction:
            case Value::kObject:
            case Value::kClass:
            case Value::kNamespace:
            case Value::kVTableIndClosure:
                invoker.AddRefObject();
                break;
            case Value::kThunkFunction:
            case Value::kThunkClosure:
                invoker.AddRefClosure();
                break;
            default:
                break;
            }
        }
    }
    cf.ReserveStacks(file, mbi.Ind, vm);
    cf.TransferDefXMLNamespace(file);
    const Abc::MethodBodyInfo* pMbi = file.File.pObject->MethodBodies[mbi_ind.Ind];
    cf.SetupRegisters(
        *file.File.pObject->Methods[pMbi->method_info_ind],
        _this,
        static_cast<unsigned int>(arg_count),
        args);

    if (HandleException) {
        cf.ACopy = true;
    } else {
        CallStack.PushBack(cf);
    }
}
}   // namespace f4m_14207c2a0

// @f4 0x14207c650
namespace f4m_14207c650 {
// src: PC_PDB_2019 0x14207c650 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    template <class Held>
    class Pickable;

    // src: PDB 1.10.155 (class template, the base of the reference-counted classes of a heap)
    template <int StatTag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects in place)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const ElemT& item)
        {
            ::new (where) ElemT(item);
        }
    };

    // src: PDB 1.10.155 (class template, the base of the allocators of the local heap)
    template <int StatTag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
    template <class ElemT, int StatTag>
    struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity); the access line is the library's
    struct ArrayDefaultPolicy
    {
    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; ResizeNoConstruct)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

        void ResizeNoConstruct(const void*, unsigned __int64);

        ElemT* Data;
        unsigned __int64 Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, base, PushBack)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        void PushBack(const ElemT& item)
        {
            ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], PushBack); the access lines are the library's
    template <class DataT>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }

        typename DataT::ItemType& operator[](unsigned __int64 at) { return Data.Data[at]; }
        const typename DataT::ItemType& operator[](unsigned __int64 at) const { return Data.Data[at]; }

        void PushBack(const typename DataT::ItemType& item) { Data.PushBack(item); }

    protected:
        DataT Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int StatTag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, the assignment, operator==,
    // operator-> and the conversion to the pointer; each with the library's force-inline marker)
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr(T* obj)
        {
            if (obj)
                obj->AddRef();

            pObject = obj;
        }
        __forceinline Ptr(const Ptr<T>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();

            pObject = source.pObject;
        }
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<T>& operator=(const Ptr<T>& source)
        {
            if (source)
                source->AddRef();
            if (pObject)
                pObject->Release();

            pObject = source;
            return *this;
        }

        __forceinline bool operator==(const Ptr& that) const { return pObject == that.pObject; }

        __forceinline T* operator->() const { return pObject; }
        __forceinline operator T*() const { return pObject; }

    protected:
        T* pObject;
    };

    // src: PDB 1.10.155 (struct template of the hash node: members First and Second, the nested reference and the hash functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& first, const ValT& second) : pFirst(&first), pSecond(&second) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return HashT()(*pFirst); }
        };

        HashNode(const HashNode& from) : First(from.First), Second(from.Second) {}
        HashNode(const NodeRef& pair) : First(*pair.pFirst), Second(*pair.pSecond) {}

        void operator=(const NodeRef& ref)
        {
            First = *ref.pFirst;
            Second = *ref.pSecond;
        }

        template <class QueryT>
        bool operator==(const QueryT& query) const { return First == query; }

        template <class QueryT>
        static unsigned __int64 CalcHash(const QueryT& query) { return HashT()(query); }

        unsigned __int64 GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            unsigned __int64 operator()(const QueryT& query) const { return query.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class QueryT>
            unsigned __int64 operator()(const QueryT& query) const { return HashNode<KeyT, ValT, HashT>::CalcHash(query); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that recomputes the hash from its node)
    template <class NodeT, class HashT>
    class HashsetNodeEntry
    {
    public:
        __int64 NextInChain;
        NodeT Value;

        HashsetNodeEntry(const HashsetNodeEntry& other) : NextInChain(other.NextInChain), Value(other.Value) {}
        HashsetNodeEntry(const typename NodeT::NodeRef& ref, __int64 chain) : NextInChain(chain), Value(ref) {}

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashT()(Value) & mask; }
        void SetCachedHash(unsigned __int64) {}
    };

    // src: PDB 1.10.155 (class template: Add, CheckExpand, the iterators, FindAlt, GetAlt; findIndexAlt, findIndexCore, add,
    // E, setRawCapacity, the table header type and the member pTable)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class RefT>
        void Add(void* heapAddr, const RefT& ref)
        {
            unsigned __int64 hash = HashT()(ref);
            add(heapAddr, ref, hash);
        }

        void CheckExpand(void* heapPlace)
        {
            if (pTable == 0)
            {
                setRawCapacity(heapPlace, 8);
            }
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            {
                setRawCapacity(heapPlace, (pTable->SizeMask + 1) * 2);
            }
        }

        struct ConstIterator
        {
            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask);
            }

            ConstIterator(const HashSetBase* owner, __int64 at) : pHash(owner), Index(at) {}

        protected:
            const HashSetBase* pHash;
            __int64 Index;
        };

        friend struct ConstIterator;

        struct Iterator : public ConstIterator
        {
            ValT& operator*() const
            {
                return const_cast<HashSetBase*>(ConstIterator::pHash)->E(ConstIterator::Index).Value;
            }

            ValT* operator->() const
            {
                return &(operator*());
            }

            Iterator(const HashSetBase* owner, __int64 at) : ConstIterator(owner, at) {}
        };

        friend struct Iterator;

        template <class QueryT>
        Iterator FindAlt(const QueryT& query)
        {
            __int64 at = findIndexAlt(query);
            if (at >= 0)
                return Iterator(this, at);

            return Iterator(0, 0);
        }

        template <class QueryT>
        const ValT* GetAlt(const QueryT& query) const
        {
            __int64 at = findIndexAlt(query);
            if (at >= 0)
                return &E(at).Value;
            return 0;
        }

    private:
        template <class QueryT>
        __int64 findIndexAlt(const QueryT& query) const
        {
            if (pTable == 0)
                return -1;

            unsigned __int64 hash = AltHashT()(query) & pTable->SizeMask;
            return findIndexCore(query, hash);
        }

        template <class QueryT>
        __int64 findIndexCore(const QueryT& query, unsigned __int64 start) const
        {
            unsigned __int64 at = start;
            const EntryT* entry = &E(at);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != at))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == start && entry->Value == query)
                    return at;

                at = entry->NextInChain;
                if (at == (unsigned __int64)-1)
                    break;

                entry = &E(at);
            }

            return -1;
        }

        template <class RefT>
        void add(void* heapPlace, const RefT& ref, unsigned __int64 hash)
        {
            CheckExpand(heapPlace);
            hash &= pTable->SizeMask;

            pTable->EntryCount++;

            __int64 home = hash;
            EntryT* homeEntry = &(E(home));

            if (homeEntry->IsEmpty())
            {
                new (homeEntry) EntryT(ref, -1);
            }
            else
            {
                __int64 vacant = home;
                do
                {
                    vacant = (vacant + 1) & pTable->SizeMask;
                } while (!E(vacant).IsEmpty());

                EntryT* vacantEntry = &E(vacant);

                if (homeEntry->GetCachedHash(pTable->SizeMask) == (unsigned __int64)home)
                {
                    // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                    new (vacantEntry) EntryT(*homeEntry);

                    homeEntry->Value = ref;
                    homeEntry->NextInChain = vacant;
                }
                else
                {
                    // The occupant belongs to another chain: the link to it is moved to the vacant entry
                    __int64 walk = homeEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* link = &E(walk);
                        if (link->NextInChain == home)
                        {
                            new (vacantEntry) EntryT(*homeEntry);
                            link->NextInChain = vacant;
                            break;
                        }
                        walk = link->NextInChain;
                    }

                    homeEntry->Value = ref;
                    homeEntry->NextInChain = -1;
                }
            }

            homeEntry->SetCachedHash(hash);
        }

        EntryT& E(unsigned __int64 at)
        {
            return *(((EntryT*)(pTable + 1)) + at);
        }
        const EntryT& E(unsigned __int64 at) const
        {
            return *(((EntryT*)(pTable + 1)) + at);
        }

        void setRawCapacity(void* heapPlace, unsigned __int64 capacity);

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, Add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    public:
        template <class RefT>
        void Add(const RefT& ref)
        {
            HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>::Add(this, ref);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Add, the iterator, Find, Get)
    template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT,
              class ContainerT = HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocT, EntryT> >
    class Hash
    {
    public:
        ContainerT mHash;

        void Add(const KeyT& first, const ValT& second)
        {
            typename NodeT::NodeRef pairRef(first, second);
            mHash.Add(pairRef);
        }

        typedef typename ContainerT::Iterator Iterator;

        Iterator Find(const KeyT& wanted) { return mHash.FindAlt(wanted); }

        const ValT* Get(const KeyT& wanted) const
        {
            const NodeT* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class ValT, class HashT, int StatTag, class NodeT, class EntryT>
    class HashLH : public Hash<KeyT, ValT, HashT, AllocatorLH<KeyT, StatTag>, NodeT, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base: the hash whose entries do not cache the hash)
    template <class KeyT, class ValT, class HashT, int StatTag>
    class HashUncachedLH
        : public HashLH<KeyT, ValT, HashT, StatTag, HashNode<KeyT, ValT, HashT>,
              HashsetNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode, the constructor)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& that) const { return pNode == that.pNode; }
        };

        namespace AS3
        {
            class CheckResult;
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;
            struct TypeInfo;

            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

            template <class Pointee>
            class SPtr;

            namespace Abc
            {
                struct TraitInfo;

                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace InstanceTraits
            {
                class CTraits;
                class Traits;
                class UserDefined;
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectScript;
                }
            }

            // src: PDB 1.10.155 (class, the hash of a string node pointer: the node's raw hash flags)
            class ASStringNodePtrHashFunc
            {
            public:
                unsigned __int64 operator()(const Ptr<ASStringNode>& node) const { return (unsigned __int64)node->HashFlags; }
            };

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
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri,
                    // SetIsInterface); the members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }
                        void SetIsInterface(bool marked = true) { IsInterface = marked; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject; the copy constructor, the destructor, the assignment from a
            // pointer, SetPtr,
            // operator*, the conversion to the pointer, AddRef and Release); the access and friend lines are the library's
            template <class Pointee>
            class SPtr
            {
            public:
                friend class Value;
                template <class Held>
                friend class APtr;

            public:
                SPtr(const SPtr<Pointee>& from)
                    : pObject(from.pObject)
                {
                    AddRef();
                }
                ~SPtr()
                {
                    Release();
                }

            public:
                SPtr<Pointee>& operator=(Pointee* target)
                {
                    return SetPtr(target);
                }

            public:
                SPtr<Pointee>& SetPtr(Pointee* target)
                {
                    if (target != pObject)
                    {
                        if (target)
                            target->AddRef();
                        Release();

                        pObject = target;
                    }

                    return *this;
                }

            public:
                Pointee& operator*() const { return *pObject; }
                operator Pointee*() const { return pObject; }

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
                        // A pointer with its low bit set holds no reference: the bit is cleared, nothing is released
                        if ((unsigned __int64)pObject & 1)
                            pObject = (Pointee*)((unsigned __int64)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            private:
                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, the assignment, operator<, operator+, operator++, Get,
            // GetRaw, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 position) : Index(position) {}

            public:
                AbsoluteIndex& operator=(const AbsoluteIndex& from)
                {
                    Index = from.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 bound)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < bound;
                }
                AbsoluteIndex operator+(unsigned __int64 step)
                {
                    return AbsoluteIndex(Index + step);
                }
                AbsoluteIndex& operator++()
                {
                    ++Index;
                    return *this;
                }

            public:
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                __int64 GetRaw() const { return Index; }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the binding types this text uses, the copy constructor, the destructor, Bind,
            // GetNamespace, GetBindingType, GetAValueInd, setNamespace, SetBindingType, SetValueInd, the bit fields and
            // members); the access and friend lines are the library's
            class SlotInfo
            {
                friend class Traits;
                friend class InstanceTraits::Traits;

            public:
                enum BindingType
                {
                    BT_Code = 11,
                    BT_Get = 12,
                    BT_Set = 13,
                    BT_GetSet = 14
                };

            public:
                SlotInfo(const SlotInfo& other);
                ~SlotInfo();

            private:
                void Bind(BindingType dt, AbsoluteIndex offset)
                {
                    SetBindingType(dt);
                    SetValueInd(offset);
                }

            public:
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }

            private:
                void setNamespace(const Instances::fl::Namespace& space);

                void SetBindingType(BindingType binding) { BindType = binding; }
                void SetValueInd(AbsoluteIndex position) { ValueInd = position.GetRaw(); }

            private:
                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                mutable SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class); its members are one gap
            class Value
            {
                unsigned char unknown000[0x20];
            };

            // src: PDB 1.10.155 (class, base, members pTraits and VTMethods, GetRaw, AddMethod); the access and friend lines
            // are the library's
            class VTable : public NewOverrideBase<331>
            {
                friend class Traits;
                friend class InstanceTraits::Traits;

            public:
                const Value& GetRaw(AbsoluteIndex ind) const
                {
                    return VTMethods[ind.Get()];
                }

            private:
                AbsoluteIndex AddMethod(const Value& m, SlotInfo::BindingType dt);

            private:
                Traits* pTraits;
                ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
            };

            // src: PDB 1.10.155 (class, the nested CIterator with Ind and Parent, its constructors, operator++, IsEnd,
            // GetSlotInfo and GetSlotName; Begin, GetSlotInfoNum, GetSlotInfo, GetSlotNameNode, AddSlotInfo, FindSlotInfo,
            // FindSlotValues, GetPrevSlotIndex, FindSlotInfoIndex, GetOwnSlotInfo, FindAddOwnSlotInfo, Add, the nested Pair,
            // members FirstOwnSlotNum, Parent, VArray and Set); the access and friend lines are the library's
            class Slots
            {
            public:
                typedef HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> NameSet;

                class CIterator
                {
                    friend class Slots;
                    friend class Traits;

                public:
                    CIterator(const CIterator& source) : Ind(source.Ind), Parent(source.Parent) {}

                private:
                    CIterator(const Slots& owner, AbsoluteIndex start) : Ind(start), Parent(&owner) {}

                public:
                    CIterator& operator++()
                    {
                        if (Ind < Parent->GetSlotInfoNum())
                            ++Ind;

                        return *this;
                    }

                    bool IsEnd() const
                    {
                        return Ind.Get() >= Parent->GetSlotInfoNum();
                    }

                    const SlotInfo& GetSlotInfo() const
                    {
                        return Parent->GetSlotInfo(Ind);
                    }
                    ASStringNode* GetSlotName() const
                    {
                        return Parent->GetSlotNameNode(Ind);
                    }

                private:
                    AbsoluteIndex Ind;
                    const Slots* Parent;
                };

                CIterator Begin() const
                {
                    return CIterator(*this, AbsoluteIndex(0));
                }

            public:
                unsigned __int64 GetSlotInfoNum() const
                {
                    return FirstOwnSlotNum + VArray.GetSize();
                }
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }
                ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotNameNode(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Key;
                }

                AbsoluteIndex AddSlotInfo(const ASString& name, const SlotInfo& v)
                {
                    return Add(name, v);
                }

            public:
                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }
                const unsigned long* FindSlotValues(const ASString& name) const
                {
                    return Set.Get(name.GetNode());
                }

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex slot)
                {
                    return VArray[slot.Get() - FirstOwnSlotNum].Value;
                }

                SlotInfo& FindAddOwnSlotInfo(const ASString& name, const SlotInfo& v, AbsoluteIndex& ind);

            protected:
                AbsoluteIndex Add(const ASString& k, const SlotInfo& v);

            private:
                struct Pair
                {
                    Pair(const SlotInfo& info, const Ptr<ASStringNode>& name) : Key(name), Prev(-1), Value(info) {}

                    Ptr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                NameSet Set;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the QNameFormat enumeration, the slots it adds,
            // members FirstOwnSlotInd, FixedValueSlotNumber, MemSize, Flags, pVM and pParent, GetParent, IsInterface, GetVM,
            // GetVT, FindSlotInfo); the interface flag is bit 2 of Flags (a literal); the members between and after them are
            // gaps; the access lines are the library's
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons,
                    qnfWithDot
                };

            public:
                virtual bool IsGlobal() const;

            public:
                const Traits* GetParent() const
                {
                    return pParent;
                }

                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat = qnfWithColons) const = 0;

            public:
                virtual unsigned int GetFixedMemSize() const;

            public:
                bool IsInterface() const { return (Flags & 4) != 0; }

            public:
                VM& GetVM() const
                {
                    return *pVM;
                }
                VTable& GetVT() const;
                virtual VMAbcFile* GetFilePtr() const;

            public:
                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }

            public:
                virtual CheckResult SetupSlotValues(Object&) const;
                virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;

            protected:
                virtual void InitOnDemand() const;

            protected:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;

            private:
                unsigned int MemSize;
                mutable __int64 Flags;
                unsigned char unknown078[8];
                VM* pVM;
                unsigned char unknown088[8];
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base, the slots it adds, GetParent, AddInterfaceSlots2This, AddInterfaceSlots);
                // its members are one gap; the access and friend lines are the library's
                class Traits : public AS3::Traits
                {
                    friend class InstanceTraits::CTraits;
                    friend class InstanceTraits::UserDefined;

                public:
                    virtual void MakeObject(Value&, Traits&);
                    virtual void AS3Constructor(const AS3::Traits&, const Value&, unsigned int, const Value*) const;
                    virtual bool SupportsInterface(const Traits&) const;

                public:
                    const Traits* GetParent() const
                    {
                        return static_cast<const Traits*>(AS3::Traits::GetParent());
                    }

                protected:
                    virtual void AddInterfaceSlots2This(VMAbcFile*, InstanceTraits::Traits&);

                private:
                    void AddInterfaceSlots(VMAbcFile* file_ptr, Traits& itr);

                private:
                    unsigned char unknown0c8[8];
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (class, base)
            class VMFile : public GASRefCountBase
            {
            };

            // src: PDB 1.10.155 (class, base)
            class VMAbcFile : public VMFile
            {
            };

            // fl::VerifyErrorTI (src: PDB 1.10.155)
            extern const TypeInfo DAT_142ebe2d0;

            // src: PDB 1.10.155 (class, the ErrorID enumeration with eIllegalInterfaceMethodBodyError, the nested class Error
            // with ID, Message and its constructor, member PublicNamespace, GetPublicNamespace, ThrowVerifyError,
            // ThrowErrorInternal); the members before PublicNamespace are one gap; the access lines are the library's
            class VM
            {
            public:
                enum ErrorID
                {
                    eIllegalInterfaceMethodBodyError = 1122
                };

            public:
                class Error
                {
                public:
                    Error(VM::ErrorID, VM&);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

            public:
                void ThrowVerifyError(const Error& failure);

            public:
                Instances::fl::Namespace& GetPublicNamespace() const
                {
                    return *PublicNamespace;
                }

            private:
                void ThrowErrorInternal(const Error& failure, const TypeInfo& info);

            private:
                unsigned char unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // The copy of a slot record: the flags one by one, then a reference on its namespace, traits and file
            // src: PC_PDB_2019 0x142063420 (function name, parameter name)
            // @f4-second-body 0x142063420
            // written after the Scaleform GFx 4.3 source
            SlotInfo::SlotInfo(const SlotInfo& other)
                : ReadOnly(other.ReadOnly), DontEnum(other.DontEnum), DontDelete(other.DontDelete), Internal(other.Internal), CppBinding(other.CppBinding),
                  BindType(other.BindType), ValueInd(other.ValueInd), Padding01(0), pNs(other.pNs), CTraits(other.CTraits), File(other.File), TI(other.TI)
            {
            }

            // src: PC_PDB_2019 0x14206dde0 (function name)
            // @f4-second-body 0x14206dde0
            // written after the Scaleform GFx 4.3 source
            SlotInfo::~SlotInfo()
            {
            }

            // The record's namespace is replaced (the record keeps a reference to it)
            // written after the Scaleform GFx 4.3 source
            void SlotInfo::setNamespace(const Instances::fl::Namespace& space)
            {
                pNs = &space;
            }

            // A new own slot goes at the end of the slot array; its name joins the name set, or, when the name is there
            // already, the new slot is linked before the earlier slots of the same name
            // src: PC_PDB_2019 0x14207a930 (function name, parameter names)
            // @f4-second-body 0x14207a930
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::Add(const ASString& k, const SlotInfo& v)
            {
                unsigned __int64 count;

                count = VArray.GetSize();
                VArray.PushBack(Pair(v, k.GetNode()));

                ASStringNode* name = k.GetNode();

                const __int64 slot = static_cast<__int64>(count);
                NameSet::Iterator found = Set.Find(name);
                if (found.IsEnd())
                {
                    Set.Add(name, static_cast<unsigned long>(slot + FirstOwnSlotNum));
                    VArray[slot].Prev = -1;
                }
                else
                {
                    const __int64 previous = found->Second;
                    VArray[slot].Prev = previous;
                    found->Second = static_cast<unsigned long>(slot + FirstOwnSlotNum);
                }

                return AbsoluteIndex(count + FirstOwnSlotNum);
            }

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 walk = *found; walk >= 0; walk = GetPrevSlotIndex(walk))
                    {
                        const AbsoluteIndex slot(walk);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PC_PDB_2019 0x142099ea0 (function name, parameter names)
            // @f4-second-body 0x142099ea0
            // written after the Scaleform GFx 4.3 source
            SlotInfo& Slots::FindAddOwnSlotInfo(const ASString& name, const SlotInfo& v, AbsoluteIndex& ind)
            {
                // A slot of that name and namespace is reused; otherwise a new one is added
                ind = FindSlotInfoIndex(name, v.GetNamespace());

                if (!ind.IsValid())
                    ind = Add(name, v);

                return GetOwnSlotInfo(ind);
            }

            // The error thrown as a verify error
            // written after the Scaleform GFx 4.3 source
            void VM::ThrowVerifyError(const Error& failure)
            {
                ThrowErrorInternal(failure, DAT_142ebe2d0);
            }

            namespace InstanceTraits
            {
                // src: PC_PDB_2019 0x14207c650 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                void Traits::AddInterfaceSlots(VMAbcFile* file_ptr, Traits& itr)
                {
                    VM& machine = GetVM();

                    for (CIterator cursor = itr.Begin(); !cursor.IsEnd(); ++cursor)
                    {
                        ASString interfaceSlotName(cursor.GetSlotName());
                        const SlotInfo& ifaceRecord = cursor.GetSlotInfo();

                        // A slot the class already holds under the interface's namespace needs nothing; otherwise the
                        // class's public slot of that name gets an alias under the interface's namespace
                        const SlotInfo* ownRecord = FindSlotInfo(interfaceSlotName, ifaceRecord.GetNamespace());
                        if (!ownRecord)
                        {
                            ownRecord = FindSlotInfo(interfaceSlotName, machine.GetPublicNamespace());
                            if (ownRecord)
                            {
                                SlotInfo newSlot(*ownRecord);
                                newSlot.setNamespace(ifaceRecord.GetNamespace());
                                AddSlotInfo(interfaceSlotName, newSlot);
                            }
                            else
                            {
                                if (itr.IsInterface())
                                {
                                    // An interface's own slot: its namespace is marked as an interface namespace and the
                                    // slot gets the interface's method table entries in this class's method table
                                    SlotInfo::BindingType binding = ifaceRecord.GetBindingType();
                                    AbsoluteIndex position(-1);

                                    const_cast<Instances::fl::Namespace&>(ifaceRecord.GetNamespace()).SetIsInterface();

                                    SlotInfo& record = FindAddOwnSlotInfo(interfaceSlotName, ifaceRecord, position);

                                    switch (binding)
                                    {
                                    case SlotInfo::BT_Code:
                                    case SlotInfo::BT_Get:
                                        {
                                            const Value& method = itr.GetVT().GetRaw(ifaceRecord.GetAValueInd());
                                            record.Bind(binding, GetVT().AddMethod(method, binding));
                                        }
                                        break;
                                    case SlotInfo::BT_Set:
                                        {
                                            const Value& method = itr.GetVT().GetRaw(ifaceRecord.GetAValueInd() + 1);
                                            record.Bind(binding, GetVT().AddMethod(method, binding));
                                        }
                                        break;
                                    case SlotInfo::BT_GetSet:
                                        // the getter first, then the setter in the entry after it
                                        {
                                            binding = SlotInfo::BT_Get;
                                            const Value& method = itr.GetVT().GetRaw(ifaceRecord.GetAValueInd());
                                            record.Bind(binding, GetVT().AddMethod(method, binding));
                                        }
                                        {
                                            binding = SlotInfo::BT_Set;
                                            const Value& method = itr.GetVT().GetRaw(ifaceRecord.GetAValueInd() + 1);
                                            record.Bind(binding, GetVT().AddMethod(method, binding));
                                        }
                                        break;
                                    default:
                                        break;
                                    }
                                }
                                else
                                {
                                    // The class does not implement every slot of the interface
                                    return GetVM().ThrowVerifyError(VM::Error(VM::eIllegalInterfaceMethodBodyError, GetVM()));
                                }
                            }
                        }
                    }

                    // The interface's parents are walked the same way
                    InstanceTraits::Traits* ancestor = const_cast<InstanceTraits::Traits*>(itr.GetParent());
                    while (ancestor)
                    {
                        ancestor->AddInterfaceSlots2This(file_ptr, *this);
                        ancestor = const_cast<InstanceTraits::Traits*>(ancestor->GetParent());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14207c650

// @f4 0x14207cf40
namespace f4m_14207cf40 {
// src: PC_PDB_2019 0x14207cf40 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    struct AllocInfo;

    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // src: PDB 1.10.155 (operator new in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        static void operator delete(void* memory, MemoryHeap* heap);
        static void operator delete(void* memory);
    };

    namespace GFx
    {
        class MovieImpl;

        // src: PDB 1.10.155 (members, base class, LoadTypeFlags values)
        class LoadQueueEntry : public NewOverrideBase<327>
        {
        public:
            enum LoadTypeFlags
            {
                LTF_VarsFlag = 4,
                LTF_BinaryFlag = 0x20
            };

            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
            unsigned int Type;
            unsigned int Method;
            void* URL;
            unsigned long EntryTime;
            bool QuietOpen;
            bool Canceled;
        };

        // src: PDB 1.10.155 (members, base class, GetNext, GetQueueEntry)
        class LoadQueueEntryMT : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntryMT();

            LoadQueueEntryMT* GetNext() const { return pNext; }
            LoadQueueEntry* GetQueueEntry() const { return pQueueEntry; }

            LoadQueueEntryMT* pNext;
            LoadQueueEntryMT* pPrev;
            MovieImpl* pMovieImpl;
            LoadQueueEntry* pQueueEntry;
        };

        // src: PDB 1.10.155 (base class, constructor, size)
        class LoadQueueEntryMT_LoadVars : public LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT_LoadVars(LoadQueueEntry* entry, MovieImpl* movie);

            uint8_t unknown028[0x10];
        };

        // src: PDB 1.10.155 (base class, constructor, size)
        class LoadQueueEntryMT_LoadBinary : public LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT_LoadBinary(LoadQueueEntry* entry, MovieImpl* movie);

            uint8_t unknown028[0x10];
        };

        // src: PDB 1.10.155 (members, GetMovieHeap, AddLoadQueueEntryMT)
        class MovieImpl
        {
        public:
            MemoryHeap* GetMovieHeap() const { return pHeap; }
            void AddLoadQueueEntryMT(LoadQueueEntryMT* entry);

            uint8_t unknown000[0x40];
            MemoryHeap* pHeap;
            uint8_t unknown048[0x2f48];
            LoadQueueEntryMT* pLoadQueueMTHead;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (member, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                operator Elem*() const { return pObject; }

                Elem* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Loader;
                }
                namespace fl_net
                {
                    class URLLoader;
                }
            }

            // src: PDB 1.10.155 (members, base class, Cancel)
            class LoadQueueEntry : public GFx::LoadQueueEntry
            {
            public:
                void Cancel(LoadQueueEntry* other)
                {
                    if (mLoader && mLoader == other->mLoader)
                        Canceled = true;
                    else if (mURLLoader && mURLLoader == other->mURLLoader)
                        Canceled = true;
                }

                SPtr<Instances::fl_display::Loader> mLoader;
                SPtr<Instances::fl_net::URLLoader> mURLLoader;
            };

            // src: PDB 1.10.155 (base class, constructor, size)
            class LoadQueueEntryMT_LoadMovie : public LoadQueueEntryMT
            {
            public:
                LoadQueueEntryMT_LoadMovie(LoadQueueEntry* entry, MovieImpl* movie);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (member, GetMovieHeap, AddLoadQueueEntryMT)
            class MovieRoot
            {
            public:
                MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
                void AddLoadQueueEntryMT(LoadQueueEntry* pentry);

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            void MovieRoot::AddLoadQueueEntryMT(LoadQueueEntry* pentry)
            {
                LoadQueueEntryMT* task = 0;
                if (pentry->Type & LoadQueueEntry::LTF_VarsFlag)
                {
                    task = new (GetMovieHeap()) LoadQueueEntryMT_LoadVars(pentry, pMovieImpl);
                }
                else if (pentry->Type & LoadQueueEntry::LTF_BinaryFlag)
                {
                    task = new (GetMovieHeap()) LoadQueueEntryMT_LoadBinary(pentry, pMovieImpl);
                }
                else
                {
                    task = new (GetMovieHeap()) LoadQueueEntryMT_LoadMovie(pentry, pMovieImpl);
                    if (task)
                    {
                        // A new movie load cancels the queued loads for the same loader.
                        LoadQueueEntry* added = static_cast<LoadQueueEntry*>(task->GetQueueEntry());
                        for (LoadQueueEntryMT* queued = pMovieImpl->pLoadQueueMTHead; queued; queued = queued->GetNext())
                        {
                            static_cast<LoadQueueEntry*>(queued->GetQueueEntry())->Cancel(added);
                        }
                    }
                }
                if (!task)
                {
                    delete pentry;
                    return;
                }
                pMovieImpl->AddLoadQueueEntryMT(task);
            }
        }
    }
}
}   // namespace f4m_14207cf40
