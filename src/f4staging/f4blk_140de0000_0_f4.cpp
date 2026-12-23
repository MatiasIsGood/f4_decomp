// src/f4staging/f4blk_140de0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140de0110
namespace f4m_140de0110 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorDirectionDegreesChannel;
void FUN_140f62fa0(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra_140de0110 { ChannelExtra_140de0110() { FUN_140f62fa0(this); } void* p; };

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
struct ChannelValue_140de0110 {
    ChannelValue_140de0110() : value(0) {}
    T value;
    ChannelExtra_140de0110 extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue_140de0110<T> {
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
template BSTAnimationGraphDataChannel<Actor, float, ActorDirectionDegreesChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0110

// @f4 0x140de0300
namespace f4m_140de0300 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorSpeedChannel;
void FUN_140f627d0(void* p);
// Extra member of this channel (constructed out of line).  src: reasoned
struct ChannelExtra_140de0300 { ChannelExtra_140de0300() { FUN_140f627d0(this); } void* p; };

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
struct ChannelValue_140de0300 {
    ChannelValue_140de0300() : value(0) {}
    T value;
    ChannelExtra_140de0300 extra;
};

template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public ChannelValue_140de0300<T> {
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
template BSTAnimationGraphDataChannel<Actor, float, ActorSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140de0300
