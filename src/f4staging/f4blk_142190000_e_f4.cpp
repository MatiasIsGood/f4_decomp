// src/f4staging/f4blk_142190000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14219e310
namespace f4m_14219e310 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;
class StringBuffer;
template<class T, int Stat> struct AllocatorDH;

template<class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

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
class ArrayDataDH : public ArrayDataBase<T, Allocator, Policy>
{
public:
    void PushBack(const T& value)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + this->Size - 1) T(value);
    }

    const MemoryHeap* pHeap;
};

template<class T, int Stat, class Policy>
class ArrayDH
{
public:
    void PushBack(const T& value) { Data.PushBack(value); }

private:
    ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> Data;
};

template<class T, int Stat, class Policy>
class ArrayDH_POD
{
    T* Data;
    UPInt Size;
    Policy SizePolicy;
    const MemoryHeap* pHeap;
};

namespace GFx {

class ASStringManager;

struct ASStringNode
{
public:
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

class ASConstString
{
public:
    ASConstString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* TruncateWhitespaceNode() const;
    bool IsEmpty() const { return pNode->Size == 0; }

protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* node) : ASConstString(node) {}

    ASString TruncateWhitespace() const { return ASString(TruncateWhitespaceNode()); }
    void Clear();

    ASString& operator=(const ASString& other)
    {
        AssignNode(other.pNode);
        return *this;
    }

private:
    void AssignNode(ASStringNode* node)
    {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
};

namespace AS3 {

template<int Stat> class RefCountCollector;
class Value;
class Traits;
class Multiname;
class CheckResult;
class AbsoluteIndex;
class GlobalSlotIndex;
class PropRef;
class SlotInfo;
class NamespaceArray;
namespace Instances { namespace fl { class XML; class XMLList; class Namespace; } }

template<int Stat>
class RefCountBaseGC
{
public:
    typedef void (*GcOpFunction)(RefCountCollector<Stat>*, const RefCountBaseGC**);

    virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, GcOpFunction op) const;
    virtual ~RefCountBaseGC();

    void AddRef_Unsafe() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;

    UPInt CollectorAndFlags;   // tagged collector pointer
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    mutable unsigned RefCount; // count and collector flags share this word
};

template<class T>
class SPtr
{
public:
    template<class U>
    SPtr(const Pickable<U>& v) : pObject(v.GetPtr()) {}

    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef_Unsafe();
    }

    ~SPtr()
    {
        if (pObject) {
            UPInt bits = reinterpret_cast<UPInt>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef_Unsafe();
            if (pObject) {
                UPInt bits = reinterpret_cast<UPInt>(pObject);
                if (bits & 1)
                    pObject = reinterpret_cast<T*>(bits - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

class Object : public RefCountBaseGC<328>
{
public:
    enum Attribute;
    class UserDataHolder;

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
    virtual void UnknownVirtual68();   // slot name not known
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, Attribute a);
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
    virtual PropRef FindDynamicSlot(const Multiname& mn);
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);
    virtual void UnknownVirtualA0();   // slot name not known

private:
    // Inferred from the instance constructor, property lookup and SetUserData.
    Traits* pTraits;
    void* pDynamicAttributeTable;
    UserDataHolder* pUserData;
};

class Instance : public Object {};

class Class : public Object
{
    UPInt uiUnknown40;   // meaning unknown
    UPInt uiUnknown48;   // meaning unknown
};

class Traits
{
};

namespace Instances { namespace fl {

class Namespace;

class XML : public Instance
{
public:
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kAttr };   // values above kElement guessed

    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void UnknownVirtualC0();   // slot name not known
    virtual void ToXMLString(StringBuffer& buf, long ident, const NamespaceArray* ns, const NamespaceArray* parent_ns);
    virtual Kind GetKind() const;
};

class XMLText : public XML {};

} }

namespace Classes { namespace fl {

class XML : public Class
{
public:
    // Settings of the XML class object; offsets from this function, names from the AS3 XML class properties.
    bool ignoreComments;                  // at 0x50 (guess)
    bool ignoreProcessingInstructions;    // at 0x51 (guess)
    bool ignoreWhitespace;                // at 0x52
};

} }

namespace InstanceTraits {

class Traits : public AS3::Traits {};

namespace fl {

class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& data, Instances::fl::XML* parent);
};

} }

}

}

}

struct XML_ParserStruct;

// Traits::GetConstructor (not bound in the symbol map).
Scaleform::GFx::AS3::Class& FUN_1420a3b70(Scaleform::GFx::AS3::Traits& tr);

namespace Scaleform { namespace GFx { namespace AS3 {

class XMLParser
{
public:
    enum Kind { kNone, kElement, kText };   // names guessed; kText = 2 from this function

private:
    void SetNodeKind(Kind k);

    const char NsSep;
    Kind NodeKind;
    InstanceTraits::fl::XML& ITr;
    XML_ParserStruct* Parser;
    SPtr<Instances::fl::XML> pCurrElem;
    ArrayDH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy> RootElements;
    ASString Text;
    ArrayDH_POD<Kind, 2, ArrayDefaultPolicy> KindStack;
};

// src: PC_PDB_2019 0x14219e310
void XMLParser::SetNodeKind(Kind k)
{
    if (NodeKind == k)
        return;

    if (NodeKind == kText)
    {
        if (static_cast<Classes::fl::XML&>(FUN_1420a3b70(ITr)).ignoreWhitespace)
            Text = Text.TruncateWhitespace();

        if (!Text.IsEmpty())
        {
            SPtr<Instances::fl::XML> ptr_el = ITr.MakeInstanceText(ITr, Text, pCurrElem.GetPtr());
            if (pCurrElem.GetPtr() && pCurrElem->GetKind() == Instances::fl::XML::kElement)
                pCurrElem->AppendChild(ptr_el);
            else
            {
                RootElements.PushBack(ptr_el);
                pCurrElem = ptr_el;
            }
            Text.Clear();
        }
    }

    NodeKind = k;
}

} } }
}   // namespace f4m_14219e310

// @f4 0x14219e5d0
namespace f4m_14219e5d0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM {
public:
    enum ErrorID {
        eWriteSealedError = 1087
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname;

CheckResult GetVectorInd(const Multiname& mn, unsigned long& ind);

class Traits {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances {
namespace fl {

class Object {
public:
    virtual ~Object();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XML : public Object {
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

// src: PC_PDB_2019 0x14219e5d0
CheckResult XML::SetProperty(const Multiname& prop_name, const Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eWriteSealedError, vm));
        return false;
    }
    return false;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219e5d0

// @f4 0x14219e650
namespace f4m_14219e650 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219e650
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
namespace Scaleform { typedef double  Double; }
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase { };
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase { };
template<class O> struct AtomicOpsRaw_DefImpl : public O { };
template<int size> struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues {
  StatGroup_Default              = 0,
  StatGroup_Core                 = 16,
  Stat_Mem                       = StatGroup_Default + 1,
  Stat_Default_Mem               = Stat_Mem + 1,
  StatHeap_Start                 =  StatGroup_Core,
  Stat_MaxId         = 64 << 6,
  Stat_EntryCount    = 512,
  HeapId_Default     = 1
};
enum StatGroup {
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
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
  static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat> class NewOverrideBase { };
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p, const T& source) { ::new(p) T(source); }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy {
  ArrayDefaultPolicy() : Capacity(0) {}
private:
  UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  typedef Allocator                                   AllocatorType;
  ArrayDataBase() : Data(0), Size(0), Policy() {}
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
  void PushBack(const ValueType& val) {
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
  }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { const MemoryHeap* pHeap; };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  UPInt   GetSize()       const       { return Data.Size;  }
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
  void    PushBack(const ValueType& val) { Data.PushBack(val); }
  void    RemoveAt(UPInt index);
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator {
public:
  typedef T                                                   ValueType;
private:
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
class StringBuffer {
  char*           pData;
  UPInt           Size;
  UPInt           BufferSize;
  UPInt           GrowSize;
  mutable bool    LengthIsSize;
  MemoryHeap*    pHeap;
public:
  StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
  ~StringBuffer();
  const char* ToCStr() const          { return (pData) ? pData : ""; }
  UPInt       GetSize() const         { return Size ; }
  void        AppendChar(UInt32 ch);
};
class StringDataPtr { };
}
namespace Scaleform {
template<class C, class HashF> class HashsetEntry { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     int SID = Stat_Default_Mem,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > { };
template<class C, class U, class HashF> struct HashNode {
  struct NodeHashF { };
  struct NodeAltHashF { };
};
template<class C, class HashF> class HashsetNodeEntry { };
template<class C, class HashF> class HashsetCachedNodeEntry { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform {
class RefCountImplCore {
protected:
  int    RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
enum PickType { PickValue };
template <typename T> class Pickable {
public:
  explicit Pickable(T* p) : pV(p) {}
public:
  T* GetPtr() const { return pV; }
private:
  T* pV;
};
template<class C> class Ptr { };
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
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
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union {
    ASStringNode*   pLower;
    ASStringNode*   pNextAlloc;
  };
  UInt32              RefCount;
  UInt32              HashFlags;
  unsigned            Size;
  void    AddRef() { RefCount++; }
  void    Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void    ReleaseNode();
};
struct ASStringNodeHolder {
  ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
  ASStringNode*  pNode;
};
class ASString;
class ASConstString : protected ASStringNodeHolder {
public:
  explicit ASConstString(ASStringNode *pnode)
  : ASStringNodeHolder(pnode) { }
  explicit ASConstString(const ASString& other);
public:
  bool        IsEmpty() const         { return pNode->Size == 0; }
  ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *pnode)
  : ASConstString(pnode) { pNode->AddRef(); }
  ASString(const ASString& src)
  : ASConstString(src) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  void        operator = (const ASString& src) { AssignNode(src.pNode); }
  inline void    AssignNode(ASStringNode *pnode) {
    pnode->AddRef();
    pNode->Release();
    pNode = pnode;
  }
};
inline ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class C> class ASStringNodeHashFunc { };
typedef HashSetUncachedLH<ASStringNode*,
              ASStringNodeHashFunc<ASStringNode*>,
              ASStringNodeHashFunc<ASStringNode*>,
              StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem> {
  ASStringNodeHash StringSet;
  MemoryHeap*      pHeap;
  struct StringNodePage { };
  struct TextPage { struct Entry { }; };
  ASStringNode*   pFreeStringNodes;
  StringNodePage* pStringNodePages;
  TextPage::Entry* pFreeTextBuffers;
  TextPage*       pTextBufferPages;
  ASStringNode    EmptyStringNode;
public:
  ASString   CreateString(const char *pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
  ASStringNode*  CreateStringNode(const char* pstr, UPInt length);
  ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT {
  ASStringNodeHolder  Builtins[Builtin_Count];
  ASStringManager*    pStringManager;
public:
  ASString        CreateString(const char *pstr, UPInt length) const  { return pStringManager->CreateString(pstr, length); }
  ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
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
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { };
}}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  typedef T       ObjType;
  typedef SPtr<T> SelfType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
  SPtr(const SPtr<ObjType>& other)
    : pObject(other.pObject) { AddRef(); }
  ~SPtr() { Release(); }
public:
  SPtr(Pickable<ObjType> v)
    : pObject(v.GetPtr()) { }
public:
  SelfType& operator =(const SelfType& other) { return Set(other); }
  SelfType& operator =(Pickable<ObjType> v) { return Pick(v); }
public:
  SelfType& Pick(Pickable<ObjType> v) {
    if (v.GetPtr() != pObject) {
      Release();
      pObject = v.GetPtr();
    }
    return *this;
  }
public:
  SelfType& Set(const SelfType& other) {
    if (&other != this) {
      other.AddRef();
      Release();
      pObject = other.pObject;
    }
    return *this;
  }
public:
  ObjType* operator->() const { return pObject; }
  ObjType*  GetPtr() const { return pObject; }
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
struct ThunkInfo;
namespace Abc {
  enum NamespaceKind {
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
  };
  typedef SInt32 SInd;
  class MiInd { };
  class MbiInd { };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl {
    class GlobalObject;
    class Namespace;
  }
}
namespace InstanceTraits { class Traits; }
class CheckResult {
public:
  CheckResult(bool r)
    : Result(r) { }
public:
  operator bool() const { return Result; }
private:
  bool Result;
};
class Value {
public:
  typedef Double Number;
  enum KindType {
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
  inline Value() : Flags(kUndefined) { }
  template <typename OT> explicit Value(const SPtr<OT>& v) : Flags(kUndefined) { AssignUnsafe(v); }
  ~Value() { Release(); }
public:
  template <typename OT> Value(Pickable<OT> v) : Flags(0) { PickUnsafe(v); }
public:
  void Assign(const Value& other);
  void Assign(const ASString& v);
  void AssignUnsafe(Object* v);
public:
  Value& operator =(const Value& other) { Assign(other); return *this; }
  Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
  template <typename OT> void PickUnsafe(Pickable<OT> v) { FUN_1420be410(v.GetPtr()); }
  void FUN_1420be410(Object* v);
public:
  void SetUndefined() {
    Release();
    SetKind(kUndefined);
  }
  void SetSInt32(SInt32 v) {
    Release();
    SetKind(kInt);
    value = v;
  }
public:
  operator ASString() const { return ASString(value); }
public:
  SInt32 AsInt() const { return value; }
  ASString AsString() const { return ASString(value); }
  Object* GetObjectA() const { return value.VS._1.VObj; }
public:
  static const Value& GetUndefined();
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
public:
  CheckResult Convert2String(ASString& result) const;
public:
  static bool IsUndefined(const KindType k) { return k == kUndefined; }
  bool IsUndefined() const { return IsUndefined(GetKind()); }
  static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  void ReleaseInternal();
  void ReleaseWeakRef();
  inline void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  inline void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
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
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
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
    VU(Object* p, const ThunkInfo& f) {
      VS._2.VObj = p;
      VS._1.VThunk = &f;
    }
    VU(Object* p, SInt32 v) {
      VS._2.VObj = p;
      VS._1.VInt = v;
    }
    VU(SInt32 v, const Traits& tr) {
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
bool IsXMLObject(Object* obj);
inline bool IsXMLObject(const Value& v) { return v.IsObject() && IsXMLObject(v.GetObjectA()); }
bool IsXMLListObject(Object* obj);
inline bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObjectA()); }
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
  explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  template <typename T> friend class SPtr;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum {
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
  enum States {
    State_InUse     = 0,
    State_InCycle   = 1,
    State_Garbage   = 2,
    State_Root      = 3,
    State_Removed   = 4,
    State_TempInUse = 5
  };
  union {
    mutable Collector*            _pRCC;
    mutable UPInt                 pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32                    RefCount;
  void Increment() const { ++RefCount; }
  unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const {
    RefCount = (RefCount & ~(Mask_State << Shift_State)) |
          (((UInt32)c & Mask_State) << Shift_State);
  }
  void ReleaseInternal() const;
protected:
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC() ;
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578
template <int Stat> inline
void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
class ASRefCountCollector : public RefCountCollector<Mem_Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo { };
class NamespaceSetInfo { };
enum MultinameKindBits {
  MN_NS_Mask      = 0x03,
  MN_NS_Qualified = 0x00,
  MN_NS_Runtime   = 0x01,
  MN_NS_Multi     = 0x02,
  MN_NameLate     = 0x04,
  MN_Attr         = 0x08
};
enum MultinameKind {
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
class Multiname { };
class StringView { };
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class HasCode : public HasTraits { };
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class SlotInfo {
public:
  enum {
    aReadOnlyOffset     = 0,
    aDontEnumOffset     = 1,
    aDontDeleteOffset   = 2,
    aInternalOffset     = 3,
    aCppBindingOffset   = 4,
    aBindingTypeOffset  = 5,
    aValueIndOffset     = 9
  };
  enum Attribute {
    aNone       = 0,
    aReadOnly   = 1 << aReadOnlyOffset,
    aDontEnum   = 1 << aDontEnumOffset,
    aDontDelete = 1 << aDontDeleteOffset,
    aInternal   = 1 << aInternalOffset,
    aCppBinding = 1 << aCppBindingOffset
  };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class XMLList;
}}
class Multiname {
public:
  Abc::MultinameKind GetKind() const { return Kind; }
  Abc::MultinameKindBits getNamespaceBits() const { return (Abc::MultinameKindBits)(Kind & Abc::MN_NS_Mask); }
  bool IsAttr() const { return (GetKind() & Abc::MN_Attr) != 0; }
  bool IsQName() const {
    const Abc::MultinameKindBits bits = getNamespaceBits();
    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
  }
public:
  bool IsAnyType() const;
  bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
public:
  const Value& GetName() const { return Name; }
  Instances::fl::Namespace& FUN_1420a8e60() const;
private:
  Abc::MultinameKind Kind;
  SPtr<GASRefCountBase> Obj;
  Value Name;
};
class PropRef { };
enum BuiltinTraitsType {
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
class Object : public GASRefCountBase {
public:
  struct DynAttrsKey { struct HashFunctor { }; };
  typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
  virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
  virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
  virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
  virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
  virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
  virtual CheckResult DeleteProperty(const Multiname& prop_name);
  virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
  virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
  virtual void AS3Constructor(unsigned argc, const Value* argv);
  virtual void InitInstance(bool  = false) ;
public:
  virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
    SlotInfo::Attribute a = SlotInfo::aNone);
public:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
  virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
  virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
  virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
  const Traits& GetTraits() const { return *pTraits; }
  Traits& GetTraits() { return *pTraits; }
  VM& GetVM() const;
public:
  virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
  virtual const SlotInfo* InitializeOnDemand(
    const SlotInfo* si,
    const ASString& name,
    const Instances::fl::Namespace& ns,
    UPInt& index);
protected:
  struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { };
private:
  SPtr<Traits>    pTraits;
  DynAttrsType    DynAttrs;
  UserDataHolder* pUserDataHolder;
};
class Class : public Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
  struct Pair { };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  VM& GetVM() const { return *pVM; }
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
  VM*                 pVM;
};
namespace ClassTraits { class Traits : public AS3::Traits { }; }
inline VM& Object::GetVM() const {
  return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
}
class Instance : public AS3::Object {
public:
  Instance(InstanceTraits::Traits& t);
   void operator delete (void *ptr, void *ptr2) ;
public:
  virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
  InstanceTraits::Traits& GetInstanceTraits() { return static_cast<InstanceTraits::Traits&>(GetTraits()); }
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance {
  protected:
    Object(InstanceTraits::Traits& t);
  };
}}
namespace InstanceTraits { namespace fl {
  class Object : public CTraits { };
}}
namespace ClassTraits { namespace fl {
  class Object : public Traits { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; }
namespace ClassTraits { class Function : public Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class NamespaceInstanceFactory;
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase {
  public:
    const Value& GetPrefix() const      { return Prefix; }
    const ASString& GetUri() const      { return Uri; }
  private:
    SPInt                           Kind:4;
    VM&                             VMRef;
    ASString                        Uri;
    Ptr<NamespaceInstanceFactory>   pFactory;
    Value                           Prefix;
  };
}}
namespace ClassTraits { namespace fl {
  class Namespace : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class ClassClass : public Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase {
public:
  typedef Value ValueType;
protected:
  ValueType*  pCurrent;
  ValueType*  pStack;
};
class ValueStack : public VSBase {
public:
  struct Page { };
private:
  Page*   pCurrentPage;
  Page*   pReserved;
};
class VRFBase {
public:
  typedef Value ValueType;
protected:
  UInt16      ReservedNum;
  ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase {
public:
  struct Page { };
private:
  UInt16      MaxReservedPageSize;
  Page*       pCurrentPage;
  Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits {
  namespace fl {
    class Boolean;
    class Number;
    class int_;
    class uint;
    class String;
    class Array;
    class Catch;
    class QName;
    class Domain;
  }
  namespace fl_vec {
    class Vector;
    class Vector_int;
    class Vector_uint;
    class Vector_double;
    class Vector_String;
  }
  namespace fl_system { class ApplicationDomain; }
}
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
private:
  bool                        DiscardResult;
  UPInt                       ScopeStackBaseInd;
  mutable Abc::TOpCodeVTP     CP;
  RegistersType*              pRegisterFile;
  MemoryHeap*                 pHeap;
  VMAbcFile*                  pFile;
  Abc::MbiInd                 MBIIndex;
  const ScopeStackType*       pSavedScope;
  const Traits*               OriginationTraits;
  ScopeStackType*             pScopeStack;
  Value*                      PrevInitialStackPos;
  SPtr<Instances::fl::Namespace>  DefXMLNamespace;
  Value*                          PrevFirstStackPos;
  Value                           Invoker;
};
class XMLSupport : public GASRefCountBase { };
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
  virtual ~VM();
public:
  enum ErrorID {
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
  class Error {
  public:
    Error(VM::ErrorID id, VM& vm);
  private:
    VM::ErrorID ID;
    ASString Message;
  };
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  StringManager& GetStringManager() const { return StringManagerRef; }
public:
  MemoryHeap* GetMemoryHeap() const { return MHeap; }
public:
  void FUN_1420d8800(const Error& e);
public:
  Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri,
                    const Value& prefix = Value::GetUndefined()) const;
  Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
  Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }
private:
  class GCGuard { };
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
  CallStackType       CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace>          PublicNamespace;
  SPtr<Instances::fl::Namespace>          AS3Namespace;
  SPtr<Instances::fl::Namespace>          VectorNamespace;
  SPtr<Instances::fl::Namespace>          ProxyNamespace;
  SPtr<Instances::fl::Namespace>          XMLNamespace;
  SPtr<ClassTraits::ClassClass>               TraitsClassClass;
  SPtr<ClassTraits::fl::Object>               TraitsObject;
  SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
  SPtr<ClassTraits::Function>                 TraitsFunction;
  SPtr<ClassTraits::fl::Boolean>              TraitsBoolean;
  SPtr<ClassTraits::fl::Number>               TraitsNumber;
  SPtr<ClassTraits::fl::int_>                 TraitsInt;
  SPtr<ClassTraits::fl::uint>                 TraitsUint;
  SPtr<ClassTraits::fl::String>               TraitsString;
  SPtr<ClassTraits::fl::Array>                TraitsArray;
  SPtr<ClassTraits::fl::QName>                TraitsQName;
  SPtr<ClassTraits::fl::Catch>                TraitsCatch;
  SPtr<ClassTraits::fl_vec::Vector>           TraitsVector;
  SPtr<ClassTraits::fl_vec::Vector_int>       TraitsVector_int;
  SPtr<ClassTraits::fl_vec::Vector_uint>      TraitsVector_uint;
  SPtr<ClassTraits::fl_vec::Vector_double>    TraitsVector_Number;
  SPtr<ClassTraits::fl_vec::Vector_String>    TraitsVector_String;
  SPtr<ClassTraits::fl_system::ApplicationDomain>    TraitsApplicationDomain;
  SPtr<ClassTraits::fl::Domain>               TraitsDomain;
  SPtr<InstanceTraits::Traits>        TraitsNull;
  SPtr<InstanceTraits::Traits>        TraitsVoid;
  SPtr<InstanceTraits::Function>      NoFunctionTraits;
  SPtr<Instances::fl::Namespace>      DefXMLNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  // @f4-second-body 0x142166f40
  Object::Object(InstanceTraits::Traits& t)
  : Instance(t) { }
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree { };
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP { };
}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances {
  namespace fl {
    class XMLElement;
    class XMLAttr;
  }
}
class NamespaceArray { };
namespace Instances { namespace fl {
  class XML : public Instances::fl::Object {
  public:
    typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    XML(InstanceTraits::Traits& t, const ASString& n, XML* p = 0);
  public:
    bool Matches(const Multiname& prop_name) const;
  public:
    virtual const NamespaceH* GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void ToString(StringBuffer& buf, SInt32 ident);
    virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
    virtual Kind GetKind() const;
    virtual Boolean3 EqualsInternal(const XML& other);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const ASString& p);
    virtual const ASString& GetName() const;
    virtual const Namespace& FUN_1420a8e60() const;
    virtual void SetNamespace(Namespace& ns);
    virtual void SetNamespace2(Namespace& ns);
    virtual Namespace& GetCurrNamespace() const;
    virtual Pickable<XML> DeepCopy(XML* parent);
    virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult GetChildIndex(UPInt& ind) const;
    virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
    virtual void DeleteChildren(XML* child);
    virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
  public:
    void AS3toString(ASString& result);
  protected:
    ASString    Text;
    SPtr<XML>   Parent;
  };
}}
namespace InstanceTraits { namespace fl {
  class XML : public fl::Object {
  public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, const ASString& n, Instances::fl::XML* p = 0);
    Pickable<Instances::fl::XMLAttr> MakeInstanceAttr(Traits& t, Instances::fl::Namespace& ns, const ASString& n, const ASString& v, Instances::fl::XML* p = 0);
  };
}}
namespace Instances { namespace fl {
  class XMLAttr : public XML {
  public:
    XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* p);
  public:
    void SetData(const ASString& v) { Data = v; }
  private:
    SPtr<Namespace> Ns;
    ASString        Data;
  };
  class XMLElement : public XML {
  public:
    XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p);
  public:
    CheckResult Replace(UPInt ind, const Value& value);
  protected:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
  private:
    SPtr<Namespace>         Ns;
    NamespaceH              Namespaces;
    ArrayLH<SPtr<XMLAttr> > Attrs;
    ArrayLH<SPtr<XML> >     Children;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class XMLList : public Instances::fl::Object {
  public:
    Pickable<XMLList> DeepCopy(XML* parent);
  private:
    SPtr<Object>        TargetObject;
    ASStringNode*       TargetProperty;
    SPtr<Namespace>     TargetNamespace;
  public:
    ArrayLH<SPtr<XML> > List;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  // @f4-second-body 0x142168280
  XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p)
  : XML(t, n, p) { Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix()); }
  CheckResult XMLElement::SetProperty(const Multiname& prop_name, const Value& value) {
    VM& vm = GetVM();
    StringManager& sm = vm.GetStringManager();
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
      vm.FUN_1420d8800(VM::Error(VM::eXMLAssignmentToIndexedXMLNotAllowed, vm));
      return false;
    }
    Value c;
    if (IsXMLObject(value)) { c = Value(static_cast<XML*>(value.GetObjectA())->DeepCopy(0)); }
    else if (IsXMLListObject(value)) { c = Value(static_cast<XMLList*>(value.GetObjectA())->DeepCopy(0)); }
    else {
      ASString str = sm.CreateEmptyString();
      if (!value.Convert2String(str))
        return false;
      c = str;
    }
    if (prop_name.IsAttr()) {
      if (IsXMLListObject(c)) {
        XMLList* cList = static_cast<XMLList*>(c.GetObjectA());
        StringBuffer buf(vm.GetMemoryHeap());
        const UPInt size = cList->List.GetSize();
        for (UPInt i = 0; i < size; ++i) {
          if (i > 0)
            buf.AppendChar(' ');
          XML* xml = cList->List[i];
          xml->ToString(buf, 0);
        }
        c = sm.CreateString(buf.ToCStr(), buf.GetSize());
      }
      else if (IsXMLObject(c)) {
        XML* cXML = static_cast<XML*>(c.GetObjectA());
        ASString s = sm.CreateEmptyString();
        cXML->AS3toString(s);
        c = s;
      }
      else
        c = c.AsString();
      SPtr<XMLAttr> a;
      for (UPInt j = 0; j < Attrs.GetSize(); ++j) {
        XMLAttr* attr = Attrs[j];
        if (attr->Matches(prop_name)) {
          if (a == 0)
            a = Attrs[j];
          else {
            if (!DeleteProperty(prop_name))
              return false;
          }
        }
      }
      if (a == 0) {
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetInstanceTraits());
        Namespace* ns = prop_name.IsQName() ? &prop_name.FUN_1420a8e60() : vm.GetDefXMLNamespace();
        if (ns == 0)
          ns = &vm.GetPublicNamespace();
        a = itr.MakeInstanceAttr(itr, *ns, prop_name.GetName(), c, this);
        Attrs.PushBack(a);
        AddInScopeNamespace(*ns);
      }
      a->SetData(c);
      return true;
    }
    bool result = true;
    Value i;
    i.SetUndefined();
    ASString propName = sm.CreateEmptyString();
    if (!prop_name.GetName().Convert2String(propName))
      return false;
    const bool primitiveAssign = !IsXMLObject(c) && !IsXMLListObject(c) && !prop_name.IsAnyType();
    for (UPInt j = Children.GetSize(); j > 0; --j) {
      const UPInt k = j - 1;
      XML* child = Children[k];
      if (child->Matches(prop_name)) {
        if (!i.IsUndefined())
          Children.RemoveAt(i.AsInt());
        i.SetSInt32(static_cast<SInt32>(k));
      }
    }
    if (i.IsUndefined()) {
      i.SetSInt32(static_cast<SInt32>(Children.GetSize()));
      if (primitiveAssign) {
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetInstanceTraits());
        Namespace* ns = prop_name.IsQName() && !prop_name.IsAnyNamespace() ? &prop_name.FUN_1420a8e60() : vm.GetDefXMLNamespace();
        if (ns == 0)
          ns = &vm.GetPublicNamespace();
        SPtr<XMLElement> y = itr.MakeInstanceElement(itr, *ns, prop_name.GetName(), this);
        if (!Replace(static_cast<UPInt>(i.AsInt()), Value(y)))
          return false;
        y->AddInScopeNamespace(*ns);
      }
    }
    if (primitiveAssign) {
      SPtr<XML> xml = Children[i.AsInt()];
      xml->DeleteChildren(0);
      if (!c.AsString().IsEmpty()) {
        if (xml->GetKind() == kElement)
          result = static_cast<XMLElement*>(xml.GetPtr())->Replace(0, c);
      }
    }
    else
      result = Replace(i.AsInt(), c);
    return result;
  }
  // @f4-second-body 0x142168130
  XMLAttr::XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* p)
  : XML(t, n, p)
  , Data(v) { Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix()); }
}}
namespace InstanceTraits { namespace fl {
  // @f4-second-body 0x142197c70
  Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, const ASString& n, Instances::fl::XML* p) {
    void* mem = Memory::AllocInHeap(GetVM().GetMemoryHeap(), sizeof(Instances::fl::XMLElement));
    return Pickable<Instances::fl::XMLElement>(new(mem) Instances::fl::XMLElement(t, ns, n, p));
  }
  // @f4-second-body 0x142197b30
  Pickable<Instances::fl::XMLAttr> XML::MakeInstanceAttr(Traits& t, Instances::fl::Namespace& ns, const ASString& n, const ASString& v, Instances::fl::XML* p) {
    void* mem = Memory::AllocInHeap(GetVM().GetMemoryHeap(), sizeof(Instances::fl::XMLAttr));
    return Pickable<Instances::fl::XMLAttr>(new(mem) Instances::fl::XMLAttr(t, ns, n, v, p));
  }
}}
namespace Instances { namespace fl {
  // @f4-second-body 0x1421680d0
  XML::XML(InstanceTraits::Traits& t, const ASString& n, XML* p)
  : Instances::fl::Object(t)
  , Text(n)
  , Parent(p) { }
}}
}}}
}   // namespace f4m_14219e650

// @f4 0x14219efa0
namespace f4m_14219efa0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219efa0
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
extern "C" int strcmp(const char* a, const char* b);
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt;
}
namespace Scaleform {
typedef long SInt32;
typedef unsigned long UInt32;
}
namespace Scaleform { typedef double Double; }
inline void* operator new (Scaleform::UPInt n, void *ptr) { return ptr; (n); }
inline void operator delete (void *ptr, void *ptr2) ;
namespace Scaleform {
struct AtomicOpsRawBase { };
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase { };
template<class O> struct AtomicOpsRaw_DefImpl : public O { };
template<int size> struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues {
  StatGroup_Default = 0,
  StatGroup_Core = 16,
  Stat_Mem = StatGroup_Default + 1,
  Stat_Default_Mem = Stat_Mem + 1,
  StatHeap_Start = StatGroup_Core,
  Stat_MaxId = 64 << 6,
  Stat_EntryCount = 512,
  HeapId_Default = 1
};
enum StatGroup {
  StatGroup_Renderer = 1 << 6,
  StatGroup_RenderGen = 2 << 6,
  StatGroup_GFxFontCache = 3 << 6,
  StatGroup_GFxMovieData = 4 << 6,
  StatGroup_GFxMovieView = 5 << 6,
  StatGroup_GFxRenderCache = 6 << 6,
  StatGroup_GFxPlayer = 7 << 6,
  StatGroup_GFxIME = 8 << 6,
  StatGroup_GFxAmp = 9 << 6,
  Stat_Image_Mem = Stat_Default_Mem + 1,
  Stat_String_Mem,
  Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void SetLimitHandler(LimitHandler* handler) = 0;
  virtual void SetLimit(UPInt newLimit) = 0;
  virtual void AddRef() = 0;
  virtual void Release() = 0;
  virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat> class NewOverrideBase { };
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p, const T& source) { ::new(p) T(source); }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Array.h:33-46
struct ArrayDefaultPolicy {
  ArrayDefaultPolicy() : Capacity(0) {}
private:
  UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T ValueType;
  typedef Allocator AllocatorType;
  ArrayDataBase() : Data(0), Size(0), Policy() {}
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
  ValueType* Data;
  UPInt Size;
  SizePolicy Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
  void PushBack(const ValueType& val) {
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
  }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType ValueType;
  UPInt GetSize() const { return Data.Size; }
  void Resize(UPInt newSize) ;
  ValueType& operator [] (UPInt index) { return Data.Data[index]; }
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
  void PushBack(const ValueType& val) { Data.PushBack(val); }
  void RemoveAt(UPInt index);
protected:
  ArrayData Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator { };
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > { };
}
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str) { return strlen(str); }
inline int __cdecl SFstrcmp(const char* dest, const char* src) { return strcmp(dest, src); }
}
namespace Scaleform {
class StringBuffer { };
class StringDataPtr {
public:
  StringDataPtr(const char* pstr)
    : pStr(pstr), Size((pstr != 0) ? SFstrlen(pstr) : 0) {}
public:
  const char* ToCStr() const { return pStr; }
  UPInt GetSize() const { return Size; }
protected:
  const char* pStr;
  UPInt Size;
};
}
namespace Scaleform {
template<class C> class FixedSizeHash { };
template<class C, class HashF> class HashsetEntry { };
template<class C, class HashF> class HashsetCachedEntry { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     int SID = Stat_Default_Mem,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     int SID = Stat_Default_Mem,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > { };
template<class C, class U, class HashF> struct HashNode {
  struct NodeHashF { };
  struct NodeAltHashF { };
};
template<class C, class HashF> class HashsetNodeEntry { };
template<class C, class HashF> class HashsetCachedNodeEntry { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container = HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform {
class RefCountImplCore {
protected:
  int RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
enum PickType { PickValue };
template <typename T> class Pickable {
public:
  explicit Pickable(T* p) : pV(p) {}
  template <typename OT> Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
public:
  T* GetPtr() const { return pV; }
  T* operator->() const { return pV; }
private:
  T* pV;
};
template<class C> class Ptr { };
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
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
class ASStringManager;
struct ASStringNode {
  const char* pData;
  ASStringManager* pManager;
  union {
    ASStringNode* pLower;
    ASStringNode* pNextAlloc;
  };
  UInt32 RefCount;
  void AddRef() { RefCount++; }
  void Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void ReleaseNode();
};
struct ASStringNodeHolder {
  ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
  ASStringNode* pNode;
};
class ASString;
class ASConstString : protected ASStringNodeHolder {
public:
  explicit ASConstString(ASStringNode *pnode)
  : ASStringNodeHolder(pnode) { }
  explicit ASConstString(const ASString& other);
public:
  ASStringNode* GetNode() const { return pNode; }
public:
  bool operator != (const char* str) const { return SFstrcmp(pNode->pData, str) != 0; }
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *pnode)
  : ASConstString(pnode) { pNode->AddRef(); }
  ASString(const ASString& src)
  : ASConstString(src) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  bool operator == (const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
};
inline ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class C> class ASStringNodeHashFunc { };
typedef HashSetUncachedLH<ASStringNode*,
              ASStringNodeHashFunc<ASStringNode*>,
              ASStringNodeHashFunc<ASStringNode*>,
              StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem> {
  ASStringNodeHash StringSet;
  MemoryHeap* pHeap;
  struct StringNodePage { };
  struct TextPage { struct Entry { }; };
  ASStringNode* pFreeStringNodes;
  StringNodePage* pStringNodePages;
  TextPage::Entry* pFreeTextBuffers;
  TextPage* pTextBufferPages;
  ASStringNode EmptyStringNode;
public:
  ASString CreateConstString(const char *pstr) { return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0)); }
  ASString CreateString(const char *pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
  ASStringNode* CreateStringNode(const char* pstr, UPInt length);
  ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
  ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
};
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT {
  ASStringNodeHolder Builtins[Builtin_Count];
  ASStringManager* pStringManager;
public:
  ASString CreateConstString(const char *pstr) const { return pStringManager->CreateConstString(pstr); }
  ASString CreateString(const char *pstr, UPInt length) const { return pStringManager->CreateString(pstr, length); }
  ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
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
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { };
}}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  typedef T ObjType;
  typedef SPtr<T> SelfType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
  SPtr(const SPtr<ObjType>& other)
    : pObject(other.pObject) { AddRef(); }
  ~SPtr() { Release(); }
public:
  SPtr(Pickable<ObjType> v)
    : pObject(v.GetPtr()) { }
public:
  SelfType& operator =(const SelfType& other);
  SelfType& operator =(ObjType* p) { return SetPtr(p); }
  SelfType& operator =(Pickable<ObjType> v) { return Pick(v); }
public:
  SelfType& Pick(Pickable<ObjType> v) {
    if (v.GetPtr() != pObject) {
      Release();
      pObject = v.GetPtr();
    }
    return *this;
  }
public:
  SelfType& SetPtr(ObjType* p) {
    if (p != pObject) {
      if (p)
        p->AddRef();
      Release();
      pObject = p;
    }
    return *this;
  }
public:
  ObjType* operator->() const { return pObject; }
  ObjType* GetPtr() const { return pObject; }
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
namespace Abc {
  enum NamespaceKind {
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
  };
  typedef SInt32 SInd;
  class MiInd { };
  class MbiInd { };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl {
    class GlobalObject;
    class Namespace;
  }
}
namespace InstanceTraits { class Traits; }
class CheckResult {
public:
  CheckResult(bool r)
    : Result(r) { }
public:
  operator bool() const { return Result; }
private:
  bool Result;
};
struct ThunkInfo { };
class Value {
public:
  typedef Double Number;
  enum KindType {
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
  inline Value(const Value& other)
  : Flags(other.Flags)
  , Bonus(other.Bonus)
  , value(other.value) { other.AddRef(); }
  Value(const ASString& v);
  Value(ASStringNode* v);
  template <typename OT> explicit Value(const SPtr<OT>& v) : Flags(kUndefined) { AssignUnsafe(v); }
  explicit Value(Object* v);
  ~Value() { Release(); }
public:
  void Assign(const ASString& v);
  void Assign(Object* v);
  void AssignUnsafe(Object* v);
public:
  Value& operator =(const ASString& v) { Assign(v); return *this; }
  Value& operator =(Object* v) { Assign(v); return *this; }
public:
  operator ASString() const { return ASString(value); }
public:
  ASString AsString() const { return ASString(value); }
  Object* GetObjectA() const { return value.VS._1.VObj; }
public:
  static const Value& GetUndefined();
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
public:
  CheckResult Convert2String(ASString& result) const;
public:
  static bool IsString(const KindType k) { return k == kString; }
  bool IsString() const { return IsString(GetKind()); }
  static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  void AddRefInternal() const;
  void ReleaseInternal();
  void AddRefWeakRef() const;
  void ReleaseWeakRef();
  inline void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  inline void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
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
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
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
    VU(Object* p, const ThunkInfo& f) {
      VS._2.VObj = p;
      VS._1.VThunk = &f;
    }
    VU(Object* p, SInt32 v) {
      VS._2.VObj = p;
      VS._1.VInt = v;
    }
    VU(SInt32 v, const Traits& tr) {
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
    double VNumber;
    VStruct VS;
  };
private:
  UInt32 Flags;
  Extra Bonus;
  VU value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool IsXMLObject(Object* obj);
inline bool IsXMLObject(const Value& v) { return v.IsObject() && IsXMLObject(v.GetObjectA()); }
bool IsXMLListObject(Object* obj);
inline bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObjectA()); }
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
  explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  template <typename T> friend class SPtr;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum {
    Flag_InRootList = 0x80000000u,
    Mask_State = 0x7,
    Shift_State = 28,
    Flag_DeleteLast = 0x8000000,
    Flag_HasWeakRef = 0x4000000,
    Flag_HasFinalize = 0x2000000,
    Flag_InList = 0x1000000,
    Flag_DelayedRelease = 0x0800000,
    Flag_ToBeFinalized = 0x0400000,
    Mask_RefCount = 0x03FFFFF
  };
  enum States {
    State_InUse = 0,
    State_InCycle = 1,
    State_Garbage = 2,
    State_Root = 3,
    State_Removed = 4,
    State_TempInUse = 5
  };
  union {
    mutable Collector* _pRCC;
    mutable UPInt pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32 RefCount;
  void Increment() const { ++RefCount; }
  unsigned Decrement() const
  {;
    return ((--RefCount) & Mask_RefCount);
  }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const {
    RefCount = (RefCount & ~(Mask_State << Shift_State)) |
          (((UInt32)c & Mask_State) << Shift_State);
  }
  void ReleaseInternal() const;
protected:
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC() ;
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578
template <int Stat> inline
void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
class ASRefCountCollector : public RefCountCollector<Mem_Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum MultinameKindBits {
  MN_NS_Mask = 0x03,
  MN_NS_Qualified = 0x00,
  MN_NS_Runtime = 0x01,
  MN_NS_Multi = 0x02,
  MN_NameLate = 0x04,
  MN_Attr = 0x08
};
enum MultinameKind {
  MN_QName = MN_NS_Qualified,
  MN_QNameA = MN_NS_Qualified | MN_Attr,
  MN_RTQName = MN_NS_Runtime,
  MN_RTQNameA = MN_NS_Runtime | MN_Attr,
  MN_RTQNameL = MN_NS_Runtime | MN_NameLate,
  MN_RTQNameLA = MN_NS_Runtime | MN_NameLate | MN_Attr,
  MN_Multiname = MN_NS_Multi,
  MN_MultinameA = MN_NS_Multi | MN_Attr,
  MN_MultinameL = MN_NS_Multi | MN_NameLate,
  MN_MultinameLA = MN_NS_Multi | MN_NameLate | MN_Attr,
  MN_Typename = 0x10,
  MN_Invalid = 0x20
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class File;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class HasCode : public HasTraits { };
class MethodBodyInfo : public HasTraits { };
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class SlotInfo {
public:
  enum {
    aReadOnlyOffset = 0,
    aDontEnumOffset = 1,
    aDontDeleteOffset = 2,
    aInternalOffset = 3,
    aCppBindingOffset = 4,
    aBindingTypeOffset = 5,
    aValueIndOffset = 9
  };
  enum Attribute {
    aNone = 0,
    aReadOnly = 1 << aReadOnlyOffset,
    aDontEnum = 1 << aDontEnumOffset,
    aDontDelete = 1 << aDontDeleteOffset,
    aInternal = 1 << aInternalOffset,
    aCppBinding = 1 << aCppBindingOffset
  };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class XMLList;
}}
class Multiname {
public:
  Multiname(VM& vm);
  Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
public:
  Abc::MultinameKind GetKind() const { return Kind; }
  bool IsAttr() const { return (GetKind() & Abc::MN_Attr) != 0; }
public:
  const Value& GetName() const { return Name; }
private:
  Abc::MultinameKind Kind;
  SPtr<GASRefCountBase> Obj;
  Value Name;
};
class PropRef { };
enum BuiltinTraitsType {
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
class Object : public GASRefCountBase {
public:
  struct DynAttrsKey { struct HashFunctor { }; };
  typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
  virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
  virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
  virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
  virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
  virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
  virtual CheckResult DeleteProperty(const Multiname& prop_name);
  virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
  virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
  virtual void AS3Constructor(unsigned argc, const Value* argv);
  virtual void InitInstance(bool = false) ;
public:
  virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
    SlotInfo::Attribute a = SlotInfo::aNone);
public:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
  virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
  virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
  virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
  const Traits& GetTraits() const { return *pTraits; }
  VM& GetVM() const;
public:
  StringManager& GetStringManager() const;
public:
  virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
  virtual const SlotInfo* InitializeOnDemand(
    const SlotInfo* si,
    const ASString& name,
    const Instances::fl::Namespace& ns,
    UPInt& index);
protected:
  struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { };
private:
  SPtr<Traits> pTraits;
  DynAttrsType DynAttrs;
  UserDataHolder* pUserDataHolder;
};
class Class : public Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
  struct Pair { };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt FirstOwnSlotNum;
  const Slots* Parent;
  VArrayType VArray;
  SetType Set;
};
namespace Instances {
  namespace fl { class GlobalObjectScript; }
}
class Traits : public GASRefCountBase, public Slots {
public:
  BuiltinTraitsType GetTraitsType() const { return TraitsType; }
public:
  bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
public:
  VM& GetVM() const { return *pVM; }
protected:
  AbsoluteIndex FirstOwnSlotInd;
  UPInt FixedValueSlotNumber;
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
  enum {
    ArrayLikeMask = 1 << ArrayLikeOffset,
    ObjectTypeMask = 1 << ObjectTypeOffset,
    IsInterfaceMask = 1 << IsInterfaceOffset,
    HasTailMask = 1 << HasTailOffset,
    IsAbcObjectMask = 1 << IsAbcObjectOffset,
    IsClassMask = 1 << IsClassOffset,
    IsFinalMask = 1 << IsFinalOffset,
    TmpBitMask = 1 << TmpBitOffset,
  };
  unsigned MemSize;
  mutable SPInt Flags;
  BuiltinTraitsType TraitsType;
  VM* pVM;
};
namespace ClassTraits { class Traits : public AS3::Traits { }; }
inline VM& Object::GetVM() const {
  return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
}
class Instance : public AS3::Object {
public:
  Instance(InstanceTraits::Traits& t);
   void operator delete (void *ptr, void *ptr2) ;
public:
  virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance {
  protected:
    Object(InstanceTraits::Traits& t);
  };
}}
namespace InstanceTraits { namespace fl {
  class Object : public CTraits { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl {
  class Namespace;
}}
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase {
  public:
    const Value& GetPrefix() const { return Prefix; }
    const ASString& GetUri() const { return Uri; }
  private:
    SPInt Kind:4;
    VM& VMRef;
    ASString Uri;
    Ptr<NamespaceInstanceFactory> pFactory;
    Value Prefix;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class ClassClass : public Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase { };
class ValueStack : public VSBase { };
class VRFBase { };
class ValueRegisterFile : public VRFBase { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances {
  namespace fl {
    class XML;
    class QName;
  }
}
class VMFile : public GASRefCountBase { };
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { };
class XMLSupport : public GASRefCountBase {
public:
  virtual CheckResult EqualsXML(bool& result, Instances::fl::XML& l, Instances::fl::XML& r) const;
  virtual CheckResult EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, const Value& r) const;
  virtual CheckResult EqualsXMLList(bool& result, Instances::fl::XMLList& l, const Value& v) const;
  virtual CheckResult EqualsQName(bool& result, Instances::fl::QName& l, Instances::fl::QName& r) const;
  virtual bool Add(Value& result, Object& l, Object& r) const;
  virtual CheckResult ToXMLString(VM& vm, Value& v) const;
  virtual void DescribeType(VM& vm, SPtr<Instances::fl::XML>& result, const Value& value) const;
  virtual const ClassTraits::Traits* GetClassTraitsXML() const;
  virtual InstanceTraits::Traits* GetITraitsXML() const;
};
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
  virtual ~VM();
public:
  enum ErrorID {
    eOutOfMemoryError = 1000,
    eNotImplementedError = 1001,
    eInvalidPrecisionError = 1002,
    eInvalidRadixError = 1003,
    eInvokeOnIncompatibleObjectError = 1004,
    eArrayIndexNotIntegerError = 1005,
    eCallOfNonFunctionError = 1006,
    eConstructOfNonFunctionError = 1007,
    eAmbiguousBindingError = 1008,
    eConvertNullToObjectError = 1009,
    eConvertUndefinedToObjectError = 1010,
    eIllegalOpcodeError = 1011,
    eLastInstExceedsCodeSizeError = 1012,
    eFindVarWithNoScopeError = 1013,
    eClassNotFoundError = 1014,
    eIllegalSetDxns = 1015,
    eDescendentsError = 1016,
    eScopeStackOverflowError = 1017,
    eScopeStackUnderflowError = 1018,
    eGetScopeObjectBoundsError = 1019,
    eCannotFallOffMethodError = 1020,
    eInvalidBranchTargetError = 1021,
    eIllegalVoidError = 1022,
    eStackOverflowError = 1023,
    eStackUnderflowError = 1024,
    eInvalidRegisterError = 1025,
    eSlotExceedsCountError = 1026,
    eMethodInfoExceedsCountError = 1027,
    eDispIdExceedsCountError = 1028,
    eDispIdUndefinedError = 1029,
    eStackDepthUnbalancedError = 1030,
    eScopeDepthUnbalancedError = 1031,
    eCpoolIndexRangeError = 1032,
    eCpoolEntryWrongTypeError = 1033,
    eCheckTypeFailedError = 1034,
    eIllegalSuperCallError = 1035,
    eCannotAssignToMethodError = 1037,
    eRedefinedError = 1038,
    eCannotVerifyUntilReferencedError = 1039,
    eCantUseInstanceofOnNonObjectError = 1040,
    eIsTypeMustBeClassError = 1041,
    eInvalidMagicError = 1042,
    eInvalidCodeLengthError = 1043,
    eInvalidMethodInfoFlagsError = 1044,
    eUnsupportedTraitsKindError = 1045,
    eMethodInfoOrderError = 1046,
    eMissingEntryPointError = 1047,
    ePrototypeTypeError = 1049,
    eConvertToPrimitiveError = 1050,
    eIllegalEarlyBindingError = 1051,
    eInvalidURIError = 1052,
    eIllegalOverrideError = 1053,
    eIllegalExceptionHandlerError = 1054,
    eWriteSealedError = 1056,
    eIllegalSlotError = 1057,
    eIllegalOperandTypeError = 1058,
    eClassInfoOrderError = 1059,
    eClassInfoExceedsCountError = 1060,
    eNumberOutOfRangeError = 1061,
    eWrongArgumentCountError = 1063,
    eCannotCallMethodAsConstructor = 1064,
    eUndefinedVarError = 1065,
    eFunctionConstructorError = 1066,
    eIllegalNativeMethodBodyError = 1067,
    eCannotMergeTypesError = 1068,
    eReadSealedError = 1069,
    ePropertyNotFoundError = 1069,
    eCallNotFoundError = 1070,
    eAlreadyBoundError = 1071,
    eZeroDispIdError = 1072,
    eDuplicateDispIdError = 1073,
    eConstWriteError = 1074,
    eMathNotFunctionError = 1075,
    eMathNotConstructorError = 1076,
    eWriteOnlyError = 1077,
    eIllegalOpMultinameError = 1078,
    eIllegalNativeMethodError = 1079,
    eIllegalNamespaceError = 1080,
    eReadSealedErrorNs = 1081,
    eNoDefaultNamespaceError = 1082,
    eXMLPrefixNotBound = 1083,
    eXMLBadQName = 1084,
    eXMLUnterminatedElementTag = 1085,
    eXMLOnlyWorksWithOneItemLists = 1086,
    eXMLAssignmentToIndexedXMLNotAllowed = 1087,
    eXMLMarkupMustBeWellFormed = 1088,
    eXMLAssigmentOneItemLists = 1089,
    eXMLMalformedElement = 1090,
    eXMLUnterminatedCData = 1091,
    eXMLUnterminatedXMLDecl = 1092,
    eXMLUnterminatedDocTypeDecl = 1093,
    eXMLUnterminatedComment = 1094,
    eXMLUnterminatedAttribute = 1095,
    eXMLUnterminatedElement = 1096,
    eXMLUnterminatedProcessingInstruction = 1097,
    eXMLNamespaceWithPrefixAndNoURI = 1098,
    eRegExpFlagsArgumentError = 1100,
    eNoScopeError = 1101,
    eIllegalDefaultValue = 1102,
    eCannotExtendFinalClass = 1103,
    eXMLDuplicateAttribute = 1104,
    eCorruptABCError = 1107,
    eInvalidBaseClassError = 1108,
    eDanglingFunctionError = 1109,
    eCannotExtendError = 1110,
    eCannotImplementError = 1111,
    eCoerceArgumentCountError = 1112,
    eInvalidNewActivationError = 1113,
    eNoGlobalScopeError = 1114,
    eNotConstructorError = 1115,
    eApplyError = 1116,
    eXMLInvalidName = 1117,
    eXMLIllegalCyclicalLoop = 1118,
    eDeleteTypeError = 1119,
    eDeleteSealedError = 1120,
    eDuplicateMethodBodyError = 1121,
    eIllegalInterfaceMethodBodyError = 1122,
    eFilterError = 1123,
    eInvalidHasNextError = 1124,
    eOutOfRangeError = 1125,
    eVectorFixedError = 1126,
    eTypeAppOfNonParamType = 1127,
    eWrongTypeArgCountError = 1128,
    eFileOpenError = 1500,
    eFileWriteError = 1501,
    eScriptTimeoutError = 1502,
    eScriptTerminatedError = 1503,
    eEndOfFileError = 1504,
    eStringIndexOutOfBoundsError = 1505,
    eInvalidRangeError = 1506,
    eNullArgumentError = 1507,
    eInvalidArgumentError = 1508,
    eShellCompressedDataError = 1509,
    eArrayFilterNonNullObjectError = 1510,
    eParamRangeError = 2006,
    eNullPointerError = 2007,
    eInvalidEnumError = 2008,
    eCannotInstantiateError = 2012,
    eArgumentError = 2015,
    eAddObjectItselfError = 2024,
    eMustBeChildError = 2025,
    eMustBeNonNegative = 2027,
    eEOFError = 2030,
    eCompressedDataError = 2058,
    eIllegalOperationError = 2077,
    eProxyGetPropertyError = 2088,
    eProxySetPropertyError = 2089,
    eProxyCallPropertyError = 2090,
    eProxyHasPropertyError = 2091,
    eProxyDeletePropertyError = 2092,
    eProxyGetDescendantsError = 2093,
    eProxyNextNameIndexError = 2105,
    eProxyNextNameError = 2106,
    eProxyNextValueError = 2107,
    eSceneNotFound = 2108,
    eFrameLabelNotFoundInScene = 2109,
    eSWFHasInvalidData = 2136,
  };
public:
  class Error {
  public:
    Error(VM::ErrorID id, VM& vm);
  private:
    VM::ErrorID ID;
    ASString Message;
  };
public:
  StringManager& GetStringManager() const { return StringManagerRef; }
public:
  MemoryHeap* GetMemoryHeap() const { return MHeap; }
public:
  void FUN_1420d8800(const Error& e);
public:
  Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri,
                    const Value& prefix = Value::GetUndefined()) const;
private:
  class GCGuard { };
public:
  const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
private:
  bool InDestructor;
  AS3::StringManager& StringManagerRef;
  GCGuard GC;
  FlashUI& UI;
  int InInitializer;
  MemoryHeap* const MHeap;
  SPtr<XMLSupport> XMLSupport_;
};
inline StringManager& Object::GetStringManager() const {
  return GetVM().GetStringManager();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  // @f4-second-body 0x142166f40
  Object::Object(InstanceTraits::Traits& t)
  : Instance(t) { }
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree { };
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP { };
}
namespace Scaleform { class FmtResource { }; }
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances {
  namespace fl {
    class XMLElement;
    class XMLText;
    class XMLAttr;
  }
}
class NamespaceArray { };
namespace Instances { namespace fl {
  class XML : public Instances::fl::Object {
  public:
    typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    XML(InstanceTraits::Traits& t, const ASString& n, XML* p = 0);
  public:
    XML* GetParent() const { return Parent; }
    XML* ResolveValue() { return this; }
    bool Matches(const Multiname& prop_name) const;
  public:
    virtual const NamespaceH* GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void ToString(StringBuffer& buf, SInt32 ident);
    virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
    virtual Kind GetKind() const;
    virtual Boolean3 EqualsInternal(const XML& other);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const ASString& p);
    virtual const ASString& GetName() const;
    virtual const Namespace& GetNamespace() const;
    virtual void SetNamespace(Namespace& ns);
    virtual void SetNamespace2(Namespace& ns);
    virtual Namespace& GetCurrNamespace() const;
    virtual Pickable<XML> DeepCopy(XML* parent);
    virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult GetChildIndex(UPInt& ind) const;
    virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
    virtual void DeleteChildren(XML* child);
    virtual void DeleteByIndex(UPInt ind);
    virtual void GetAttributes(Instances::fl::XMLList& list);
    virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
    virtual SPtr<Instances::fl::QName> GetQName();
    virtual void Normalize();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;
    virtual void ResolveNamespaces(HashSetDH<ASString>& nr, XML* lp) const;
    virtual XML* RemoveNamespace(const Value& ns);
    virtual CheckResult Replace(const Multiname& prop_name, const Value& value);
    virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
    virtual void SetChildren(const Value& value);
  public:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
  public:
    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XML.cpp:3838
    void AS3length(SInt32& result) { result = 1; }
    void AS3setName(const Value& result, const Value& name);
    SInt32 AS3length() {
      SInt32 result;
      AS3length(result);
      return result;
    }
    void AS3setName(const Value& name) { AS3setName(Value::GetUndefined(), name); }
  protected:
    ASString Text;
    SPtr<XML> Parent;
  };
}}
namespace InstanceTraits { namespace fl {
  class XML : public fl::Object {
  public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, const ASString& n, Instances::fl::XML* p = 0);
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& txt, Instances::fl::XML* p = 0);
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const StringDataPtr& txt, Instances::fl::XML* p = 0);
    Pickable<Instances::fl::XMLAttr> MakeInstanceAttr(Traits& t, Instances::fl::Namespace& ns, const ASString& n, const ASString& v, Instances::fl::XML* p = 0);
  };
}}
namespace Instances { namespace fl {
  class XMLAttr : public XML {
  public:
    XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* p);
  private:
    SPtr<Namespace> Ns;
    ASString Data;
  };
  class XMLElement : public XML {
  public:
    XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p);
  public:
    bool FindAttr(const Multiname& prop_name, UPInt& i) const;
    ArrayLH<SPtr<XML> >& GetElementChildren() { return Children; }
    XMLAttr* GetAttr(UPInt i) const { return Attrs[i]; }
    XML* GetChild(UPInt i) const { return Children[i]; }
  public:
    CheckResult Replace(UPInt ind, const Value& value);
  private:
    SPtr<Namespace> Ns;
    NamespaceH Namespaces;
    ArrayLH<SPtr<XMLAttr> > Attrs;
    ArrayLH<SPtr<XML> > Children;
  };
  class XMLText : public XML {
  public:
    XMLText(InstanceTraits::Traits& t, const ASString& txt, XML* p);
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl {
  class XMLList;
}}
namespace Instances { namespace fl {
  class XMLList : public Instances::fl::Object {
  public:
    Pickable<XMLList> ShallowCopy();
    Pickable<Instances::fl::XMLList> MakeInstance();
    UPInt GetSize() const { return List.GetSize(); }
    ASStringNode* GetTargetProperty() const { return TargetProperty; }
    CheckResult ResolveValue(XML*& result);
  public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
  private:
    SPtr<Object> TargetObject;
    ASStringNode* TargetProperty;
    SPtr<Namespace> TargetNamespace;
  public:
    ArrayLH<SPtr<XML> > List;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  // @f4-second-body 0x142168280
  XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p)
  : XML(t, n, p) { Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix()); }
  // @f4-second-body 0x142186a70
  bool XMLElement::FindAttr(const Multiname& prop_name, UPInt& i) const {
    if (prop_name.GetName().IsString()) {
      const ASString name = prop_name.GetName().AsString();
      const UPInt size = Attrs.GetSize();
      for (i = 0; i < size; ++i) {
        XMLAttr* attr = GetAttr(i);
        if (attr->Matches(prop_name))
          return true;
      }
    }
    return false;
  }
  // @f4-second-body 0x142168610
  XMLText::XMLText(InstanceTraits::Traits& t, const ASString& txt, XML* p)
  : XML(t, txt, p) { }
  // @f4-second-body 0x142168130
  XMLAttr::XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* p)
  : XML(t, n, p)
  , Data(v) { Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix()); }
}}
namespace InstanceTraits { namespace fl {
  // @f4-second-body 0x142197c70
  Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, const ASString& n, Instances::fl::XML* p) {
    void* mem = Memory::AllocInHeap(GetVM().GetMemoryHeap(), sizeof(Instances::fl::XMLElement));
    return Pickable<Instances::fl::XMLElement>(new(mem) Instances::fl::XMLElement(t, ns, n, p));
  }
  // @f4-second-body 0x142197d90
  Pickable<Instances::fl::XMLText> XML::MakeInstanceText(Traits& t, const ASString& txt, Instances::fl::XML* p) {
    void* mem = Memory::AllocInHeap(GetVM().GetMemoryHeap(), sizeof(Instances::fl::XMLText));
    return Pickable<Instances::fl::XMLText>(new(mem) Instances::fl::XMLText(t, txt, p));
  }
  // @f4-second-body 0x142197e40
  Pickable<Instances::fl::XMLText> XML::MakeInstanceText(Traits& t, const StringDataPtr& txt, Instances::fl::XML* p) {
    VM& vm = t.GetVM();
    StringManager& sm = vm.GetStringManager();
    const ASString s = sm.CreateString(txt.ToCStr(), txt.GetSize());
    void* mem = Memory::AllocInHeap(vm.GetMemoryHeap(), sizeof(Instances::fl::XMLText));
    return Pickable<Instances::fl::XMLText>(new(mem) Instances::fl::XMLText(t, s, p));
  }
  // @f4-second-body 0x142197b30
  Pickable<Instances::fl::XMLAttr> XML::MakeInstanceAttr(Traits& t, Instances::fl::Namespace& ns, const ASString& n, const ASString& v, Instances::fl::XML* p) {
    void* mem = Memory::AllocInHeap(GetVM().GetMemoryHeap(), sizeof(Instances::fl::XMLAttr));
    return Pickable<Instances::fl::XMLAttr>(new(mem) Instances::fl::XMLAttr(t, ns, n, v, p));
  }
}}
namespace Instances { namespace fl {
  // @f4-second-body 0x1421680d0
  XML::XML(InstanceTraits::Traits& t, const ASString& n, XML* p)
  : Instances::fl::Object(t)
  , Text(n)
  , Parent(p) { }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value FUN_142065d50(Object* v);
namespace Instances { namespace fl {
  // @f4-second-body 0x14219d260
  CheckResult XMLList::ResolveValue(XML*& result) {
    result = 0;
    const UPInt size = GetSize();
    VM& vm = GetVM();
    if (size > 0) {
      if (size == 1)
        result = List[0].GetPtr();
      else {
        vm.FUN_1420d8800(VM::Error(VM::eXMLAssigmentOneItemLists, vm));
        return false;
      }
    }
    else if (TargetObject.GetPtr() && TargetProperty && ASConstString(TargetProperty) != "*") {
      const Traits& tr = TargetObject->GetTraits();
      const BuiltinTraitsType tt = tr.GetTraitsType();
      XML* base = 0;
      if (tt == Traits_XML && tr.IsInstanceTraits())
        base = static_cast<XML*>(TargetObject.GetPtr())->ResolveValue();
      else if (tt == Traits_XMLList && tr.IsInstanceTraits()) {
        XMLList* target = static_cast<XMLList*>(TargetObject.GetPtr());
        if (!target->ResolveValue(base))
          return false;
      }
      else
        return false;
      if (base) {
        InstanceTraits::fl::XML& xml_itr = static_cast<InstanceTraits::fl::XML&>(*vm.GetXMLSupport().GetITraitsXML());
        SPtr<XML> el(xml_itr.MakeInstanceElement(
          xml_itr,
          *TargetNamespace,
          ASString(TargetProperty),
          base
          ));
        base->AppendChild(el);
        List.PushBack(el);
        result = el.GetPtr();
      }
    }
    return true;
  }
  CheckResult XMLList::SetProperty(const Multiname& prop_name, const Value& value) {
    VM& vm = GetVM();
    UInt32 i;
    if (GetVectorInd(prop_name, i)) {
      XML* r = 0;
      XMLList* rList = 0;
      if (TargetObject != 0) {
        const Traits& tr = TargetObject->GetTraits();
        if (tr.IsInstanceTraits()) {
          switch (tr.GetTraitsType()) {
          case Traits_XML:
            r = static_cast<XML*>(TargetObject.GetPtr())->ResolveValue();
            break;
          case Traits_XMLList:
            rList = static_cast<XMLList*>(TargetObject.GetPtr());
            if (!rList->ResolveValue(r))
              return false;
            break;
          default:
            ((void)0);
            break;
          }
        }
        if (r == 0)
          return false;
      }
      if (i >= GetSize()) {
        if (rList != 0) {
          if (rList->GetSize() != 1)
            return false;
          r = rList->List[0];
        }
        if (r && r->GetKind() != XML::kElement)
          return false;
        XMLElement* rElement = static_cast<XMLElement*>(r);
        SPtr<Instances::fl::XML> y;
        InstanceTraits::fl::XML& itr_xml = static_cast<InstanceTraits::fl::XML&>(*vm.GetXMLSupport().GetITraitsXML());
        const bool isAttribute = (TargetNamespace && TargetProperty && Multiname(*TargetNamespace, ASString(TargetProperty)).IsAttr());
        if (isAttribute) {
          UPInt attrIndex;
          Multiname target_mn(*TargetNamespace, ASString(TargetProperty));
          if (rElement->FindAttr(target_mn, attrIndex))
            return false;
          StringManager& sm = vm.GetStringManager();
          y = itr_xml.MakeInstanceAttr(itr_xml, *TargetNamespace, ASString(TargetProperty), sm.CreateEmptyString(), r);
        }
        else if (TargetProperty == 0 || ASString(TargetProperty) == "*")
          y = itr_xml.MakeInstanceText(itr_xml, "", r);
        else
          y = itr_xml.MakeInstanceElement(itr_xml, *TargetNamespace, ASString(TargetProperty), r);
        i = (UInt32)GetSize();
        if (!isAttribute) {
          if (r != 0) {
            UInt32 j;
            const UPInt size = rElement->GetElementChildren().GetSize();
            if (i > 0) {
              j = 0;
              const XML* xml = List[i - 1];
              while (j < size - 1 && rElement->GetChild(j) != xml) { ++j; }
            }
            else
              j = static_cast<UInt32>(size - 1);
            if (!r->InsertChildAt(j + 1, Value(y)))
              return false;
          }
          if (IsXMLObject(value))
            y->AS3setName(static_cast<XML*>(value.GetObjectA())->GetName());
          else if (IsXMLListObject(value))
            y->AS3setName(static_cast<XMLList*>(value.GetObjectA())->GetTargetProperty());
        }
        List.PushBack(y);
      }
      Value V(value);
      {
        bool isTextValue = true;
        if (IsXMLObject(value)) {
          const XML* xmlValue = static_cast<XML*>(value.GetObjectA());
          const XML::Kind xmlKind = xmlValue->GetKind();
          isTextValue = (xmlKind == XML::kText || xmlKind == XML::kAttr);
        }
        else if (IsXMLListObject(value))
          isTextValue = false;
        if (isTextValue) {
          StringManager& sm = vm.GetStringManager();
          ASString strValue = sm.CreateEmptyString();
          if (value.Convert2String(strValue))
            V = strValue;
          else
            return false;
        }
      }
      XML* xml = List[i];
      XML::Kind xmlKind = xml->GetKind();
      if (xmlKind == XML::kAttr) {
        Multiname z(const_cast<Namespace&>(xml->GetNamespace()), xml->GetName());
        xml->GetParent()->SetProperty(z, V);
        SPtr<XMLList> attr = MakeInstance();
        xml->GetParent()->GetProperty(z, *attr);
        List[i] = attr->List[0];
      }
      else if (IsXMLListObject(V)) {
        SPtr<XMLList> c = static_cast<XMLList*>(V.GetObjectA())->ShallowCopy();
        XML* parent = xml->GetParent();
        const UPInt csize = c->GetSize();
        if (parent != 0) {
          UPInt q;
          if (xml->GetChildIndex(q)) {
            if (!static_cast<XMLElement*>(parent)->Replace(q, Value(c)))
              return false;
            for (UPInt j = 0; j < csize; ++j) {
              XML* newElt = static_cast<XMLElement*>(parent)->GetChild(q + j);
              c->List[j] = newElt;
            }
          }
        }
        UPInt oldSize = List.GetSize();
        if (csize > 1)
          List.Resize(oldSize + csize - 1);
        if (csize == 0)
          List.RemoveAt(i);
        else if (csize > 1) {
          for (UPInt j = oldSize - 1; j > i; --j) {
            List[j + csize - 1] = List[j];
            List[j] = 0;
          }
        }
        for (UPInt j = 0; j < csize; ++j) {
          XML* l_value = List[i + j];
          XML* r_value = c->List[j];
          if (l_value && r_value->GetKind() != XML::kElement) {
            const Multiname mn(l_value->GetCurrNamespace(), Value(GetStringManager().CreateConstString("*")));
            Pickable<XML> new_xml = l_value->DeepCopy(l_value->GetParent());
            List[i + j] = new_xml;
            if (!new_xml->SetProperty(mn, FUN_142065d50(r_value)))
              return false;
          }
          else
            List[i + j] = r_value;
        }
      }
      else if (IsXMLObject(V) || xmlKind == XML::kText || xmlKind == XML::kComment || xmlKind == XML::kInstruction) {
        XML* parent = xml->GetParent();
        if (parent != 0) {
          UPInt q;
          if (xml->GetChildIndex(q)) {
            if (!static_cast<XMLElement*>(parent)->Replace(q, V))
              return false;
            if (static_cast<XMLElement*>(parent)->GetElementChildren().GetSize() <= q)
              return false;
            V = static_cast<XMLElement*>(parent)->GetChild(q);
          }
        }
        if (V.IsString()) {
          InstanceTraits::fl::XML& itr_xml = static_cast<InstanceTraits::fl::XML&>(*vm.GetXMLSupport().GetITraitsXML());
          List[i] = itr_xml.MakeInstanceText(itr_xml, V, parent);
        }
        else { List[i] = static_cast<XML*>(V.GetObjectA()); }
      }
      else {
        const Multiname mn(vm);
        if (!List[i]->SetProperty(mn, V))
          return false;
      }
    }
    else if (GetSize() <= 1) {
      if (GetSize() == 0) {
        XML* r;
        if (!ResolveValue(r))
          return false;
        if (r == 0 || r->AS3length() != 1)
          return false;
        List.PushBack(r);
      }
      if (!List[0]->SetProperty(prop_name, value))
        return false;
    }
    else {
      vm.FUN_1420d8800(VM::Error(VM::eXMLAssigmentOneItemLists, vm));
      return false;
    }
    return true;
  }
}}
}}}
}   // namespace f4m_14219efa0
