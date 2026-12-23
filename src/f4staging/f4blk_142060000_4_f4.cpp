// src/f4staging/f4blk_142060000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142064870
namespace f4m_142064870 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef size_t UPInt;
struct MemoryHeap {
    struct VTable {
        void *slots[10];
        void *(*Alloc)(MemoryHeap *, size_t, void *);
        void *nextSlots[4];
        MemoryHeap *(*GetAllocHeap)(MemoryHeap *, const void *);
    } *vfptr;
};
extern MemoryHeap *DAT_146577eb0;
template <class T> class Pickable {
  public:
    T *pObject;
    explicit Pickable(T *obj) : pObject(obj) {}
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};
template <class T, int Stat> struct AllocatorLH {};
template <class T, class Alloc, class Policy> class ArrayDataBase {
    T *Data;
    UPInt Size;
    Policy SizePolicy;
  public:
    ArrayDataBase() : Data(0), Size(0) {}
    void Reserve(const void *heapAddr, UPInt newSize);
    UPInt GetSize() const { return Size; }
    __forceinline void ResizeNoConstruct(const void *heap, UPInt newSize) {
        if (newSize < Size) {
            if (newSize < (SizePolicy.Capacity >> 1))
                Reserve(heap, newSize);
        } else if (newSize > SizePolicy.Capacity)
            Reserve(heap, newSize + (newSize >> 2));
        Size = newSize;
    }
    __forceinline void PushBack(const T &val) {
        ResizeNoConstruct(this, GetSize() + 1);
        new (Data + GetSize() - 1) T(val);
    }
};
template <class T, int Stat = 2>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, Stat>, ArrayDefaultPolicy> {};
template <class T, int Stat> class ArrayLH_POD : public ArrayLH<T, Stat> {};
template <class T> struct ArrayDH {
    T *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit ArrayDH(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
};
template <class T, int Shift, int Increment, int Stat> class ArrayPagedCC {
    void *pHeap;
    UPInt Size, NumPages, MaxPages;
    T **Pages;
    T DefaultValue;
  public:
    explicit ArrayPagedCC(const T &val) : Size(0), NumPages(0), MaxPages(0), Pages(0), DefaultValue(val) {}
};

namespace GFx {
struct ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned RefCount, HashFlags;
    UPInt Size;
    void ReleaseNode();
};
class ASString {
    ASStringNode *pNode;

  public:
    __forceinline ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {

class VM;
class FlashUI;
class StringManager;
class ASRefCountCollector;
class VMAbcFile;
struct ClassInfo;
extern const ClassInfo DAT_142ebdeb0;
extern const void *DAT_142eafb18[];
extern const char DAT_142c4bb83[];
extern bool DAT_143866608;
extern const char *DAT_143866658, *DAT_143866668, *DAT_143866660, *DAT_143866670;

template <int Stat> class RefCountBaseGC {
    void ReleaseInternal() const;
  public:
    struct Virtuals {
        void *baseOps[4];
        ASString *(*GetName)(const RefCountBaseGC *, ASString *);
        void *traitOps[5];
        void (*MakeObject)(RefCountBaseGC *);
    };
  protected:
    const Virtuals *vfptr;
    ASRefCountCollector *_pRCC;
    RefCountBaseGC *pNext, *pPrev;
    mutable UInt32 RefCount;
    RefCountBaseGC(ASRefCountCollector &gc) : _pRCC(&gc), RefCount(1) {}
  public:
    static void operator delete(void *, MemoryHeap *);
    static void *operator new(size_t bytes, MemoryHeap *heap) {
        return heap->vfptr->Alloc(heap, bytes, 0);
    }
    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
typedef RefCountBaseGC<328> GASRefCountBase;
extern const GASRefCountBase::Virtuals DAT_142eafa90, DAT_142eafb00;

template <class T> class SPtr {
  public:
    T *pObject;
    explicit SPtr(T *p = 0) : pObject(p) {}
    SPtr(const SPtr &src) : pObject(src.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject && !(reinterpret_cast<UPInt>(pObject) & 1))
            pObject->Release();
    }
    T *operator->() const { return pObject; }
    SPtr &SetPtr(T *p);
};

class XMLSupport : public GASRefCountBase {
    bool Enabled;
  public:
    explicit XMLSupport(ASRefCountCollector &gc) : GASRefCountBase(gc), Enabled(false) { vfptr = &DAT_142eafa90; }
};
class Traits;
class Object : public GASRefCountBase {
    Traits *pTraits;
    void *DynAttrs, *pUserDataHolder;
};
class Class : public Object {
    Class *ParentClass;
    Object *pPrototype;
};
namespace Classes {
class ClassClass : public Class {
    friend class AS3::VM;
    void SetupPrototype();
};
}

class Value {
    UInt32 Flags;
    union Extra { void *pWeakProxy; } Bonus;
    union VU {
        double VNumber;
        struct { Object *VObj; void *VClosure; } VS;
    } value;
    enum Kind { kUndefined, kObject = 12 };
  public:
    Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
    template <class T> explicit Value(const SPtr<T> &obj) : Flags(kUndefined) {
        Extra &extra = Bonus;
        extra.pWeakProxy = 0;
        SetObject(obj.pObject);
    }
    // Object values use only the first half of the payload.
    void SetPayload(Object *p) {
        VU payload;
        payload.VS.VObj = p;
        value = payload;
    }
    void SetObject(Object *p) {
        Flags = (Flags & ~31u) | kObject;
        SetPayload(p);
        if (p)
            p->AddRef();
    }
};
class ValueStack {
    Value *pCurrent, *pFirst;
    void *pCurrentPage, *pReserved;
  public:
    ValueStack();
};
class ValueRegisterFile {
    struct Page {
        unsigned short CurrPos, PageSize, ReservedNum;
        Value *pCurrent;
        Page *pNext, *pPrev;
        Value Values[1];
    };
    unsigned short CurrPos;
    Value *pCurrent;
    unsigned short MaxReservedPageSize, MaxAllocatedPageSize;
    Page *pCurrentPage, *pReserved;
    Page *AllocPage(unsigned short size);
  public:
    ValueRegisterFile() : CurrPos(0), pCurrent(0), MaxReservedPageSize(0), MaxAllocatedPageSize(0),
                          pCurrentPage(0), pReserved(0) {
        pCurrentPage = AllocPage(0);
        pCurrentPage->pNext = 0;
        pCurrentPage->pPrev = 0;
        pCurrent = pCurrentPage->Values;
    }
};
namespace Abc { enum NamespaceKind { NS_Public }; }
namespace Instances { namespace fl {
class Namespace : public GASRefCountBase {
    friend class AS3::VM;
    unsigned Kind;
    VM &VMRef;
    ASString Uri;
    void *pFactory;
    Value Prefix;
    Namespace(VM &, Abc::NamespaceKind, const char *);
};
}}
class CallFrame {
    bool DiscardResult, ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt *CP;
    ValueRegisterFile *pRegisterFile;
    MemoryHeap *pHeap;
    VMAbcFile *pFile;
    int MBIIndex;
    const ArrayDH<Value> *pSavedScope;
    const Traits *OriginationTraits;
    ArrayDH<Value> *pScopeStack;
    Value *PrevInitialStackPos;
    Instances::fl::Namespace *DefXMLNamespace;
    Value *PrevFirstStackPos;
    Value Invoker;
  public:
    explicit CallFrame(MemoryHeap *heap) : DiscardResult(false), ACopy(false), ScopeStackBaseInd(0), CP(0),
        pRegisterFile(0), pHeap(heap), pFile(0), MBIIndex(0), pSavedScope(0), OriginationTraits(0),
        pScopeStack(0), PrevInitialStackPos(0), DefXMLNamespace(0), PrevFirstStackPos(0) {}
    CallFrame(const CallFrame &);
    ~CallFrame();
};

class Traits : public GASRefCountBase {
    void *Slots[6];
    UPInt FirstOwnSlotInd, FixedValueSlotNumber, MemSize, Flags, TraitsType;
    VM *pVM;
  public:
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    void *pVTable[2];
    ArrayDH<Value> InitScope;
    // The low bit marks an unowned reference. Only owned references need a release.
    void SetConstructor(Class *p) {
        if (p != pConstructor.pObject) {
            if (pConstructor.pObject) {
                if (reinterpret_cast<UPInt>(pConstructor.pObject) & 1)
                    pConstructor.pObject = reinterpret_cast<Class *>(reinterpret_cast<UPInt>(pConstructor.pObject) - 1);
                else
                    pConstructor.pObject->Release();
            }
            pConstructor.pObject = p;
        }
    }
    Class *GetConstructor() {
        if (!pConstructor.pObject)
            vfptr->MakeObject(this);
        return pConstructor.pObject;
    }
};
namespace InstanceTraits {
class Traits : public AS3::Traits {
  public:
    Instances::fl::Namespace *Ns;
    // The virtual name getter returns the address of the caller's string storage.
    const ASString &GetName(ASString &result) {
        return *vfptr->GetName(this, &result);
    }
};
class Anonimous : public Traits {
    void *instanceData[4];
  public:
    explicit Anonimous(VM &);
};
class Void : public Traits {
    void *instanceData[4];
  public:
    explicit Void(VM &);
};
class Function : public Traits {
    friend class AS3::VM;
    void *functionData[7];
  protected:
    Function(VM &, const ClassInfo &);
};
namespace fl {
class GlobalObject : public Traits {
    void *instanceData[4];
  public:
    explicit GlobalObject(VM &);
};
}
}
namespace Instances { namespace fl {
class GlobalObject : public Object {};
class GlobalObjectCPP : public GlobalObject {
    void *globalData[20];
  public:
    GlobalObjectCPP(VM &, InstanceTraits::Traits &);
};
}}
namespace ClassTraits {
class Traits : public AS3::Traits {
  public:
    InstanceTraits::Traits *ITraits;
    void RegisterSlots();
};
class ClassClass : public Traits {
  public:
    explicit ClassClass(VM &);
};
namespace fl {
class Object : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Namespace : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
}
class Function : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
namespace fl {
class Boolean : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Number : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class int_ : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class uint : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class String : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Array : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class QName : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Catch : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
}
namespace fl_vec {
class Vector : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Vector_int : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Vector_uint : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Vector_double : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
class Vector_String : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
}
namespace fl_system {
class ApplicationDomain : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
}
namespace fl {
class Domain : public Traits {
  public:
    static Pickable<Traits> MakeClassTraits(VM &);
};
}
}
template <class T, int Stat> class MultinameHash {
    void *Table;
    MemoryHeap *pHeap;
  public:
    explicit MultinameHash(MemoryHeap *heap) : Table(0), pHeap(heap) {}
    void Add(const ASString &, const Instances::fl::Namespace &, const T &);
};
class VMAppDomain : public GASRefCountBase {
    VMAppDomain *ParentDomain;
  public:
    MultinameHash<ClassTraits::Traits *, 329> ClassTraitsSet;
    ArrayLH<SPtr<VMAppDomain>, 329> ChildDomains;
    explicit VMAppDomain(VM &vm);
    VMAppDomain(VM &, VMAppDomain *);
};
class VM {
    struct GCGuard {
        ASRefCountCollector &GC;
        explicit GCGuard(ASRefCountCollector &gc) : GC(gc) {}
    };
    const void **vfptr;
    bool Initialized, InDestructor, LoadingAbcFile;
    StringManager &StringManagerRef;
    GCGuard GC;
    FlashUI &UI;
    int InInitializer;
    MemoryHeap *MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject *> GlobalObjects;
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
    ArrayLH_POD<VMAbcFile *, 329> VMAbcFilesWeak;
    friend class VMAppDomain;
    template <class T> __forceinline T *Register() {
        return Register<T>(T::MakeClassTraits(*this).pObject);
    }
    template <class T> __forceinline T *Register(ClassTraits::Traits *traits) {
        VMAppDomain *domain = SystemDomain.pObject;
        InstanceTraits::Traits *it = traits->ITraits;
        Instances::fl::Namespace *ns = it->Ns;
        ASString name;
        const ASString &key = it->GetName(name);
        ClassTraits::Traits *entry = traits;
        domain->ClassTraitsSet.Add(key, *ns, entry);
        return static_cast<T *>(traits);
    }
  public:
    void EnableXMLSupport();
    VM(FlashUI &_ui, StringManager &sm, ASRefCountCollector &gc);
};

inline VMAppDomain::VMAppDomain(VM &vm)
    : GASRefCountBase(vm.GC.GC), ParentDomain(0),
      ClassTraitsSet((vfptr = &DAT_142eafb00, vm.MHeap)) {}

// src: PC_PDB_2019 0x142064870
VM::VM(FlashUI &_ui, StringManager &sm, ASRefCountCollector &gc)
    : vfptr(DAT_142eafb18), Initialized(false), InDestructor(false), LoadingAbcFile(false),
      StringManagerRef(sm), GC(gc), UI(_ui), InInitializer(0),
      MHeap(DAT_146577eb0->vfptr->GetAllocHeap(DAT_146577eb0, this)),
      XMLSupport_(new (MHeap) XMLSupport(GC.GC)), ScopeStack(MHeap), HandleException(false),
      CallStack(CallFrame(MHeap)), SystemDomain(new (MHeap) VMAppDomain(*this)),
      CurrentDomain(DAT_143866608 ? SPtr<VMAppDomain>(new (MHeap) VMAppDomain(*this, SystemDomain.pObject))
                                  : SPtr<VMAppDomain>(SystemDomain)),
      PublicNamespace(new (MHeap) Instances::fl::Namespace(*this, Abc::NS_Public, DAT_142c4bb83)),
      AS3Namespace(new (MHeap) Instances::fl::Namespace(*this, Abc::NS_Public, DAT_143866658)),
      VectorNamespace(new (MHeap) Instances::fl::Namespace(*this, Abc::NS_Public, DAT_143866668)),
      ProxyNamespace(new (MHeap) Instances::fl::Namespace(*this, Abc::NS_Public, DAT_143866660)),
      XMLNamespace(new (MHeap) Instances::fl::Namespace(*this, Abc::NS_Public, DAT_143866670)),
      TraitsClassClass(Register<ClassTraits::ClassClass>(new (MHeap) ClassTraits::ClassClass(*this))),
      TraitsObject(Register<ClassTraits::fl::Object>()),
      TraitsNamespace(Register<ClassTraits::fl::Namespace>()),
      TraitsFunction(Register<ClassTraits::Function>()),
      TraitsBoolean(Register<ClassTraits::fl::Boolean>()),
      TraitsNumber(Register<ClassTraits::fl::Number>()),
      TraitsInt(Register<ClassTraits::fl::int_>()),
      TraitsUint(Register<ClassTraits::fl::uint>()),
      TraitsString(Register<ClassTraits::fl::String>()),
      TraitsArray(Register<ClassTraits::fl::Array>()),
      TraitsQName(Register<ClassTraits::fl::QName>()),
      TraitsCatch(Register<ClassTraits::fl::Catch>()),
      TraitsVector(Register<ClassTraits::fl_vec::Vector>()),
      TraitsVector_int(Register<ClassTraits::fl_vec::Vector_int>()),
      TraitsVector_uint(Register<ClassTraits::fl_vec::Vector_uint>()),
      TraitsVector_Number(Register<ClassTraits::fl_vec::Vector_double>()),
      TraitsVector_String(Register<ClassTraits::fl_vec::Vector_String>()),
      TraitsApplicationDomain(Register<ClassTraits::fl_system::ApplicationDomain>()),
      TraitsDomain(Register<ClassTraits::fl::Domain>()),
      TraitsNull(new (MHeap) InstanceTraits::Anonimous(*this)),
      TraitsVoid(new (MHeap) InstanceTraits::Void(*this)),
      NoFunctionTraits(new (MHeap) InstanceTraits::Function(*this, DAT_142ebdeb0)),
      TraitaGlobalObject(new (MHeap) InstanceTraits::fl::GlobalObject(*this)),
      GlobalObject(new (MHeap) Instances::fl::GlobalObjectCPP(*this, *TraitaGlobalObject.pObject)),
      GlobalObjectValue(GlobalObject) {
    EnableXMLSupport();
    Class *constructor = TraitsFunction->ITraits->GetConstructor();
    if (constructor)
        constructor->AddRef();
    NoFunctionTraits->SetConstructor(constructor);
    Initialized = true;
    GlobalObjects.PushBack(GlobalObject.pObject);
    TraitsClassClass->pParent.SetPtr(TraitsObject.pObject);
    TraitsClassClass->RegisterSlots();
    static_cast<Classes::ClassClass *>(TraitsClassClass->ITraits->GetConstructor())->SetupPrototype();
    TraitsObject->RegisterSlots();
    TraitsNamespace->RegisterSlots();
}
}
}
}
}   // namespace f4m_142064870
