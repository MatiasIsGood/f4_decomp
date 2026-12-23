// src/f4staging/f4blk_140a60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140a67050
namespace f4m_140a67050 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_140a67050(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_140a67050(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a67050

// @f4 0x140a67080
namespace f4m_140a67080 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_140a67080(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a67080

// @f4 0x140a67130
namespace f4m_140a67130 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0x110 kept under its spin lock at +0x118.
struct LockedFlagOwner_118_110 {
    char unk000[0x110];
    bool flag;  // 110
    char unk111[0x7];
    BSSpinLock lock;  // 118
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_118_110 {
    LockedFlagOwner_118_110* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool FUN_140a67130(LockedFlagReader_118_110* reader)
{
    LockedFlagOwner_118_110* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a67130

// @f4 0x140a671b0
namespace f4m_140a671b0 {
// The engine's string handle, as stored in a queued notification.  src: PDB 1.10.155
struct BSFixedString {
    const char* data;
};

// Tests whether one HUD notification is a quest notification.  src: PDB 1.10.155
bool FUN_140ae29a0(const BSFixedString* text);

// One queued HUD notification; only its text is inspected here.  src: PDB 1.10.155
struct NotificationEntry {
    uint8_t pad0[0x30];
    BSFixedString text;
    uint8_t pad1[0x38];
};

// The notifications queue: a heap block plus the shared array base.  src: PDB 1.10.155
struct NotificationArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The model that owns the queue.  src: PDB 1.10.155
struct HUDNotificationsModel {
    uint8_t pad0[0x98];
    NotificationArray notifications;
};

// The predicate's capture: the notifications model.  src: PDB 1.10.155
struct QuestNotificationPredicate {
    HUDNotificationsModel* model;

    // True when any queued notification is a quest notification.  src: PDB 1.10.155
    char operator()() const;
};

char QuestNotificationPredicate::operator()() const
{
    const NotificationArray* const queue = &model->notifications;
    const NotificationEntry* end = nullptr;
    const NotificationEntry* iter = nullptr;

    if (queue->size != 0) {
        iter = static_cast<const NotificationEntry*>(queue->data);
        end = iter + queue->size;
    }

    for (const NotificationEntry* it = iter; it != end; ++it) {
        if (FUN_140ae29a0(&it->text))
            return 1;
    }
    return 0;
}
}   // namespace f4m_140a671b0

// @f4 0x140a67230
namespace f4m_140a67230 {
// addr: 0x140a67230
// src: public symbol name, PC_PDB_2019 0x140a67230
struct Item_140a67230 { char pad[0x30]; char sub[0x40]; };
struct Arr_140a67230 {
    char pad[0x98]; Item_140a67230* data; char pad2[0x8]; unsigned int count;
    bool AnyMatch_140a67230() const;
};
struct Ref_140a67230 { Arr_140a67230* p; };
bool FUN_140ae29a0(void* p);
bool Arr_140a67230::AnyMatch_140a67230() const {
    Item_140a67230* it = count == 0 ? 0 : data;
    Item_140a67230* last = count == 0 ? 0 : data + count;
    for (; it != last; ++it) {
        if (FUN_140ae29a0((void*)it->sub)) return true;
    }
    return false;
}
bool FUN_140a67230(Ref_140a67230** self) { return (*self)->p->AnyMatch_140a67230(); }
}   // namespace f4m_140a67230

// @f4 0x140a67320
namespace f4m_140a67320 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x181 and a state byte at +0x180 under its spin lock at +0x184.
struct LockedStateOwner_184_181_180 {
    char unk000[0x180];
    uint8_t state;  // 180
    bool flag;  // 181
    char unk182[0x2];
    BSSpinLock lock;  // 184
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_184_181_180 {
    LockedStateOwner_184_181_180* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool FUN_140a67320(LockedStateReader_184_181_180* reader)
{
    LockedStateOwner_184_181_180* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace f4m_140a67320

// @f4 0x140a673b0
namespace f4m_140a673b0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x199 and a state byte at +0x198 under its spin lock at +0x19c.
struct LockedStateOwner_19c_199_198 {
    char unk000[0x198];
    uint8_t state;  // 198
    bool flag;  // 199
    char unk19A[0x2];
    BSSpinLock lock;  // 19C
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_19c_199_198 {
    LockedStateOwner_19c_199_198* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool FUN_140a673b0(LockedStateReader_19c_199_198* reader)
{
    LockedStateOwner_19c_199_198* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace f4m_140a673b0

// @f4 0x140a67460
namespace f4m_140a67460 {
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

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    Object10* m28; // +0x28
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x74];
    unsigned char m74; // +0x74
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x34];
    unsigned char m34; // +0x34
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

struct Object10
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char FUN_140a67130(void*, void*);
unsigned char FUN_140a67320(void*, void*);
unsigned char FUN_140a673b0(void*);

bool FUN_140a67460(Object* apArg1)
{
    Object2* value4 = apArg1->m0;
    if (value4->m1 == 0)
    {
        Object2* value = value4;
        (&value4->m0)[0] = value4->m8->m74;
        value->m1 = 1;
        value4 = value;
    }
    if (value4->m0 != 0)
    {
        Object4* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value5 = apArg1->m8;
            value5->m0 = FUN_140a673b0(&apArg1->m8->m8);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value6 = value5;
        }
        if (value6->m0 == 0)
        {
            Object5* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value7 = apArg1->m10;
                apArg1->m10->m0 = apArg1->m10->m8->m34;
                value7->m1 = 1;
                value10 = value7;
            }
            void* value13 = value6;
            if (value10->m0 != 0)
            {
                Object7* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object7* value11 = apArg1->m18;
                    value11->m0 = FUN_140a67130(&apArg1->m18->m8, value10);
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value12 = value11;
                }
                if (value12->m0 != 0)
                {
                    return false;
                }
                value13 = value12;
            }
            Object8* value17 = apArg1->m20;
            if (apArg1->m20->m1 == 0)
            {
                Object8* value14 = apArg1->m20;
                apArg1->m20->m0 = apArg1->m20->m8->m94;
                value14->m1 = 1;
                value17 = value14;
            }
            void* value20 = value13;
            if (value17->m0 != 0)
            {
                Object10* value19 = apArg1->m28;
                if (apArg1->m28->m1 == 0)
                {
                    Object10* value18 = apArg1->m28;
                    value18->m0 = FUN_140a67320(&apArg1->m28->m8, value17);
                    if (value18->m1 == 0)
                    {
                        value18->m1 = 1;
                    }
                    value19 = value18;
                }
                if (value19->m0 != 0)
                {
                    return false;
                }
                value20 = value19;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a67460

// @f4 0x140a67590
namespace f4m_140a67590 {
// src: reasoned name. An object whose first field is its name text.
struct NamedText {
    const char* name;  // 00
};

// src: modding community (BSFixedString: one pooled string handle).
struct PooledName {
    void* handle;  // 00
};

void FUN_141b41d70(PooledName* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. Makes a BSFixedString of the object's name in the result and returns it.
PooledName* FUN_140a67590(const NamedText* object, PooledName* result)
{
    FUN_141b41d70(result, object->name);
    return result;
}
}   // namespace f4m_140a67590

// @f4 0x140a675f0
namespace f4m_140a675f0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0xc8 kept under its spin lock at +0xd0.
struct LockedFlagOwner_d0_c8 {
    char unk000[0xc8];
    bool flag;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_d0_c8 {
    LockedFlagOwner_d0_c8* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool FUN_140a675f0(LockedFlagReader_d0_c8* reader)
{
    LockedFlagOwner_d0_c8* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a675f0

// @f4 0x140a676c0
namespace f4m_140a676c0 {
// FUN_140a676c0: a closure's test: true when its cached flag is set and FUN_140ae29a0 accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool FUN_140ae29a0(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool FUN_140a676c0();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::FUN_140a676c0()
{
    return flag->Get() && FUN_140ae29a0(&target->owner->part);
}
}   // namespace f4m_140a676c0

// @f4 0x140a67760
namespace f4m_140a67760 {
// HUDNotificationsModel data used by the cached notification count.  // src: PDB 1.10.155
struct NotificationModel
{
    unsigned __int64 unk00, unk08, unk10, unk18;
    unsigned __int64 unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58;
    unsigned __int64 unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98;
    unsigned __int64 unkA0;
    unsigned int notificationCount; // +0xa8
};

// The cached flag is published after its value, so a reader that sees the
// flag set always sees the new value.  // src: PDB 1.10.155
union ValueFlag
{
    bool hasValue;
    volatile bool published;
};

// BSTOptional<unsigned int> with the lambda that computes the count.  // src: PDB 1.10.155
struct NotificationCountCache
{
    unsigned int count;            // AlignedBuffer._Val, +0
    ValueFlag flag;                // hasValue, +4
    NotificationModel* model;      // Functor.__this, +8
};

// BSTOptional<bool> with the lambda that consumes the count.  // src: PDB 1.10.155
struct HasNotificationsCache
{
    bool hasNotifications;         // AlignedBuffer._Val, +0
    bool hasValue;                 // +1
    NotificationCountCache* countCache; // Functor.numNotifications, +8
};

struct NotificationOwner // HUDNotificationsModel  // src: PDB 1.10.155
{
    char pad[0x98];
    const char* objectiveName; // +0x98
};

// capture object of <lambda_5a4d9b6998c55d50b8bbb597146f5757>  // src: PDB 1.10.155
struct NotificationLambda
{
    HasNotificationsCache* hasNotifications;
    NotificationOwner* owner; // __this
};

bool FUN_140ae29d0(const char* name); // nsHUDNotifications::IsObjectiveNotification  // src: PDB 1.10.155

// <lambda_5a4d9b6998c55d50b8bbb597146f5757>::operator()  // src: PDB 1.10.155
bool FUN_140a67760(NotificationLambda* ctx)
{
    HasNotificationsCache* state = ctx->hasNotifications;
    if (state->hasValue == 0)
    {
        NotificationCountCache* cache = state->countCache;
        if (cache->flag.hasValue == 0)
        {
            cache->count = cache->model->notificationCount;
            cache->flag.published = true;
        }
        bool wasUnchecked = state->hasValue == 0;
        state->hasNotifications = cache->count > 0;
        if (wasUnchecked)
            state->hasValue = true;
    }
    return state->hasNotifications && FUN_140ae29d0(ctx->owner->objectiveName + 0x30);
}
}   // namespace f4m_140a67760

// @f4 0x140a67800
namespace f4m_140a67800 {
// FUN_140a67800: a closure's test: true when its cached flag is set and FUN_140ae2a00 accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool FUN_140ae2a00(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool FUN_140a67800();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::FUN_140a67800()
{
    return flag->Get() && FUN_140ae2a00(&target->owner->part);
}
}   // namespace f4m_140a67800

// @f4 0x140a678a0
namespace f4m_140a678a0 {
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

unsigned char FUN_140a675f0(void*);
unsigned char FUN_140a676c0(void*);

unsigned char FUN_140a678a0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140a675f0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = FUN_140a676c0(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a678a0

// @f4 0x140a67940
namespace f4m_140a67940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object5* m8;
    Object7* m10;
    Object9* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    unsigned int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0xa8];
    int ma8;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object6* m8;
};

struct Object6
{
    uint8_t pad0[0x1bc];
    unsigned char m1bc;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    uint8_t pad0[0x34];
    unsigned char m34;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

unsigned char FUN_140a678a0(void*);

bool FUN_140a67940(Object* apArg1)
{
    Object2* p0 = apArg1->m0;
    if (p0->m1 == 0)
    {
        Object3* p08 = p0->m8;
        if (p08->m4 == 0)
        {
            (&p08->m0)[0] = p08->m8->ma8;
            p08->m4 = 1;
        }
        p0->m0 = (p08->m0 > 0);
        if (p0->m1 == 0)
        {
            p0->m1 = 1;
        }
    }
    if (p0->m0 != 0)
    {
        Object5* p8 = apArg1->m8;
        if (p8->m1 == 0)
        {
            (&p8->m0)[0] = p8->m8->m1bc;
            p8->m1 = 1;
        }
        if (p8->m0 == 0)
        {
            Object7* p10 = apArg1->m10;
            if (p10->m1 == 0)
            {
                (&p10->m0)[0] = p10->m8->m34;
                p10->m1 = 1;
            }
            if (p10->m0 != 0)
            {
                Object9* p18 = apArg1->m18;
                if (p18->m1 == 0)
                {
                    p18->m0 = FUN_140a678a0(&p18->m8);
                    if (p18->m1 == 0)
                    {
                        p18->m1 = 1;
                    }
                }
                if (p18->m0 == 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140a67940

// @f4 0x140a67a20
namespace f4m_140a67a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
    Object5* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

unsigned char FUN_140a66e30(void*);
unsigned char FUN_140a67320(void*);
unsigned char FUN_140a675f0(void*);

bool FUN_140a67a20(Object* apArg1)
{
    unsigned char result = FUN_140a66e30(apArg1->m0);
    if (result == 0 && apArg1->m0->ma8 == 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value2 = apArg1->m8;
            unsigned char result2 = FUN_140a675f0(&apArg1->m8->m8);
            value2->m0 = result2;
            if (value2->m1 == 0)
            {
                value2->m1 = 1;
            }
            value4 = value2;
        }
        void* value12 = value4;
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                unsigned char result3 = FUN_140a67320(&apArg1->m10->m8);
                value5->m0 = result3;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                Object5* value11 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object5* value8 = apArg1->m18;
                    apArg1->m18->m0 = apArg1->m18->m8->m94;
                    value8->m1 = 1;
                    value11 = value8;
                }
                if (value11->m0 != 0)
                {
                    return true;
                }
            }
            value12 = value7;
        }
    }
    return false;
}
}   // namespace f4m_140a67a20

// @f4 0x140a67b00
namespace f4m_140a67b00 {
struct TESQuest;

// BSTOptional<XPChangeData> payload: the optional's storage plus its flag.  src: PDB 1.10.155
struct XPChangeOptional {
    unsigned char buffer[16]; // std::_Align_type<double,16> AlignedBuffer
    bool hasValue;            // +0x10
};

// A HUD notification as it is queued.  src: PDB 1.10.155
struct HUDNotificationEvent {
    void* MessageType;               // +0x00  BSFixedString
    void* MessageTitle;              // +0x08  BSFixedStringCS
    TESQuest* pQuest;                // +0x10
    void* pObjective;                // +0x18  BGSQuestObjective
    const void* pMarkerData;         // +0x20  MapMarkerData
    XPChangeOptional XPChange;       // +0x28
    bool SuppressNotification;       // +0x38
};

// BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct ObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// nsHUDTypes::NotificationInfo, fields this function touches.  src: PDB 1.10.155
struct NotificationInfo {
    void* Title;                 // +0x00  BSFixedStringCS
    void* Prefix;                // +0x08  BSFixedStringCS
    void* strSoundName;          // +0x10  BSFixedString
    ObjectiveArray ObjectivesA;  // +0x18
    void* MessageType;           // +0x30  BSFixedString
    TESQuest* pQuest;            // +0x38
};

// Capture of HUDNotificationsModel::ProcessEvent's notification lambda.  src: PDB 1.10.155
struct NotificationCapture {
    void* model;                        // +0x00  HUDNotificationsModel
    const HUDNotificationEvent* arEvent; // +0x08
    bool* addToExisting;                 // +0x10
};

HUDNotificationEvent* FUN_140a6c010(HUDNotificationEvent* pEvent, const HUDNotificationEvent* pSource);
void FUN_140a67e80(ObjectiveArray* pObjectives, HUDNotificationEvent* pEvent);

// HUDNotificationsModel::ProcessEvent::<lambda_f971...>::operator()  // src: PDB 1.10.155
bool FUN_140a67b00(NotificationCapture* self, NotificationInfo* pInfo)
{
    const HUDNotificationEvent* pEvent = self->arEvent;
    if (pInfo->pQuest == pEvent->pQuest) {
        HUDNotificationEvent copy;
        HUDNotificationEvent* pCopy = FUN_140a6c010(&copy, pEvent);
        FUN_140a67e80(&pInfo->ObjectivesA, pCopy);
        *self->addToExisting = true;
    }
    return *self->addToExisting == false;
}
}   // namespace f4m_140a67b00

// @f4 0x140a67b70
namespace f4m_140a67b70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a67b70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a67b70

// @f4 0x140a67bf0
namespace f4m_140a67bf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a67bf0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a67bf0

// @f4 0x140a67c80
namespace f4m_140a67c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a67c80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a67c80

// @f4 0x140a67cd0
namespace f4m_140a67cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a67cd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a67cd0

// @f4 0x140a67d50
namespace f4m_140a67d50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a67d50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a67d50

// @f4 0x140a67d70
namespace f4m_140a67d70 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a67d70(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a67d70

// @f4 0x140a67f60
namespace f4m_140a67f60 {
// Arena-backed entry list.  src: reasoned from FUN_140a74ce0 (bump allocator,
// count at +0x30) and FUN_140a64380 (fills a 0x28-byte entry).
struct EntryArena {
    void* block00;
    void* block08;
    void* block10;
    void* block18;
    void* block20;
    void* block28;
    uint32_t count;
};

struct EntryData;

void* FUN_140a74ce0(EntryArena* arena);
void FUN_140a64380(void* entry, const EntryData* data);

int FUN_140a67f60(EntryArena* arena, const EntryData* data)
{
    void* entry = FUN_140a74ce0(arena);
    if (entry)
        FUN_140a64380(entry, data);
    return arena->count - 1;
}
}   // namespace f4m_140a67f60

// @f4 0x140a67fa0
namespace f4m_140a67fa0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140a67fa0
{
    explicit BSAutoLock_140a67fa0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140a67fa0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Obj_140a67fa0
{
public:
    bool FUN_140a67fa0(uint32_t useLock);
    void FUN_140a704f0() throw();

    void* vtable;           // 0x00
    char pad08[8];
    uint8_t ready;          // 0x10
    char pad11[7];
    BSSpinLock lock;        // 0x18
};

bool Obj_140a67fa0::FUN_140a67fa0(uint32_t useLock)
{
    if (useLock) {
        uint8_t isReady;
        {
            BSAutoLock_140a67fa0 guard(&lock);
            isReady = ready;
        }
        if (!isReady)
            return false;
    }
    FUN_140a704f0();
    return true;
}
}   // namespace f4m_140a67fa0
