// src/f4staging/f4blk_142150000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142157070
namespace f4m_142157070 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142157070
namespace Scaleform {
typedef size_t              UPInt;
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
class MemoryHeap : public ListNode<MemoryHeap>
{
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class StringDataPtr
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
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
public:
    unsigned        GetLength() const;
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
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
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
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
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
struct ThunkInfo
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
    void SetSInt32(SInt32 v)
    {
        Release();
        SetKind(kInt);
        value = v;
    }
public:
    ASString AsString() const
    {
        return ASString(value);
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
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
template <typename T>
struct Clean
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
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
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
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
namespace InstanceTraits { namespace fl
{
    class String : public fl::Object
    {
    public:
        static void lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    void String::lengthGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        (ti);(vm);(result);(argc); (argv);
        result.SetSInt32(_this.AsString().GetLength());
    }
}}
}}}
}   // namespace f4m_142157070

// @f4 0x1421570f0
namespace f4m_1421570f0 {
extern void FUN_1420c6890(void *);
extern unsigned long FUN_14211cf90(const char **);
inline unsigned long nextChar(const char *&str) {
  unsigned long c = FUN_14211cf90(&str);
  if (!c)
    --str;
  return c;
}
namespace Scaleform {
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  unsigned GetLength() const;
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *p) {
    pNode = p;
    ++pNode->RefCount;
  }
  ASString(const ASString &rhs) {
    pNode = rhs.pNode;
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *node = pNode;
    if (!--node->RefCount)
      node->ReleaseNode();
  }
};
namespace AS3 {
struct ThunkInfo;
class CheckResult {
public:
  bool Result;
  ~CheckResult() {}
};
class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union Payload {
    double number;
    long integer;
    void *pointers[2];
  } value;
  void Release() {
    unsigned long flags = Flags;
    if (static_cast<int>(flags & 31) > 9) {
      if (static_cast<unsigned char>(flags >> 9) & 1)
        ReleaseWeakRef();
      else
        FUN_1420c6890(this);
    }
  }
  __forceinline void assignInt(long v) {
    Release();
    Flags = (Flags & ~31u) | 2;
    Payload next;
    next.integer = v;
    value = next;
  }
  void SetSInt32(long v);
  CheckResult Convert2Int32(long &) const;

private:
  void ReleaseWeakRef();

public:
  CheckResult Convert2String(ASString &) const;
};
class StringManager {
public:
  ASStringNode *Builtins[65];
  struct Manager {
    char pool[64];
    ASStringNode EmptyStringNode;
  } *pStringManager;
  ASStringNode *empty() const { return &pStringManager->EmptyStringNode; }
};
class VM {
public:
  void *vt;
  bool Initialized, InDestructor, LoadingAbcFile;
  StringManager &StringManagerRef;
};
namespace InstanceTraits {
namespace fl {
class String {
public:
  static void AS3indexOf(const ThunkInfo &, VM &, const Value &, Value &,
                         unsigned, const Value *);
};
// src: PC_PDB_2019 0x1421570f0
void String::AS3indexOf(const ThunkInfo &ti, VM &vm, const Value &_this,
                        Value &result, unsigned argc, const Value *argv) {
  if (!argc) {
    result.assignInt(-1);
    return;
  }
  StringManager &strings = vm.StringManagerRef;
  ASString thisStr(strings.empty());
  if (!_this.Convert2String(thisStr).Result)
    return;
  ASString searchAddRef(strings.empty());
  if (!argv[0].Convert2String(searchAddRef).Result)
    return;
  if (!searchAddRef.GetLength()) {
    result.SetSInt32(0);
    return;
  }
  const char *search = searchAddRef.pNode->pData;
  const char *str = thisStr.pNode->pData;
  long start;
  if (argc > 1) {
    start = 0;
    if (!argv[1].Convert2Int32(start).Result)
      return;
  } else
    start = 0;
  unsigned long first = nextChar(search);
  for (int index = 0;; ++index) {
    unsigned long c = nextChar(str);
    if (!c)
      break;
    if (index >= start && c == first) {
      const char *s1 = str;
      const char *s2 = search;
      unsigned long x, y;
      do {
        x = nextChar(s1);
        y = nextChar(s2);
      } while (x && y && x == y);
      if (!y) {
        result.SetSInt32(index);
        return;
      }
      if (!x) {
        result.SetSInt32(-1);
        return;
      }
    }
  }
  result.assignInt(-1);
}
} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421570f0

// @f4 0x142157340
namespace f4m_142157340 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl {
class __multiple_inheritance Error;
} // namespace fl
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<Error, 1, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl::Error::*DAT_14657d460)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 1 of Error on the this-object and stores the string it returns.  src: PC_PDB_2019 0x142157340
template <>
void ThunkFunc0<Instances::fl::Error, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl::Error* obj = static_cast<Instances::fl::Error*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657d460)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142157340

// @f4 0x142157490
namespace f4m_142157490 {
extern void (*DAT_14657d470)(void* self, void* out);
extern int DAT_14657d478;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl { class Error; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_ASString
{
    UnboxArgV0_ASString(VM& v, Value& res) throw() : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node) {}
    VM* vm;
    Value* result;
    ASString r;
};

// src: PC_PDB_2019 0x142157490
template <>
void ThunkFunc0<Instances::fl::Error, 2, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV0_ASString a(vm, result);
    DAT_14657d470((char*)self + DAT_14657d478, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_142157490

// @f4 0x142157500
namespace f4m_142157500 {
// src: PC_PDB_2019 0x142157500
// Scaleform AS3 thunk for Math method 8 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142157500)(double& result, double a0);
extern MathMethod142157500 DAT_14657d9e0;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 8, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d9e0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142157500

// @f4 0x1421575e0
namespace f4m_1421575e0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class CheckResult { public: bool Result; };
class Value {
public:
    enum KindType { kNumber = 4 };
    union VU {
        VU() {}
        VU(double v) : VNumber(v) {}
        double VNumber;
        struct { void* p1; void* p2; } VS;
    };
    CheckResult Convert2Number(double& result) const;
    void* GetObject() const { return value.VS.p1; }
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
    void SetNumber(double v) {
        SetKind(kNumber);
        value = VU(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    VU value;         // 10
};
}}
}
double FUN_1421ae900();   // Scaleform::GFx::NumberUtil::POSITIVE_INFINITY
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Classes { namespace fl { class Math; } }
template <class T> struct DefArgs1 { DefArgs1(T v) : d0(v) {} T d0; };
template <class R, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<double, double> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<double>& da) : vm(_vm), result(_result), r(FUN_1421ae900()), a0(da.d0) {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }
    ~UnboxArgV1() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;          // 00
    Value& result;   // 08
    double r;        // 10
    double a0;       // 18
};
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*DAT_14657d9f0)(void* self, double& result, double a0);   // Method (member pointer code)
extern "C" int DAT_14657d9f8;                                              // Method (this adjustment)

// src: PC_PDB_2019 0x1421575e0
template <>
void ThunkFunc1<Classes::fl::Math, 9, double, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    void* self = obj.GetObject();
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(FUN_1421ae900()));
    if (!vm.IsException())
        DAT_14657d9f0(static_cast<char*>(self) + DAT_14657d9f8, args.r, args.a0);
}
}   // namespace f4m_1421575e0

// @f4 0x1421576c0
namespace f4m_1421576c0 {
// src: PC_PDB_2019 0x1421576c0
// Scaleform AS3 thunk for Domain method 0 (a no-argument method returning a Domain): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Classes
{
namespace fl
{
struct DomainLink1421576c0
{
};

class Domain : public Object, public DomainLink1421576c0
{
};
}
}

namespace Instances
{
namespace fl
{
class Domain : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Classes::fl::Domain::*DomainMethod1421576c0)(SPtr<Instances::fl::Domain>& result);
extern DomainMethod1421576c0 DAT_14657e250;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Classes::fl::Domain, 0, SPtr<Instances::fl::Domain> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Classes::fl::Domain* obj = reinterpret_cast<Classes::fl::Domain*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Domain> > args(vm, result);
    (obj->*DAT_14657e250)(args.r);
}
}
}
}
}   // namespace f4m_1421576c0

// @f4 0x142157770
namespace f4m_142157770 {
// src: PC_PDB_2019 0x142157770
// Scaleform AS3 thunk for Math method 10 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142157770)(double& result, double a0);
extern MathMethod142157770 DAT_14657da00;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 10, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657da00)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142157770

// @f4 0x142157850
namespace f4m_142157850 {
// src: PC_PDB_2019 0x142157850
// Scaleform AS3 thunk for Math method 11 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142157850)(double& result, double a0);
extern MathMethod142157850 DAT_14657da10;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 11, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657da10)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142157850

// @f4 0x142157930
namespace f4m_142157930 {
// src: PC_PDB_2019 0x142157930
// Scaleform AS3 thunk for XML method 0 (a no-argument method returning a Object): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Classes
{
namespace fl
{
struct XMLLink142157930
{
};

class XML : public Object, public XMLLink142157930
{
};
}
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Classes::fl::XML::*XMLMethod142157930)(SPtr<Instances::fl::Object>& result);
extern XMLMethod142157930 DAT_14657def0;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Classes::fl::XML, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Classes::fl::XML* obj = reinterpret_cast<Classes::fl::XML*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*DAT_14657def0)(args.r);
}
}
}
}
}   // namespace f4m_142157930

// @f4 0x1421579e0
namespace f4m_1421579e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1421579e0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;              // +0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    ~ASString() { ASStringNode* p = pNode; if (--p->RefCount == 0) p->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class
{
public:
    Object& GetPrototype();
};
namespace Classes { namespace fl { class String : public Class {}; } }

class Value
{
public:
    enum { kString = 10, kObject = 12, kVTableInd = 15 };
    enum KindType { kObjectK = 12, kVTableIndK = 15 };
    int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { KindType k = (KindType)GetKind(); return k >= kObjectK && k <= kVTableIndK; }
    bool IsString() const { return GetKind() == kString; }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& v);
    void Assign(const Value& v);
    unsigned int Flags;      // +0x00
    void* Bonus;             // +0x08
    Object* pObject;         // +0x10
    void* pad18;
};

class StringManager
{
public:
    const ASString& GetEmptyString() const { return EmptyString; }
    ASString EmptyString;    // +0x00
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eInvokeOnIncompatibleObjectError = 1058 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    Classes::fl::String& GetClassString() const;
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    virtual ~VM();
    char pad08[8];
    StringManager* pStringManager;   // +0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void valueOfProto_1421579e0(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void String::valueOfProto_1421579e0(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassString().GetPrototype())
    {
        result.Assign(vm.GetStringManager().GetEmptyString());
        return;
    }
    if (!_this.IsString())
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

} }

} } }
}   // namespace f4m_1421579e0

// @f4 0x142157ab0
namespace f4m_142157ab0 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl {
class __multiple_inheritance RegExp;
} // namespace fl
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<RegExp, 0, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl::RegExp::*DAT_14657dbc0)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 0 of RegExp on the this-object and stores the string it returns.  src: PC_PDB_2019 0x142157ab0
template <>
void ThunkFunc0<Instances::fl::RegExp, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl::RegExp* obj = static_cast<Instances::fl::RegExp*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657dbc0)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142157ab0

// @f4 0x142157c20
namespace f4m_142157c20 {
// src: PC_PDB_2019 0x142157c20
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;              // +0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    ~ASString() { ASStringNode* p = pNode; if (--p->RefCount == 0) p->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class
{
public:
    Object& GetPrototype();
};
namespace Classes { namespace fl { class String : public Class {}; } }

class Value
{
public:
    enum { kString = 10, kObject = 12, kVTableInd = 15 };
    enum KindType { kObjectK = 12, kVTableIndK = 15 };
    int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { KindType k = (KindType)GetKind(); return k >= kObjectK && k <= kVTableIndK; }
    bool IsString() const { return GetKind() == kString; }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& v);
    void Assign(const Value& v);
    unsigned int Flags;      // +0x00
    void* Bonus;             // +0x08
    Object* pObject;         // +0x10
    void* pad18;
};

class StringManager
{
public:
    const ASString& GetEmptyString() const { return EmptyString; }
    ASString EmptyString;    // +0x00
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eInvokeOnIncompatibleObjectError = 1058 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    Classes::fl::String& GetClassString() const;
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    virtual ~VM();
    char pad08[8];
    StringManager* pStringManager;   // +0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void String::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassString().GetPrototype())
    {
        result.Assign(vm.GetStringManager().GetEmptyString());
        return;
    }
    if (!_this.IsString())
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

} }

} } }
}   // namespace f4m_142157c20

// @f4 0x142157cf0
namespace f4m_142157cf0 {
// src: PC_PDB_2019 0x142157cf0
// Scaleform AS3 thunk for Math method 12 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142157cf0)(double& result, double a0);
extern MathMethod142157cf0 DAT_14657da20;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 12, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657da20)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142157cf0

// @f4 0x142157ed0
namespace f4m_142157ed0 {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    void ReleaseNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pNode) : pNode(pNode)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    ASStringNode* pNode;
};

namespace AS3
{

struct ThunkInfo;
class VM;
class Object;
class Class;
class Traits;

class XMLSupport
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual Traits* GetITraitsXML() const;
};

class Traits
{
public:
    Class& GetConstructor() const;
};

class Class
{
public:
    Object& GetPrototype();
};

class Object
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual bool HasOwnProperty(const ASString& name);
};

class Value
{
public:
    bool IsObject() const
    {
        unsigned int k = Flags & 0x1fu;
        return k >= 12u && k <= 15u;
    }

    bool IsString() const
    {
        return (Flags & 0x1fu) == 10u;
    }

    Object* GetObject() const { return value.VObj; }
    ASStringNode* GetStringNode() const { return value.VStr; }

    void SetBool(bool v);

    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    union
    {
        Object* VObj;
        ASStringNode* VStr;
    } value;
};

bool IsXMLObject(Object* obj);

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1004,
        eXMLIllegalPrefixPublicNamespace = 1508
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        uint32_t unk04;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    XMLSupport* pXMLSupport;
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    static void AS3hasOwnProperty(
        const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML
{
public:
    static void HasOwnPropertyProto(
        const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};
}
}

}
}
}

Scaleform::GFx::AS3::Class* FUN_1420a3b70(Scaleform::GFx::AS3::Traits* pTraits);
void FUN_1420d83e0(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::VM::Error& err);

// src: PC_PDB_2019 0x142157ed0
void Scaleform::GFx::AS3::InstanceTraits::fl::XML::HasOwnPropertyProto(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject()) {
        Class* pCtor = FUN_1420a3b70(vm.pXMLSupport->GetITraitsXML());
        if (_this.GetObject() == &pCtor->GetPrototype()) {
            Instances::fl::Object::AS3hasOwnProperty(ti, vm, _this, result, argc, argv);
            return;
        }
    }

    if (_this.IsObject() && IsXMLObject(_this.GetObject())) {
        Object* pObj = _this.GetObject();
        if (argc >= 1 && argv[0].IsString()) {
            ASString sName(argv[0].GetStringNode());
            result.SetBool(pObj->HasOwnProperty(sName));
        } else {
            FUN_1420d83e0(vm, VM::Error(VM::eXMLIllegalPrefixPublicNamespace, vm));
        }
    } else {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, vm));
    }
}
}   // namespace f4m_142157ed0
