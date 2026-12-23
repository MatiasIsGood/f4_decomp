// src/f4staging/f4blk_140ab0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <stdint.h>

// @f4 0x140ab9040
namespace f4m_140ab9040 {
class CopySource;
struct CopyResult;

void FUN_140ab8f30(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140ab9040(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140ab8f30(holder->source, out);
    return out;
}
}   // namespace f4m_140ab9040

// @f4 0x140ab9070
namespace f4m_140ab9070 {
struct Reference_140ab9070;

struct Handle_140ab9070 { uint32_t value; };
struct Source_140ab9070 { int pad; };
void FUN_140ab8f30(Source_140ab9070* source, Handle_140ab9070* result);
void FUN_14000ab60(const Handle_140ab9070* handle, Reference_140ab9070** reference);
struct HandleCache_140ab9070
{
    Handle_140ab9070 handle;
    bool valid;
    Source_140ab9070* source;
};
struct HandleOwner_140ab9070
{
    HandleCache_140ab9070* cache;
    Reference_140ab9070** FUN_140ab9070(Reference_140ab9070** out);
};
Reference_140ab9070** HandleOwner_140ab9070::FUN_140ab9070(Reference_140ab9070** out)
{
    HandleCache_140ab9070* c = cache;
    if (!c->valid)
    {
        Handle_140ab9070 value;
        FUN_140ab8f30(c->source, &value);
        Handle_140ab9070* h = &c->handle;
        if (c->valid)
            *h = value;
        else
        {
            *h = value;
            c->valid = true;
        }
    }
    *out = 0;
    FUN_14000ab60(&c->handle, out);
    return out;
}
}   // namespace f4m_140ab9070

// @f4 0x140ab90e0
namespace f4m_140ab90e0 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* FUN_140ac6420(unsigned __int64);
void FUN_1402f7b50(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_140ab90e0(Object* apThis, unsigned __int64 auiArg1)
{
	Result0* r0 = FUN_140ac6420(apThis->u0);
	FUN_1402f7b50(auiArg1, r0->u0, 0);
	return auiArg1;
}
}   // namespace f4m_140ab90e0

// @f4 0x140ab9110
namespace f4m_140ab9110 {
class TaskManager;
extern TaskManager* DAT_145aa4388;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class SubjectEvaluator {
public:
    virtual void V00();
    virtual float Evaluate(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    SubjectEvaluator evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool FUN_140ab9110(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)DAT_145aa4388;
    void* field = FUN_14006b1f0(source)->field;
    return manager->evaluator.Evaluate(field) > 0.0f;
}
}   // namespace f4m_140ab9110

// @f4 0x140ab9150
namespace f4m_140ab9150 {
class TaskManager;
extern TaskManager* DAT_145aa4388;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class SubjectEvaluator {
public:
    virtual void V00();
    virtual float Evaluate(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    SubjectEvaluator evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool FUN_140ab9150(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)DAT_145aa4388;
    void* field = FUN_14006b1f0(source)->field;
    return manager->evaluator.Evaluate(field) > 0.0f;
}
}   // namespace f4m_140ab9150

// @f4 0x140ab91c0
namespace f4m_140ab91c0 {
// HUDRolloverModel.cpp: a [&] lambda over four cached calculations.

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

    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }

    bool operator==(const ObjectRefHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    uint32_t        uiUnk0C;     // 0C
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

bool FUN_140ab8db0(const void* apCalculation);
struct RolloverRefLambda
{
    ObjectRefHandle FUN_140ab8f30() const;
};
const bool& FUN_140ac8f70(void* apCachedCalculation);

struct ShowCalculation
{
    typedef bool result_type;
    void* pCapture;
    bool operator()() const { return FUN_140ab8db0(this); }
};

struct RolloverRefCalculation
{
    typedef ObjectRefHandle result_type;
    const RolloverRefLambda* pLambda;
    ObjectRefHandle operator()() const { return pLambda->FUN_140ab8f30(); }
};

struct ViewCasterTargetCalculation
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct Closure_140ab91c0
{
    BSTCachedCalculation<ShowCalculation>*             pShow;        // 00
    BSTCachedCalculation<RolloverRefCalculation>*      pRolloverRef; // 08
    BSTCachedCalculation<ViewCasterTargetCalculation>* pViewTarget;  // 10
    void*                                              pCondition;   // 18
};

// src: PC_PDB_2019 0x140ab91c0
bool FUN_140ab91c0(const Closure_140ab91c0* apClosure)
{
    return (*apClosure->pShow)() && (*apClosure->pRolloverRef)() == (*apClosure->pViewTarget)() && FUN_140ac8f70(apClosure->pCondition);
}
}   // namespace f4m_140ab91c0

// @f4 0x140ab92a0
namespace f4m_140ab92a0 {
struct Object2
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object3
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mC;
};

struct Cache
{
    uint32_t value;
    uint8_t initialized;
    uint8_t pad5[0x3];
    void* context;
};

struct Object
{
    Object2* m0;
    Cache* m8;
    Cache* m10;
};

struct Scratch
{
    volatile uint32_t value;
};

unsigned char FUN_140ab8e50(void*);
Object3* FUN_140ac8a30(void*);
void* FUN_140ab8f30(void*, void*);

bool FUN_140ab92a0(Object* apArg1)
{
    Object2* condition = apArg1->m0;
    if (condition->m1 == 0)
    {
        condition->m0 = FUN_140ab8e50((uint8_t*)condition + 8);
        if (condition->m1 == 0)
        {
            condition->m1 = 1;
        }
    }

    if (condition->m0 != 0)
    {
        Cache* viewCasterData = apArg1->m10;
        if (viewCasterData->initialized == 0)
        {
            Object3* result = FUN_140ac8a30(viewCasterData->context);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            viewCasterData->value = result->mC;
            if (viewCasterData->initialized == 0)
            {
                viewCasterData->initialized = 1;
            }
        }

        Cache* otherData = apArg1->m8;
        if (otherData->initialized == 0)
        {
            Scratch scratch;
            FUN_140ab8f30(otherData->context, const_cast<uint32_t*>(&scratch.value));
            otherData->value = scratch.value;
            if (otherData->initialized == 0)
            {
                otherData->initialized = 1;
            }
        }

        if (otherData->value == viewCasterData->value)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ab92a0

// @f4 0x140ab9370
namespace f4m_140ab9370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object6* m10;
    Object5* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int m0;
    unsigned char m4;
};

struct Object6
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Handle
{
    volatile int value;
};

unsigned char FUN_1409e6e10(Object*);
void* FUN_1409e7980(void*);
void* FUN_140ab8f30(void*, void*);
Object4* FUN_140ac8cd0(void*);

bool FUN_140ab9370(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char result = FUN_1409e6e10(apArg1);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    void* value15 = value3;
    if (value3->m0 != 0)
    {
        Object3* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value4 = apArg1->m8;
            Object4* result2 = (Object4*)FUN_140ac8cd0(apArg1->m8->m8);
            value4->m0 = (result2->m0 != 0);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value14 = value7;
        if (value7->m0 != 0)
        {
            Object5* value10 = apArg1->m18;
            if (apArg1->m18->m4 == 0)
            {
                Object5* value8 = apArg1->m18;
                Handle robotHandle;
                FUN_1409e7980(&robotHandle);
                int robotValue = robotHandle.value;
                (&value8->m0)[0] = robotValue;
                if (value8->m4 == 0)
                {
                    (&value8->m4)[0] = 1;
                }
                value10 = value8;
            }
            Object6* value13 = apArg1->m10;
            if (apArg1->m10->m4 == 0)
            {
                Object6* value11 = apArg1->m10;
                Handle componentHandle;
                FUN_140ab8f30(apArg1->m10->m8, &componentHandle);
                int componentValue = componentHandle.value;
                (&value11->m0)[0] = componentValue;
                if (value11->m4 == 0)
                {
                    (&value11->m4)[0] = 1;
                }
                value13 = value11;
            }
            if (value13->m0 == value10->m0)
            {
                return true;
            }
            value14 = value13;
        }
        value15 = value14;
    }
    return false;
}
}   // namespace f4m_140ab9370

// @f4 0x140ab9470
namespace f4m_140ab9470 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char FUN_140ab91c0(void*);
unsigned char FUN_140ab92a0(void*);

unsigned char FUN_140ab9470(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140ab91c0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = FUN_140ab92a0(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140ab9470

// @f4 0x140ab9500
namespace f4m_140ab9500 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* FUN_140ac6420(ChainKey* key);    // finds the link for the key
void* FUN_140154ea0(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* FUN_140ab9500(const ChainHolder* holder)
{
    return FUN_140154ea0(FUN_140ac6420(holder->key)->target);
}
}   // namespace f4m_140ab9500

// @f4 0x140ab9530
namespace f4m_140ab9530 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140ab9530(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace f4m_140ab9530

// @f4 0x140ab9610
namespace f4m_140ab9610 {
extern "C" void* FUN_140ac8f00(void* self);
extern "C" void* FUN_140ac6420(void* self);
extern "C" void* FUN_140154ea0(void* self);
extern "C" bool FUN_140dff960(void* self, void* arg);
extern "C" void* DAT_145aa4388;

struct Cls_140ab9610 {
    void* unk00;
    uint8_t unk08[8];
};

struct Cls_140ab9610_b {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

extern "C" bool FUN_140ab9610(Cls_140ab9610* self)
{
    void* rax = FUN_140ac8f00(self->unk00);
    if (*reinterpret_cast<uint8_t*>(rax) != 0) {
        Cls_140ab9610_b* rbx = reinterpret_cast<Cls_140ab9610_b*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        void* rdi = DAT_145aa4388;
        if (rbx->unk08 == 0) {
            void* r = FUN_140ac6420(rbx->unk10);
            void* v = FUN_140154ea0(*reinterpret_cast<void**>(r));
            rbx->unk00 = v;
            if (rbx->unk08 == 0) {
                rbx->unk08 = 1;
            }
        }
        bool al = FUN_140dff960(rbx->unk00, rdi);
        if (al) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9610

// @f4 0x140ab9790
namespace f4m_140ab9790 {
class LookupKey;

// src: reasoned name. An object whose virtual at slot 0x31 (+0x188) is called.
class SlotObject49 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Invoke();  // slot 0x31
};

// src: reasoned name. What the lookup returns: a pointer to the object.
struct SlotObjectRef {
    SlotObject49* object;
};

SlotObjectRef* FUN_140ac6420(LookupKey* key);  // finds the object for the key

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a forwarding template). Calls slot 0x31 of the held key's object.
void FUN_140ab9790(const LookupHolder* holder)
{
    FUN_140ac6420(holder->key)->object->Invoke();
}
}   // namespace f4m_140ab9790

// @f4 0x140ab9820
namespace f4m_140ab9820 {
extern uint64_t FUN_140154ea0(uint64_t);
extern uint64_t FUN_140ac6420(uint64_t);

bool FUN_140ab9820(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  argument1 = (int64_t *)*argument1;
  if ((char)argument1[1] == '\0') {
    value1 = (uint64_t *)FUN_140ac6420((uint64_t)(argument1[2]));
    value2 = FUN_140154ea0((uint64_t)(*value1));
    *argument1 = value2;
    if ((char)argument1[1] == '\0') {
      *(uint8_t *)(argument1 + 1) = 1;
    }
  }
  return ((*(uint32_t *)(*argument1 + 0x43c) >> 1) & 1) ? true : false;
}
}   // namespace f4m_140ab9820

// @f4 0x140ab9880
namespace f4m_140ab9880 {
extern uint64_t FUN_140154ea0(uint64_t);
extern uint64_t FUN_140ac6420(uint64_t);

class TESNPC;
struct Actor {
  TESNPC* GetNPC() const;
};

struct Holder {
  Actor* value;
  bool computed;
  void* calculation;
};

bool FUN_140ab9880(Holder** argument1)
{
  Holder* holder = *argument1;
  if (!holder->computed) {
    uint64_t* result = (uint64_t*)FUN_140ac6420((uint64_t)holder->calculation);
    Actor* actor = (Actor*)FUN_140154ea0((uint64_t)*result);
    holder->value = actor;
    if (!holder->computed)
      holder->computed = true;
  }
  TESNPC* npc = holder->value->GetNPC();
  uint32_t flags = *(uint32_t*)((char*)npc + 0x70);
  return ((flags >> 0x17) & 1) ? true : false;
}
}   // namespace f4m_140ab9880

// @f4 0x140ab98e0
namespace f4m_140ab98e0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140ab98e0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0;
}
}   // namespace f4m_140ab98e0

// @f4 0x140ab9940
namespace f4m_140ab9940 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140ab9940(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xc0000;
}
}   // namespace f4m_140ab9940

// @f4 0x140ab99b0
namespace f4m_140ab99b0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140ac6420(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140154ea0(*FUN_140ac6420(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140ab99b0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0;
}
}   // namespace f4m_140ab99b0

// @f4 0x140ab9b10
namespace f4m_140ab9b10 {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* DAT_145aa4388;  // the manager the call goes to

TaskLookupValue** FUN_140ac6420(TaskLookupKey* key);  // the slot for the key
void FUN_140eba720(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eba720 on the manager.
void FUN_140ab9b10(TaskLookupKey** holder)
{
    FUN_140eba720(DAT_145aa4388, *FUN_140ac6420(*holder));
}
}   // namespace f4m_140ab9b10

// @f4 0x140ab9bb0
namespace f4m_140ab9bb0 {
struct Object;
struct Result0;
struct Type2_8;
struct Result1;
struct Type4_10;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
	Type4_10* p10;
};

struct Result0
{
	unsigned char u0;
};

struct Type2_8
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result1
{
	unsigned __int64 u0;
};

struct Type4_10
{
	unsigned __int64 u0;
	unsigned char u8;
};

extern unsigned __int64 DAT_145aa4388;
Result0* FUN_140ac8f00(unsigned __int64);
Result1* FUN_140ac6420(unsigned __int64);
unsigned __int64 FUN_140154ea0(unsigned __int64);
unsigned __int64 FUN_140eb5ce0(unsigned __int64);

unsigned char FUN_140ab9bb0(Object* apThis)
{
	Result0* r0 = FUN_140ac8f00(apThis->u0);
	if (r0->u0)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u8)
	{
	Result1* r1 = FUN_140ac6420(apThis->p8->u10);
	unsigned __int64 r2 = FUN_140154ea0(r1->u0);
	v0->u0 = r2;
	if (!v0->u8)
	{
	v0->u8 = 1;
	}
	}
	Type4_10* v1 = apThis->p10;
	if (!v1->u8)
	{
	unsigned __int64 r3 = FUN_140eb5ce0(DAT_145aa4388);
	v1->u0 = r3;
	if (!v1->u8)
	{
	v1->u8 = 1;
	}
	}
	unsigned __int64 v2 = v1->u0;
	if (v0->u0 == v2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ab9bb0

// @f4 0x140ab9c60
namespace f4m_140ab9c60 {
extern "C" void* FUN_140ac8f00(void* self);
extern "C" void* FUN_140ac6420(void* self);
extern "C" void* FUN_140154ea0(void* self);
extern "C" bool FUN_140da74b0(void* self, uint32_t flags);

struct Cls_140ab9c60 {
    void* unk00;
    uint8_t unk08[8];
};

struct Cls_140ab9c60_b {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

extern "C" bool FUN_140ab9c60(Cls_140ab9c60* self)
{
    void* p = FUN_140ac8f00(self->unk00);
    if (*reinterpret_cast<uint8_t*>(p) != 0) {
        Cls_140ab9c60_b* b = *reinterpret_cast<Cls_140ab9c60_b**>(reinterpret_cast<uint8_t*>(self) + 8);
        if (b->unk08 == 0) {
            void* q = FUN_140ac6420(b->unk10);
            void* r = FUN_140154ea0(*reinterpret_cast<void**>(q));
            b->unk00 = r;
            if (b->unk08 == 0) {
                b->unk08 = 1;
            }
        }
        if (FUN_140da74b0(b->unk00, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9c60

// @f4 0x140ab9ce0
namespace f4m_140ab9ce0 {
extern "C" void* FUN_140eb5ce0(void* self);
extern "C" void* DAT_145aa4388;

struct FUN_140ab9ce0_Inner {
    void* unk00;
    uint8_t unk08;
};

struct FUN_140ab9ce0_Outer {
    FUN_140ab9ce0_Inner* unk00;
};

extern "C" bool FUN_140ab9ce0(FUN_140ab9ce0_Outer* self)
{
    FUN_140ab9ce0_Inner* inner = self->unk00;
    if (inner->unk08 == 0) {
        void* result = FUN_140eb5ce0(DAT_145aa4388);
        inner->unk00 = result;
        if (inner->unk08 == 0) {
            inner->unk08 = 1;
        }
    }
    void* obj = inner->unk00;
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x130);
    return (flags & 0x1E0000U) == 0xE0000U;
}
}   // namespace f4m_140ab9ce0

// @f4 0x140ab9d40
namespace f4m_140ab9d40 {
struct Settings_140ab9d40
{
    char pad00[0x43c];
    uint32_t flags;     // 0x43c

    bool IsX() const { return (flags >> 9) & 1; }
};

struct LazyPtr_140ab9d40
{
    Settings_140ab9d40* value;  // 0x00
    bool valid;                 // 0x08
};

extern void* DAT_145aa4388;
Settings_140ab9d40* FUN_140eb5ce0(void* arg) throw();

bool FUN_140ab9d40(LazyPtr_140ab9d40** self)
{
    LazyPtr_140ab9d40* lazy = *self;
    if (!lazy->valid)
    {
        Settings_140ab9d40* v = FUN_140eb5ce0(DAT_145aa4388);
        lazy->value = v;
        if (!lazy->valid)
            lazy->valid = true;
    }
    uint32_t f = lazy->value->flags; return (f >> 9) & 1 ? true : false;
}
}   // namespace f4m_140ab9d40

// @f4 0x140ab9db0
namespace f4m_140ab9db0 {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct ProcessLists;
struct PlayerCharacter;
extern ProcessLists* DAT_145aa4388;
PlayerCharacter* FUN_140eb5ce0(ProcessLists* lists);

struct LazyPlayer {
    PlayerCharacter* Get() {
        if (!cached.hasValue) {
            cached = FUN_140eb5ce0(DAT_145aa4388);
        }
        return cached.value;
    }

    Optional<PlayerCharacter*> cached;
};

struct ConditionA;
struct ConditionB;
bool* FUN_140ac7640(ConditionA* condition);
bool* FUN_140ac84f0(ConditionB* condition);

struct PlayerCheck {
    bool FUN_140ab9db0();

    LazyPlayer* player;
    ConditionA* first;
    ConditionB* second;
};

// True when there is a player and either the first condition is off or the second is on.
bool PlayerCheck::FUN_140ab9db0() {
    if (player->Get()) {
        if (!*FUN_140ac7640(first) || *FUN_140ac84f0(second)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9db0

// @f4 0x140ab9e40
namespace f4m_140ab9e40 {
extern "C" void* DAT_145aa4388;
extern "C" void* FUN_140eb5ce0(void* arg);
extern "C" void FUN_14040b760(void* arg);

struct FUN_140ab9e40_Struct {
    void* unk00;
    uint8_t unk08;
};

extern "C" void FUN_140ab9e40(FUN_140ab9e40_Struct** self)
{
    FUN_140ab9e40_Struct* obj = *self;
    if (obj->unk08 == 0) {
        void* result = FUN_140eb5ce0(DAT_145aa4388);
        obj->unk00 = result;
        if (obj->unk08 == 0) {
            obj->unk08 = 1;
        }
    }
    FUN_14040b760(obj->unk00);
}
}   // namespace f4m_140ab9e40

// @f4 0x140ab9ea0
namespace f4m_140ab9ea0 {
struct Object;
struct Type1_0;
struct Result0;
class Type3_0;
struct Type4_8;

struct Object
{
	Type1_0* p0;
	Type4_8* p8;
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result0
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
};

struct Member8_Type4_8
{
	char data[0x8];
};

struct Type4_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type4_8 k8;
};

Result0* FUN_140ac6420(unsigned __int64);
unsigned char FUN_140ab9db0(void*);

unsigned char FUN_140ab9ea0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	Result0* r0 = FUN_140ac6420(v0->u8);
	unsigned char r1 = r0->p0->V49();
	v0->u0 = (unsigned char)r1;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type4_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r2 = FUN_140ab9db0(&apThis->p8->k8);
	v1->u0 = (unsigned char)r2;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ab9ea0

// @f4 0x140ab9f30
namespace f4m_140ab9f30 {
void FUN_140acbcb0(uint64_t, uint64_t);
void FUN_140ad3210(uint64_t, uint64_t);

uint8_t FUN_140ab9f30(int64_t *argument1)



{

  int64_t value1;

  uint8_t value2 [80];

  

  value1 = *argument1;

  if (*(char *)(value1 + 0x48) == '\0') {

    FUN_140acbcb0((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

    FUN_140ad3210((uint64_t)(value1),(uint64_t)(value2));

  }

  if (*(char *)(value1 + 0x38) != '\0') {

    value1 = *argument1;

    if (*(char *)(value1 + 0x48) == '\0') {

      FUN_140acbcb0((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

      FUN_140ad3210((uint64_t)(value1),(uint64_t)(value2));

    }

    if (*(char *)(value1 + 0x28) != '\0') {

      return 1;

    }

  }

  return 0;

}
}   // namespace f4m_140ab9f30

// @f4 0x140ab9fe0
namespace f4m_140ab9fe0 {
// Block whose word at 0x10 carries the flag in bit 23.
struct FlagBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t word;  // 0x10
};

FlagBlock** FUN_140ac6420(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool FUN_140ab9fe0(void** object)
{
    FlagBlock* block = *FUN_140ac6420(*object);
    if ((block->word >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace f4m_140ab9fe0
