// src/f4staging/f4blk_142180000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142187440
namespace f4m_142187440 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayLH {
public:
  T *Data;
  size_t Size;
  size_t GetSize() const { return Size; }
  const T &operator[](size_t i) const { return Data[i]; }
};
namespace GFx {
class ASStringNode {
  void *links[3];

public:
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
  ~ASString() {
    if (!--pNode->RefCount)
      pNode->ReleaseNode();
  }
};
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace {
  char objectState[40];

public:
  __int64 TypeAndFlags;
  int GetKind() const {
    return int(static_cast<__int64>(static_cast<unsigned __int64>(TypeAndFlags)
                                    << 60) >>
               60);
  }
  void *prefix;
  ASString URI;
  bool operator==(const Namespace &other) const {
    return URI.pNode == other.URI.pNode &&
           (TypeAndFlags & 15) == (other.TypeAndFlags & 15);
  }
};
} // namespace fl
} // namespace Instances
using Instances::fl::Namespace;
template <class T> class SPtr {
  T *pObject;

public:
  T *GetPtr() const { return pObject; }
  operator T *() const { return pObject; }
  T &operator*() const { return *pObject; }
};
class NamespaceSet {
public:
  char objectState[40];
  ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
  const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> &GetNamespaces() const {
    return Namespaces;
  }
};
struct VM {
  char core[424];
  Namespace *PublicNamespace;
  char traits[208];
  Namespace *DefaultXMLNamespace;
};
struct Traits {
  char core[128];
  VM *pVM;
};
class Multiname {
public:
  unsigned Kind;
  NamespaceSet *Ns;
  unsigned Flags;
  void *proxy;
  ASString Name;
  bool IsAttr() const { return (Kind >> 3) & 1; }
  bool IsQName() const {
    switch (Kind & 3) {
    case 0:
    case 1:
      return true;
    default:
      return false;
    }
  }
  NamespaceSet &GetNamespaceSet() const { return *Ns; }
  bool IsAnyType() const;
  bool ContainsNamespace(const Namespace &) const;
};
extern Namespace *FUN_1420a8e60(const Multiname *);
namespace Instances {
namespace fl {
struct XML;
struct XMLOps {
  void *inherited[30];
  const ASString &(*GetName)(const XML *);
  Namespace &(*GetNamespace)(const XML *);
};
struct XML {
  const XMLOps *dispatch;
  char state[32];
  Traits *pTraits;
  __forceinline bool Matches(const Multiname &prop_name) const {
    bool found = false;
    if ((prop_name.Flags & 31) == 10) {
      ASString name(prop_name.Name);
      if (dispatch->GetName(this).pNode == name.pNode ||
          prop_name.IsAnyType()) {
        if (prop_name.IsQName()) {
          if (!prop_name.Ns)
            found = true;
          else {
            Namespace *ns = FUN_1420a8e60(&prop_name);
            VM *vm = pTraits->pVM;

            const ASString *uri;
            if (vm->DefaultXMLNamespace)
              uri = &vm->DefaultXMLNamespace->URI;
            else
              uri = &vm->PublicNamespace->URI;
            if (ns->GetKind() == 0 &&
                (prop_name.IsAttr() || ns->URI.pNode->Size))
              uri = &ns->URI;
            if (uri->pNode == dispatch->GetNamespace(this).URI.pNode)
              found = true;
          }
        } else if (prop_name.IsAnyType())
          found = true;
        else {
          VM *vm = pTraits->pVM;
          Namespace &ns = dispatch->GetNamespace(this);
          Namespace *def = !prop_name.IsAttr() && vm->DefaultXMLNamespace
                               ? vm->DefaultXMLNamespace
                               : vm->PublicNamespace;
          if (prop_name.ContainsNamespace(*vm->PublicNamespace)) {
            const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> &namespaces =
                prop_name.GetNamespaceSet().GetNamespaces();
            for (size_t j = 0, n = namespaces.GetSize(); j < n; ++j) {
              Namespace *entry = (namespaces[j]).GetPtr();
              if (entry->GetKind() == 0) {
                if (entry->URI.pNode->Size == 0) {
                  if (def->URI.pNode == ns.URI.pNode) {
                    found = true;
                    break;
                  }
                } else if (entry->URI.pNode == ns.URI.pNode) {
                  found = true;
                  break;
                }
              }
            }
          } else if (*def == ns)
            found = true;
        }
      }
    }
    return found;
  }
};
class XMLElement : public XML {
  char elementState[88];
  XML **Children;
  size_t Size;

public:
  class CallBack {
  public:
    virtual ~CallBack();
    virtual bool Process(size_t i) = 0;
  };
  unsigned long ForEachChild(const Multiname &, CallBack &);
};
// src: PC_PDB_2019 0x142187440
unsigned long XMLElement::ForEachChild(const Multiname &prop_name,
                                       CallBack &cb) {
  unsigned long count = 0;
  size_t size = Size;
  for (size_t i = 0; i < size; ++i) {
    XML *child = Children[i];
    if (child->Matches(prop_name)) {
      ++count;
      if (!cb.Process(i))
        break;
    }
  }
  return count;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142187440

// @f4 0x1421876d0
namespace f4m_1421876d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421876d0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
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
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    bool        operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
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
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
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
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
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
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
};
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
    ASString AsString() const
    {
        return ASString(value);
    }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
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
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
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
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class MethodBodyInfo : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class NamespaceSet : public GASRefCountBase
{
public:
    typedef ArrayLH<SPtr<Instances::fl::Namespace> > TContainer;
    const TContainer& GetNamespaces() const
    {
        return Namespaces;
    }
private:
    TContainer  Namespaces;
};
class Multiname
{
public:
    Abc::MultinameKindBits getNamespaceBits() const
    {
        return (Abc::MultinameKindBits)(Kind & Abc::MN_NS_Mask);
    }
    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
public:
    bool IsAnyType() const;
    bool IsAnyNamespace() const;
public:
    const Value& GetName() const
    {
        return Name;
    }
    Instances::fl::Namespace& FUN_1420a8e60() const;
    NamespaceSet& GetNamespaceSet() const
    {
        return *static_cast<NamespaceSet*>(Obj.GetPtr());
    }
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
class PropRef
{
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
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
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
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
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        bool operator == (const Namespace& other) const
        {
            return (Uri == other.Uri) && (Kind == other.Kind);
        }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
    };
}}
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
namespace Instances
{
    namespace fl
    {
        class XMLAttr;
    }
}
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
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
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    public:
        ArrayLH<SPtr<XML> >&        GetElementChildren() { return Children; }
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        class CallBack
        {
        public:
            virtual ~CallBack() ;
            virtual void Call(UPInt li, UPInt ii) = 0;
        };
        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    UInt32 XMLList::ForEachChild(const Multiname& prop_name, CallBack& cb)
    {
        UInt32 result = 0;
        if (prop_name.GetName().IsString())
        {
            const ASString name = prop_name.GetName().AsString();
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* el = List[i];
                const XML::Kind kind = el->GetKind();
                if (kind == XML::kElement)
                {
                    XMLElement* other = static_cast<XMLElement*>(el);
                    const ArrayLH<SPtr<XML> >& children = other->GetElementChildren();
                    const UPInt children_size = children.GetSize();
                    for (UPInt k = 0; k < children_size; ++k)
                    {
                        XML* child = children[k];
                        if (child->GetName() == name || prop_name.IsAnyType())
                        {
                            if (prop_name.IsQName())
                            {
                                if (prop_name.IsAnyNamespace())
                                {
                                    cb.Call(i, k);
                                    ++result;
                                }
                                else
                                {
                                    const Instances::fl::Namespace& ns = prop_name.FUN_1420a8e60();
                                    if (ns == child->FUN_1420a8e60())
                                    {
                                        cb.Call(i, k);
                                        ++result;
                                    }
                                }
                            }
                            else
                            {
                                const NamespaceSet& nss = prop_name.GetNamespaceSet();
                                const NamespaceSet::TContainer& namespaces = nss.GetNamespaces();
                                const UPInt size = namespaces.GetSize();
                                for(UPInt j = 0; j < size; ++j)
                                {
                                    const Instances::fl::Namespace& ns = *namespaces[j];
                                    if (ns == child->FUN_1420a8e60())
                                    {
                                        cb.Call(i, k);
                                        ++result;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return result;
    }
}}
}}}
}   // namespace f4m_1421876d0

// @f4 0x142187e00
namespace f4m_142187e00 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

template <int N> class RefCountBaseGC {};
template <int N> class RefCountCollector {};

typedef void (*ForEachChildOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Value
{
public:
    Value(const ASString& str) throw();

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value;
    void* pad18;

    void FUN_1420c6890() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, ForEachChildOp op);

class Object
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const;
    char pad08[0x40 - 8];
};

namespace Instances {
namespace fl {

class XML : public Object
{
public:
    ASString Text;      // 0x40
    XML* Parent;        // 0x48
};

class XMLAttr : public XML
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const;

    void* Ns;           // 0x50
    ASString Data;      // 0x58
};

// src: PC_PDB_2019 0x142187e00
void XMLAttr::ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const
{
    XML::ForEachChild_GC(prcc, op);
    if (Parent)
        op(prcc, (const RefCountBaseGC<328>**)&Parent);
    if (Ns)
        op(prcc, (const RefCountBaseGC<328>**)&Ns);
    Value v(Data);
    if ((int)(v.Flags & 0x1f) > 10 && !v.IsWeakRef())
        ForEachChild_GC_Internal(prcc, v, op);
}

}
}
}
}
}
}   // namespace f4m_142187e00
