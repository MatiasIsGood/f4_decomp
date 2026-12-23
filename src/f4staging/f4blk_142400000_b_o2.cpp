// src/f4staging/f4blk_142400000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14240b070
namespace f4m_14240b070 {
extern void (*DAT_146593b80)(void* target, void* slot);
extern int32_t DAT_146593b88;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_14240b070(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146593b80(anchor + DAT_146593b88, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_14240b070

// @f4 0x14240b0e0
namespace f4m_14240b0e0 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_1465937f8;
extern void (*DAT_1465937f0)(char* destination, char* text, bool flag);

void FUN_14240b0e0(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465937f0(data + DAT_1465937f8, text, flag);
}
}   // namespace f4m_14240b0e0

// @f4 0x14240b140
namespace f4m_14240b140 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146593b10;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_14240b140(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593b10)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_14240b140

// @f4 0x14240b1b0
namespace f4m_14240b1b0 {
extern void (*DAT_146593b90)(void* target, void* slot);
extern int32_t DAT_146593b98;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_14240b1b0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146593b90(anchor + DAT_146593b98, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_14240b1b0

// @f4 0x14240b220
namespace f4m_14240b220 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_14240b220
{
    virtual ~NativeBaseA_14240b220();
};

struct NativeBaseB_14240b220
{
    virtual ~NativeBaseB_14240b220();
};

struct NativeTarget_14240b220 : NativeBaseA_14240b220, NativeBaseB_14240b220
{
};

extern void (NativeTarget_14240b220::*DAT_146593800)(bool& result);

struct CallState_14240b220
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_14240b220
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_14240b220* target;  // 0x10
};

struct ResultValue_14240b220
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_14240b220(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_14240b220
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_14240b220 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_14240b220* state;
    ResultSlot_14240b220* out;
    bool result;
};

void FUN_14240b220(void* self, CallState_14240b220* state, CallArgs_14240b220* args, ResultSlot_14240b220* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593800)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_14240b220* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_14240b220(flag);
    }
}
}   // namespace f4m_14240b220

// @f4 0x14240b290
namespace f4m_14240b290 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146593b28;
extern void (*DAT_146593b20)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_14240b290(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146593b20(DAT_146593b28 + base, request.target, request.amount);
    }
}
}   // namespace f4m_14240b290

// @f4 0x14240b320
namespace f4m_14240b320 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f161f0;
extern const void* const DAT_142f175e0[];
extern const void* const DAT_142f17640[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f175e0;
    }
    static Pickable<InteractiveObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class InteractiveObjectEx;
}}

namespace Classes { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(ClassTraits::fl_gfx::InteractiveObjectEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f17640;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f161f0 (TypeInfo "InteractiveObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::InteractiveObjectEx> ClassTraits::fl_gfx::InteractiveObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InteractiveObjectEx> ctr(new (mh) InteractiveObjectEx(vm, DAT_142f161f0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::InteractiveObjectEx> itr(static_cast<InstanceTraits::fl_gfx::InteractiveObjectEx*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f161f0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::InteractiveObjectEx> cl(new (mh) Classes::fl_gfx::InteractiveObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240b320

// @f4 0x14240b5b0
namespace f4m_14240b5b0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_146593b30;
extern int32_t DAT_146593b38;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_14240b5b0(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_146593b30(holder->unk10 + DAT_146593b38, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_14240b5b0

// @f4 0x14240b660
namespace f4m_14240b660 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b660(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b660

// @f4 0x14240b680
namespace f4m_14240b680 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b680(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b680

// @f4 0x14240b6a0
namespace f4m_14240b6a0 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b6a0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b6a0

// @f4 0x14240b6c0
namespace f4m_14240b6c0 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b6c0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b6c0

// @f4 0x14240b6e0
namespace f4m_14240b6e0 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b6e0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b6e0

// @f4 0x14240b700
namespace f4m_14240b700 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b700(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b700

// @f4 0x14240b720
namespace f4m_14240b720 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b720(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b720

// @f4 0x14240b740
namespace f4m_14240b740 {
void FUN_1420be0d0(void* apThis);

void* FUN_14240b740(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_14240b740

// @f4 0x14240b780
namespace f4m_14240b780 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char DAT_142ed8740[];

void FUN_1420852c0(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void FUN_1420c6b30(void* a_value);
void FUN_1420c6890(void* a_value);

void FUN_14240b780(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b780
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b780 value;
    value.type = 0;
    value.objectInterface = 0;
    FUN_1420852c0(a_owner, DAT_142ed8740, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
    }
}
}   // namespace f4m_14240b780

// @f4 0x14240b7e0
namespace f4m_14240b7e0 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char DAT_142f15c50[];

void FUN_1420852c0(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void FUN_1420c6b30(void* a_value);
void FUN_1420c6890(void* a_value);

void FUN_14240b7e0(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b7e0
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b7e0 value;
    value.type = 0;
    value.objectInterface = 0;
    FUN_1420852c0(a_owner, DAT_142f15c50, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
    }
}
}   // namespace f4m_14240b7e0

// @f4 0x14240b840
namespace f4m_14240b840 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char DAT_142f031b0[];

void FUN_1420852c0(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void FUN_1420c6b30(void* a_value);
void FUN_1420c6890(void* a_value);

void FUN_14240b840(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b840
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b840 value;
    value.type = 0;
    value.objectInterface = 0;
    FUN_1420852c0(a_owner, DAT_142f031b0, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) FUN_1420c6b30(&value); else FUN_1420c6890(&value);
    }
}
}   // namespace f4m_14240b840

// @f4 0x14240b8a0
namespace f4m_14240b8a0 {
extern "C" void FUN_142081560(void* self, void* obj);
extern "C" void FUN_1420c6790(void* self);

struct RefCounted_1423ba2c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

extern "C" void FUN_14240b8a0(void* self, RefCounted_1423ba2c0** objPtr)
{
    RefCounted_1423ba2c0* obj = *objPtr;
    if (obj != nullptr) {
        obj->flags = (obj->flags + 1) & 0x8fbfffff;
    }
    FUN_142081560(self, obj);
    if (obj != nullptr && (reinterpret_cast<uintptr_t>(obj) & 1) == 0) {
        uint32_t flags = obj->flags;
        if ((flags & 0x3fffff) != 0) {
            obj->flags = flags - 1;
            FUN_1420c6790(obj);
        }
    }
}
}   // namespace f4m_14240b8a0

// @f4 0x14240b990
namespace f4m_14240b990 {
// src: PDB 1.10.155 0x14240b990

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;

class String
{
public:
    const char* ToCStr() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return reinterpret_cast<const char*>(base + 12);
    }

    UPInt GetSize() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return *reinterpret_cast<const UPInt*>(base) & 0x7FFFFFFFFFFFFFFFui64;
    }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseHashFunctor
    {
        static UPInt GetHash(const String& str)
        {
            return String::BernsteinHashFunctionCIS(str.ToCStr(), str.GetSize(), 5381);
        }
    };

private:
    const char* pData;
};

namespace Render
{
namespace Text
{
struct ImageDesc;
}
}

template<class T>
class Ptr
{
public:
    T* pObject;
};

template<class Value, class HashF>
struct StringLH_HashNode
{
    typedef String KeyType;
    typedef Value ValueType;

    struct NodeHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    struct NodeAltHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    String Key;
};

template<class T, int Alignment>
struct AllocatorLH
{
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashNode Node;
    UPInt Hash;
    UPInt Reserved0;
    UPInt Reserved1;
};

template<class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    Entry* Entries;

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

public:
    template<class K>
    SInt64 FindIndexCore(const K& key, UPInt hash) const
    {
        return findIndexCore(key, hash);
    }
};

typedef Render::Text::ImageDesc ImageDescType;
typedef Ptr<ImageDescType> ImageDescPtr;
typedef StringLH_HashNode<ImageDescPtr, String::NoCaseHashFunctor> AltNode;
typedef AllocatorLH<ImageDescPtr, 2> AltAllocator;
typedef HashsetCachedNodeEntry<AltNode, AltNode::NodeHashF> AltEntry;
typedef HashSetBase<AltNode, AltNode::NodeHashF, AltNode::NodeAltHashF, AltAllocator, AltEntry> AltHashSet;

}

void* FUN_14240b990(Scaleform::AltHashSet* self, const Scaleform::String& key)
{
    if (self->Entries)
    {
        Scaleform::UPInt hash = Scaleform::AltNode::NodeHashF::GetHash(key);
        Scaleform::AltEntry* entries = self->Entries;
        Scaleform::SInt64 index = self->FindIndexCore(key, hash & entries->Hash);

        if (index >= 0)
            return &entries[index + 1];
    }
    return 0;
}
}   // namespace f4m_14240b990

// @f4 0x14240be60
namespace f4m_14240be60 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_14240be60(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_14240be60

// @f4 0x14240bff0
namespace f4m_14240bff0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_14240bff0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_14240bff0
