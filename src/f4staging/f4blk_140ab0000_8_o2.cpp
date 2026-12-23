// src/f4staging/f4blk_140ab0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x140ab8470
namespace f4m_140ab8470 {
extern int DAT_145a66328;
extern int DAT_145a66338;
extern unsigned char DAT_145a66320[];
extern unsigned char DAT_145a66330[];
unsigned char FUN_140ab8530(void*, void*, void*, int);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bcb0c0();
void FUN_142bcb0d0();

void FUN_140ab8470(void* apArg1, void* apArg2)
{
    if ((DAT_145a66338 & 1) == 0)
    {
        DAT_145a66338 = DAT_145a66338 | 1;
        FUN_141b41d40(DAT_145a66330, "SpecialActivate");
        FUN_142936bcc(FUN_142bcb0d0);
    }
    unsigned char result3 = FUN_140ab8530((uint8_t*)apArg1 - 0x10, apArg2, DAT_145a66330, 0);
    if (result3 == 0)
    {
        if ((DAT_145a66328 & 1) == 0)
        {
            DAT_145a66328 = DAT_145a66328 | 1;
            FUN_141b41d40(DAT_145a66320, "SecondaryActivate");
            FUN_142936bcc(FUN_142bcb0c0);
        }
        FUN_140ab8530((uint8_t*)apArg1 - 0x10, apArg2, DAT_145a66320, 1);
    }
}
}   // namespace f4m_140ab8470

// @f4 0x140ab8610
namespace f4m_140ab8610 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Sub_140ab8610 {
    uint8_t unk00[8];
    uint8_t flag8;
    uint8_t flag9;
    uint8_t unka[2];
    BSSpinLock lock;
};

struct Obj_140ab8610 {
    uint8_t unk00[0x4f8];
    Sub_140ab8610 sub;
};

extern "C" void FUN_140acada0(Sub_140ab8610* sub);

uint32_t FUN_140ab8610(Obj_140ab8610* self) {
    Sub_140ab8610* sub = &self->sub;
    LockGuard guard(&sub->lock);
    if (sub->flag9) {
        sub->flag8 = 1;
    } else {
        sub->flag8 = 1;
        sub->flag9 = 1;
    }
    FUN_140acada0(sub);
    return 0;
}
}   // namespace f4m_140ab8610

// @f4 0x140ab8690
namespace f4m_140ab8690 {
void FUN_1400244d0(BSSpinLock* lock, uint8_t flag);
void FUN_140acada0(void* object);

struct LockedState_140ab8690 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t flag08;
    uint8_t flag09;
    uint8_t unk0a;
    uint8_t unk0b;
    BSSpinLock lock;
};

struct Owner_140ab8690 {
    uint8_t unk000[0x4f0];
    LockedState_140ab8690 state;
};

int FUN_140ab8690(Owner_140ab8690* owner)
{
    LockedState_140ab8690* state = &owner->state;
    BSSpinLock* lock = &state->lock;

    FUN_1400244d0(lock, 0);

    if (state->flag09 != 0)
    {
        state->flag08 = 0;
    }
    else
    {
        state->flag08 = 0;
        state->flag09 = 1;
    }

    FUN_140acada0(state);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return 0;
}
}   // namespace f4m_140ab8690

// @f4 0x140ab8720
namespace f4m_140ab8720 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ab8720(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140ab8720

// @f4 0x140ab8750
namespace f4m_140ab8750 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ab8750(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140ab8750

// @f4 0x140ab8770
namespace f4m_140ab8770 {
extern "C" {
    void FUN_14040bb30(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* FUN_140ab8770(TargetObject* self, void* param_rdx) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    FUN_14040bb30(param_rdx, self);
    return self;
}
}   // namespace f4m_140ab8770

// @f4 0x140ab87a0
namespace f4m_140ab87a0 {
class TaskManager;
extern TaskManager* DAT_145aa4388;  // the object the event is sent to

void FUN_140560d00(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. Asks for a float about the subject with event 0x4a (zero when unanswered).
float FUN_140ab87a0(void* subject)
{
    float result = 0.0f;
    FUN_140560d00(0x4a, DAT_145aa4388, subject, &result);
    return result;
}
}   // namespace f4m_140ab87a0

// @f4 0x140ab87e0
namespace f4m_140ab87e0 {
class TaskManager;
extern TaskManager* DAT_145aa4388;  // the object the event is sent to

void FUN_140560d00(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. What event 0x51 fills: a pointer and a word.
struct EventAnswer51 {
    void* object;    // 00
    uint32_t value;  // 08
};

// src: reasoned name (a getter returning a small struct). Asks for the answer about the subject with event 0x51.
EventAnswer51* FUN_140ab87e0(EventAnswer51* answer, void* subject)
{
    answer->object = 0;
    answer->value = 0;
    FUN_140560d00(0x51, DAT_145aa4388, subject, answer);
    return answer;
}
}   // namespace f4m_140ab87e0

// @f4 0x140ab8830
namespace f4m_140ab8830 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x3b0.
struct ValueSource3B0 {
    char unk00[0x3b0];
    char value[1];  // 3b0
};

void FUN_140acbcb0(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder3B0 {
    ValueSource3B0* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* FUN_140ab8830(const ValueSourceHolder3B0* holder, CopiedValue* out)
{
    FUN_140acbcb0(holder->source->value, out);
    return out;
}
}   // namespace f4m_140ab8830

// @f4 0x140ab8870
namespace f4m_140ab8870 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x4c8.
struct ValueSource4C8 {
    char unk00[0x4c8];
    char value[1];  // 4c8
};

void FUN_140acbc20(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder4C8 {
    ValueSource4C8* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* FUN_140ab8870(const ValueSourceHolder4C8* holder, CopiedValue* out)
{
    FUN_140acbc20(holder->source->value, out);
    return out;
}
}   // namespace f4m_140ab8870

// @f4 0x140ab88b0
namespace f4m_140ab88b0 {
void* __fastcall FUN_140ac76c0(void* a1);

bool __fastcall FUN_140ab88b0(void** a1) {
    void* pResult = FUN_140ac76c0(*a1);
    if (*(uint8_t*)((uint8_t*)pResult + 1) != 0) {
        void* pResult2 = FUN_140ac76c0(*a1);
        if (*(uint8_t*)pResult2 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab88b0

// @f4 0x140ab88f0
namespace f4m_140ab88f0 {
class TestedGlobal;

extern TestedGlobal* DAT_1459d9dd0;  // the object tested

bool FUN_140c1ffd0(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool FUN_140ab88f0()
{
    if (DAT_1459d9dd0 && FUN_140c1ffd0(DAT_1459d9dd0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ab88f0

// @f4 0x140ab8920
namespace f4m_140ab8920 {
class TestedGlobal;

extern TestedGlobal* DAT_1459d9dd0;  // the object tested

bool FUN_140c1ffd0(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool FUN_140ab8920()
{
    if (DAT_1459d9dd0 && FUN_140c1ffd0(DAT_1459d9dd0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ab8920

// @f4 0x140ab8970
namespace f4m_140ab8970 {
struct Object;
struct Type1_0;
struct Localm58;
struct Type3_50;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x24];
	unsigned char u48;
	char pad49[0x7];
	Type3_50* p50;
};

struct Localm58
{
	char pad00[0x50];
};

struct Member3b0_Type3_50
{
	char data[0x8];
};

struct Type3_50
{
	char pad00[0x3b0];
	Member3b0_Type3_50 k3b0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
};

void FUN_140acbcb0(void*, void*);
void FUN_140ad3210(Type1_0*, void*);

Arg1* FUN_140ab8970(Object* apThis, Arg1* apArg1)
{
	Localm58 kLocalm58;
	Type1_0* v0 = apThis->p0;
	if (!v0->u48)
	{
	FUN_140acbcb0(&v0->p50->k3b0, &kLocalm58);
	FUN_140ad3210(v0, &kLocalm58);
	}
	apArg1->u0 = v0->u0;
	apArg1->u4 = v0->u4;
	apArg1->u8 = v0->u8;
	apArg1->uc = v0->uc;
	apArg1->u10 = v0->u10;
	apArg1->u18 = v0->u18;
	apArg1->u20 = v0->u20;
	return apArg1;
}
}   // namespace f4m_140ab8970

// @f4 0x140ab8a00
namespace f4m_140ab8a00 {
class LookupGetterKey_140ab8a00;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140ab8a00 {
    uint32_t field;  // 0
};

LookupGetterRecord_140ab8a00* FUN_140ac8a30(LookupGetterKey_140ab8a00* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140ab8a00 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140ab8a00 {
public:
    LookupGetterValue_140ab8a00 FUN_140ab8a00();

    LookupGetterKey_140ab8a00* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140ab8a00 LookupGetter_140ab8a00::FUN_140ab8a00()
{
    LookupGetterValue_140ab8a00 result;
    result.value = FUN_140ac8a30(key)->field;
    return result;
}
}   // namespace f4m_140ab8a00

// @f4 0x140ab8a40
namespace f4m_140ab8a40 {
extern "C" void* FUN_140ac8a30(void* self);

struct Cls_140ab8a40 {
    void* unk00;
};

extern "C" uint32_t* FUN_140ab8a40(Cls_140ab8a40* self, uint32_t* out)
{
    void* result = FUN_140ac8a30(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8);
    *out = value;
    return out;
}
}   // namespace f4m_140ab8a40

// @f4 0x140ab8a80
namespace f4m_140ab8a80 {
extern "C" void* FUN_140ac8a30(void* self);

struct Cls_140ab8a80 {
    void* unk00;
};

extern "C" uint32_t* FUN_140ab8a80(Cls_140ab8a80* self, uint32_t* out)
{
    void* result = FUN_140ac8a30(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0xc);
    *out = value;
    return out;
}
}   // namespace f4m_140ab8a80

// @f4 0x140ab8ae0
namespace f4m_140ab8ae0 {
void FUN_1409e7980(void*, void*);

void* FUN_140ab8ae0(void* apArg1, void* apArg2)
{
    FUN_1409e7980(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_140ab8ae0

// @f4 0x140ab8b00
namespace f4m_140ab8b00 {
void FUN_1409e7980(void* apThis);

void* FUN_140ab8b00(void* apThis)
{
	FUN_1409e7980(apThis);
	return apThis;
}
}   // namespace f4m_140ab8b00

// @f4 0x140ab8b40
namespace f4m_140ab8b40 {
extern "C" uint32_t* FUN_140ac8a30(void* self);
extern "C" void FUN_14000ab60(void* self, void* out);

struct FUN_140ab8b40_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* FUN_140ab8b40(FUN_140ab8b40_Struct** self, void* out)
{
    FUN_140ab8b40_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = FUN_140ac8a30((void*)obj->unk08);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        obj->unk00 = *val;
        if (obj->unk04 == 0) {
            obj->unk04 = 1;
        }
    }
    *(uint64_t*)out = 0;
    FUN_14000ab60(obj, out);
    return out;
}
}   // namespace f4m_140ab8b40

// @f4 0x140ab8bb0
namespace f4m_140ab8bb0 {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (FUN_140ac8a30, handle at +8), then the handle is resolved into a smart pointer (FUN_14000ab60, the
// handle manager's GetSmartPointer). Real names unknown.

struct TESObjectREFR;

// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle140ab8bb0
{
    uint32_t handle;
};

void FUN_14000ab60(const ObjectRefHandle140ab8bb0& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;   // 00
    bool hasValue;   // 04
};

struct Target140ab8bb0
{
    char unk00[0x08];
    ObjectRefHandle140ab8bb0 handle;   // 08
};

struct Source140ab8bb0;
Target140ab8bb0* FUN_140ac8a30(Source140ab8bb0* source);

struct Cache140ab8bb0
{
    BSTOptional<ObjectRefHandle140ab8bb0> handle;   // 00
    Source140ab8bb0* source;                        // 08
};

struct Getter140ab8bb0
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache140ab8bb0* cache;   // 00
};

NiPointer<TESObjectREFR> Getter140ab8bb0::GetReference() const
{
    Cache140ab8bb0* data = cache;
    if (!data->handle.has_value())
        data->handle = FUN_140ac8a30(data->source)->handle;
    NiPointer<TESObjectREFR> refr;
    FUN_14000ab60(data->handle.value(), refr);
    return refr;
}
}   // namespace f4m_140ab8bb0

// @f4 0x140ab8c20
namespace f4m_140ab8c20 {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (FUN_140ac8a30, handle at +0xc), then the handle is resolved into a smart pointer (FUN_14000ab60, the
// handle manager's GetSmartPointer). Real names unknown.

struct TESObjectREFR;

// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle140ab8c20
{
    uint32_t handle;
};

void FUN_14000ab60(const ObjectRefHandle140ab8c20& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;   // 00
    bool hasValue;   // 04
};

struct Target140ab8c20
{
    char unk00[0x0c];
    ObjectRefHandle140ab8c20 handle;   // 0c
};

struct Source140ab8c20;
Target140ab8c20* FUN_140ac8a30(Source140ab8c20* source);

struct Cache140ab8c20
{
    BSTOptional<ObjectRefHandle140ab8c20> handle;   // 00
    Source140ab8c20* source;                        // 08
};

struct Getter140ab8c20
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache140ab8c20* cache;   // 00
};

NiPointer<TESObjectREFR> Getter140ab8c20::GetReference() const
{
    Cache140ab8c20* data = cache;
    if (!data->handle.has_value())
        data->handle = FUN_140ac8a30(data->source)->handle;
    NiPointer<TESObjectREFR> refr;
    FUN_14000ab60(data->handle.value(), refr);
    return refr;
}
}   // namespace f4m_140ab8c20

// @f4 0x140ab8d10
namespace f4m_140ab8d10 {
extern "C" void FUN_140acbcb0(void* self, void* out);
extern "C" void FUN_140ad3210(void* self, void* in);
extern "C" void* FUN_140ac67a0(void* self);

struct Obj_140ab8d10 {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer_140ab8d10 {
    Obj_140ab8d10* unk00;
    void* unk08;
};

extern "C" bool FUN_140ab8d10(Outer_140ab8d10* self)
{
    Obj_140ab8d10* obj = self->unk00;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        FUN_140acbcb0(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        FUN_140ad3210(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = FUN_140ac67a0(self->unk08);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab8d10

// @f4 0x140ab8db0
namespace f4m_140ab8db0 {
extern "C" void FUN_140acbcb0(void* self, void* out);
extern "C" void FUN_140ad3210(void* self, void* in);
extern "C" void* FUN_140ac6f80(void* self);

struct Obj_140ab8d10 {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer_140ab8d10 {
    Obj_140ab8d10* unk00;
    void* unk08;
};

extern "C" bool FUN_140ab8db0(Outer_140ab8d10* self)
{
    Obj_140ab8d10* obj = self->unk00;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        FUN_140acbcb0(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        FUN_140ad3210(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = FUN_140ac6f80(self->unk08);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab8db0

// @f4 0x140ab8e50
namespace f4m_140ab8e50 {
// FUN_140ab8e50
struct Buffer_140ab8e50 {
    char data[0x50];
};

struct Inner_140ab8e50 {
    char data[0x10];
};

struct Source_140ab8e50 {
    char pad[0x3b0];
    Inner_140ab8e50 inner;      // 0x3b0
};

struct Target_140ab8e50 {
    char pad0[0x38];
    bool ready;             // 0x38
    char pad1[0xf];
    bool filled;            // 0x48
    char pad2[7];
    Source_140ab8e50* source;   // 0x50
};

struct Context_140ab8e50 {
    Target_140ab8e50* target;   // 0x00
    void* lookup;               // 0x08
};

void FUN_140acbcb0(Inner_140ab8e50* src, Buffer_140ab8e50* out);
void FUN_140ad3210(Target_140ab8e50* target, Buffer_140ab8e50* in);
void** FUN_140ac8680(void* lookup);

bool FUN_140ab8e50(Context_140ab8e50* ctx)
{
    Target_140ab8e50* t = ctx->target;
    if (!t->filled) {
        Buffer_140ab8e50 buf;
        FUN_140acbcb0(&t->source->inner, &buf);
        FUN_140ad3210(t, &buf);
    }
    if (t->ready) {
        void** r = FUN_140ac8680(ctx->lookup);
        if (*r)
            return true;
    }
    return false;
}
}   // namespace f4m_140ab8e50

// @f4 0x140ab8ee0
namespace f4m_140ab8ee0 {
class LookupKey8EE0;
void** FUN_140ac8cd0(LookupKey8EE0* key);  // the slot for the key

// src: reasoned name. Whether the held key's slot holds something.
bool FUN_140ab8ee0(LookupKey8EE0* const* holder)
{
    return *FUN_140ac8cd0(*holder) != 0;
}
}   // namespace f4m_140ab8ee0

// @f4 0x140ab8f30
namespace f4m_140ab8f30 {
// HUDRolloverModel.cpp: a [&] lambda choosing a rollover reference from three cached
// conditions, each paired with a cached handle taken from the view caster data.

extern int DAT_1438cce04;   // the invalid handle value

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() : uiHandle(DAT_1438cce04) {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    ObjectRefHandle hActivate;   // 0C
    void*           pUnk10;      // 10
    void*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool FUN_140ab8d10(const void* apCalculation);
bool FUN_140ab8db0(const void* apCalculation);
bool FUN_140ab8e50(const void* apCalculation);

struct ConditionA { typedef bool result_type; void* pCapture; bool operator()() const { return FUN_140ab8d10(this); } };
struct ConditionB { typedef bool result_type; void* pCapture; bool operator()() const { return FUN_140ab8db0(this); } };
struct ConditionC { typedef bool result_type; void* pCapture; bool operator()() const { return FUN_140ab8e50(this); } };

struct CasterHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hCaster; }
};

struct TargetHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct ActivateHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hActivate; }
};

struct RolloverRefLambda
{
    BSTCachedCalculation<ConditionA>*     pConditionA;   // 00
    BSTCachedCalculation<CasterHandle>*   pCaster;       // 08
    BSTCachedCalculation<ConditionB>*     pConditionB;   // 10
    BSTCachedCalculation<TargetHandle>*   pTarget;       // 18
    BSTCachedCalculation<ConditionC>*     pConditionC;   // 20
    BSTCachedCalculation<ActivateHandle>* pActivate;     // 28

    ObjectRefHandle FUN_140ab8f30() const;
};

// src: PC_PDB_2019 0x140ab8f30
ObjectRefHandle RolloverRefLambda::FUN_140ab8f30() const
{
    ObjectRefHandle hResult;
    if ((*pConditionA)())
        hResult = (*pCaster)();
    else if ((*pConditionB)())
        hResult = (*pTarget)();
    else if ((*pConditionC)())
        hResult = (*pActivate)();
    return hResult;
}
}   // namespace f4m_140ab8f30
