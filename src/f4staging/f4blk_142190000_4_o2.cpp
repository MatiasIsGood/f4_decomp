// src/f4staging/f4blk_142190000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142194020
namespace f4m_142194020 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class GlobalObjectScript; } }

template <class T>
class SPtr {
public:
    T* ptr;

    T* operator->() const { return ptr; }
};

namespace Abc {

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    uint32_t Kind;
};

class MethodInfo {
public:
    long unk00;
    long RetTypeInd;
    long MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    long unk00;
    long unk04;
    long unk08;
    long unk0c;
    long unk10;
    long unk14;
    long MethodInfoInd;
};

class File {
public:
    uint8_t unk00[0xb0];
    Multiname* Multinames;
    uint8_t unkB8[0x28];
    MethodInfo** MethodInfos;
    uint8_t unkE8[0x70];
    MethodBodyInfo** MethodBodyInfos;
};

typedef long MiInd;

}

class VMAbcFile {
public:
    uint8_t unk00[0x98];
    Abc::File* pFile;
};

namespace InstanceTraits {

class Function {
public:
    const Abc::Multiname& GetReturnType() const;

    uint8_t unkF0[0xf0];
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

inline Abc::File* GetAbcFile(const SPtr<VMAbcFile>& f) { return f.ptr->pFile; }

}
}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142194020
const Abc::Multiname& InstanceTraits::Function::GetReturnType() const
{
    const Abc::MiInd methodInfoInd = MethodInfoInd;
    Abc::MethodInfo* const methodInfo = GetAbcFile(File)->MethodInfos[methodInfoInd];
    Abc::File* const abcFile = GetAbcFile(File);
    Abc::MethodBodyInfo* const bodyInfo = abcFile->MethodBodyInfos[methodInfo->MethodBodyInfoInd];
    Abc::MethodInfo* const returnMethodInfo = abcFile->MethodInfos[bodyInfo->MethodInfoInd];
    return abcFile->Multinames[returnMethodInfo->RetTypeInd];
}
}   // namespace f4m_142194020

// @f4 0x142194070
namespace f4m_142194070 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    template <class T>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h * 65599) + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                uint32_t Bonus;
                void* value1;
                void* value2;
                void* value3;
            };

            struct ValueHashEntry
            {
                SPInt NextInChain;
                UPInt HashValue;
                struct Node
                {
                    UPInt First;
                    Value Second;
                } Pair;

                bool IsEmpty() const { return NextInChain == -2; }
            };

            struct ValueHashTable
            {
                UPInt EntryCount;
                UPInt SizeMask;
                ValueHashEntry Entries[1];

                const ValueHashEntry& E(UPInt index) const { return Entries[index]; }
            };

            struct ValueHash
            {
                ValueHashTable* pTable;

                SPInt findIndex(const UPInt& key) const
                {
                    if (!pTable)
                        return -1;
                    UPInt hashValue = FixedSizeHash<UPInt>()(key) & pTable->SizeMask;
                    SPInt index = hashValue;
                    const ValueHashEntry* e = &pTable->E(index);
                    if (e->IsEmpty() || e->HashValue != hashValue)
                        return -1;
                    for (;;)
                    {
                        if (e->HashValue == hashValue && e->Pair.First == key)
                            return index;
                        index = e->NextInChain;
                        if (index == -1)
                            break;
                        e = &pTable->E(index);
                    }
                    return -1;
                }

                const ValueHashEntry::Node* Get(const UPInt& key) const
                {
                    SPInt index = findIndex(key);
                    if (index >= 0)
                        return &pTable->E(index).Pair;
                    return 0;
                }
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt Length;
                    UPInt ValueHLowInd;
                    UPInt ValueHHighInd;
                    Value DefaultValue;
                    void* ValueA[4];
                    ValueHash ValueH;

                private:
                    UPInt GetRightEqualInd(UPInt start_from, UPInt end_ind) const;
                };

                // src: PC_PDB_2019 0x142194070
                UPInt SparseArray::GetRightEqualInd(UPInt start_from, UPInt end_ind) const
                {
                    UPInt index = start_from;
                    for (; index <= end_ind; ++index)
                    {
                        if (ValueH.Get(index))
                            break;
                    }
                    return index;
                }
            }
        }
    }
}
}   // namespace f4m_142194070

// @f4 0x142194130
namespace f4m_142194130 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class XML; } }

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* pObject;
};

namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x20];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
};

} }

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

template <class T, int N, class P>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, N>, P> Data;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    void GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const;

    char pad00[0x20];
    SPtr<Instances::fl::XML>* RootData;     // 0x20
    unsigned __int64 RootSize;              // 0x28
};

// src: PC_PDB_2019 0x142194130
void XMLParser::GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const
{
    for (unsigned __int64 i = 0; i < RootSize; i++)
        nodes.Data.PushBack(RootData[i]);
}

}}}
}   // namespace f4m_142194130

// @f4 0x1421941f0
namespace f4m_1421941f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void* FUN_1421941f0(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            FUN_142093ff0(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace f4m_1421941f0

// @f4 0x1421947d0
namespace f4m_1421947d0 {
struct RefTarget_14219e1d0;

struct RefCounted_1421947d0 {
    uint8_t unk00[0x18];
    long refCount;   
};

struct Inner_1421947d0 {
    uint8_t unk00[0x80];
    void* ptr80;     
};

struct Owner_1421947d0 {
    uint8_t unk00[0x28];
    Inner_1421947d0* inner;   
    uint8_t unk30[0x30];
    uint64_t state60;         
};

struct Temp_1421947d0 {
    uint8_t unk00[8];
    RefCounted_1421947d0* ref;   
};

void* FUN_14205fb80(Temp_1421947d0* out, int id, void* arg);
void FUN_1420d8800(void* arg, void* result);
void FUN_1421aca00(RefTarget_14219e1d0*);

uint8_t* FUN_1421947d0(Owner_1421947d0* owner, uint8_t* out)
{
    if (owner->state60 != 1) {
        void* arg = owner->inner->ptr80;
        Temp_1421947d0 temp;
        void* result = FUN_14205fb80(&temp, 0x43e, arg);
        FUN_1420d8800(arg, result);

        RefCounted_1421947d0* ref = temp.ref;
        if (--ref->refCount == 0)
            FUN_1421aca00((RefTarget_14219e1d0*)ref);

        *out = 0;
        return out;
    }

    *out = 1;
    return out;
}
}   // namespace f4m_1421947d0

// @f4 0x142194840
namespace f4m_142194840 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142194840()
{
    return false;
}
}   // namespace f4m_142194840

// @f4 0x1421949e0
namespace f4m_1421949e0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            __declspec(noalias) CheckResult GetArrayInd(ASStringNode* sn, UInt32& ind);

            // stand-in: only the kind and the int/string payload are reached here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsInt() const { return GetKind() == kInt; }
                bool IsUInt() const { return GetKind() == kUInt; }
                bool IsString() const { return GetKind() == kString; }
                bool IsIntOrUInt() const { return GetKind() == kInt || GetKind() == kUInt; }
                SInt32 AsInt() const { return value.VInt; }
                ASStringNode* GetStringNode() const { return value.VStr; }

                unsigned Flags;
                void* Bonus;
                union
                {
                    SInt32 VInt;
                    ASStringNode* VStr;
                    void* VPtr[2];
                } value;
            };

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }

                int Kind;
                void* Obj;
                Value Name;
            };

            // stand-in: only the virtual reached here
            class Object
            {
            public:
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                char unk08[0x38];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }

                    UPInt Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    public:
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        Impl::SparseArray SA;
                    };

                    // src: PC_PDB_2019 0x1421949e0
                    bool Array::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        const Value& name = prop_name.GetName();
                        if (name.IsIntOrUInt())
                        {
                            const SInt32 ind = name.AsInt();
                            return ind >= 0 && (UPInt)ind < SA.GetSize();
                        }
                        if (name.IsString())
                        {
                            UInt32 ind = 0;
                            if (GetArrayInd(name.GetStringNode(), ind))
                                return ind < SA.GetSize();
                        }
                        return Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421949e0

// @f4 0x142194a90
namespace f4m_142194a90 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    volatile unsigned int m0; // +0x0
};

struct StackObj28
{
    void* m0; // +0x0
    void* volatile m8; // +0x8
    ~StackObj28() {}
};

extern unsigned char DAT_142ec27e8[];
Object* FUN_1420af0d0(void*, void*, void*);
int FUN_1421873a0(void*, void*, void*);
int FUN_142187440(void*, void*, void*);

bool FUN_142194a90(void* apArg1, Object2* apArg2, Tag)
{
    char tmp2;
    {
      int tmp;
      {
        
        if ((FUN_1420af0d0(&tmp2, apArg2, &tmp))->m0 != 0)
        {
            return (tmp == 0);
        }
        StackObj28 tmp3;
        tmp3.m8 = apArg1;
        tmp3.m0 = DAT_142ec27e8;
        if ((((uint8_t)(apArg2->m0 >> 3) & 1)) != 0)
        {
            return ((FUN_1421873a0(apArg1, apArg2, &tmp3)) != 0);
        }
        if ((FUN_142187440(apArg1, apArg2, &tmp3)) != 0)
        {
            return true;
        }
      }
    }
    return false;
}
}   // namespace f4m_142194a90

// @f4 0x142194b30
namespace f4m_142194b30 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142194b30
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
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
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
struct ThunkInfo;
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
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
private:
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
};
template <int Stat> class RefCountCollector;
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
    class VMAbcFile;
}}}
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
class Multiname
{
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
class VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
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
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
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
        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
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
    bool XMLList::HasProperty(const Multiname& prop_name, bool check_prototype)
    {
        bool result = false;
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
                result = true;
        }
        else
        {
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = List[i];
                if (xml->GetKind() == XML::kElement)
                {
                    XMLElement* el = static_cast<XMLElement*>(xml);;
                    if (el->HasProperty(prop_name, check_prototype))
                    {
                        result = true;
                        break;
                    }
                }
            }
        }
        return result;
    }
}}
}}}
}   // namespace f4m_142194b30

// @f4 0x142194c10
namespace f4m_142194c10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142194c10()
{
    return false;
}
}   // namespace f4m_142194c10

// @f4 0x142194c20
namespace f4m_142194c20 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142194c20()
{
    return true;
}
}   // namespace f4m_142194c20

// @f4 0x142194c30
namespace f4m_142194c30 {
struct Element_142194c30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual int unkd0();
};

struct Container_142194c30 {
    uint8_t unk00[0x88];
    Element_142194c30** items;
    uint64_t count;
};

bool FUN_142194c30(Container_142194c30* container)
{
    uint64_t count = container->count;
    uint64_t index = 0;
    if (count != 0) {
        do {
            Element_142194c30* element = container->items[index];
            if (element->unkd0() == 1)
                return false;
            ++index;
        } while (index < count);
    }
    return true;
}
}   // namespace f4m_142194c30

// @f4 0x142194ca0
namespace f4m_142194ca0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142194ca0()
{
    return true;
}
}   // namespace f4m_142194ca0

// @f4 0x142194cb0
namespace f4m_142194cb0 {
extern double DAT_142ec3a80;
extern double DAT_142ec3ad0;

double FUN_142937abc(double value);
double FUN_142937ac2(double value, double divisor);

double FUN_142194cb0(double hours)
{
    double result = FUN_142937ac2(FUN_142937abc(hours / DAT_142ec3ad0), DAT_142ec3a80);

    if (0.0 > result)
        result += DAT_142ec3a80;

    return result;
}
}   // namespace f4m_142194cb0

// @f4 0x142194cf0
namespace f4m_142194cf0 {
typedef void (*Callback0V)(void);
extern void FUN_142093ff0(uint64_t, uint64_t);

void FUN_142194cf0(int64_t *argument1)
{
  if ((char)argument1[8] == '\0') {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      FUN_142093ff0((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
      return;
    }
  }
  return;
}
}   // namespace f4m_142194cf0

// @f4 0x142194d40
namespace f4m_142194d40 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_142093ff0(uint64_t, uint64_t);

void FUN_142194d40(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      FUN_142093ff0((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      FUN_142093ff0((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return;
}
}   // namespace f4m_142194d40

// @f4 0x142194f80
namespace f4m_142194f80 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Boolean; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Boolean;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo DAT_142ebe330[2];

namespace Classes { namespace fl {

class Boolean : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x142194f80
void Scaleform::GFx::AS3::Classes::fl::Boolean::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(DAT_142ebe330[i]);
    AddConstructor(obj);
}
}   // namespace f4m_142194f80
