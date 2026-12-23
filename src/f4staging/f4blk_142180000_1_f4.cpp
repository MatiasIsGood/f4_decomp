// src/f4staging/f4blk_142180000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421811b0
namespace f4m_1421811b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* p = &Data[Size - 1];
        if (p)
            ::new (p) T(val);
    }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(T* p) throw() : pObject(p)
    {
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
    }
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    template <class R>
    SPtr(const SPtr<R>& o) throw() : pObject(o.pObject)
    {
        if (pObject)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328> {};
class XMLAttr : public XML {};

class XMLElement
{
public:
    class CallBack
    {
    public:
        virtual bool Call(UPInt ind) = 0;
        XMLElement* pElem;
    };
    char pad[0x70];
    SPtr<XMLAttr>* Attrs;       // 0x70
};

class XMLList
{
public:
    char pad[0x58];
    ArrayDataBase<SPtr<XML>, AllocatorLH<SPtr<XML>, 2>, ArrayDefaultPolicy> Array;   // 0x58
};

class AttrGet : public XMLElement::CallBack
{
public:
    virtual bool Call(UPInt ind);
    XMLList& List;
};

// src: PC_PDB_2019 0x1421811b0
bool AttrGet::Call(UPInt ind)
{
    List.Array.PushBack(pElem->Attrs[ind]);
    return true;
}
}}}}}
}   // namespace f4m_1421811b0

// @f4 0x142181490
namespace f4m_142181490 {
// src: PC_PDB_2019 0x142181490 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
void FUN_1420c6890(Value* apValue) throw();   // Value::ReleaseInternal

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of Flags, weak-reference bit 9)
class Value
{
public:
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }

    static const Value& GetUndefined() throw();

    void Swap(Value& other) throw();

    bool IsRefCounted() const { return (int)Kind > 9; }
    bool IsWeakRef() const { return WeakRef != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }

private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
    void ReleaseWeakRef() throw();

public:
    union
    {
        unsigned long Flags;   // 00
        struct
        {
            unsigned long Kind : 5;
            unsigned long Unused : 4;
            unsigned long WeakRef : 1;
        };
    };

    struct Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        void* pData;
        void* pData2;
    };

    Extra Bonus;   // 08
    VU value;      // 10
};

namespace Instances {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::FunctionBase, reduced to the virtual calls used here)
class FunctionBase
{
public:
    virtual ~FunctionBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv);
    virtual void Execute(const Value& _this, Value& result, unsigned int argc, const Value* const argv) throw();
};

void FunctionBase::Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv)
{
    Value r(Value::GetUndefined());
    Execute(_this, r, argc, argv);
    r.Swap(result);
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142181490

// @f4 0x1421815c0
namespace f4m_1421815c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
template <class T, int SID> struct AllocatorLH {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};
namespace GFx { namespace AS3 {
template <int Stat> class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void* pRCCollector08;
    void* pNext10;
    void* pPrev18;
    unsigned RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((reinterpret_cast<UPInt>(this) & 1) != 0) return;
        if ((RefCount & 0x3fffff) == 0) return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
};
template <class T> class SPtr {
public:
    T* pObject;
    SPtr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { if (pObject) pObject->Release(); }
};
namespace Instances { namespace fl {
class XML : public RefCountBaseGC<328> {};
// Element node: child list lives at +0x88.
class XMLElement : public XML {
public:
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40;
    void* pUnknown48; void* pUnknown50; void* pUnknown58; void* pUnknown60;
    void* pUnknown68; void* pUnknown70; void* pUnknown78; void* pUnknown80;
    XML** Children;
};
class XMLList {
public:
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18;
    void* pUnknown20; void* pUnknown28; void* pUnknown30; void* pUnknown38;
    void* pUnknown40; void* pUnknown48; void* pUnknown50;
    ArrayDataBase<SPtr<XML>, AllocatorLH<SPtr<XML>, 2>, ArrayDefaultPolicy> List;
    struct CallBack {
        virtual void Call(UPInt li, UPInt ii) = 0;
        XMLList& List;
    };
};
class ListGet : public XMLList::CallBack {
public:
    XMLList& NewList;
    virtual void Call(UPInt li, UPInt ii);
};

// src: PC_PDB_2019 0x1421815c0
void ListGet::Call(UPInt li, UPInt ii)
{
    SPtr<XML> node(static_cast<XMLElement*>(List.List.Data[li].pObject)->Children[ii]);
    NewList.List.PushBack(node);
}
}}}}}
}   // namespace f4m_1421815c0

// @f4 0x142181890
namespace f4m_142181890 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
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
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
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
class VMFile;
class Traits;
class Class;
class Value;
class CallFrame;

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
}
}

namespace Abc {

struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* FUN_142065d20(Value* self, Class* v);
void FUN_1420d83f0(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    Value(Class* v) {
        FUN_142065d20(this, v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    uint64_t TraitsData[16];
    VM* pVM;
    uint64_t TraitsMid[4];
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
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

    bool IsException() const { return HandleException; }

    void ThrowError(const Error& e) {
        FUN_1420d83f0(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    CallFrame(
        const Value& invoker,
        VM& vm,
        VMFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class Classes::UserDefined;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Classes {

class UDBase : public Class {
};

class UserDefined : public UDBase {
private:
    void CallStaticConstructor();
};

}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142181890
void Scaleform::GFx::AS3::Classes::UserDefined::CallStaticConstructor() {
    ClassTraits::UserDefined& tr = static_cast<ClassTraits::UserDefined&>(GetTraits());
    VM& vm = tr.GetVM();
    const int32_t mi_ind = tr.GetClassInfo().GetStaticInitInd();
    VMFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(mi_ind).GetMethodBodyInfoInd();

    Value _this_val;
    const Value& _this = *FUN_142065d20(&_this_val, this);
    Value invoker_val;
    const Value& invoker = *FUN_142065d20(&invoker_val, this);

    if (vm.CallStack.GetSize() == 128) {
        vm.ThrowError(VM::Error(VM::eStackOverflowError, vm));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, true, tr.GetSavedScope(), &tr);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, 0, NULL);

        if (vm.IsException()) {
            cf.SetACopy();
        } else {
            vm.CallStack.PushBack(cf);
        }
    }
}
}   // namespace f4m_142181890
