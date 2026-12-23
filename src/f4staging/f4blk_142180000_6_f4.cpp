// src/f4staging/f4blk_142180000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x142186330
namespace f4m_142186330 {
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
class VMAbcFile;
class Traits;
class Class;
class Value;
class CallFrame;
class Object;

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
class GlobalObjectScript;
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
Value* FUN_142065d50(Value* self, Object* v);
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
    Value(Object* v) {
        FUN_142065d50(this, v);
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

class VMAbcFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class CheckResult {
public:
    operator bool() const { return Result; }
    bool Result;
};

namespace Abc { class HasTraits; class ScriptInfo; }

class Traits {
    friend class Instances::fl::GlobalObjectScript;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& obj) const;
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
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMAbcFile* pFile;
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

    __forceinline CallFrame(
        const Value& invoker,
        VM& vm,
        VMAbcFile& file,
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

    __forceinline void InitStackAndNamespace(VM& vm) {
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
    friend class Instances::fl::GlobalObjectScript;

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
    VMAbcFile* pFile;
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

namespace Abc {
class HasTraits {
public:
    uint64_t HasTraitsData[3];
};
class ScriptInfo : public HasTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    int32_t MethodInfoInd;
};
}  // namespace Abc

namespace InstanceTraits {
class CTraits : public Traits {
public:
    uint64_t CTraitsData[4];
};
namespace fl {
class GlobalObjectScript : public CTraits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ScriptInfo& GetScript() const { return *pScript; }
    CheckResult SetupSlots(Object& obj) const { return SetupSlotValues(*pFile, *pScript, obj); }

    VMAbcFile* pFile;
    const Abc::ScriptInfo* pScript;
};
}  // namespace fl
}  // namespace InstanceTraits

namespace Instances {
namespace fl {
class GlobalObject : public Object {
};
class GlobalObjectScript : public GlobalObject {
public:
    virtual void Execute();

    bool Initialized;
};
}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142186330
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::Execute() {
    if (Initialized)
        return;
    InstanceTraits::fl::GlobalObjectScript& itr = static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits());
    if (!itr.SetupSlotValues(itr.GetFile(), itr.GetScript(), *this))
        return;
    InstanceTraits::fl::GlobalObjectScript& tr = static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits());
    VM& vm = tr.GetVM();
    VMAbcFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(tr.GetScript().GetMethodInfoInd()).GetMethodBodyInfoInd();

    {
    Value _this_val;
    const Value& _this = *FUN_142065d50(&_this_val, this);
    Value invoker_val;
    const Value& invoker = *FUN_142065d50(&invoker_val, this);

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
    if (!GetTraits().GetVM().IsException())
        Initialized = true;
}
}   // namespace f4m_142186330

// @f4 0x142186a70
namespace f4m_142186a70 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142186a70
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
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class SysAllocBase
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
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
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
{
public:
    const Value& GetName() const
    {
        return Name;
    }
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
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
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    public:
        bool Matches(const Multiname& prop_name) const;
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLAttr : public XML
    {
    };
    class XMLElement : public XML
    {
    public:
        bool FindAttr(const Multiname& prop_name, UPInt& i) const;
        XMLAttr*    GetAttr(UPInt i) const { return Attrs[i]; }
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    bool XMLElement::FindAttr(const Multiname& prop_name, UPInt& i) const
    {
        if (prop_name.GetName().IsString())
        {
            const ASString name = prop_name.GetName().AsString();
            const UPInt size = Attrs.GetSize();
            for (i = 0; i < size; ++i)
            {
                XMLAttr* attr = GetAttr(i);
                if (attr->Matches(prop_name))
                    return true;
            }
        }
        return false;
    }
}}
}}}
}   // namespace f4m_142186a70

// @f4 0x142186c20
namespace f4m_142186c20 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int RefCount;           // 0x18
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

class Multiname;

namespace Instances {
namespace fl {

class XML
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int GetKind() const;                          // slot 26 (0xd0)
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement;
}
}

class Value
{
public:
    unsigned long Flags;
    void* Bonus;
    ASStringNode* pStringNode;       // 0x20 in Multiname
};

class Multiname
{
public:
    int Kind;                         // 0x00
    char pad04[4];
    void* Obj;                        // 0x08
    Value Name;                       // 0x10
};

namespace Instances {
namespace fl {

class XMLElement : public XML
{
public:
    bool FindChild(const Multiname& prop_name, unsigned __int64& i) const;

    char pad08[0x88 - 8];
    XML** ChildrenData;               // 0x88
    unsigned __int64 ChildrenSize;    // 0x90
};

// src: PC_PDB_2019 0x142186c20
bool XMLElement::FindChild(const Multiname& prop_name, unsigned __int64& i) const
{
    if ((prop_name.Name.Flags & 0x1f) == 10)
    {
        ASString name(prop_name.Name.pStringNode);
        unsigned __int64 size = ChildrenSize;
        for (i = 0; i < size; ++i)
        {
            XML* child = ChildrenData[i];
            if (child->GetKind() == 1 && child->Matches(prop_name))
                return true;
        }
    }
    return false;
}

}
}
}
}
}
}   // namespace f4m_142186c20

// @f4 0x142186ce0
namespace f4m_142186ce0 {
namespace Scaleform {
template<class K, class V, class Hash> struct HashNode {
    K First;
    V Second;
};

template<class K, class V, class Hash, int Stat> class HashLH {
    typedef HashNode<K, V, Hash> Node;
    struct Entry {
        intptr_t NextInChain;
        size_t HashValue;
        Node Data;
    };
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;

    intptr_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        const size_t bucket = Hash()(key) & pTable->SizeMask;
        intptr_t index = bucket;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain != -2 && entry->HashValue == bucket) {
            for (;;) {
                if (entry->HashValue == bucket && entry->Data.First == key)
                    return index;
                index = entry->NextInChain;
                if (index == -1)
                    break;
                entry = &pTable->Entries[index];
            }
        }
        return -1;
    }
public:
    const V* Get(const K& key) const {
        const intptr_t index = findIndexAlt(key);
        const Node* node = index < 0 ? 0 : &pTable->Entries[index].Data;
        return node ? &node->Second : 0;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
};
class ASConstString {
protected:
    ASStringNode* pNode;
public:
    unsigned GetHashCode() const { return pNode->HashFlags & 0xffffff; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {
public:
    ASString(const ASString& other) : ASConstString(other) { ++pNode->RefCount; }
    ~ASString() { if (--pNode->RefCount == 0) pNode->ReleaseNode(); }
};

namespace AS3 {
class Value {
    unsigned long Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct VU { uintptr_t first, second; } value;
};
class GASRefCountBase { unsigned char collectorState[40]; };
class Traits;
class Object : public GASRefCountBase {
    struct DynAttrsKey {
        bool DontEnum;
        ASString Name;
        DynAttrsKey(const ASString& name) : DontEnum(false), Name(name) {}
        bool operator==(const DynAttrsKey& key) const { return Name == key.Name; }
        struct HashFunctor {
            size_t operator()(const DynAttrsKey& key) const { return key.Name.GetHashCode(); }
        };
    };
    Traits* pTraits;
    HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2> DynAttrs;
    struct UserDataHolder* pUserDataHolder;
public:
    const Value* FindDynamicSlot(const ASString& name) const;
};

// src: PC_PDB_2019 0x142186ce0
const Value* Object::FindDynamicSlot(const ASString& name) const {
    return DynAttrs.Get(DynAttrsKey(name));
}
}}}
}   // namespace f4m_142186ce0

// @f4 0x142186d90
namespace f4m_142186d90 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLElement;
}
} // namespace Instances

class Object {
public:
  virtual ~Object();
  char gcHeader[0x18];
  unsigned RefCount;
};
extern void FUN_1420c6790(Object *);
class Value {
public:
  unsigned Flags;
  void *pWeakProxy;
  void *payload[2];
  Value() : Flags(0), pWeakProxy(0) {}
  explicit Value(Object *);
};
extern void FUN_142065d50(Value *, Object *);
inline Value::Value(Object *object) { FUN_142065d50(this, object); }
class PropRef {
  size_t taggedSlot;
  size_t index;
  Value receiver;

public:
  PropRef() : taggedSlot(0), index(0) {}
  PropRef(Object *owner, Object *slot)
      : taggedSlot(reinterpret_cast<size_t>(slot) | 2), receiver(owner) {}
};
class Multiname {
public:
  unsigned Kind;
  char namespaceState[12];
  Value Name;
  bool IsAttr() const { return static_cast<unsigned char>(Kind >> 3) & 1; }
};

namespace Instances {
namespace fl {
class XML : public Object {
public:
  bool Matches(const Multiname &) const;
};
class XMLElement : public XML {
public:
  class CallBack {
  public:
    virtual ~CallBack() {}
    virtual bool Call(size_t index) = 0;
    XMLElement *element;
    XML *first;
    void release() {
      XML *object = first;
      if (object && !(reinterpret_cast<size_t>(object) & 1) &&
          (object->RefCount & 0x3fffff)) {
        --object->RefCount;
        FUN_1420c6790(object);
      }
    }
  };
  char xmlState[0x70 - sizeof(XML)];
  struct AttributePtr {
    XML *pObject;
    XML *operator->() const { return pObject; }
  };
  AttributePtr *attributes;
  size_t attributeCount;

  unsigned long ForEachChild(const Multiname &, CallBack &);
  unsigned long ForEachAttr(const Multiname &name, CallBack &cb) {
    unsigned long count = 0;
    if ((name.Name.Flags & 31) == 10) {
      size_t limit = attributeCount;
      for (size_t i = 0; i < limit; ++i) {
        if (attributes[i]->Matches(name)) {
          ++count;
          if (!cb.Call(i))
            break;
        }
      }
    }
    return count;
  }

protected:
  virtual PropRef FindDynamicSlot(const Multiname &);
};
class AttrGetFirst : public XMLElement::CallBack {
public:
  explicit AttrGetFirst(XMLElement *owner) {
    element = owner;
    first = 0;
  }
  virtual ~AttrGetFirst() { release(); }
  virtual bool Call(size_t);
};
class ChildGetFirst : public XMLElement::CallBack {
public:
  explicit ChildGetFirst(XMLElement *owner) {
    element = owner;
    first = 0;
  }
  virtual ~ChildGetFirst() { release(); }
  virtual bool Call(size_t);
};
// src: community symbol map 0x142186d90
PropRef XMLElement::FindDynamicSlot(const Multiname &name) {
  if (name.IsAttr()) {
    AttrGetFirst attr(this);
    if (ForEachAttr(name, attr))
      return PropRef(this, attr.first);
    return PropRef();
  }
  ChildGetFirst child(this);
  if (ForEachChild(name, child))
    return PropRef(this, child.first);
  return PropRef();
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142186d90

// @f4 0x142186fb0
namespace f4m_142186fb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142186fb0
typedef __int64 ptrdiff_t;
extern "C" int strcmp(const char* a, const char* b);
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
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
};
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class SysAllocBase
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
    const MemoryHeap* pHeap;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    typedef T                                                   ValueType;
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
private:
    ValueType DefaultValue;
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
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
class HashsetNodeEntry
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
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
template<class C>
class Ptr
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
    bool        operator == (const char* str) const
    {
        return SFstrcmp(pNode->pData, str) == 0;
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
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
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
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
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
        class GlobalObject;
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
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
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
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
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
class Multiname
{
};
class PropRef
{
};
enum BuiltinTraitsType
{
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
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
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
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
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
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        const Value& GetPrefix() const      { return Prefix; }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances {
    namespace fl
    {
        class QName;
    }
}
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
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
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    Instances::fl::Namespace& GetXMLNamespace() const
    {
        return *XMLNamespace;
    }
private:
    class GCGuard
    {
    };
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
        XML* GetParent() const { return Parent; }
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
        virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    Namespace* XMLElement::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const
    {
        Namespace* result = 0;
        const SPtr<Namespace>* r = 0;
        const UPInt nsize = Namespaces.GetSize();
        for (UPInt i = 0; i < nsize; ++i)
        {
            const Namespace& ns = *Namespaces[i];
            const Value& pref = ns.GetPrefix();
            if (pref.IsString() && pref.AsString() == prefix)
            {
                r = &Namespaces[i];
                break;
            }
        }
        if (r)
            result = *r;
        else
            result = XML::FindNamespaceByPrefix(prefix, lp);
        return result;
    }
}}
namespace Instances { namespace fl
{
// @f4-second-body 0x142186f50
    Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const
    {
        if (GetParent() != lp)
            return GetParent()->FindNamespaceByPrefix(prefix, lp);
        if (prefix == "xml")
            return &GetVM().GetXMLNamespace();
        return 0;
    }
}}
}}}
}   // namespace f4m_142186fb0
