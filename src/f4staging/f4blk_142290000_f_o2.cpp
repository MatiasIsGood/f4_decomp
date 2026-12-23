// src/f4staging/f4blk_142290000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229f060
namespace f4m_14229f060 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14229f060(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14229f060

// @f4 0x14229f0e0
namespace f4m_14229f0e0 {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    long _0;
};

struct UnboxArgV1_29f0e0 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult FUN_142087060(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x14229f0e0
UnboxArgV1_29f0e0::UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        FUN_142087060(argv_, &check, &a0);
    }
}
}   // namespace f4m_14229f0e0

// @f4 0x14229f1e0
namespace f4m_14229f1e0 {
struct CheckResult {
};

struct Value {
    unsigned long Flags;
    unsigned long long extra;
    unsigned long long value;
    void FUN_142087060(CheckResult* cr, long* out) const;
};

struct DefArgs1_long {
    long _0;
};

class UnboxArgV1 {
public:
    void* m_base;
    void* m_base2;
    long a0;
    // src: PC_PDB_2019 0x14229f1e0
    UnboxArgV1(void* vm, Value& result, unsigned int argc,
               Value const* argv, DefArgs1_long const& da);
};

UnboxArgV1::UnboxArgV1(void* vm, Value& result, unsigned int argc,
                       Value const* argv, DefArgs1_long const& da)
    : m_base(vm), m_base2(&result), a0(da._0) {
    if (argc) {
        CheckResult cr;
        argv[0].FUN_142087060(&cr, &a0);
    }
}
}   // namespace f4m_14229f1e0

// @f4 0x14229f220
namespace f4m_14229f220 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142ee2010;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_14229f220(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142ee2010;
    return object;
}
}   // namespace f4m_14229f220

// @f4 0x14229f250
namespace f4m_14229f250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
};

extern unsigned char DAT_142ee2070[];
void FUN_14205f840(void*);

void* FUN_14229f250(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee2070;
    apArg1->m50 = 3;
    return apArg1;
}
}   // namespace f4m_14229f250

// @f4 0x14229f280
namespace f4m_14229f280 {
extern uint8_t DAT_142ee1f90[];
extern void FUN_142166ee0(void);

uint64_t * FUN_14229f280(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee1f90);
  return argument1;
}
}   // namespace f4m_14229f280

// @f4 0x14229f2b0
namespace f4m_14229f2b0 {
struct Object_14229f2b0
{
    void* vtable;                       
    uint8_t unk08[0x40 - 0x08];         
    uint32_t flags;                     
    uint32_t unk44;                     
    uint32_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
};

struct OtherObject_14229f2b0
{
    uint8_t unk00[0x50];                
    uint32_t unk50;                     
};

extern char DAT_142ee1ef0;

void FUN_142166f40(Object_14229f2b0* object);
OtherObject_14229f2b0* FUN_1420a3b70(void* arg);

Object_14229f2b0* FUN_14229f2b0(Object_14229f2b0* object, void* arg)
{
    FUN_142166f40(object);
    object->vtable = &DAT_142ee1ef0;
    OtherObject_14229f2b0* other = FUN_1420a3b70(arg);

    uint32_t lowBits = other->unk50;
    uint32_t currentFlags = object->flags;
    currentFlags &= 0xffffffe0;
    lowBits &= 7;
    uint32_t newFlags = lowBits | currentFlags;

    object->unk44 = 0;
    object->unk48 = 0;
    object->flags = newFlags;
    (&object->unk50)[0] = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    return object;
}
}   // namespace f4m_14229f2b0

// @f4 0x14229f310
namespace f4m_14229f310 {
extern const unsigned char DAT_142ee1ef0[];

// The traits object is only passed through.
struct Traits_14229f310;

struct ByteArray_14229f310
{
	void* m_vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int m_encoding : 3;
	unsigned int m_endian : 2;
	unsigned int m_flagsRest : 27;
	unsigned int Position;
	unsigned int Length;
	unsigned char unk48;
	unsigned char unk49;
	unsigned char unk4a;
	unsigned char unk4b;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
};

void FUN_142166f40(ByteArray_14229f310* self, Traits_14229f310* t);

// src: PC_PDB_2019 0x14229f310
void* FUN_14229f310(ByteArray_14229f310* self, Traits_14229f310* t, unsigned int enc)
{
	FUN_142166f40(self, t);
	self->m_vtable = (void*)DAT_142ee1ef0;
	self->m_encoding = enc & 7;
	self->m_endian = 0;
	self->Position = 0;
	self->m_word50 = 0;
	self->m_word58 = 0;
	self->m_word60 = 0;
	return self;
}
}   // namespace f4m_14229f310

// @f4 0x14229f370
namespace f4m_14229f370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ee2340[];
void FUN_142166e80(void*);

void* FUN_14229f370(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee2340;
    apArg1->m78 = 0xa;
    return apArg1;
}
}   // namespace f4m_14229f370

// @f4 0x14229f3a0
namespace f4m_14229f3a0 {
extern uint8_t DAT_142ee22c0[];
extern void FUN_142166ee0(void);

uint64_t * FUN_14229f3a0(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *(uint32_t *)(argument1 + 0xf) = 10;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee22c0);
  return argument1;
}
}   // namespace f4m_14229f3a0

// @f4 0x14229f3d0
namespace f4m_14229f3d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee2220[];
void FUN_142166f40(void*);

void* FUN_14229f3d0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ee2220;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_14229f3d0

// @f4 0x14229f400
namespace f4m_14229f400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee23a0[];
void FUN_142166e80(void*);

void* FUN_14229f400(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee23a0;
    return apArg1;
}
}   // namespace f4m_14229f400

// @f4 0x14229f430
namespace f4m_14229f430 {
extern uint8_t DAT_142ee2400[];
extern void FUN_14205f840(void);

uint64_t * FUN_14229f430(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee2400);
  argument1[10] = (uint64_t)"bigEndian";
  argument1[0xb] = (uint64_t)"littleEndian";
  return argument1;
}
}   // namespace f4m_14229f430

// @f4 0x14229f470
namespace f4m_14229f470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee24d0[];
void FUN_142166e80(void*);

void* FUN_14229f470(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee24d0;
    return apArg1;
}
}   // namespace f4m_14229f470

// @f4 0x14229f4a0
namespace f4m_14229f4a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2530[];
void FUN_142166e80(void*);

void* FUN_14229f4a0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee2530;
    return apArg1;
}
}   // namespace f4m_14229f4a0

// @f4 0x14229f4d0
namespace f4m_14229f4d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2590[];
void FUN_142166e80(void*);

void* FUN_14229f4d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee2590;
    return apArg1;
}
}   // namespace f4m_14229f4d0

// @f4 0x14229f530
namespace f4m_14229f530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2710[];
void FUN_142166e80(void*);

void* FUN_14229f530(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee2710;
    return apArg1;
}
}   // namespace f4m_14229f530

// @f4 0x14229f560
namespace f4m_14229f560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2690[];
void FUN_142166ee0(void*);

void* FUN_14229f560(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ee2690;
    return apArg1;
}
}   // namespace f4m_14229f560

// @f4 0x14229f590
namespace f4m_14229f590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char DAT_142ee25f0[];
void FUN_142166f40(void*);

void* FUN_14229f590(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ee25f0;
    apArg1->m40 = -1;
    apArg1->m48 = -1;
    apArg1->m50 = -1;
    apArg1->m58 = -1;
    apArg1->m60 = -1;
    return apArg1;
}
}   // namespace f4m_14229f590

// @f4 0x14229f5e0
namespace f4m_14229f5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2960[];
void FUN_142216d90(void*);

void* FUN_14229f5e0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ee2960;
    return apArg1;
}
}   // namespace f4m_14229f5e0

// @f4 0x14229f610
namespace f4m_14229f610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee28e0[];
void FUN_142216df0(void*);

void* FUN_14229f610(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ee28e0;
    return apArg1;
}
}   // namespace f4m_14229f610

// @f4 0x14229f640
namespace f4m_14229f640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142ee2840[];
void FUN_142216e20(void*);

void* FUN_14229f640(Object* apArg1)
{
    FUN_142216e20(apArg1);
    apArg1->m0 = DAT_142ee2840;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_14229f640

// @f4 0x14229f690
namespace f4m_14229f690 {
void FUN_141b58820(void* self, const char* version, size_t size);

struct PluginInfo_14229f690
{
    uint8_t unk00[0x58];
};

PluginInfo_14229f690* FUN_14229f690(PluginInfo_14229f690* self)
{
    memset(self, 0, 0x58);
    FUN_141b58820(self, "1.2.7", 0x58);
    return self;
}
}   // namespace f4m_14229f690

// @f4 0x14229f6f0
namespace f4m_14229f6f0 {
struct Node_14229f6f0
{
    uint32_t flags;              
    uint8_t unk04[28];           
};

struct Holder_14229f6f0
{
    Node_14229f6f0 first;        
    Node_14229f6f0 second;       
};

void FUN_1420c6b30(void* node);
void FUN_1420c6890(void* node);

static inline void processNode_14229f6f0(Node_14229f6f0* node)
{
    uint32_t flags = node->flags;
    if ((int32_t)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(node);
        else
            FUN_1420c6890(node);
    }
}

void FUN_14229f6f0(Holder_14229f6f0* holder)
{
    processNode_14229f6f0(&holder->second);
    processNode_14229f6f0(&holder->first);
}
}   // namespace f4m_14229f6f0

// @f4 0x14229f760
namespace f4m_14229f760 {
struct Manager_142290290;

class MemoryManager_14229f760 {
public:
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
    virtual void unk60(void* block);
};

extern Manager_142290290* DAT_146577eb0;

void FUN_1422a0b50(void* entry);

struct Table_14229f760 {
    uint64_t unk00;
    uint64_t lastIndex;
    uint8_t slots[1];
};

void FUN_14229f760(Table_14229f760** self)
{
    Table_14229f760* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            uint8_t* slot = (uint8_t*)(*self) + 0x10 + index * 0x50;
            if (*(int64_t*)slot != -2)
                FUN_1422a0b50(slot);
        }
        (*reinterpret_cast<MemoryManager_14229f760**>(&DAT_146577eb0))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_14229f760

// @f4 0x14229f810
namespace f4m_14229f810 {
// src: PC_PDB_2019 0x14229f810
// Scaleform AS3 UnboxArgV1<long, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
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
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<long, long>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_14229f810

// @f4 0x14229f910
namespace f4m_14229f910 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229f910 : public Traits {
    virtual ~TraitsSub_14229f910();
};

TraitsSub_14229f910::~TraitsSub_14229f910() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229f910

// @f4 0x14229f990
namespace f4m_14229f990 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern Object* DAT_146577eb0;
void FUN_14206c290(void*);

void FUN_14229f990(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m50);
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14229f990

// @f4 0x14229f9c0
namespace f4m_14229f9c0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229f9c0 : public Traits {
    virtual ~TraitsSub_14229f9c0();
};

TraitsSub_14229f9c0::~TraitsSub_14229f9c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229f9c0

// @f4 0x14229fa30
namespace f4m_14229fa30 {
extern "C" void* DAT_142ee2220;
extern "C" void FUN_14206c290(void*);

namespace Scaleform
{
    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF {};
        struct NodeAltHashF {};
    };

    template <class T, int SID>
    struct AllocatorLH {};

    template <class T, class HashF>
    class HashsetCachedNodeEntry {};

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                struct HashFunctor {};
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    class Dictionary
                    {
                    public:
                        void* vptr;
                        unsigned char m_pad0[64 - sizeof(void*)];
                        bool WeakKeys;
                        HashSetBase<
                            HashNode<Value, Value, Value::HashFunctor>,
                            HashNode<Value, Value, Value::HashFunctor>::NodeHashF,
                            HashNode<Value, Value, Value::HashFunctor>::NodeAltHashF,
                            AllocatorLH<Value, 2>,
                            HashsetCachedNodeEntry<
                                HashNode<Value, Value, Value::HashFunctor>,
                                HashNode<Value, Value, Value::HashFunctor>::NodeHashF
                            >
                        > ValueH;
                    };
                }
            }
        }
    }
}

extern "C" void FUN_14229fa30(Scaleform::GFx::AS3::Instances::fl_utils::Dictionary* self)
{
    self->vptr = &DAT_142ee2220;
    self->ValueH.~HashSetBase();
    FUN_14206c290(self);
}
}   // namespace f4m_14229fa30

// @f4 0x14229fa60
namespace f4m_14229fa60 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fa60 : public Traits {
    virtual ~TraitsSub_14229fa60();
};

TraitsSub_14229fa60::~TraitsSub_14229fa60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fa60

// @f4 0x14229fad0
namespace f4m_14229fad0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fad0 : public Traits {
    virtual ~TraitsSub_14229fad0();
};

TraitsSub_14229fad0::~TraitsSub_14229fad0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fad0

// @f4 0x14229fb30
namespace f4m_14229fb30 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fb30 : public Traits {
    virtual ~TraitsSub_14229fb30();
};

TraitsSub_14229fb30::~TraitsSub_14229fb30() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fb30

// @f4 0x14229fb90
namespace f4m_14229fb90 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fb90 : public Traits {
    virtual ~TraitsSub_14229fb90();
};

TraitsSub_14229fb90::~TraitsSub_14229fb90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fb90

// @f4 0x14229fbf0
namespace f4m_14229fbf0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fbf0 : public Traits {
    virtual ~TraitsSub_14229fbf0();
};

TraitsSub_14229fbf0::~TraitsSub_14229fbf0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fbf0

// @f4 0x14229fc70
namespace f4m_14229fc70 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14229fc70 : public Traits {
    virtual ~TraitsSub_14229fc70();
};

TraitsSub_14229fc70::~TraitsSub_14229fc70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14229fc70

// @f4 0x14229fce0
namespace f4m_14229fce0 {
struct Object_14229fce0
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
    void* unk68;
};

void FUN_14210ec90(void* ptr);
void FUN_142219160(Object_14229fce0* self);

void FUN_14229fce0(Object_14229fce0* self)
{
    if (self->unk68)
        FUN_14210ec90(self->unk68);
    FUN_142219160(self);
}
}   // namespace f4m_14229fce0

// @f4 0x14229fd20
namespace f4m_14229fd20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_142080fd0(void*, void*);

void* FUN_14229fd20(Object2* apArg1, Object* apArg2)
{
    FUN_142080fd0(apArg1, apArg2);
    FUN_142080fd0(&apArg1->m20, &apArg2->m20);
    return apArg1;
}
}   // namespace f4m_14229fd20

// @f4 0x14229fd50
namespace f4m_14229fd50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_142080fd0(void*, void*);

void FUN_14229fd50(Object2* apArg1, Object* apArg2)
{
    FUN_142080fd0(apArg1, apArg2->m0);
    FUN_142080fd0(&apArg1->m20, apArg2->m8);
}
}   // namespace f4m_14229fd50

// @f4 0x14229fd80
namespace f4m_14229fd80 {
// src: PC_PDB_2019 0x14229fd80
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class IntervalTimer;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::AS3::IntervalTimer>;
}
}   // namespace f4m_14229fd80

// @f4 0x14229fdc0
namespace f4m_14229fdc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_14229fdc0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14229fdc0

// @f4 0x14229fe00
namespace f4m_14229fe00 {
// src: PC_PDB_2019 0x14229fe00
// Scaleform AS3 SPtr<ByteArray>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_utils
{
class ByteArray : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_utils::ByteArray>& SPtr<Instances::fl_utils::ByteArray>::operator=(Pickable<Instances::fl_utils::ByteArray> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14229fe00

// @f4 0x14229ff60
namespace f4m_14229ff60 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x1c];
    unsigned int m20; // +0x20
};

void FUN_140003110(Object*);
void FUN_1420c6890(void*);
void FUN_1420c6b30(void*);

Object* FUN_14229ff60(Object* apArg1, unsigned int apArg2)
{
    if (((int)(apArg1->m20 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m20 >> 9) & 1)) != 0)
        {
            FUN_1420c6b30(&apArg1->m20);
        }
        else
        {
            FUN_1420c6890(&apArg1->m20);
        }
    }
    if (((int)(apArg1->m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m0 >> 9) & 1)) != 0)
        {
            FUN_1420c6b30(apArg1);
        }
        else
        {
            FUN_1420c6890(apArg1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14229ff60

// @f4 0x14229ffe0
namespace f4m_14229ffe0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14229ffe0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_14229ffe0
