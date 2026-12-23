// src/f4staging/f4blk_140ed0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140ed5240
namespace f4m_140ed5240 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_ed5240 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        uint8_t** ptr;
        uint8_t* inlineBuf[1];
    };
    uint32_t size;

    uint8_t** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Obj_140ed5240 {
    uint8_t unk00[0x40];
    SmallArr_ed5240 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;
    uint8_t unk_d0[8];
    uint32_t activeIdx;

    void TargetFunc(void** cfgPtr);
};

extern "C" void* DAT_145b02e50;
extern "C" void* DAT_142d45088;
extern "C" void** FUN_1416269a0(uint8_t* graph);
extern "C" bool FUN_14172aff0(void* cfg, void* hkbChar, void** functor);

void Obj_140ed5240::TargetFunc(void** cfgPtr) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    if (activeIdx < arr40.size) {
        uint8_t** slot = &arr40.Data()[activeIdx];
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50) {
            void* functor = &DAT_142d45088;
            FUN_14172aff0(*cfgPtr, *slot + 0x1c8, &functor);
        }
    }
}
}   // namespace f4m_140ed5240

// @f4 0x140ed5610
namespace f4m_140ed5610 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerXSumChannel;
void FUN_140f63ba0(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra_140ed5610 { ChannelExtra_140ed5610() { FUN_140f63ba0(this); } void* p; };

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
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue_140ed5610 {
    ChannelValue_140ed5610() : value(0) {}
    T value;
    ChannelExtra_140ed5610 extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue_140ed5610<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXSumChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140ed5610

// @f4 0x140ed5760
namespace f4m_140ed5760 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerYSumChannel;
void FUN_140f63c90(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra_140ed5760 { ChannelExtra_140ed5760() { FUN_140f63c90(this); } void* p; };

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
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue_140ed5760 {
    ChannelValue_140ed5760() : value(0) {}
    T value;
    ChannelExtra_140ed5760 extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue_140ed5760<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYSumChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140ed5760

// @f4 0x140ed57d0
namespace f4m_140ed57d0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerDirectionSmoothedChannel;
void FUN_140f639e0(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra_140ed57d0 { ChannelExtra_140ed57d0() { FUN_140f639e0(this); } void* p; };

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
// The channel value and its extra member: constructed before the derived vtable store, i.e. a base.  src: reasoned
template <class T>
struct ChannelValue_140ed57d0 {
    ChannelValue_140ed57d0() : value(0) {}
    T value;
    ChannelExtra_140ed57d0 extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue_140ed57d0<T> {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), ref(ref)
    {
        this->value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerDirectionSmoothedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140ed57d0
