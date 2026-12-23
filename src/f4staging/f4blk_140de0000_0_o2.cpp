// src/f4staging/f4blk_140de0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x140de0040
namespace f4m_140de0040 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCNormDotUpChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0040

// @f4 0x140de00a0
namespace f4m_140de00a0 {
// src: Bethesda's BSFixedString (copy constructor is an import)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

void FUN_140f62d00(void* member) throw(); // constructor of the member at 0x20

struct BSAnimationGraphChannel_Member
{
    BSAnimationGraphChannel_Member() throw() { FUN_140f62d00(this); }
    uint64_t data;
};

// src: RTTI
class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& name) throw() : channelName(name), value(0) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString                  channelName; // 0x10
    uint32_t                       value;       // 0x18
    BSAnimationGraphChannel_Member unk20;       // 0x20
};

class Actor;
class ActorDirectionChannel;

// src: RTTI
template <class T, class V, class C>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, T* object, const uint32_t& initial) throw()
        : BSAnimationGraphChannel(name), object(object)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    BSTAnimationGraphDataChannel* FUN_140de00a0(const BSFixedString& name, T* object, const uint32_t& initial);

    T* object; // 0x28
};

typedef BSTAnimationGraphDataChannel<Actor, float, ActorDirectionChannel> ActorDirectionDataChannel;

// Constructor of the actor direction channel.
template <>
ActorDirectionDataChannel* ActorDirectionDataChannel::FUN_140de00a0(const BSFixedString& name, Actor* object, const uint32_t& initial)
{
    this->ActorDirectionDataChannel::BSTAnimationGraphDataChannel(name, object, initial);
    return this;
}
}   // namespace f4m_140de00a0

// @f4 0x140de0180
namespace f4m_140de0180 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorLeftWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0180

// @f4 0x140de01e0
namespace f4m_140de01e0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de01e0

// @f4 0x140de0240
namespace f4m_140de0240 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0240

// @f4 0x140de02a0
namespace f4m_140de02a0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorRollChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de02a0

// @f4 0x140de0370
namespace f4m_140de0370 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x20];
    void* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142d2d850[];
extern unsigned char DAT_142d40ce8[];
extern unsigned char DAT_142d40d08[];
void FUN_140f636d0(void*);
void FUN_141b41d70(void*, void*, void*, void*);

void* FUN_140de0370(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = DAT_142d2d850;
    FUN_141b41d70(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    FUN_140f636d0(&arChannelName->m20);
    arChannelName->m48 = arInitialVal;
    arChannelName->m0 = DAT_142d40ce8;
    arChannelName->m20 = DAT_142d40d08;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace f4m_140de0370

// @f4 0x140de03f0
namespace f4m_140de03f0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorTimeDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de03f0

// @f4 0x140de0450
namespace f4m_140de0450 {
// src: modding community; interned animation channel name.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

// src: reasoned name; initialization of the channel synchronization state.
extern void FUN_140f62b30(void* state);

// src: reasoned name; shared reference count initialized before channel construction.
class AnimationChannelReferenceCount {
public:
    AnimationChannelReferenceCount() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: RTTI.
class BSAnimationGraphChannel : public AnimationChannelReferenceCount {
public:
    BSAnimationGraphChannel(const BSFixedString& channelName)
        : name(channelName), channelIndex(0) {
        FUN_140f62b30(&state);
    }
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
    uint32_t channelIndex;
    void* state;
};

// src: RTTI.
class Actor;
// src: RTTI.
class ActorTurnDeltaChannel;

// src: RTTI.
template <class Owner, class Value, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& channelName, Owner* channelOwner,
                                const uint32_t& index);
    virtual ~BSTAnimationGraphDataChannel();

    Owner* owner;
};

// src: RTTI; constructs the actor turn delta animation channel.
template <>
BSTAnimationGraphDataChannel<Actor, float, ActorTurnDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& channelName, Actor* channelOwner, const uint32_t& index)
    : BSAnimationGraphChannel(channelName), owner(channelOwner) {
    channelIndex = index;
}
}   // namespace f4m_140de0450

// @f4 0x140de04c0
namespace f4m_140de04c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142d2d850[];
extern unsigned char DAT_142d40cb0[];
extern unsigned char DAT_142d40cd0[];
void FUN_140f638a0(void*);
void FUN_141b41d70(void*, void*, void*, void*);

void* FUN_140de04c0(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = DAT_142d2d850;
    FUN_141b41d70(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    FUN_140f638a0(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = DAT_142d40cb0;
    arChannelName->m20 = DAT_142d40cd0;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace f4m_140de04c0

// @f4 0x140de0540
namespace f4m_140de0540 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0540

// @f4 0x140de05a0
namespace f4m_140de05a0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCOnStairsChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace f4m_140de05a0

// @f4 0x140de0600
namespace f4m_140de0600 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCSuportChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace f4m_140de0600

// @f4 0x140de0660
namespace f4m_140de0660 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0660(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0660

// @f4 0x140de0680
namespace f4m_140de0680 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0680(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0680

// @f4 0x140de06a0
namespace f4m_140de06a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de06a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de06a0

// @f4 0x140de06c0
namespace f4m_140de06c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de06c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de06c0

// @f4 0x140de06e0
namespace f4m_140de06e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de06e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de06e0

// @f4 0x140de0700
namespace f4m_140de0700 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0700(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0700

// @f4 0x140de0720
namespace f4m_140de0720 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0720(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0720

// @f4 0x140de0740
namespace f4m_140de0740 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0740(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0740

// @f4 0x140de0760
namespace f4m_140de0760 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0760(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0760

// @f4 0x140de0780
namespace f4m_140de0780 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de0780(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0780

// @f4 0x140de07a0
namespace f4m_140de07a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de07a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de07a0

// @f4 0x140de07c0
namespace f4m_140de07c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de07c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de07c0

// @f4 0x140de07e0
namespace f4m_140de07e0 {
// An allocator object: its vtable, a pointer to the object it serves and a scratch slot.
class BSScrapArrayAllocator {
public:
    const void* vtable;    // +0x00
    void* owner;           // +0x08
    uint32_t scratch;      // +0x10
};

// A dynamic array of pointers whose storage comes from the thread's scrap heap.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;  // +0x00
    uint32_t size;                    // +0x18
    uint32_t capacity;                // +0x1c
};

// Zeroes the element count of an array base.
void FUN_141b10d00(void* arrayBase);
// Copies the array's elements into the block the functor allocates.
void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

// Builds a copy of the array on this array's own storage.  src: reasoned name (copies a BSScrapArray)
void* FUN_140de07e0(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_140de07e0

// @f4 0x140de0850
namespace f4m_140de0850 {
void FUN_141b10d00(void*);

void* FUN_140de0850(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140de0850

// @f4 0x140de0880
namespace f4m_140de0880 {
void FUN_141b10d00(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray_140de0880 : public BSScrapArrayAllocator
{
public:
    ScrapArray_140de0880* FUN_140de0880(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

ScrapArray_140de0880* ScrapArray_140de0880::FUN_140de0880(uint32_t minCount, uint32_t count)
{
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = count;
    if (minCount > count)
        reserve = minCount;
    if (FUN_141b10d50(&base, functor, reserve, 8) && count)
        base.size = count;
    return this;
}
}   // namespace f4m_140de0880

// @f4 0x140de0910
namespace f4m_140de0910 {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject_140de0910 {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* FUN_141b10d00(BSTArrayBase*);

UnkObject_140de0910* FUN_140de0910(UnkObject_140de0910* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140de0910

// @f4 0x140de0940
namespace f4m_140de0940 {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject_140de0940 {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* FUN_141b10d00(BSTArrayBase*);

UnkObject_140de0940* FUN_140de0940(UnkObject_140de0940* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140de0940

// @f4 0x140de0970
namespace f4m_140de0970 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140de0970(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de0970

// @f4 0x140de09a0
namespace f4m_140de09a0 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* FUN_140de09a0();
};

void FUN_141b10d00(Member* member);

// Starts empty and constructs the member.
Holder* Holder::FUN_140de09a0()
{
    first = 0;
    second = 0;
    count = 0;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_140de09a0

// @f4 0x140de09d0
namespace f4m_140de09d0 {
struct InitializedOwner140de09d0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140de09d0* FUN_140de09d0(InitializedOwner140de09d0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140de09d0

// @f4 0x140de0a00
namespace f4m_140de0a00 {
struct InitializedOwner140de0a00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140de0a00* FUN_140de0a00(InitializedOwner140de0a00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140de0a00

// @f4 0x140de0a30
namespace f4m_140de0a30 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* FUN_140de0a30(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_140de0a30

// @f4 0x140de0aa0
namespace f4m_140de0aa0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
class BGSObjectInstanceScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapBSTArray* BGSObjectInstanceScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace f4m_140de0aa0

// @f4 0x140de0b10
namespace f4m_140de0b10 {
struct InitializedOwner140de0b10 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140de0b10* FUN_140de0b10(InitializedOwner140de0b10* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140de0b10

// @f4 0x140de0d90
namespace f4m_140de0d90 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0D90();
};

// Starts unlocked with empty lists.
LockedLists140DE0D90::LockedLists140DE0D90() : flag(false)
{
}
}   // namespace f4m_140de0d90

// @f4 0x140de0e00
namespace f4m_140de0e00 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E00();
};

// Starts unlocked with empty lists.
LockedLists140DE0E00::LockedLists140DE0E00() : flag(false)
{
}
}   // namespace f4m_140de0e00

// @f4 0x140de0e70
namespace f4m_140de0e70 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E70();
};

// Starts unlocked with empty lists.
LockedLists140DE0E70::LockedLists140DE0E70() : flag(false)
{
}
}   // namespace f4m_140de0e70

// @f4 0x140de0ee0
namespace f4m_140de0ee0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0EE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0EE0();
};

// Starts unlocked with empty lists.
LockedLists140DE0EE0::LockedLists140DE0EE0() : flag(false)
{
}
}   // namespace f4m_140de0ee0

// @f4 0x140de0f50
namespace f4m_140de0f50 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0F50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0F50();
};

// Starts unlocked with empty lists.
LockedLists140DE0F50::LockedLists140DE0F50() : flag(false)
{
}
}   // namespace f4m_140de0f50

// @f4 0x140de0fc0
namespace f4m_140de0fc0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0FC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0FC0();
};

// Starts unlocked with empty lists.
LockedLists140DE0FC0::LockedLists140DE0FC0() : flag(false)
{
}
}   // namespace f4m_140de0fc0
