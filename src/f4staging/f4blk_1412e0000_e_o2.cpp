// src/f4staging/f4blk_1412e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <utility>

// @f4 0x1412ee0c0
namespace f4m_1412ee0c0 {
void FUN_141b10d10(void* arr, void* data, int at, int from, int n, int elemSize);

struct Entry { __int64 key; __int64 value; };
struct EntryArray {
    char pad0[8];
    Entry* data;                // +0x08
    char pad10[8];
    unsigned int count;         // +0x18
};
struct Kept_int { volatile int v; };

int FUN_1412ee0c0(EntryArray* self, __int64 key)
{
    unsigned int count = self->count;
    unsigned int flags = 0;
    Kept_int keep;
    keep.v = 0;
    Entry* it = 0;
    if (count)
        it = self->data;
    for (;;) {
        flags |= 1;
        Entry* end;
        if (count == 0)
            end = 0;
        else
            end = self->data + count;
        bool more = it != end;
        if (flags & 1)
            flags &= ~1u;
        if (!more)
            return count;
        if (it->key == key) {
            Entry* data = self->data;
            __int64 index = it - data;
            if (count == 1) {
                if (data) {
                    self->count = 0;
                    count = 0;
                    it = 0;
                    continue;
                }
            } else {
                FUN_141b10d10(&self->count, data, (int)index, (int)index + 1, count - (int)index - 1, 16);
                --self->count;
            }
            count = self->count;
            if (count == 0) {
                it = 0;
                continue;
            }
            it = self->data + (unsigned int)index;
            continue;
        }
        ++it;
    }
}
}   // namespace f4m_1412ee0c0

// @f4 0x1412ee260
namespace f4m_1412ee260 {
struct Object;
struct Type1_10;
struct Type2_0;
struct Arg2;

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg2
{
	unsigned char u0;
};

unsigned char FUN_1412ed870(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1412ee260(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = FUN_1412ed870(auiArg1, apThis->u8, apThis->p10->u0, apThis->u18);
	apThis->p0->u0 = (unsigned char)r0;
	unsigned int v0 = (unsigned char)r0;
	apArg2->u0 = (unsigned char)r0;
	return !(unsigned char)v0;
}
}   // namespace f4m_1412ee260

// @f4 0x1412ee2d0
namespace f4m_1412ee2d0 {
extern "C" bool FUN_1412ed930(void* self, void* a, void* b);

struct FUN_1412ed720_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool FUN_1412ee2d0(FUN_1412ed720_Struct* self, void* param)
{
    uint8_t result = (uint8_t)FUN_1412ed930(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace f4m_1412ee2d0

// @f4 0x1412ee380
namespace f4m_1412ee380 {
struct CachedErrorMessage1412ee380 {
    const void* const* vtable;
    const void* capture;
    void* message;
};

struct RegistrationLogContext1412ee380 {
    const char* linePrefix;
    const char* eventType;
    unsigned __int64 eventTarget;
    const void* registeredObj;
    const void* vm;
};

struct BSScriptIVirtualMachine1412ee380 {
    void** vtable;
};

struct BSScriptErrorLogger1412ee380;
typedef BSScriptErrorLogger1412ee380* (*GetErrorLoggerFn1412ee380)(const BSScriptIVirtualMachine1412ee380* vm);

extern const void* const DAT_142d8eb78[];
void FUN_14270a120(CachedErrorMessage1412ee380* error);
void FUN_14270a140(CachedErrorMessage1412ee380* error);
void FUN_141b41ca0(void** str);
void FUN_141b41e60(void** str);
void FUN_14270a8f0(BSScriptErrorLogger1412ee380* logger, CachedErrorMessage1412ee380* error, uint32_t severity);

namespace BSScript {
class Object;
class IVirtualMachine;
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1412ee380
void OutputEventRegistrationToLog(char const* apLinePrefix, char const* apEventType, unsigned __int64 aEventTarget,
                                  BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const& aspRegisteredObj,
                                  BSScript::IVirtualMachine const& aVM)
{
    RegistrationLogContext1412ee380 context;
    context.linePrefix = apLinePrefix;
    context.eventType = apEventType;
    context.eventTarget = aEventTarget;
    context.registeredObj = &aspRegisteredObj;
    context.vm = &aVM;

    const BSScriptIVirtualMachine1412ee380* vm = reinterpret_cast<const BSScriptIVirtualMachine1412ee380*>(&aVM);
    BSScriptErrorLogger1412ee380* logger = reinterpret_cast<GetErrorLoggerFn1412ee380>(vm->vtable[0x190 / 8])(vm);

    CachedErrorMessage1412ee380 error;
    FUN_14270a120(&error);
    error.vtable = DAT_142d8eb78;
    error.capture = &context;
    FUN_141b41ca0(&error.message);
    FUN_14270a8f0(logger, &error, 0);
    FUN_141b41e60(&error.message);
    FUN_14270a140(&error);
}

}
}
}   // namespace f4m_1412ee380

// @f4 0x1412ee540
namespace f4m_1412ee540 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void FUN_1412f3800(void* object, void* context, ArgList* args);

void FUN_1412ee540(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    FUN_1412f3800(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ee540

// @f4 0x1412ee5b0
namespace f4m_1412ee5b0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void FUN_1412f8680(void* object, void* context, ArgList* args);

void FUN_1412ee5b0(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    FUN_1412f8680(&object->unknown008, context, &args);
}
}   // namespace f4m_1412ee5b0

// @f4 0x1412ee620
namespace f4m_1412ee620 {
// src: PC_PDB_2019 0x1412ee620
// void GameScript::Internal::HitRegistrationList::HandleEvent(...) (Game/Script/EventHandlers/
// BGSGameScriptCombatEventHandler.cpp): under the script memory context (0x12), walks the registration map and
// removes the registrations whose hit filters the event satisfies (they get the event sent to them).

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class TESForm;
class TESObjectREFR;
class BGSProjectile;
class BSFixedString;

namespace BSScript
{
    class IVirtualMachine;
}

// src: symbol map (HitFilterVisitor, the ConditionalRemoveImpl functor): every hit detail, by reference.
struct HitFilterVisitor
{
    HitFilterVisitor(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* const& apCause,
                     const TESForm* const& apSource, const BGSProjectile* const& apProjectile, const bool& abPowerHit,
                     const bool& abSneakHit, const bool& abBashHit, const bool& abBlockHit, const BSFixedString& arMaterial) :
        rCause(apCause),
        rSource(apSource),
        rProjectile(apProjectile),
        rPowerHit(abPowerHit),
        rSneakHit(abSneakHit),
        rBashHit(abBashHit),
        rBlockHit(abBlockHit),
        rVM(aVM),
        rTarget(aTarget),
        rMaterial(arMaterial)
    {
    }

    const TESObjectREFR* const& rCause;         // 00
    const TESForm* const& rSource;              // 08
    const BGSProjectile* const& rProjectile;    // 10
    const bool& rPowerHit;                      // 18
    const bool& rSneakHit;                      // 20
    const bool& rBashHit;                       // 28
    const bool& rBlockHit;                      // 30
    BSScript::IVirtualMachine& rVM;             // 38
    const TESObjectREFR& rTarget;               // 40
    const BSFixedString& rMaterial;             // 48

private:
    HitFilterVisitor& operator=(const HitFilterVisitor&);
};

// src: PC_PDB_2019 (BSTScatterTableBase<...HitFilterSet...>::ConditionalRemoveImpl<HitFilterVisitor>)
struct HitRegistrationTable;
void FUN_1412f6150(HitRegistrationTable* apTable, const HitFilterVisitor& arVisitor) throw();

// src: PC_PDB_2019 (BSTScatterTableBase<...>, reduced)
struct HitRegistrationTable
{
    uint32_t uiPad00;           // 00
    uint32_t uiSize;            // 04
};

// src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>, reduced: its
// scatter table base sits at +8)
struct HitRegistrationMap
{
    void* pUnk00;               // 00
    HitRegistrationTable kTable;    // 08
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::HitRegistrationList)
        class HitRegistrationList
        {
        public:
            void HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* apCause,
                             const TESForm* apSource, const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                             bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial);

            uint32_t uiRefCount;            // 00 (BSIntrusiveRefCounted)
            HitRegistrationMap RegistrationMap;     // 08
        };

        void HitRegistrationList::HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget,
                                              const TESObjectREFR* apCause, const TESForm* apSource,
                                              const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                                              bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial)
        {
            MemoryContextScope scope(0x12);
            FUN_1412f6150(&RegistrationMap.kTable, HitFilterVisitor(aVM, aTarget, apCause, apSource, apProjectile, abPowerHit,
                                                                abSneakHit, abBashHit, abBlockHit, arMaterial));
        }
    }
}
}   // namespace f4m_1412ee620

// @f4 0x1412ee6d0
namespace f4m_1412ee6d0 {
void FUN_1412fb4c0(char*, uint64_t*, void*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412ee6d0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint64_t out2;
    out1.f0 = arg3;
    out1.f8 = arg1;
    FUN_1412fb4c0((arg0 + 0x8), &out2, &out1, arg1, arg2, arg3);
}
}   // namespace f4m_1412ee6d0

// @f4 0x1412ee720
namespace f4m_1412ee720 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412ee720
{
    explicit ScopedMemoryContext_1412ee720(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1412ee720() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Pair_1412ee720
{
    void* second;
    void* first;
};

struct Inner_1412ee720
{
    char data[8];
};

void FUN_1412fa1e0(Inner_1412ee720* self, Pair_1412ee720* pair, void* a, void* b, void* c, void* d) throw();

struct Object_1412ee720
{
    char pad[8];
    Inner_1412ee720 inner;      // 0x08

    void FUN_1412ee720(void* a, void* b, void* c, void* d);
};

void Object_1412ee720::FUN_1412ee720(void* a, void* b, void* c, void* d)
{
    ScopedMemoryContext_1412ee720 memoryContext(0x12);
    Pair_1412ee720 pair;
    pair.second = c;
    pair.first = a;
    FUN_1412fa1e0(&inner, &pair, a, b, c, d);
}
}   // namespace f4m_1412ee720

// @f4 0x1412ee790
namespace f4m_1412ee790 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FUN_1412ee790(Arg* arg);
};

void FUN_1412f5f50(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_1412ee790(Arg* arg)
{
    Arg* copy = arg;
    FUN_1412f5f50(&member, &copy);
}
}   // namespace f4m_1412ee790

// @f4 0x1412ee7c0
namespace f4m_1412ee7c0 {
void FUN_1412f7b70(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412ee7c0(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    FUN_1412f7b70((arg0 + 0x10), &out1);
}
}   // namespace f4m_1412ee7c0

// @f4 0x1412ee7f0
namespace f4m_1412ee7f0 {
// The captures handed to the per-entry visit: five pointer-sized values.
struct EntryVisitor {
    const void* unk00;
    const void* unk08;
    const void* unk10;
    const void* unk18;
    const void* unk20;
};

// The table walked at +0x10 of the owner.
struct EntryTable {
    void FUN_1412f7e50(const EntryVisitor& visitor);
};

struct EntryOwner {
    void* unk00;
    void* unk08;
    EntryTable table;

    void FUN_1412ee7f0(const void* a, const void* b, const void* c, const void* d, const void* e);
};

// Visits every entry of the table with the given captures.
void EntryOwner::FUN_1412ee7f0(const void* a, const void* b, const void* c, const void* d, const void* e)
{
    EntryVisitor visitor = { a, b, c, d, e };
    table.FUN_1412f7e50(visitor);
}
}   // namespace f4m_1412ee7f0

// @f4 0x1412ee890
namespace f4m_1412ee890 {
struct ScriptObject;
struct HandleTarget;

void* FUN_1412ece70(HandleTarget* target, void* handle, ScriptObject* first, ScriptObject* second, uint32_t a,
                    uint32_t b, uint32_t c, uint32_t d, uint8_t flag);

// Lambda-style forwarder: every capture is held by reference and dereferenced into the call.
struct ForwardCapture {
    void** handle;
    ScriptObject** first;
    ScriptObject** second;
    uint32_t* a;
    uint32_t* b;
    uint32_t* c;
    uint32_t* d;
    uint8_t* flag;

    void* FUN_1412ee890(HandleTarget** target);
};

void* ForwardCapture::FUN_1412ee890(HandleTarget** target)
{
    return FUN_1412ece70(*target, *handle, *first, *second, *a, *b, *c, *d, *flag);
}
}   // namespace f4m_1412ee890

// @f4 0x1412ee960
namespace f4m_1412ee960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object10* m0; // +0x0
    Object9* m8; // +0x8
    Object8* m10; // +0x10
    Object7* m18; // +0x18
    Object6* m20; // +0x20
    Object5* m28; // +0x28
    Object4* m30; // +0x30
    Object3* m38; // +0x38
};

struct Object2
{
    Object13* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    Object12* m0; // +0x0
};

struct Object9
{
    Object11* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};

struct Object11
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object12
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object13
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

void FUN_1412f46a0(void*, void*, unsigned char, void*);

void FUN_1412ee960(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    Object13* value = apArg2->m0;
    int value2 = apArg1->m38->m0;
    int value3 = apArg1->m30->m0;
    int value4 = apArg1->m28->m0;
    int value5 = apArg1->m20->m0;
    int value6 = apArg1->m18->m0;
    Object12* value7 = apArg1->m10->m0;
    Object11* value8 = apArg1->m8->m0;
    tmp.m0 = apArg1->m0->m0;
    int value9;
    if (value8 != 0)
    {
        value9 = value8->m14;
    }
    else
    {
        value9 = 0;
    }
    tmp.m8 = value9;
    int value10 = 0;
    if (value7 != 0)
    {
        value10 = value7->m14;
    }
    tmp.mc = value10;
    tmp.m10 = value6;
    tmp2 = &tmp;
    tmp.m14 = value5;
    tmp.m18 = value4;
    tmp.m1c = value3;
    tmp.m20 = value2;
    FUN_1412f46a0(&value->m8, &tmp2, 1, value);
}
}   // namespace f4m_1412ee960

// @f4 0x1412eed60
namespace f4m_1412eed60 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptType {
  union {
    uintptr_t bits;
    unsigned raw;
  };
  ScriptType(unsigned kind) {
    bits = 0;
    raw = kind;
  }
};
struct Variable {
  ScriptType type;
  uintptr_t value;
  Variable(const ScriptType &kind) : type(kind), value(0) {}
  void swap(Variable &other) {
    std::swap(type, other.type);
    std::swap(value, other.value);
  }
};
struct Arguments {
  void *heap;
  Variable *data;
};
struct Object;
struct VM;
struct FixedString {
  const char *entry;
};
extern void FUN_140551440(Arguments *, unsigned);
extern Variable FUN_1412f1100(Object *, VM *);
extern Variable FUN_1412f1330(Object *, VM *);
extern Variable FUN_1412f1560(Object *, VM *);
extern void FUN_1426f0960(Variable *);
extern void FUN_1426ef070(Variable *, FixedString *);
extern unsigned FUN_1404de1a0(const Variable *);
struct EventArguments {
  Object *sender;
  VM *vm;
  Object **source;
  Object **target;
  Object **extra;
  bool *firstFlag, *secondFlag, *thirdFlag, *fourthFlag;
  FixedString *name;
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  void restore() const { DAT_146a8c9c0 = previous; }
};
bool FUN_1412eed60(const EventArguments &event, Arguments &arguments) {
  MemoryContext context;
  FUN_140551440(&arguments, 9);
  {
    Variable temporary = FUN_1412f1100(event.sender, event.vm);
    temporary.swap(arguments.data[0]);
    FUN_1426f0960(&temporary);
  }
  {
    Variable temporary = FUN_1412f1100(*event.source, event.vm);
    temporary.swap(arguments.data[1]);
    FUN_1426f0960(&temporary);
  }
  {
    Variable temporary = FUN_1412f1330(*event.target, event.vm);
    temporary.swap(arguments.data[2]);
    FUN_1426f0960(&temporary);
  }
  {
    Variable temporary = FUN_1412f1560(*event.extra, event.vm);
    temporary.swap(arguments.data[3]);
    FUN_1426f0960(&temporary);
  }
  {
    bool value = *event.firstFlag;
    Variable temporary(5);
    if (FUN_1404de1a0(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[4]);
    FUN_1426f0960(&temporary);
  }
  {
    bool value = *event.secondFlag;
    Variable temporary(5);
    if (FUN_1404de1a0(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[5]);
    FUN_1426f0960(&temporary);
  }
  {
    bool value = *event.thirdFlag;
    Variable temporary(5);
    if (FUN_1404de1a0(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[6]);
    FUN_1426f0960(&temporary);
  }
  {
    bool value = *event.fourthFlag;
    Variable temporary(5);
    if (FUN_1404de1a0(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[7]);
    FUN_1426f0960(&temporary);
  }
  {
    Variable name(2);
    FUN_1426ef070(&name, event.name);
    name.swap(arguments.data[8]);
    FUN_1426f0960(&name);
  }
  context.restore();
  return true;
}
}   // namespace f4m_1412eed60
