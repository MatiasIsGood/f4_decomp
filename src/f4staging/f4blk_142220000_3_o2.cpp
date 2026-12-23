// src/f4staging/f4blk_142220000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422231e0
namespace f4m_1422231e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    bool FUN_1422231e0() const;

    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

bool Scaleform::GFx::AS3::Instances::fl_events::Event::FUN_1422231e0() const
{
    return (flags & 8) != 0 || (flags & 0x10) != 0;
}
}   // namespace f4m_1422231e0

// @f4 0x142223200
namespace f4m_142223200 {
// src: PC_PDB_2019 0x142223200

namespace Scaleform
{

class KeyModifiers
{
public:
    bool IsSpecialKeyPressed() const;

private:
    unsigned char States;   // 0x00
};

bool KeyModifiers::IsSpecialKeyPressed() const
{
    return (States & 7) != 0;
}

}   // namespace Scaleform
}   // namespace f4m_142223200

// @f4 0x142223210
namespace f4m_142223210 {
// src: PC_PDB_2019 0x142223210
//
// Reports whether the class traits were user defined.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Traits {
            public:
                unsigned char pad_0000[0x70];
                unsigned __int64 Flags;   // +0x70

                bool IsUserDefined() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::Traits::IsUserDefined() const
{
    return ((Flags >> 4) & 1) != 0;
}
}   // namespace f4m_142223210

// @f4 0x142223220
namespace f4m_142223220 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed09f0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed09f0;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> MakeInstance(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::MakeInstance(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223220

// @f4 0x1422232d0
namespace f4m_1422232d0 {
void *FUN_142080150(void *key);
void *FUN_142216770(void *parent, void *key);

void **FUN_1422232d0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142216770(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422232d0

// @f4 0x142223320
namespace f4m_142223320 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142ed14d0[];
Object2* FUN_142080150(void*, void*);
void FUN_142218150(Object2*, void*);

void* FUN_142223320(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142218150(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed14d0;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142223320

// @f4 0x1422233a0
namespace f4m_1422233a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1260[];
Object2* FUN_142080150(void*, void*);
void FUN_142218150(Object2*, void*);

void* FUN_1422233a0(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142218150(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed1260;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422233a0

// @f4 0x142223410
namespace f4m_142223410 {
extern "C" const void* const DAT_142ed0780[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(ASStringNode* node)
    {
        pNode = node;
        ASStringNode* n = pNode;
        ++n->RefCount;
        return *this;
    }
};

class ASStringManager
{
public:
    char mgrState[0x40];
    ASStringNode Builtin;
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_events { class Event; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object
{
public:
    static Pickable<Instances::fl_events::Event> MakeInstance(Event& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142ed0780;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field40 = &mgr->Builtin;
        field48 = 0;
        field50 = 0;
        ((unsigned char*)this)[0x5c] &= 0xc0;
        (&field58)[0] = 2;
    }

private:
    ASStringNodeHolder field40;
    __int64 field48;
    __int64 field50;
    int field58;
    unsigned char field5c;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142223410
Pickable<Instances::fl_events::Event> Event::MakeInstance(Event& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::Event>(
        storage ? new (storage) Instances::fl_events::Event(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223410

// @f4 0x1422234b0
namespace f4m_1422234b0 {
typedef uint64_t code_t(...);


extern uint64_t PTR_FUN_142ed0c60;
uint64_t FUN_142080150(int64_t a1);
uint64_t * FUN_142166f40(uint64_t *a1, uint64_t);

uint64_t * FUN_1422234b0(uint64_t * __restrict a1,int64_t a2)
{
  uint64_t *pu1;
  
  pu1 = (uint64_t *)FUN_142080150(a2);
  if (pu1 != (uint64_t *)0x0) {
    FUN_142166f40(pu1,a2);
    *a1 = (uint64_t)(pu1);
    *pu1 = (uint64_t)(&PTR_FUN_142ed0c60);
    *(8 + pu1) = *(uint64_t *)(a2 + 0x80);
    pu1[9] = 0;
    *(uint8_t *)(pu1 + 10) = 1;
    return a1;
  }
  *a1 = 0;
  return a1;
}
}   // namespace f4m_1422234b0

// @f4 0x142223540
namespace f4m_142223540 {
void* FUN_142080150(void* object);
void* FUN_142216fa0(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* FUN_142223540(ResultHolder* output, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
    {
        output->unknown000 = FUN_142216fa0(found, source);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace f4m_142223540

// @f4 0x142223590
namespace f4m_142223590 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed3610[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class GeolocationEvent : public Event
{
public:
    __forceinline explicit GeolocationEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed3610;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class GeolocationEvent : public Event
{
public:
    static Pickable<Instances::fl_events::GeolocationEvent> MakeInstance(GeolocationEvent& t);
};

// src: PC_PDB_2019 0x142223590
Pickable<Instances::fl_events::GeolocationEvent> GeolocationEvent::MakeInstance(GeolocationEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::GeolocationEvent>(
        storage ? new (storage) Instances::fl_events::GeolocationEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223590

// @f4 0x142223640
namespace f4m_142223640 {
void *FUN_142080150(void *key);
void *FUN_142217200(void *parent, void *key);

void **FUN_142223640(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142217200(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223640

// @f4 0x142223690
namespace f4m_142223690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3dd0[];
Object2* FUN_142080150(void*, void*);
void FUN_142218150(Object2*, void*);

void* FUN_142223690(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142218150(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed3dd0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142223690

// @f4 0x142223700
namespace f4m_142223700 {
extern "C" const void* const DAT_142ed2ec0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[65];
};

namespace AS3
{
struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class TextEvent : public Event {};
class ErrorEvent : public TextEvent {};
}
}

namespace Instances
{
namespace fl_events
{
class TextEvent
{
public:
protected:
    __declspec(nothrow) explicit TextEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char rest[0x38];
};

class ErrorEvent : public TextEvent
{
public:
protected:
    __declspec(nothrow) explicit ErrorEvent(InstanceTraits::Traits& traits) : TextEvent(traits) {}

    int errorID;
};

class IOErrorEvent : public ErrorEvent
{
public:
    explicit IOErrorEvent(InstanceTraits::Traits& traits) : ErrorEvent(traits)
    {
        ((const void**)this)[0] = DAT_142ed2ec0;
        Text = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString Text;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class IOErrorEvent : public ErrorEvent
{
public:
    static Pickable<Instances::fl_events::IOErrorEvent> MakeInstance(IOErrorEvent& t);
};

// src: PC_PDB_2019 0x142223700
Pickable<Instances::fl_events::IOErrorEvent> IOErrorEvent::MakeInstance(IOErrorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::IOErrorEvent>(
        storage ? new (storage) Instances::fl_events::IOErrorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223700

// @f4 0x142223790
namespace f4m_142223790 {
void *FUN_142080150(void *key);
void *FUN_1422175f0(void *parent, void *key);

void **FUN_142223790(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1422175f0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223790

// @f4 0x1422237e0
namespace f4m_1422237e0 {
void *FUN_142080150(void *key);
void *FUN_1422178b0(void *parent, void *key);

void **FUN_1422237e0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1422178b0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422237e0

// @f4 0x142223830
namespace f4m_142223830 {
void *FUN_142080150(void *key);
void *FUN_1422179d0(void *parent, void *key);

void **FUN_142223830(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1422179d0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223830

// @f4 0x142223880
namespace f4m_142223880 {
extern "C" const void* const DAT_142ed2500[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class GestureEvent : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class GestureEvent
{
public:
protected:
    __declspec(nothrow) explicit GestureEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x88];
};

class PressAndTapGestureEvent : public GestureEvent
{
public:
    explicit PressAndTapGestureEvent(InstanceTraits::Traits& traits) : GestureEvent(traits)
    {
        ((const void**)this)[0] = DAT_142ed2500;
        field98 = 0;
        field90 = 0;
        fieldA8 = 0;
        fieldA0 = 0;
        fieldB0 = 0;
    }

private:
    __int64 field90;
    __int64 field98;
    __int64 fieldA0;
    __int64 fieldA8;
    short fieldB0;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class PressAndTapGestureEvent : public GestureEvent
{
public:
    static Pickable<Instances::fl_events::PressAndTapGestureEvent> MakeInstance(PressAndTapGestureEvent& t);
};

// src: PC_PDB_2019 0x142223880
Pickable<Instances::fl_events::PressAndTapGestureEvent> PressAndTapGestureEvent::MakeInstance(PressAndTapGestureEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::PressAndTapGestureEvent>(
        storage ? new (storage) Instances::fl_events::PressAndTapGestureEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223880

// @f4 0x142223910
namespace f4m_142223910 {
void *FUN_142080150(void *key);
void *FUN_142217c10(void *parent, void *key);

void **FUN_142223910(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142217c10(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223910

// @f4 0x142223960
namespace f4m_142223960 {
void *FUN_142080150(void *key);
void *FUN_142217e10(void *parent, void *key);

void **FUN_142223960(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142217e10(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223960

// @f4 0x1422239b0
namespace f4m_1422239b0 {
void *FUN_142080150(void *key);
void *FUN_142217fa0(void *parent, void *key);

void **FUN_1422239b0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142217fa0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422239b0

// @f4 0x142223a00
namespace f4m_142223a00 {
void *FUN_142080150(void *key);
void *FUN_142218150(void *parent, void *key);

void **FUN_142223a00(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142218150(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223a00

// @f4 0x142223a50
namespace f4m_142223a50 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed4400[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed4400;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> FUN_142223a50(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::FUN_142223a50(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223a50

// @f4 0x142223b00
namespace f4m_142223b00 {
void *FUN_142080150(void *key);
void *FUN_1422183d0(void *parent, void *key);

void **FUN_142223b00(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1422183d0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223b00

// @f4 0x142223b50
namespace f4m_142223b50 {
void *FUN_142080150(void *key);
void *FUN_142218530(void *parent, void *key);

void **FUN_142223b50(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142218530(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223b50

// @f4 0x142223ba0
namespace f4m_142223ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed09f0[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142223ba0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed09f0;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    FUN_1420be0d0(apArg2, value3);
}
}   // namespace f4m_142223ba0

// @f4 0x142223c40
namespace f4m_142223c40 {
void* FUN_142080150(void* object);
void* FUN_142216770(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142223c40(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142216770(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142223c40

// @f4 0x142223c80
namespace f4m_142223c80 {
extern uint8_t DAT_142ed14d0;

struct Object_142223c80
{
    void* unk00;             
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
};
void* FUN_142080150(void*);
void* FUN_142218150(void*, void*);
void FUN_1420be0d0(void*, void*);

void FUN_142223c80(void* unused, void* container, void* type)
{
    Object_142223c80* object = reinterpret_cast<Object_142223c80*>(FUN_142080150(type));
    if (object != 0)
    {
        FUN_142218150(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142ed14d0;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(container, object);
}
}   // namespace f4m_142223c80

// @f4 0x142223ce0
namespace f4m_142223ce0 {
extern unsigned char DAT_142ed1260[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142218150(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142223ce0(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142218150(created, source);
        created->unknown000 = DAT_142ed1260;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142223ce0

// @f4 0x142223d40
namespace f4m_142223d40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142223d40(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value6;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ed0780;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        (&result->m40)[0] = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m48 = 0;
        result->m50 = 0;
        (&result->m5c)[0] &= -0x40;
        result->m58 = 2;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    FUN_1420be0d0(apArg2, value6);
}
}   // namespace f4m_142223d40

// @f4 0x142223de0
namespace f4m_142223de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char DAT_142ed0c60[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142223de0(void* apArg1, void* apArg2, Object2* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value5;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ed0c60;
        result->m40 = apArg3->m80;
        (&result->m48)[0] = 0;
        result->m50 = 1;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    FUN_1420be0d0(apArg2, value5);
}
}   // namespace f4m_142223de0

// @f4 0x142223e50
namespace f4m_142223e50 {
void* FUN_142080150(void* object);
void* FUN_142216fa0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142223e50(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142216fa0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142223e50

// @f4 0x142223e90
namespace f4m_142223e90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed3610[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142223e90(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed3610;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    FUN_1420be0d0(apArg2, value3);
}
}   // namespace f4m_142223e90

// @f4 0x142223f30
namespace f4m_142223f30 {
void* FUN_142080150(void* object);
void* FUN_142217200(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142223f30(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142217200(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142223f30

// @f4 0x142223f70
namespace f4m_142223f70 {
extern unsigned char DAT_142ed3dd0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142218150(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142223f70(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142218150(created, source);
        created->unknown000 = DAT_142ed3dd0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142223f70

// @f4 0x142223fd0
namespace f4m_142223fd0 {
// src: PC_PDB_2019 0x142223fd0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ed2ec0[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142218150(uint8_t*, uint8_t*);

void FUN_142223fd0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142218150(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ed2ec0;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)(r0 + 0x70) = t4;
        *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) + 1);
        v0 = r0;
        v1 = (uint8_t*)t3;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v0);
}
}   // namespace f4m_142223fd0
