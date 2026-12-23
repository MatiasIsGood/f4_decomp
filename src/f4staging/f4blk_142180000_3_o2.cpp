// src/f4staging/f4blk_142180000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142183030
namespace f4m_142183030 {
namespace Scaleform {

namespace UTF8Util {

// Returns the next UTF-8 character and advances the buffer past it.
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

// Same as DecodeNextChar_Advance0, but leaves the buffer on the terminating
// zero character instead of stepping over it.
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}

}  // namespace UTF8Util

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    unsigned    Size;
    unsigned    HashFlags;
    int         RefCount;
};

class ASString;

class ASConstString
{
protected:
    ASStringNode* pNode;

public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) {}

    const char* ToCStr() const { return pNode->pData; }

    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
    bool operator != (const ASConstString& str) const { return pNode != str.pNode; }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    bool operator == (const ASString& str) const { return pNode == str.pNode; }
    bool operator != (const ASString& str) const { return pNode != str.pNode; }
};

namespace AS3 {
namespace InstanceTraits {
namespace fl {

class String
{
public:
    static long Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r);
};

// src: PC_PDB_2019 0x142183030
long String::Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r)
{
    long result = 0;

    if (l == r)
        return 0;

    const char* l_str = l.ToCStr();
    const char* r_str = r.ToCStr();

    // Character by character, since the difference in character values is
    // part of the result.
    unsigned long l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
    unsigned long r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);

    while (!result && l_char && r_char)
    {
        result = r_char - l_char;

        if (!result)
        {
            l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
            r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);
        }
    }

    if (!result && l_char != r_char)
    {
        // Equal so far, but one of the strings ended here.
        if (r_char == 0)
            result = -1;
        else
            result = 1;
    }

    return result;
}

}  // namespace fl
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142183030

// @f4 0x142183180
namespace f4m_142183180 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142183180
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
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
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
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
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
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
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
    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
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
    bool Convert2Boolean() const;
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
class HasCode : public HasTraits
{
};
}}}}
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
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
namespace Classes { namespace fl
{
    class Boolean : public Class
    {
    public:
        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl
{
    void Boolean::Construct(Value& result, unsigned argc, const Value* argv, bool )
    {
        if (argc > 0)
            result.SetBool(argv[0].Convert2Boolean());
        else
            result.SetBool(false);
    }
}}
}}}
}   // namespace f4m_142183180

// @f4 0x142183220
namespace f4m_142183220 {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421aca00; reference count layout inferred from its callers.
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode();
};

// src: reasoned name for the string handle owned by VM::Error.
class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            node->ReleaseNode();
        }
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 0x14205fb80
class VM
{
public:
    // src: reasoned name for rejecting arguments to the Function constructor.
    enum ErrorID {
        FunctionConstructorArgumentsError = 0x42a
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID Id;
        ASString Message;
    };
};

extern "C" void FUN_1420d8750(VM* vm, const VM::Error& error);

// src: reasoned partial layout through the owning virtual machine.
class Traits
{
public:
    virtual ~Traits();

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    VM* pVM;
};

// src: PC_PDB_2019 0x1420863e0; traits member inferred from the access to the virtual machine.
class Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);

protected:
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
};

namespace Classes {

class Function : public Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
};

// src: PC_PDB_2019 0x142183220
void Function::Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall)
{
    if (argc > 0) {
        VM& vm = *pTraits->pVM;
        FUN_1420d8750(&vm, VM::Error(VM::FunctionConstructorArgumentsError, vm));
        return;
    }
    Class::Construct(_this, argc, argv, extCall);
}

}
}
}
}
}   // namespace f4m_142183220

// @f4 0x142183290
namespace f4m_142183290 {
namespace Scaleform {
template <class T> class Pickable
{
public:
    T* pV;
    Pickable(T* v) : pV(v) {}
    Pickable(const Pickable& s) : pV(s.pV) {}
};
namespace GFx {
namespace AS3 {

class Object;
class Value
{
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value[2];
    void Pick(Object* v);
};

class VM;
class Traits_1
{
public:
    char pad[0x80];
    VM* pVM;
};

class Object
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
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
    virtual void v21(Value& result, unsigned int argc, const Value* argv, bool);
    char pad[0x20];
    Traits_1* pTraits;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
}

class VM
{
public:
    Pickable<Instances::fl::Object> MakeObject() const;
};

namespace Instances {
class FunctionBase : public fl::Object
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183290
void FunctionBase::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    Traits_1* t = pTraits;
    VM& vm = *t->pVM;
    result.Pick(vm.MakeObject().pV);
    v21(result, argc, argv, true);
}
}
}
}
}
}   // namespace f4m_142183290

// @f4 0x142183310
namespace f4m_142183310 {
struct Local_142181570;
struct RefObj_142181570;

struct RefCounted_142183310
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

struct TempResult_142183310
{
    void* unk00;                     
    RefCounted_142183310* unk08;     
};

struct Holder_142183310
{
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
    void* unk80;     
};

struct Owner_142183310
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    Holder_142183310* unk28;     
};
void* FUN_14205fb80(Local_142181570*,int,void*);
void FUN_1420d8800(void* obj, void* result);
void FUN_1421aca00(RefObj_142181570*);

void FUN_142183310(Owner_142183310* self)
{
    Holder_142183310* holder = self->unk28;
    void* obj = holder->unk80;
    TempResult_142183310 temp;
    void* result = FUN_14205fb80((Local_142181570*)&temp, 0x3ef, obj);
    FUN_1420d8800(obj, result);
    RefCounted_142183310* ref = temp.unk08;
    if (--ref->refCount == 0)
        FUN_1421aca00((RefObj_142181570*)ref);
}
}   // namespace f4m_142183310

// @f4 0x142183360
namespace f4m_142183360 {
struct Local_142181570;
struct RefObj_142181570;

struct RefCounted_142183360 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t refCount;                   
};

struct ObjectHandle_142183360 {
    void* unk00;                         
    RefCounted_142183360* refObj;        
};

struct Inner_142183360 {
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
    void* unk80;                         
};

struct Outer_142183360 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    Inner_142183360* inner;              
};
void* FUN_14205fb80(Local_142181570*,int,void*);
void FUN_1420d8800(void* arg, void* result);
void FUN_1421aca00(RefObj_142181570*);

void FUN_142183360(Outer_142183360* object)
{
    Inner_142183360* inner = object->inner;
    void* unk80 = inner->unk80;

    ObjectHandle_142183360 local;
    void* result = FUN_14205fb80((Local_142181570*)&local, 0x434, unk80);
    FUN_1420d8800(unk80, result);

    RefCounted_142183360* refObj = local.refObj;
    if (--refObj->refCount == 0)
        FUN_1421aca00((RefObj_142181570*)refObj);
}
}   // namespace f4m_142183360

// @f4 0x1421835d0
namespace f4m_1421835d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;                 // 0x00
    unsigned __int64 Bonus;    // 0x08
    union VU
    {
        VU(double v) { VNumber = v; }
        double VNumber;        // 0x10
        struct
        {
            unsigned __int64 _1; // 0x10
            double _2;           // 0x18
        } VS;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

struct ASStringNode
{
    unsigned char pad00[0x18];
    int RefCount;              // 0x18
};

struct VM;

struct Traits
{
    unsigned char pad00[0x80];
    VM* pVM;                   // 0x80
};

namespace Classes
{
namespace fl
{

// src: PC_PDB_2019 0x1421835d0
class Number
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool formal);

private:
    unsigned char pad08[0x20];
    Traits* pTraits;           // 0x28
};

}
}
}
}
}

extern "C" {
void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseInternal
void FUN_1420c6b30(Scaleform::GFx::AS3::Value* value);                                            // Value::ReleaseWeakRef
Scaleform::GFx::AS3::CheckResult* FUN_1420872e0(const Scaleform::GFx::AS3::Value* value,
                                                Scaleform::GFx::AS3::CheckResult* result,
                                                double& outNumber);                              // Value::Convert2Number
void FUN_1420d0e90(Scaleform::GFx::AS3::Value* value, double number);                             // Value::SetNumber
void* FUN_14205fb80(void* error, unsigned int errorId, void* vm);                                 // VM::Error::Error
void FUN_1420d83e0(void* vm, void* error);                                                        // VM::ThrowError
void FUN_1421aca00(Scaleform::GFx::AS3::ASStringNode* node);                                      // ASStringNode::ReleaseNode
}

struct VMError1401835d0
{
    int id;
    int pad;
    Scaleform::GFx::AS3::ASStringNode* pNode;
};


// src: PC_PDB_2019 0x1421835d0
void Scaleform::GFx::AS3::Classes::fl::Number::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc == 0)
    {
        int flags = result.Flags;
        if ((flags & 0x1f) > 9)
        {
            unsigned char weakRef = static_cast<unsigned char>(static_cast<unsigned int>(flags) >> 9);
            if ((weakRef & 1) != 0)
                FUN_1420c6b30(&result);
            else
                FUN_1420c6890(&result);
        }
        result.Flags = (result.Flags & static_cast<int>(0xffffffe4u)) | 4;
        result.value = 0.0;
    }
    else if (argc == 1)
    {
        double v;
        Scaleform::GFx::AS3::CheckResult check;
        if (FUN_1420872e0(argv, &check, v)->Result)
            FUN_1420d0e90(&result, v);
    }
    else
    {
        Scaleform::GFx::AS3::VM* vm = this->pTraits->pVM;
        VMError1401835d0 err;
        void* pErr = FUN_14205fb80(&err, 0x427, vm);
        FUN_1420d83e0(vm, pErr);
        Scaleform::GFx::AS3::ASStringNode* node = err.pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
}
}   // namespace f4m_1421835d0

// @f4 0x1421837b0
namespace f4m_1421837b0 {
void FUN_142080fd0(__int64, __int64);
void FUN_1420863e0(__int64, __int64, int, __int64, unsigned char);
__int64 FUN_1420ae7f0(__int64, __int64);

void FUN_1421837b0(__int64 obj, __int64 value, int value2, __int64 value3, unsigned char flag)
{
    __int64 value4;
    __int64 ptr;
    if (value2 == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
        ptr = FUN_1420ae7f0(value4, value3);
        if (*(int*)((char*)ptr + 0x78) == 12) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                FUN_142080fd0(value, value3);
                goto done;
            }
        }
    }
    FUN_1420863e0(obj, value, (unsigned int)value2, value3, (unsigned char)(unsigned int)flag);
    done:
    return;
}
}   // namespace f4m_1421837b0

// @f4 0x142183d30
namespace f4m_142183d30 {
void FUN_142080fd0(__int64, __int64);
void FUN_1420863e0(__int64, __int64, int, __int64, unsigned char);
__int64 FUN_1420ae7f0(__int64, __int64);

void FUN_142183d30(__int64 obj, __int64 value, int value2, __int64 value3, unsigned char flag)
{
    __int64 value4;
    __int64 ptr;
    if (value2 == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
        ptr = FUN_1420ae7f0(value4, value3);
        if (*(int*)((char*)ptr + 0x78) == 14) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                FUN_142080fd0(value, value3);
                goto done;
            }
        }
    }
    FUN_1420863e0(obj, value, (unsigned int)value2, value3, (unsigned char)(unsigned int)flag);
    done:
    return;
}
}   // namespace f4m_142183d30

// @f4 0x142183dc0
namespace f4m_142183dc0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

namespace Classes
{
namespace fl
{
class int_
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);

    unsigned char m_pad_0008[0x20];         // +0x08
};
}
}
}
}
}

extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, int* apiValue);
extern "C" void FUN_1420d21f0(void* apValue, int aiValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142183dc0
void Scaleform::GFx::AS3::Classes::fl::int_::Construct(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* argv, bool)
{
    if (argc != 0)
    {
        int iValue;
        CheckResult check;
        if (*reinterpret_cast<unsigned char*>(FUN_142087060(&argv[0], &check, &iValue)) == 0)
            return;
        FUN_1420d21f0(&result, iValue);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= 0xffffffe2;
    result.Flags |= 2;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.iValue = 0;
    result.value = temp;
}
}   // namespace f4m_142183dc0

// @f4 0x142183e40
namespace f4m_142183e40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool operator!() const throw() { return !Result; }
    bool Result;
};

class Value;
}}}
void FUN_1420c6890(Scaleform::GFx::AS3::Value* v) throw();
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    void SetUInt32(unsigned long v);

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
private:
    void ReleaseWeakRef() throw();
public:

    void ReleaseOld() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    union VU
    {
        unsigned long VUInt;
        void* ptr;
        double d;
        char raw[16];
    };

    unsigned long Flags;
    char pad04[4];
    void* Bonus;
    VU value;
};

namespace Classes { namespace fl {

class uint
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183e40
void uint::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    if (argc)
    {
        unsigned long v;
        if (!argv->Convert2UInt32(v))
            return;
        result.SetUInt32(v);
    }
    else
    {
        result.ReleaseOld();
        result.Flags = (result.Flags & 0xffffffe3) | 3;
        Value::VU vu;
        vu.VUInt = 0;
        result.value = vu;
    }
}

} }

}}}
}   // namespace f4m_142183e40
