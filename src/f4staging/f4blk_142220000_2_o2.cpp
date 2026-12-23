// src/f4staging/f4blk_142220000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142222000
namespace f4m_142222000 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142222000();
};

int BGSActionData::FUN_142222000() {
    return 0;
}
}   // namespace f4m_142222000

// @f4 0x142222010
namespace f4m_142222010 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142222010();
};

int BGSActionData::FUN_142222010() {
    return 0;
}
}   // namespace f4m_142222010

// @f4 0x142222020
namespace f4m_142222020 {
const char* FUN_142222020()
{
    return "Event";
}
}   // namespace f4m_142222020

// @f4 0x142222030
namespace f4m_142222030 {
const char* FUN_142222030()
{
    return "NetStatusEvent";
}
}   // namespace f4m_142222030

// @f4 0x142222040
namespace f4m_142222040 {
const char* FUN_142222040()
{
    return "TimerEvent";
}
}   // namespace f4m_142222040

// @f4 0x142222050
namespace f4m_142222050 {
namespace Scaleform {

struct ArrayDefaultPolicy;

namespace GFx {

struct ASStringHashFunctor;

// An AS3 string: a handle to a reference-counted buffer that also caches the string's hash.
class ASString
{
public:
    struct Data
    {
        uint8_t       Header[0x1c];     // 0x00 the reference count, the length and the text
        unsigned long Hash;             // 0x1c
    };

    Data* pData;                        // 0x00
};

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher
{
public:
    struct Listener;
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3

} // namespace GFx

// The array the listeners are kept in; only its type is needed here.
template <class T, int H, class Policy>
class ArrayLH;

// One entry of a hash table: the key, the value and the functor that hashes the key.
template <class K, class V, class H>
class HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    K Key;                              // 0x00
    V Value;
};

template <class K, class V, class H>
unsigned __int64 HashNode<K, V, H>::GetHash() const
{
    return Key.pData->Hash;
}

template class HashNode<GFx::ASString,
                        ArrayLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, ArrayDefaultPolicy>*,
                        GFx::ASStringHashFunctor>;

} // namespace Scaleform

// src: PC_PDB_2019 0x142222050
}   // namespace f4m_142222050

// @f4 0x142222060
namespace f4m_142222060 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_142222060(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace f4m_142222060

// @f4 0x142222070
namespace f4m_142222070 {
struct Obj_142222070
{
    void* f;
    void* FUN_142222070();
};

void* Obj_142222070::FUN_142222070()
{
    return f;
}
}   // namespace f4m_142222070

// @f4 0x142222080
namespace f4m_142222080 {
struct Obj_142222080
{
    void* f;
    void* FUN_142222080();
};

void* Obj_142222080::FUN_142222080()
{
    return f;
}
}   // namespace f4m_142222080

// @f4 0x142222090
namespace f4m_142222090 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class Event;
}
}
}
}
}

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    T* GetPtr() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142222090
Scaleform::GFx::AS3::Instances::fl_events::Event*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::Event>::GetPtr() const
{
    return pV;
}
}   // namespace f4m_142222090

// @f4 0x1422220a0
namespace f4m_1422220a0 {
struct Obj_1422220a0
{
    void* f;
    void* FUN_1422220a0();
};

void* Obj_1422220a0::FUN_1422220a0()
{
    return f;
}
}   // namespace f4m_1422220a0

// @f4 0x1422220b0
namespace f4m_1422220b0 {
struct Obj_1422220b0
{
    void* f;
    void* FUN_1422220b0();
};

void* Obj_1422220b0::FUN_1422220b0()
{
    return f;
}
}   // namespace f4m_1422220b0

// @f4 0x1422220c0
namespace f4m_1422220c0 {
struct Obj_1422220c0
{
    void* f;
    void* FUN_1422220c0();
};

void* Obj_1422220c0::FUN_1422220c0()
{
    return f;
}
}   // namespace f4m_1422220c0

// @f4 0x1422220d0
namespace f4m_1422220d0 {
struct Obj_1422220d0
{
    void* f;
    void* FUN_1422220d0();
};

void* Obj_1422220d0::FUN_1422220d0()
{
    return f;
}
}   // namespace f4m_1422220d0

// @f4 0x1422220e0
namespace f4m_1422220e0 {
struct Obj_1422220e0
{
    void* f;
    void* FUN_1422220e0();
};

void* Obj_1422220e0::FUN_1422220e0()
{
    return f;
}
}   // namespace f4m_1422220e0

// @f4 0x1422220f0
namespace f4m_1422220f0 {
struct Obj_1422220f0
{
    void* f;
    void* FUN_1422220f0();
};

void* Obj_1422220f0::FUN_1422220f0()
{
    return f;
}
}   // namespace f4m_1422220f0

// @f4 0x142222100
namespace f4m_142222100 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class IMEEvent;

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx

template <typename T>
class Pickable
{
public:
    T* GetPtr() const;

private:
    T* pV;
};

} // namespace Scaleform

Scaleform::GFx::AS3::Instances::fl_events::IMEEvent*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>::GetPtr() const // src: PC_PDB_2019 0x142222100
{
    return pV;
}
}   // namespace f4m_142222100

// @f4 0x142222110
namespace f4m_142222110 {
struct Obj_142222110
{
    void* f;
    void* FUN_142222110();
};

void* Obj_142222110::FUN_142222110()
{
    return f;
}
}   // namespace f4m_142222110

// @f4 0x142222120
namespace f4m_142222120 {
// src: PC_PDB_2019 0x142222120

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class Event;

class KeyboardEvent
{
public:
    Event* pEvent;
    int EvtId;
    int KeyLocation;
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

template <typename T>
class Pickable
{
public:
    T* pV;

    T* GetPtr() const;
};

template <typename T>
T* Pickable<T>::GetPtr() const
{
    return pV;
}

} // namespace Scaleform

template class Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>;
}   // namespace f4m_142222120

// @f4 0x142222130
namespace f4m_142222130 {
struct Obj_142222130
{
    void* f;
    void* FUN_142222130();
};

void* Obj_142222130::FUN_142222130()
{
    return f;
}
}   // namespace f4m_142222130

// @f4 0x142222140
namespace f4m_142222140 {
struct Obj_142222140
{
    void* f;
    void* FUN_142222140();
};

void* Obj_142222140::FUN_142222140()
{
    return f;
}
}   // namespace f4m_142222140

// @f4 0x142222150
namespace f4m_142222150 {
struct Obj_142222150
{
    void* f;
    void* FUN_142222150();
};

void* Obj_142222150::FUN_142222150()
{
    return f;
}
}   // namespace f4m_142222150

// @f4 0x142222160
namespace f4m_142222160 {
struct Obj_142222160
{
    void* f;
    void* FUN_142222160();
};

void* Obj_142222160::FUN_142222160()
{
    return f;
}
}   // namespace f4m_142222160

// @f4 0x142222170
namespace f4m_142222170 {
struct Obj_142222170
{
    void* f;
    void* FUN_142222170();
};

void* Obj_142222170::FUN_142222170()
{
    return f;
}
}   // namespace f4m_142222170

// @f4 0x142222180
namespace f4m_142222180 {
struct Obj_142222180
{
    void* f;
    void* FUN_142222180();
};

void* Obj_142222180::FUN_142222180()
{
    return f;
}
}   // namespace f4m_142222180

// @f4 0x142222190
namespace f4m_142222190 {
struct Obj_142222190
{
    void* f;
    void* FUN_142222190();
};

void* Obj_142222190::FUN_142222190()
{
    return f;
}
}   // namespace f4m_142222190

// @f4 0x1422221a0
namespace f4m_1422221a0 {
struct Obj_1422221a0
{
    void* f;
    void* FUN_1422221a0();
};

void* Obj_1422221a0::FUN_1422221a0()
{
    return f;
}
}   // namespace f4m_1422221a0

// @f4 0x1422221b0
namespace f4m_1422221b0 {
// src: PC_PDB_2019 0x1422221b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class AccelerometerEvent {
};

} // namespace fl_events
} // namespace Instances

template <class T>
class SPtr {
    T* pObject;

public:
    T* GetPtr() const;
};

template <class T>
T* SPtr<T>::GetPtr() const { return pObject; }

template class SPtr<Instances::fl_events::AccelerometerEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422221b0

// @f4 0x1422221c0
namespace f4m_1422221c0 {
__int64 FUN_1422221c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1422221c0

// @f4 0x1422221d0
namespace f4m_1422221d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_events {
class GeolocationEvent;
}
} // namespace Instances

template <class T>
class SPtr {
    T* pObject;
public:
    T* GetPtr() const;
};

// src: PC_PDB_2019 0x1422221d0
template <class T>
T* SPtr<T>::GetPtr() const {
    return pObject;
}

template class SPtr<Instances::fl_events::GeolocationEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422221d0

// @f4 0x1422221e0
namespace f4m_1422221e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_gfx {
class GamePadAnalogEvent;
}
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    T* GetPtr() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// Returns the referenced object pointer held by the smart pointer.
// src: PC_PDB_2019 0x1422221e0
Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent*
Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>::GetPtr() const
{
    return pObject;
}
}   // namespace f4m_1422221e0

// @f4 0x1422221f0
namespace f4m_1422221f0 {
// src: PC_PDB_2019 0x1422221f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_events {

class Event {
};

class KeyboardEvent : public Event {
public:
    int EvtId;
    int KeyLocation;
};

} // namespace fl_events
} // namespace Instances

// A ref-counted smart pointer: the managed object pointer sits at offset 0.
template <class T>
class SPtr {
    T* pObject;

public:
    T* GetPtr() const;
};

template <class T>
T* SPtr<T>::GetPtr() const {
    return pObject;
}

// Instantiate the specialization so the accessor is emitted into this unit.
template class SPtr<Instances::fl_events::KeyboardEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422221f0

// @f4 0x142222200
namespace f4m_142222200 {
// src: PC_PDB_2019 0x142222200

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class InteractiveObject;

} // namespace fl_display
} // namespace Instances

// Smart pointer holding a single object pointer at offset zero.
template <class T>
class SPtr
{
public:
    T* GetPtr() const;

private:
    T* pObject;
};

template <class T>
T* SPtr<T>::GetPtr() const
{
    return pObject;
}

// Instantiate the specialization used by the display-object code.
template class SPtr<Instances::fl_display::InteractiveObject>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142222200

// @f4 0x142222210
namespace f4m_142222210 {
__int64 FUN_142222210(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142222210

// @f4 0x142222220
namespace f4m_142222220 {
__int64 FUN_142222220(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142222220

// @f4 0x142222230
namespace f4m_142222230 {
__int64 FUN_142222230(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142222230

// @f4 0x142222240
namespace f4m_142222240 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// A smart pointer to one AS3 display object. The object pointer is the only
// field, so its address is the address of the wrapper itself.
template <class T>
class SPtr {
    T* pObject;
public:
    // src: PC_PDB_2019 0x142222240
    T** GetRawPtr() const { return (T**)&pObject; }
};

}
}
}

template class Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>;
}   // namespace f4m_142222240

// @f4 0x142222250
namespace f4m_142222250 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_142222250();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_142222250()
{
    return form;
}
}   // namespace f4m_142222250

// @f4 0x142222260
namespace f4m_142222260 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_142222260();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_142222260()
{
    return form;
}
}   // namespace f4m_142222260

// @f4 0x142222270
namespace f4m_142222270 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_142222270(Object* apArg1)
{
    return apArg1->m0->m10;
}
}   // namespace f4m_142222270

// @f4 0x142222280
namespace f4m_142222280 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_142222280(Object* apArg1)
{
    return apArg1->m0->m10;
}
}   // namespace f4m_142222280

// @f4 0x142222290
namespace f4m_142222290 {
extern unsigned char DAT_142ecedd8[];

void* FUN_142222290()
{
    return DAT_142ecedd8;
}
}   // namespace f4m_142222290

// @f4 0x1422222a0
namespace f4m_1422222a0 {
extern unsigned char DAT_142ed5d90[];

void* FUN_1422222a0()
{
    return DAT_142ed5d90;
}
}   // namespace f4m_1422222a0

// @f4 0x1422222b0
namespace f4m_1422222b0 {
__int64 FUN_1422222b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1422222b0

// @f4 0x1422222c0
namespace f4m_1422222c0 {
__int64 FUN_1422222c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1422222c0

// @f4 0x1422222d0
namespace f4m_1422222d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct SPtrTraits
{
    uint8_t unknown000[0x80];
    VM* vm;
};

class Object
{
public:
    uint8_t unknown000[0x28];
    SPtrTraits* pTraits;

    VM& FUN_1422222d0() const;
};

}
}
}

Scaleform::GFx::AS3::VM& Scaleform::GFx::AS3::Object::FUN_1422222d0() const
{
    return *((SPtrTraits*)((uintptr_t)pTraits & ~(uintptr_t)1))->vm;
}
}   // namespace f4m_1422222d0

// @f4 0x1422222e0
namespace f4m_1422222e0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class EventDispatcherImpl
{
public:
    unsigned char m_unused_0000[0x12];      // +0x00
    unsigned char m_buttonHandlerCount;     // +0x12
    unsigned char m_buttonHandlerState;     // +0x13
};

class EventDispatcher
{
public:
    bool HasButtonHandlers() const;

    unsigned char m_base_0000[0x48];        // +0x00
    EventDispatcherImpl* pImpl;             // +0x48
};

// src: PC_PDB_2019 0x1422222e0
bool EventDispatcher::HasButtonHandlers() const
{
    if (pImpl)
        return pImpl->m_buttonHandlerCount > 0 || pImpl->m_buttonHandlerState > 0;
    return false;
}
}
}
}
}
}
}   // namespace f4m_1422222e0

// @f4 0x142222300
namespace f4m_142222300 {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
public:
    size_t GetSize() const { return Size; }
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

template<class K, class V, class H> struct HashNode {
    struct NodeHashF {
        size_t operator()(const HashNode& node) const { return H()(node.First); }
    };
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return H()(key); }
    };
    K First;
    V Second;
    bool operator==(const K& key) const { return First == key; }
};
template<class N, class H> class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    N Value;
    size_t GetCachedHash(size_t mask) const { return H()(Value) & mask; }
};
template<class N, class H> class HashsetCachedNodeEntry;
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == key)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> T* GetAlt(const K& key) {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};
template<class T, class H, class A, class Alloc, class Entry> class HashSet : public HashSetBase<T, H, A, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K,V,H>,
         class Entry = HashsetCachedNodeEntry<Node, typename Node::NodeHashF>,
         class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash {
    Set Nodes;
public:
    V* Get(const K& key) {
        Node* node = Nodes.GetAlt(key);
        return node ? &node->Second : 0;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
    ASStringNode* pNode;
public:
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};
struct ASStringHashFunctor {
    size_t operator()(const ASString& string) const { return string.GetHashFlags(); }
};
namespace AS3 {
class VM;
class Traits;
class WeakProxy;
class GASRefCountBase;
struct ThunkInfo;
class Value {
    unsigned Flags;
    WeakProxy* pWeakProxy;
    union { GASRefCountBase* object; const ThunkInfo* thunk; unsigned index; } first;
    union { GASRefCountBase* receiver; const Traits* traits; } second;
};
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
protected:
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    struct DynAttrsKey {
        struct HashFunctor;
        unsigned Attributes;
        ASString Name;
    };
    struct UserDataHolder;
    SPtr<Traits> pTraits;
    Hash<DynAttrsKey, Value, DynAttrsKey::HashFunctor, AllocatorLH<DynAttrsKey, 2> > DynAttrs;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    struct Listener;
    typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerArray;
    typedef HashNode<ASString, ListenerArray*, ASStringHashFunctor> ListenerNode;
    struct ListenersHash : Hash<ASString, ListenerArray*, ASStringHashFunctor,
                                AllocatorLH<ASString, 324>, ListenerNode,
                                HashsetNodeEntry<ListenerNode, ListenerNode::NodeHashF> > {};
    struct EventDispatcherImpl {
        ListenersHash CaptureListeners, BubbleListeners;
    };
    VM& Vm;
    AutoPtr<EventDispatcherImpl> pImpl;
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
};

// src: PC_PDB_2019 0x142222300
bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
{
    if (pImpl.pObject) {
        ListenersHash& listeners = useCapture ? pImpl.pObject->CaptureListeners : pImpl.pObject->BubbleListeners;
        ListenerArray** found = listeners.Get(type);
        if (found && *found && (*found)->GetSize() > 0)
            return true;
    }
    return false;
}
}}}}}
}   // namespace f4m_142222300
