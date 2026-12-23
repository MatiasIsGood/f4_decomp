// src/f4staging/f4blk_1420a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420a18d0
namespace f4m_1420a18d0 {
extern const char DAT_142c4bb84[];      // "."

namespace Scaleform {

class String
{
public:
    void AppendString(const char* putf8str, int64_t utf8StrSize = -1);
    const char* ToCStr() const { return (const char*)((HeapTypeBits & ~(uintptr_t)3) + 0xc); }

    uintptr_t HeapTypeBits;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;                  // 0x00
    void* pManager;                     // 0x08
    ASStringNode* pLower;               // 0x10
    uint32_t RefCount;                  // 0x18
    uint32_t HashFlags;                 // 0x1c
    uint32_t Size;                      // 0x20

    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class DisplayObject
{
public:
    const char* GetAbsolutePath(String* ppath) const;
    ASString GetName() const;

    char pad00[0x38];
    DisplayObject* pParent;             // 0x38
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
};

namespace AS3 {

class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    virtual const char* GetAbsolutePath(String* ppath) const;

    char pad08[0x10];
    DisplayObject* pDispObj;            // 0x18
};

// src: PC_PDB_2019 0x1420a18d0
const char* AvmDisplayObj::GetAbsolutePath(String* ppath) const
{
    DisplayObject* parent = pDispObj->pParent;
    if (parent)
    {
        parent->GetAbsolutePath(ppath);
        ppath->AppendString(DAT_142c4bb84);
        ASString name = pDispObj->GetName();
        ppath->AppendString(name.ToCStr());
    }
    return ppath->ToCStr();
}

}}}
}   // namespace f4m_1420a18d0

// @f4 0x1420a1b00
namespace f4m_1420a1b00 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vftable;
    mutable int32_t RefCount;

    void AddRef() const {
        ++RefCount;
    }

    bool AddRef_NotZero() const {
        int32_t count = RefCount;
        if (count != 0) {
            RefCount = count + 1;
            return true;
        }
        return false;
    }

    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    Ptr(const Ptr<T>& src) : pObject(src.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct WeakPtrProxy {
    int32_t RefCount;
    int32_t Pad04;
    RefCountNTSImpl* pObject;

    void Release() {
        if (--RefCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

template <class T>
class WeakPtr {
public:
    mutable WeakPtrProxy* pProxy;

    T* GetObjectAddRef() const {
        T* pobj = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                pobj = static_cast<T*>(pProxy->pObject);
                int32_t count = pobj->RefCount;
                if (count == 0) {
                    pobj = 0;
                } else {
                    pobj->RefCount = count + 1;
                }
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return pobj;
    }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

class MouseState {
public:
    Ptr<InteractiveObject> GetActiveEntity() const;

    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
};

// src: PC_PDB_2019 0x1420a1b00
Ptr<InteractiveObject> MouseState::GetActiveEntity() const
{
    InteractiveObject* pobj = ActiveEntity.GetObjectAddRef();
    Ptr<InteractiveObject> res(pobj);
    if (pobj) {
        pobj->Release();
    }
    return res;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a1b00

// @f4 0x1420a1bb0
namespace f4m_1420a1bb0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;
template<class T, int Stat> struct AllocatorGH;

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, UPInt size);
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy>
{
    typedef T ValueType;
    void PushBack(const T& value)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(value);
    }
};

template<class DataType>
class ArrayBase
{
public:
    void PushBack(const typename DataType::ValueType& value) { Data.PushBack(value); }

private:
    DataType Data;
};

template<class T, int Stat, class Policy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, Policy> > {};

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
    T DefaultValue;
};

namespace GFx { namespace AS3 {

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe() const { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    mutable unsigned RefCount; // Count and collector flags share this word.
};

class VMAbcFile : public RefCountBaseGC<328> {};

template<class T>
class SPtr
{
public:
    SPtr(T* ptr) : pObject(ptr)
    {
        if (pObject)
            pObject->AddRef_Unsafe();
    }

    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef_Unsafe();
    }

    ~SPtr()
    {
        if (pObject) {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;
class VMAppDomain;
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class ClassClass; }
namespace ClassTraits { namespace fl { class Object; } }
namespace ClassTraits { namespace fl { class Namespace; } }
namespace ClassTraits { class Function; }
namespace ClassTraits { namespace fl { class Boolean; } }
namespace ClassTraits { namespace fl { class Number; } }
namespace ClassTraits { namespace fl { class int_; } }
namespace ClassTraits { namespace fl { class uint; } }
namespace ClassTraits { namespace fl { class String; } }
namespace ClassTraits { namespace fl { class Array; } }
namespace ClassTraits { namespace fl { class QName; } }
namespace ClassTraits { namespace fl { class Catch; } }
namespace ClassTraits { namespace fl_vec { class Vector; } }
namespace ClassTraits { namespace fl_vec { class Vector_int; } }
namespace ClassTraits { namespace fl_vec { class Vector_uint; } }
namespace ClassTraits { namespace fl_vec { class Vector_double; } }
namespace ClassTraits { namespace fl_vec { class Vector_String; } }
namespace ClassTraits { namespace fl_system { class ApplicationDomain; } }
namespace ClassTraits { namespace fl { class Domain; } }
namespace InstanceTraits { class Traits; }
namespace InstanceTraits { class Function; }
namespace InstanceTraits { namespace fl { class GlobalObject; } }
namespace Instances { namespace fl { class GlobalObjectCPP; } }
namespace Instances { namespace fl { class GlobalObject; } }

// Names of internal storage members below are inferred from construction and copying.
class Value
{
    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        struct { void* First; void* Second; } ObjectPair;
    } value;
};

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    UPInt SavedScopeSize;
    UPInt uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

class VM
{
public:
    virtual ~VM();
    UPInt GetAllLoadedAbcFiles(Array<SPtr<VMAbcFile>, 2, ArrayDefaultPolicy>* destArray) const;

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
    SPtr<ClassTraits::fl::QName> TraitsQName;
    SPtr<ClassTraits::fl::Catch> TraitsCatch;
    SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
    SPtr<ClassTraits::fl::Domain> TraitsDomain;
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    SPtr<InstanceTraits::Function> NoFunctionTraits;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    Value GlobalObjectValue;
    ArrayLH_POD<VMAbcFile*, 329, ArrayDefaultPolicy> VMAbcFilesWeak;
};

// src: PC_PDB_2019 0x1420a1bb0
UPInt VM::GetAllLoadedAbcFiles(Array<SPtr<VMAbcFile>, 2, ArrayDefaultPolicy>* destArray) const
{
    UPInt i = 0;
    if (!InDestructor) {
        const UPInt size = VMAbcFilesWeak.Size;
        for (; i < size; ++i)
            destArray->PushBack(VMAbcFilesWeak.Data[i]);
    }
    return i;
}

} } }
}   // namespace f4m_1420a1bb0
