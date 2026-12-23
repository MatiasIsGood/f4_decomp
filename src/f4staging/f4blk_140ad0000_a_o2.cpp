// src/f4staging/f4blk_140ad0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <atomic>

// @f4 0x140ada630
namespace f4m_140ada630 {
// src: PC_PDB_2019 0x140ada630

template <class T>
struct BSTOptional_140ada630 {
    BSTOptional_140ada630() : m_hasValue(false) {}
    BSTOptional_140ada630(const BSTOptional_140ada630& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }

    T m_value;
    bool m_hasValue;
};

struct Out_140ada630 {
    Out_140ada630(const BSTOptional_140ada630<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ada630<uint32_t> m_opt;
    bool m_dirty;
};

struct Target_140ada630 {
    uint64_t m_unk00;
    BSTOptional_140ada630<uint32_t> m_opt;
    bool m_dirty;
    BSSpinLock m_lock;
};

class Host_140ada630 {
public:
    Out_140ada630 ReadAndClear_140ada630();
    Target_140ada630* m_target;
};

Out_140ada630 Host_140ada630::ReadAndClear_140ada630() {
    Target_140ada630* t = m_target;
    BSAutoLock<BSSpinLock> guard(t->m_lock);
    Out_140ada630 out(t->m_opt);
    out.m_dirty = t->m_dirty;
    t->m_dirty = false;
    return out;
}
}   // namespace f4m_140ada630

// @f4 0x140ada6e0
namespace f4m_140ada6e0 {
uint64_t FUN_140ade770(uint64_t);

uint8_t FUN_140ada6e0(int64_t *argument1)



{

  int64_t value1;

  

  if (*(int *)(*argument1 + 0xa0) == 0) {

    value1 = FUN_140ade770((uint64_t)(argument1[1]));

    if (*(char *)(value1 + 8) != '\0') {

      value1 = FUN_140ade770((uint64_t)(argument1[1]));

      if (*(char *)(value1 + 4) == '\0') {

        return static_cast<uint8_t>(1);

      }

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_140ada6e0

// @f4 0x140ada740
namespace f4m_140ada740 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct FlagByte {
    uint8_t byte;
    FlagByte& operator=(uint8_t v) { byte = v; return *this; }
};

struct OutputData {
    uint32_t value;
    FlagByte valid;
};


uint32_t * FUN_140ada740(int64_t *argument1,uint32_t *argument2)
{
  uint32_t *value1;
  int64_t value2;
  OutputData *out = (OutputData *)argument2;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x34);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out->valid = 0;
  if (*(char *)(value2 + 0x2c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x28);
    out->valid = 1;
  }
  *(uint8_t *)(argument2 + 2) = *(uint8_t *)(value2 + 0x30);
  *(uint8_t *)(value2 + 0x30) = 0;

  return argument2;
}
}   // namespace f4m_140ada740

// @f4 0x140ada7e0
namespace f4m_140ada7e0 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* FUN_140ade860(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t FUN_140ada7e0(const LookupHolder* holder)
{
    return FUN_140ade860(holder->key)->value;
}
}   // namespace f4m_140ada7e0

// @f4 0x140ada810
namespace f4m_140ada810 {
extern uint32_t DAT_1438cce04;  // the invalid handle

// src: reasoned name. A handle and whether it is valid.
struct FlaggedHandle {
    uint32_t handle;  // 00
    bool valid;       // 04
};

FlaggedHandle* FUN_140ade860(void* source);  // the handle for the source

// src: reasoned name. Holds the source.
struct HandleSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source's handle is valid and not the
// invalid handle.
bool FUN_140ada810(HandleSourceHolder* holder)
{
    return FUN_140ade860(holder->source)->valid && FUN_140ade860(holder->source)->handle != DAT_1438cce04;
}
}   // namespace f4m_140ada810

// @f4 0x140ada870
namespace f4m_140ada870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

extern int DAT_1438cce04;
Object4* FUN_140ade860(void*);

bool FUN_140ada870(Object* apArg1)
{
    Object3* value4;
    Object3* value;
    Object4* result;
    int value3;
    void* value11;
    Object5* value10;
    Object5* value5;
    Object4* result2;
    Object4* result3;
    if (apArg1->m0->ma0 == 1)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value = apArg1->m8;
            result = (Object4*)FUN_140ade860(apArg1->m8->m8);
            value->m0 = result->m8;
            if (value->m1 == 0)
            {
                value3 = result->m8;
                value->m1 = 1;
            }
            value4 = value;
        }
        value11 = value4;
        if (value4->m0 != 0)
        {
            value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                result2 = (Object4*)FUN_140ade860(apArg1->m10->m8);
                unsigned char value9;
                if (result2->m4 != 0)
                {
                    result3 = (Object4*)FUN_140ade860(value5->m8);
                    if (result3->m0 == DAT_1438cce04)
                    {
                        goto L_71;
                    }
                    value9 = 1;
                }
                else
                {
                    L_71: ;
                    value9 = 0;
                }
                value5->m0 = value9;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value10 = value5;
            }
            if (value10->m0 == 0)
            {
                return true;
            }
            value11 = value10;
        }
    }
    return false;
}
}   // namespace f4m_140ada870

// @f4 0x140ada940
namespace f4m_140ada940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x9c];
    unsigned char m9c; // +0x9c
    uint8_t pad9d[0x3];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object7* m8; // +0x8
    void* m10; // +0x10
};

struct Object7
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object8
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

extern void* DAT_145b5b6d8;
Object8* FUN_140ade770(void*);

bool FUN_140ada940(Object* apArg1)
{
    Object3* value4;
    Object5* sub;
    Object3* value3;
    Object6* value7;
    Object6* value5;
    if (apArg1->m0->m9c != 0)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            sub = (Object5*)&apArg1->m8->m8->m80;
            unsigned char value2;
            if (sub->m10 != 0 && (void*)DAT_145b5b6d8 >= (void*)sub->m8)
            {
                value2 = 1;
            }
            else
            {
                value2 = 0;
            }
            value3 = apArg1->m8;
            apArg1->m8->m0 = value2;
            value3->m1 = 1;
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                unsigned char value6;
                if ((apArg1->m10->m8->ma0 == 0 && FUN_140ade770(apArg1->m10->m10)->m8 != 0) && FUN_140ade770(value5->m10)->m4 == 0)
                {
                    value6 = 1;
                }
                else
                {
                    value6 = 0;
                }
                value5->m0 = value6;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (!(value7->m0 != 0 || apArg1->m0->ma0 == 2))
            {
                goto L_b9;
            }
        }
        return true;
    }
    L_b9: ;
    return false;
}
}   // namespace f4m_140ada940

// @f4 0x140adaa20
namespace f4m_140adaa20 {
// HUDTargetHealthModel.cpp: reads the model's target health under the model's
// spin lock and copies it into the caller's result.
// src: PC_PDB_2019 0x140adaa20

struct HUDTargetHealthModel {
    uint8_t     pad0[0x48];
    uint32_t    health;          // 0x48
    bool        hasHealth;       // 0x4c
    uint8_t     pad4d[3];
    bool        pendingVisible;  // 0x50
    uint8_t     pad51[3];
    BSSpinLock  lock;            // 0x54
};

struct Closure {
    HUDTargetHealthModel* model;
};

struct TargetHealth {
    uint32_t      value;
    volatile bool valid;
    uint8_t       pad5[3];
    bool          visible;
};

TargetHealth* ReadTargetHealth(Closure* self, TargetHealth* out)
{
    BSSpinLock* lock = &self->model->lock;
    HUDTargetHealthModel* model = self->model;

    lock->Lock();
    out->valid = false;
    if (model->hasHealth) {
        out->value = model->health;
        out->valid = true;
    }
    out->visible = model->pendingVisible;
    model->pendingVisible = false;
    if (lock)
        lock->Unlock();
    return out;
}
}   // namespace f4m_140adaa20

// @f4 0x140adaac0
namespace f4m_140adaac0 {
class LookupGetterKey_140adaac0;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adaac0 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adaac0* FUN_140ade770(LookupGetterKey_140adaac0* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adaac0 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adaac0 {
public:
    LookupGetterValue_140adaac0 FUN_140adaac0();

    LookupGetterKey_140adaac0* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adaac0 LookupGetter_140adaac0::FUN_140adaac0()
{
    LookupGetterValue_140adaac0 result;
    result.value = FUN_140ade770(key)->field;
    return result;
}
}   // namespace f4m_140adaac0

// @f4 0x140adab00
namespace f4m_140adab00 {
class LookupGetterKey_140adab00;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adab00 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adab00* FUN_140ade860(LookupGetterKey_140adab00* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adab00 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adab00 {
public:
    LookupGetterValue_140adab00 FUN_140adab00();

    LookupGetterKey_140adab00* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adab00 LookupGetter_140adab00::FUN_140adab00()
{
    LookupGetterValue_140adab00 result;
    result.value = FUN_140ade860(key)->field;
    return result;
}
}   // namespace f4m_140adab00

// @f4 0x140adab40
namespace f4m_140adab40 {
class LookupGetterKey_140adab40;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adab40 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adab40* FUN_140aded30(LookupGetterKey_140adab40* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adab40 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adab40 {
public:
    LookupGetterValue_140adab40 FUN_140adab40();

    LookupGetterKey_140adab40* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adab40 LookupGetter_140adab40::FUN_140adab40()
{
    LookupGetterValue_140adab40 result;
    result.value = FUN_140aded30(key)->field;
    return result;
}
}   // namespace f4m_140adab40

// @f4 0x140adab80
namespace f4m_140adab80 {
extern "C" uint32_t* FUN_140ade770(void* self);
extern "C" void FUN_14000ab60(void* self, void* out);

struct FUN_140ab8b40_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* FUN_140adab80(FUN_140ab8b40_Struct** self, void* out)
{
    FUN_140ab8b40_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = FUN_140ade770((void*)obj->unk08);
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
}   // namespace f4m_140adab80

// @f4 0x140adabf0
namespace f4m_140adabf0 {
struct TargetHandle
{
    uint32_t bits;
};

struct TargetSmartPtr
{
    void* ptr;
};

const TargetHandle& FUN_140ade860(void* calculation);
bool FUN_14000ac90(const TargetHandle* handle, TargetSmartPtr& outPtr);

struct CachedTargetHandle
{
    TargetHandle handle;
    bool hasValue;
    void* sourceCalculation;
};

struct TargetHealthLambda
{
    CachedTargetHandle* cache;

    TargetSmartPtr& FUN_140adabf0(TargetSmartPtr& outPtr);
};

// src: PC_PDB_2019 0x140adabf0
TargetSmartPtr& TargetHealthLambda::FUN_140adabf0(TargetSmartPtr& outPtr)
{
    CachedTargetHandle* entry = cache;
    if (!entry->hasValue)
    {
        const TargetHandle& val = FUN_140ade860(entry->sourceCalculation);
        if (entry->hasValue)
        {
            entry->handle = val;
        }
        else
        {
            entry->handle = val;
            entry->hasValue = true;
        }
    }

    TargetHandle resolvedHandle = entry->handle;
    outPtr.ptr = 0;
    FUN_14000ac90(&resolvedHandle, outPtr);
    return outPtr;
}
}   // namespace f4m_140adabf0

// @f4 0x140adace0
namespace f4m_140adace0 {
extern "C" void* FUN_140ade770(void* self);
extern "C" void* FUN_140ade990(void* self);

struct FUN_140adace0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool FUN_140adace0(FUN_140adace0_Struct* self)
{
    void* a = FUN_140ade770(self->unk00);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = FUN_140ade990(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adace0

// @f4 0x140adad40
namespace f4m_140adad40 {
extern "C" void* FUN_140ade860(void* self);
extern "C" void* FUN_140ade540(void* self);

struct FUN_140adace0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool FUN_140adad40(FUN_140adace0_Struct* self)
{
    void* a = FUN_140ade860(self->unk00);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = FUN_140ade540(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adad40

// @f4 0x140adad90
namespace f4m_140adad90 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* FUN_140adeaf0(ChainKey* key);    // finds the link for the key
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
void* FUN_140adad90(const ChainHolder* holder)
{
    return FUN_140154ea0(FUN_140adeaf0(holder->key)->target);
}
}   // namespace f4m_140adad90

// @f4 0x140adadc0
namespace f4m_140adadc0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adadc0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace f4m_140adadc0

// @f4 0x140adae20
namespace f4m_140adae20 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
uint32_t FUN_140adae20(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1;
}
}   // namespace f4m_140adae20

// @f4 0x140adaee0
namespace f4m_140adaee0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* DAT_145aa4388;  // the object the second value comes from

void* FUN_140eb5ce0(LazyGlobalSource* owner);  // computes the second value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140eb5ce0(DAT_145aa4388));
    }
    return cache->value;
}

// src: reasoned name. A functor comparing two lazily cached objects.
struct TwoLazyCaches {
    HeldLazyCache* first;     // 00
    GlobalLazyCache* second;  // 08
};

// src: reasoned name (one instance of a functor template). Whether both caches hold the same object.
bool FUN_140adaee0(TwoLazyCaches* functor)
{
    HeldLazyCache* first = functor->first;
    GetCached(first);
    return first->value == GetCached(functor->second);
}
}   // namespace f4m_140adaee0

// @f4 0x140adaf70
namespace f4m_140adaf70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
CachedObject* FUN_140154ea0(CachedObject* object);  // resolves what the slot holds
bool FUN_140da74b0(CachedObject* object, bool flag);  // the call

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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adaf70(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return FUN_140da74b0(GetCached(cache), true);
}
}   // namespace f4m_140adaf70

// @f4 0x140adafd0
namespace f4m_140adafd0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** FUN_140adeaf0(CacheSource* source);  // finds the slot for the source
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
        AssignCached(cache, FUN_140154ea0(*FUN_140adeaf0(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool FUN_140adafd0(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000;
}
}   // namespace f4m_140adafd0
