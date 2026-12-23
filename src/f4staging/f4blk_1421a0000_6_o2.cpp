// src/f4staging/f4blk_1421a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421a6020
namespace f4m_1421a6020 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
class SparseArray { public: void Resize(uint64_t); };
}}}}
struct ArrayOwner { unsigned char unknown[0x40]; Scaleform::GFx::AS3::Impl::SparseArray array; };

void FUN_1421a6020(ArrayOwner* self, void*, unsigned count)
{
    self->array.Resize(count);
}
}   // namespace f4m_1421a6020

// @f4 0x1421a64f0
namespace f4m_1421a64f0 {
struct RefCounted_1421a64f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421a64f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421a64f0* target;   
};

void FUN_1421aca00(RefCounted_1421a64f0* object);

void FUN_1421a64f0(Owner_1421a64f0* owner, RefCounted_1421a64f0** slot)
{
    RefCounted_1421a64f0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421a64f0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1421a64f0

// @f4 0x1421a6550
namespace f4m_1421a6550 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a6550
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
struct ASStringNode
{
};
class ASString;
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
namespace ClassTraits
{
    class Traits;
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl FUN_1421ae900();
    GFx::Double __cdecl FUN_1421ae8c0();
}
}}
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
public:
    void DoNotCheck() const
    {
    }
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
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
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        value = v;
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
    CheckResult ToNumberValue();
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
enum Boolean3 { undefined3, true3, false3 };
CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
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
class Object : public GASRefCountBase
{
};
class Class : public Object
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
namespace Classes { namespace fl
{
    class Math : public Class
    {
    public:
        void max(Value& result, unsigned argc, const Value* const argv);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl
{
    void Math::max(Value& result, unsigned argc, const Value* const argv)
    {
        if (argc > 0)
        {
            Boolean3 lt;
            result = argv[0];
            for(unsigned  i = 1; i < argc; ++i)
            {
                const Value& v = argv[i];
                if (!AbstractLessThan(lt, v, result))
                    return;
                if (lt == undefined3)
                    return result.SetNumber(NumberUtil::FUN_1421ae900());
                else if (lt == false3)
                    result = v;
            }
            result.ToNumberValue().DoNotCheck();
        }
        else
            result.SetNumber(NumberUtil::FUN_1421ae8c0());
    }
}}
}}}
}   // namespace f4m_1421a6550

// @f4 0x1421a6690
namespace f4m_1421a6690 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142175250();

void FUN_1421a6690(void)
{
    FUN_142175250();
    return;
}
}   // namespace f4m_1421a6690

// @f4 0x1421a66a0
namespace f4m_1421a66a0 {
int FUN_142192b60(void* self);
void FUN_1421a40e0(void*,void*,double,double);

void FUN_1421a66a0(void* self, double a, double b)
{
    int count = FUN_142192b60(self);
    FUN_1421a40e0(self, (void*)3, b, (double)count);
}
}   // namespace f4m_1421a66a0

// @f4 0x1421a66e0
namespace f4m_1421a66e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern double DAT_142c68010;

double FUN_142937ac2(double value, double modulus);

class Date
{
public:
    void FUN_1421a66e0(double& result);

    uint8_t unknown000[0x48];
    double unknown048;
};

void Date::FUN_1421a66e0(double& result)
{
    double value = unknown048;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0xfffffffffffffULL) != 0)
    {
        result = value;
        return;
    }
    value = FUN_142937ac2(value, DAT_142c68010);
    if (0.0 > value)
        value += DAT_142c68010;
    result = value;
}
}   // namespace f4m_1421a66e0

// @f4 0x1421a6750
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a6750 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a6750(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(3), value, 0.0);
}
}   // namespace f4m_1421a6750
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a6760
namespace f4m_1421a6760 {
// src: PC_PDB_2019 0x1421a6760 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (POSITIVE_INFINITY)
        class NumberUtil
        {
        public:
            static double POSITIVE_INFINITY();
        };

        double FUN_1421ae900();   // NumberUtil::NaN (src: PDB 1.10.155; the map gives this address another name)

        namespace AS3
        {
            // src: PDB 1.10.155 (enum values)
            enum Boolean3
            {
                undefined3 = 0,
                true3 = 1,
                false3 = 2
            };

            // src: PDB 1.10.155 (member, constructors, destructor, conversion, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, release helpers, Assign, operator=, SetNumber, ToNumberValue)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1fu) | kind; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                CheckResult ToNumberValue();

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown008[0x8];
                VU value;

            private:
                void ReleaseWeakRef();
            };

            CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

            namespace Classes
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (min)
                    class Math
                    {
                    public:
                        void min(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void Math::min(Value& result, unsigned int argc, const Value* const argv)
                    {
                        // no arguments give +Infinity; any pair that does not compare gives NaN
                        if (argc > 0)
                        {
                            Boolean3 lt;
                            result = argv[0];
                            for (unsigned int i = 1; i < argc; ++i)
                            {
                                const Value& item = argv[i];
                                if (!AbstractLessThan(lt, result, item))
                                {
                                    return;
                                }
                                if (lt == undefined3)
                                {
                                    return result.SetNumber(FUN_1421ae900());
                                }
                                else if (lt == false3)
                                {
                                    result = item;
                                }
                            }
                            result.ToNumberValue().DoNotCheck();
                        }
                        else
                        {
                            result.SetNumber(NumberUtil::POSITIVE_INFINITY());
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a6760

// @f4 0x1421a68a0
namespace f4m_1421a68a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421752f0();

void FUN_1421a68a0(void)
{
    FUN_1421752f0();
    return;
}
}   // namespace f4m_1421a68a0

// @f4 0x1421a68b0
namespace f4m_1421a68b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Value;

class Date
{
public:
    int GetLocalTZA(void) const;
    enum TimeEntry;
    void applyTimeArg(TimeEntry entry, double first, double second);
    void FUN_1421a68b0(const Value& result, double value);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::FUN_1421a68b0(const Value& result, double value)
{
    int localTZA = GetLocalTZA();
    applyTimeArg(TimeEntry(1), value, static_cast<double>(localTZA));
}
}   // namespace f4m_1421a68b0

// @f4 0x1421a68f0
namespace f4m_1421a68f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142175790();

void FUN_1421a68f0(void)
{
    FUN_142175790();
    return;
}
}   // namespace f4m_1421a68f0

// @f4 0x1421a6900
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a6900 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a6900(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(1), value, 0.0);
}
}   // namespace f4m_1421a6900
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a6910
namespace f4m_1421a6910 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421753a0();

void FUN_1421a6910(void)
{
    FUN_1421753a0();
    return;
}
}   // namespace f4m_1421a6910

// @f4 0x1421a6920
namespace f4m_1421a6920 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Value;

namespace Instances
{
namespace fl
{

enum DateEntry
{
    DateEntry_Month = 1
};

struct Date
{
    int GetLocalTZA() const;
    void applyDateArg(DateEntry entry, double value, double localTZA);
    void monthSet(Value const& result, double value);
};

}
}
}
}
}

int FUN_142192b60(void* obj);
void FUN_1421a3ec0(void* obj, int entry, double value, double localTZA);

// src: PC_PDB_2019 0x1421a6920
void Scaleform::GFx::AS3::Instances::fl::Date::monthSet(Scaleform::GFx::AS3::Value const& result, double value)
{
    int localTZA = FUN_142192b60(this);
    FUN_1421a3ec0(this, 1, value, static_cast<double>(localTZA));
}
}   // namespace f4m_1421a6920

// @f4 0x1421a6960
namespace f4m_1421a6960 {
// src: PC_PDB_2019 0x1421a6960

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int MonthFromTime(double time);

    void monthUTCGet(double& result);
};

void Date::monthUTCGet(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : MonthFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a6960

// @f4 0x1421a69c0
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a69c0 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a69c0(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::DateEntry>(1), value, 0.0);
}
}   // namespace f4m_1421a69c0
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a69d0
namespace f4m_1421a69d0 {
struct Record_1421a69d0 { unsigned char unknown[0x60]; unsigned flags; };

void FUN_1421a69d0(const Record_1421a69d0* self, unsigned char* result)
{
    *result = (self->flags & 0x2u) != 0;
}
}   // namespace f4m_1421a69d0

// @f4 0x1421a6b40
namespace f4m_1421a6b40 {
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142ec1910[];
extern "C" char DAT_142dd7fec[];
extern "C" char DAT_142ce3220[];
extern "C" char DAT_142ce0210[];
extern "C" char DAT_142c7b718[];

namespace Scaleform {
namespace GFx {

class ASString {
public:
    const char* m_data;
    void Append(const char* text, unsigned __int64 length);
};

namespace AS3 {
namespace Instances {
namespace fl {

class Object {
public:
    char m_unknown[0x58];
    bool IsGlobal;
    char m_pad[7];
    unsigned int OptionFlags;
};

class RegExp : public Object {
};

// src: PC_PDB_2019 0x1421a6b40
ASString* FUN_1421a6b40(RegExp* self, ASString* result) {
    char* owner = *(char**)((char*)self + 0x28);
    char* holder = *(char**)(owner + 0x80);
    char* table = *(char**)(holder + 0x10);
    char* data = *(char**)(table + 0x208) + 0x40;
    result->m_data = data;
    ++*(int*)(data + 0x18);

    const char* text = self->IsGlobal ? DAT_142ec1910 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    text = (self->OptionFlags & 1) ? DAT_142dd7fec : DAT_142c4bb83;
    result->Append(text, strlen(text));

    unsigned char low = (unsigned char)(self->OptionFlags >> 1);
    text = (low & 1) ? DAT_142ce3220 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 2);
    text = (low & 1) ? DAT_142ce0210 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 3);
    text = (low & 1) ? DAT_142c7b718 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    return result;
}

}}}}}
}   // namespace f4m_1421a6b40

// @f4 0x1421a6c90
namespace f4m_1421a6c90 {
namespace Scaleform {

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}
};

namespace GFx {
namespace AS3 {

class VMAppDomain;

template <int Stat>
class RefCountBaseGC {
public:
    void* vftable;
    uint64_t pad08[3];
    mutable uint32_t RefCount;

    void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr<T>& operator=(T* p) {
        if (pObject != p) {
            Release();
            pObject = p;
        }
        return *this;
    }

    SPtr<T>& Pick(Pickable<T> p) {
        if (p.pV != pObject) {
            Release();
            pObject = p.pV;
        }
        return *this;
    }
};

namespace Instances {
namespace fl {
class Domain;
}
}

namespace InstanceTraits {
namespace fl {
class Domain {
public:
    static Pickable<Instances::fl::Domain> MakeInstance(Domain& t);
};
}
}

namespace Instances {
namespace fl {

class Domain : public RefCountBaseGC<328> {
public:
    InstanceTraits::fl::Domain* pTraits;
    uint64_t pad30[2];
    SPtr<VMAppDomain> VMDomain;

    void parentDomainGet(SPtr<Domain>& result);
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

Scaleform::GFx::AS3::VMAppDomain* FUN_1420aa300(Scaleform::GFx::AS3::VMAppDomain* domain);

// src: PC_PDB_2019 0x1421a6c90
void Scaleform::GFx::AS3::Instances::fl::Domain::parentDomainGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>& result) {
    VMAppDomain* parent = FUN_1420aa300(VMDomain.pObject);
    if (!parent) {
        result = 0;
        return;
    }

    result.Pick(InstanceTraits::fl::Domain::MakeInstance(*pTraits));
    result.pObject->VMDomain.SetPtr(parent);
}
}   // namespace f4m_1421a6c90

// @f4 0x1421a6ed0
namespace f4m_1421a6ed0 {
namespace Scaleform { namespace GFx {

// Reference counted string node behind ASString. // src: PDB 1.10.155
class ASStringNode
{
public:
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1c
    unsigned int Size;          // 0x20

    void ReleaseNode();
};

// Constant string node holder. // src: PDB 1.10.155
class ASStringNodeHolder
{
public:
    ASStringNode* pNode;
};

// 8 byte string handle. // src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;
};

namespace NumberUtil {
    double POSITIVE_INFINITY();
    double StringToInt(const char* pstr, unsigned long size, long radix, unsigned long* pOffset);
}

namespace AS3 {

// Outcome of a value conversion. // src: PDB 1.10.155
class CheckResult
{
public:
    bool Result;

    CheckResult() : Result(false) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;
class Traits;

// 65 builtin strings, index 16 holds the empty string. // src: PDB 1.10.155
class StringManager
{
public:
    ASStringNodeHolder Builtins[65];
};

// Script virtual machine. // src: PDB 1.10.155
class VM
{
public:
    void* __vftable;                        // 0x00
    bool Initialized;                       // 0x08
    bool InDestructor;                      // 0x09
    bool LoadingAbcFile;                    // 0x0a
    char gap_0b[5];
    StringManager* StringManagerRef;        // 0x10
};

// Traits every object points at, pVM sits at 0x80. // src: reasoned
class Traits
{
public:
    char gap_00[0x80];
    VM* pVM;                                // 0x80
};

template<class T>
class SPtr
{
public:
    T* pObject;
};

// AS3 value: 32 bytes, type tag, weak reference and the payload. // src: PDB 1.10.155
class Value
{
public:
    union Extra
    {
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* VObject;
        Scaleform::GFx::ASStringNode* VStr;
    };

    union V2U
    {
        void* VObject;
        const void* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        double VNumber;
        VStruct VS;
    };

    unsigned int Flags;     // 0x00
    Extra Bonus;            // 0x08
    VU value;               // 0x10

    Value();
    Value(double number);

    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    CheckResult Convert2Int32(long& value) const;
    void Assign(const Value& other);
};

// Value::ReleaseWeakRef // src: PC_PDB_2019 0x1420c6b30
void FUN_1420c6b30(Value* pValue);

// Value::ReleaseInternal // src: PC_PDB_2019 0x1420c6890
void FUN_1420c6890(Value* pValue);

inline Value::Value() : Flags(0)
{
    Bonus.pWeakProxy = nullptr;
    value.VS._1.VObject = nullptr;
    value.VS._2.VObject = nullptr;
}

inline Value::Value(double number) : Flags(4)
{
    Bonus.pWeakProxy = nullptr;
    value.VNumber = number;
}

namespace Instances { namespace fl {

// The ActionScript global object. // src: PDB 1.10.155
class GlobalObjectCPP
{
public:
    char gap_00[0x28];
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Traits> pTraits;   // 0x28

    void parseInt(Value& result, unsigned int argc, Value const* const argv);
};

}}

}}}

// src: PC_PDB_2019 0x1421a6ed0
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseInt(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    Scaleform::GFx::AS3::Value const* const argv)
{
    unsigned long offset;
    ASString str;
    str.pNode = this->pTraits.pObject->pVM->StringManagerRef->Builtins[16].pNode;
    ++str.pNode->RefCount;

    if (argc < 1 || argv->Convert2String(str).Result)
    {
        long radix = 0;
        unsigned int size = str.pNode->Size;
        offset = 0;

        if (size == 0)
        {
            Value number(NumberUtil::POSITIVE_INFINITY());
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    FUN_1420c6b30(&number);
                else
                    FUN_1420c6890(&number);
            }
        }
        else if (argc < 2 || argv[1].Convert2Int32(radix).Result)
        {
            const char* pText = str.pNode->pData;
            Value number(NumberUtil::StringToInt(pText, size, radix, &offset));
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    FUN_1420c6b30(&number);
                else
                    FUN_1420c6890(&number);
            }
        }
    }

    Scaleform::GFx::ASStringNode* pNode = str.pNode;
    if (--pNode->RefCount == 0)
        pNode->ReleaseNode();
}
}   // namespace f4m_1421a6ed0
