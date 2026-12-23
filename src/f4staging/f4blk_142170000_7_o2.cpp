// src/f4staging/f4blk_142170000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142177360
namespace f4m_142177360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142177380(void*, Object*);

void* FUN_142177360(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142177380(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142177360

// @f4 0x142177420
namespace f4m_142177420 {
struct RefCounted_1421768b0;

struct RefCounted_142177420 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_142177420 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result_142177420 {
    uint64_t unk00;
    RefCounted_142177420* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142177380(void* arg);

Result_142177420* FUN_142177420(Owner_142177420* owner, Result_142177420* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_142177420* ref = *(RefCounted_142177420**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_142177380(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_142177420

// @f4 0x1421774a0
namespace f4m_1421774a0 {
// src: PC_PDB_2019 0x1421774a0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142177380(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void FUN_1421774a0(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142177380(*self->children, first, second);
    }
}
}   // namespace f4m_1421774a0

// @f4 0x142177510
namespace f4m_142177510 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142177530(void*, Object*);

void* FUN_142177510(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142177530(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142177510

// @f4 0x142177a50
namespace f4m_142177a50 {
struct RefCounted_1421768b0;

struct RefCounted_142177a50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_142177a50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result_142177a50 {
    uint64_t unk00;
    RefCounted_142177a50* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142177530(void* arg);

Result_142177a50* FUN_142177a50(Owner_142177a50* owner, Result_142177a50* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_142177a50* ref = *(RefCounted_142177a50**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_142177530(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_142177a50

// @f4 0x142177ad0
namespace f4m_142177ad0 {
// src: PC_PDB_2019 0x142177ad0 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142177530(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void FUN_142177ad0(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142177530(*self->children, first, second);
    }
}
}   // namespace f4m_142177ad0

// @f4 0x142177c20
namespace f4m_142177c20 {
// src: PC_PDB_2019 0x142177c20 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142177b40(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void FUN_142177c20(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142177b40(*self->children, first, second);
    }
}
}   // namespace f4m_142177c20

// @f4 0x142177c90
namespace f4m_142177c90 {
struct Node_142177c90 {
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();
};

void FUN_1421ab6f0(void* out, const char* name);

void FUN_142177c90(Node_142177c90* node, void* out)
{
    const char* name = 0;
    switch (node->unkd0())
    {
    case 1: name = "element"; break;
    case 2: name = "text"; break;
    case 3: name = "comment"; break;
    case 4: name = "processing-instruction"; break;
    case 5: name = "attribute"; break;
    }
    FUN_1421ab6f0(out, name);
}
}   // namespace f4m_142177c90

// @f4 0x142177d00
namespace f4m_142177d00 {
// src: PC_PDB_2019 0x142177d00 (Instances::fl::XMLList::AS3<method>, forwarding to the single child's XML method)
// XMLList forwarder: with exactly one child, forward the call to that child; otherwise throw the
// "uninitialized" error. The error's message string is released when the error goes out of scope.
void FUN_142177c90(void *child, void *first, void *second) throw();
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode() throw();
    char header[0x18];
    int RefCount;
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eUninitializedError = 0x43e };
    class Error {
    public:
        Error(ErrorID id, VM &vm) throw();
        ~Error() throw()
        {
            ASStringNode *node = message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        void *header;
        ASStringNode *message;
    };
    void ThrowUninitializedError(const Error &error) throw();
};
} } }
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct XMLListHolder { char pad[0x80]; VM *vm; };
struct XMLList {
    char pad0[0x28];
    XMLListHolder *holder;
    char pad1[0x28];
    void **children;
    unsigned long long count;
};

void FUN_142177d00(XMLList *self, void *first, void *second)
{
    if (self->count != 1) {
        VM *vm = self->holder->vm;
        vm->ThrowUninitializedError(VM::Error(VM::eUninitializedError, *vm));
    } else {
        FUN_142177c90(*self->children, first, second);
    }
}
}   // namespace f4m_142177d00

// @f4 0x142177d70
namespace f4m_142177d70 {
// Scaleform GFx AS3 XML instance and the smart pointer that owns it.
// src: PDB 1.10.155
namespace Scaleform
{
namespace GFx
{
class ASString
{
public:
    void* pNode; // +0x00
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject; // +0x00

    SPtr<T>& SetPtr(T* pobject);
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    void** vtable;      // +0x00
    char m_pad08[0x38]; // +0x08
    ASString Text;      // +0x40
    SPtr<XML> Parent;   // +0x48

    void AS3normalize(SPtr<XML>& result);
};

// src: PC_PDB_2019 0x142177d70
void XML::AS3normalize(SPtr<XML>& result)
{
    typedef void (*NormalizeProc)(XML*);

    // The result pointer is still in the second argument slot for the call.
    ((NormalizeProc)this->vtable[46])(this);
    result.SetPtr(this);
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142177d70

// @f4 0x142177da0
namespace f4m_142177da0 {
typedef void (*Callback0V)(void);
extern void FUN_1421a0320(uint64_t, uint64_t);

void FUN_142177da0(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  FUN_1421a0320((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  if (value1 != 0) {
    do {
      ((Callback0V)(*(uint64_t *)(**(int64_t **)(*(int64_t *)(argument1 + 0x58) + value2 * 8) + 0x170)))();
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142177da0

// @f4 0x142177e00
namespace f4m_142177e00 {
struct DelegateState_142177e00
{
    uint8_t unk00[0x48];
    void* unk48;
};

void FUN_1420812d0(uint32_t* value, void* delegate);
void FUN_1420c6b30(uint32_t* value);
void FUN_1420c6890(uint32_t* value);

void FUN_142177e00(DelegateState_142177e00* state, uint32_t* value)
{
    void* delegate = state->unk48;
    if (delegate == 0)
    {
        uint32_t flags = *value;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                FUN_1420c6b30(value);
            else
                FUN_1420c6890(value);
        }
        *value &= 0xffffffe0;
        return;
    }
    FUN_1420812d0(value, delegate);
}
}   // namespace f4m_142177e00

// @f4 0x142177e60
namespace f4m_142177e60 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142177e60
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
    ObjType* operator->() const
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
    void Assign(Object* v);
public:
    Value& operator =(Object* v) { Assign(v); return *this; }
public:
    void SetUndefined()
    {
        Release();
        SetKind(kUndefined);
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
};
template <int Stat> class RefCountCollector;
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
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
        XML* GetParent() const { return Parent; }
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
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
        void AS3parent(Value& result);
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
    void XMLList::AS3parent(Value& result)
    {
        const UPInt size = List.GetSize();
        if (size == 0)
            return result.SetUndefined();
        XML* parent = List[0]->GetParent();
        for (UPInt i = 1; i < size; ++i)
        {
            XML* cur_parent = List[i]->GetParent();
            if (parent != cur_parent)
                return result.SetUndefined();
        }
        if (parent)
            result = parent;
        else
            result.SetUndefined();
    }
}}
}}}
}   // namespace f4m_142177e60

// @f4 0x142177f10
namespace f4m_142177f10 {
struct Container_142177f10
{
    uint64_t count;                      
};

struct Object_142177f10
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    Container_142177f10 list;            
};

void* FUN_142181040(Container_142177f10* list, uint64_t index);
void FUN_142080fd0(void* arg, void* element);
void FUN_14219b770(Container_142177f10* list, uint64_t index, uint32_t arg3, uint32_t arg4);

void FUN_142177f10(Object_142177f10* self, void* arg)
{
    Container_142177f10* list = &self->list;

    uint64_t count = list->count;
    if (count != 0)
    {
        void* element = FUN_142181040(list, count - 1);
        FUN_142080fd0(arg, element);

        count = list->count;
        if (count != 0)
        {
            FUN_14219b770(list, count - 1, 1, 0);
        }
    }
}
}   // namespace f4m_142177f10

// @f4 0x142177f70
namespace f4m_142177f70 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142177f70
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
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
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
struct ThunkInfo
{
};
class Value
{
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
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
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
    void Increment() const;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const;
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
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
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
};
class VRFBase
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
        virtual const Namespace& GetNamespace() const;
        virtual void SetNamespace(Namespace& ns);
        virtual void SetNamespace2(Namespace& ns);
        virtual Namespace& GetCurrNamespace() const;
        virtual Pickable<XML> DeepCopy(XML* parent);
        virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
        virtual CheckResult GetChildIndex(UPInt& ind) const;
        virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
        virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
    public:
        void AS3prependChild(SPtr<Instances::fl::XML>& result, const Value& value);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XML::AS3prependChild(SPtr<Instances::fl::XML>& result, const Value& value)
    {
        if (InsertChildAt(0, value))
            result = this;
        else
            result = 0;
    }
}}
}}}
}   // namespace f4m_142177f70
