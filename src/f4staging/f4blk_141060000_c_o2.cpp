// src/f4staging/f4blk_141060000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14106c010
namespace f4m_14106c010 {
// FUN_14106c010: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c010 {
public:
    virtual ~Shared_14106c010();

    volatile long refCount;  // 08
};

struct Object_14106c010 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c010();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c010* shared;  // 18
};

void Object_14106c010::FUN_14106c010()
{
    Shared_14106c010* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c010

// @f4 0x14106c040
namespace f4m_14106c040 {
// FUN_14106c040: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c040 {
public:
    virtual ~Shared_14106c040();

    volatile long refCount;  // 08
};

struct Object_14106c040 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c040();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c040* shared;  // 18
};

void Object_14106c040::FUN_14106c040()
{
    Shared_14106c040* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c040

// @f4 0x14106c070
namespace f4m_14106c070 {
// FUN_14106c070: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c070 {
public:
    virtual ~Shared_14106c070();

    volatile long refCount;  // 08
};

struct Object_14106c070 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c070();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c070* shared;  // 18
};

void Object_14106c070::FUN_14106c070()
{
    Shared_14106c070* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c070

// @f4 0x14106c0a0
namespace f4m_14106c0a0 {
// FUN_14106c0a0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c0a0 {
public:
    virtual ~Shared_14106c0a0();

    volatile long refCount;  // 08
};

struct Object_14106c0a0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c0a0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c0a0* shared;  // 18
};

void Object_14106c0a0::FUN_14106c0a0()
{
    Shared_14106c0a0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c0a0

// @f4 0x14106c0d0
namespace f4m_14106c0d0 {
// FUN_14106c0d0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c0d0 {
public:
    virtual ~Shared_14106c0d0();

    volatile long refCount;  // 08
};

struct Object_14106c0d0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c0d0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c0d0* shared;  // 18
};

void Object_14106c0d0::FUN_14106c0d0()
{
    Shared_14106c0d0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c0d0

// @f4 0x14106c100
namespace f4m_14106c100 {
// FUN_14106c100: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c100 {
public:
    virtual ~Shared_14106c100();

    volatile long refCount;  // 08
};

struct Object_14106c100 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c100();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c100* shared;  // 18
};

void Object_14106c100::FUN_14106c100()
{
    Shared_14106c100* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c100

// @f4 0x14106c130
namespace f4m_14106c130 {
// FUN_14106c130: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c130 {
public:
    virtual ~Shared_14106c130();

    volatile long refCount;  // 08
};

struct Object_14106c130 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c130();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c130* shared;  // 18
};

void Object_14106c130::FUN_14106c130()
{
    Shared_14106c130* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c130

// @f4 0x14106c160
namespace f4m_14106c160 {
// FUN_14106c160: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c160 {
public:
    virtual ~Shared_14106c160();

    volatile long refCount;  // 08
};

struct Object_14106c160 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c160();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c160* shared;  // 18
};

void Object_14106c160::FUN_14106c160()
{
    Shared_14106c160* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c160

// @f4 0x14106c190
namespace f4m_14106c190 {
// FUN_14106c190: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c190 {
public:
    virtual ~Shared_14106c190();

    volatile long refCount;  // 08
};

struct Object_14106c190 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c190();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c190* shared;  // 18
};

void Object_14106c190::FUN_14106c190()
{
    Shared_14106c190* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c190

// @f4 0x14106c1c0
namespace f4m_14106c1c0 {
// FUN_14106c1c0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c1c0 {
public:
    virtual ~Shared_14106c1c0();

    volatile long refCount;  // 08
};

struct Object_14106c1c0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c1c0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c1c0* shared;  // 18
};

void Object_14106c1c0::FUN_14106c1c0()
{
    Shared_14106c1c0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c1c0

// @f4 0x14106c1f0
namespace f4m_14106c1f0 {
// FUN_14106c1f0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c1f0 {
public:
    virtual ~Shared_14106c1f0();

    volatile long refCount;  // 08
};

struct Object_14106c1f0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c1f0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c1f0* shared;  // 18
};

void Object_14106c1f0::FUN_14106c1f0()
{
    Shared_14106c1f0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c1f0

// @f4 0x14106c220
namespace f4m_14106c220 {
// FUN_14106c220: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c220 {
public:
    virtual ~Shared_14106c220();

    volatile long refCount;  // 08
};

struct Object_14106c220 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c220();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c220* shared;  // 18
};

void Object_14106c220::FUN_14106c220()
{
    Shared_14106c220* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c220

// @f4 0x14106c250
namespace f4m_14106c250 {
// A reference-counted object: its first virtual method disposes of it and its
// thread-safe count lives just after the vtable pointer.
struct RefCountedObject {
    virtual void Release(int freeMemory) = 0;
    volatile long refCount;
};

// Its owner keeps a pointer to that object at offset 0x18.
struct RefCountOwner {
    unsigned char reserved[0x18];
    RefCountedObject* object;
};

void FUN_14108a530(RefCountOwner* owner);

void FUN_14106c250(RefCountOwner* owner)
{
    RefCountedObject* object = owner->object;
    if (object != nullptr) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->Release(1);
    }
    FUN_14108a530(owner);
}
}   // namespace f4m_14106c250

// @f4 0x14106c280
namespace f4m_14106c280 {
// FUN_14106c280: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c280 {
public:
    virtual ~Shared_14106c280();

    volatile long refCount;  // 08
};

struct Object_14106c280 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c280();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c280* shared;  // 18
};

void Object_14106c280::FUN_14106c280()
{
    Shared_14106c280* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c280

// @f4 0x14106c2b0
namespace f4m_14106c2b0 {
// FUN_14106c2b0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c2b0 {
public:
    virtual ~Shared_14106c2b0();

    volatile long refCount;  // 08
};

struct Object_14106c2b0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c2b0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c2b0* shared;  // 18
};

void Object_14106c2b0::FUN_14106c2b0()
{
    Shared_14106c2b0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c2b0

// @f4 0x14106c2e0
namespace f4m_14106c2e0 {
// FUN_14106c2e0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c2e0 {
public:
    virtual ~Shared_14106c2e0();

    volatile long refCount;  // 08
};

struct Object_14106c2e0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c2e0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c2e0* shared;  // 18
};

void Object_14106c2e0::FUN_14106c2e0()
{
    Shared_14106c2e0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c2e0

// @f4 0x14106c310
namespace f4m_14106c310 {
// Reference-counted object with a virtual deleting destructor.
class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    long refCount;  // 0x08
};

struct CountedHolder;
void FUN_14108a530(CountedHolder* holder);

// Object holding one counted reference at 0x18 on top of its base part.
struct CountedHolder
{
    uint8_t pad00[0x18];
    NiRefObject* reference;  // 0x18

    void FUN_14106c310();
};

// Destructor: drops the reference, then destroys the base part.
void CountedHolder::FUN_14106c310()
{
    NiRefObject* held = reference;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis(1);
    FUN_14108a530(this);
}
}   // namespace f4m_14106c310

// @f4 0x14106c340
namespace f4m_14106c340 {
// FUN_14106c340: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c340 {
public:
    virtual ~Shared_14106c340();

    volatile long refCount;  // 08
};

struct Object_14106c340 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c340();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c340* shared;  // 18
};

void Object_14106c340::FUN_14106c340()
{
    Shared_14106c340* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c340

// @f4 0x14106c370
namespace f4m_14106c370 {
// FUN_14106c370: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c370 {
public:
    virtual ~Shared_14106c370();

    volatile long refCount;  // 08
};

struct Object_14106c370 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c370();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c370* shared;  // 18
};

void Object_14106c370::FUN_14106c370()
{
    Shared_14106c370* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c370

// @f4 0x14106c3c0
namespace f4m_14106c3c0 {
// FUN_14106c3c0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c3c0 {
public:
    virtual ~Shared_14106c3c0();

    volatile long refCount;  // 08
};

struct Object_14106c3c0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c3c0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c3c0* shared;  // 18
};

void Object_14106c3c0::FUN_14106c3c0()
{
    Shared_14106c3c0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c3c0

// @f4 0x14106c3f0
namespace f4m_14106c3f0 {
// Reference-counted engine object (NiRefObject layout).
class RefObject
{
public:
    virtual ~RefObject();

    volatile long refCount;  // 0x08
};

// Owner of a counted reference at 0x18.
struct ReferenceHolder
{
    uint8_t headerData[0x18];
    RefObject* reference;  // 0x18
};

void FUN_14108a530(ReferenceHolder* holder);

// Drops the held reference, deleting the object on the last release, then finishes tearing the holder down.
void FUN_14106c3f0(ReferenceHolder* holder)
{
    RefObject* reference = holder->reference;
    if (reference && _InterlockedDecrement(&reference->refCount) == 0)
        delete reference;
    FUN_14108a530(holder);
}
}   // namespace f4m_14106c3f0

// @f4 0x14106c420
namespace f4m_14106c420 {
// FUN_14106c420: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106c420 {
public:
    virtual ~Shared_14106c420();

    volatile long refCount;  // 08
};

struct Object_14106c420 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106c420();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106c420* shared;  // 18
};

void Object_14106c420::FUN_14106c420()
{
    Shared_14106c420* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106c420

// @f4 0x14106c450
namespace f4m_14106c450 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c450(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c450

// @f4 0x14106c490
namespace f4m_14106c490 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c490(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c490

// @f4 0x14106c4d0
namespace f4m_14106c4d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c4d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c4d0

// @f4 0x14106c510
namespace f4m_14106c510 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c510(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c510

// @f4 0x14106c550
namespace f4m_14106c550 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c550(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c550

// @f4 0x14106c590
namespace f4m_14106c590 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c590(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c590

// @f4 0x14106c5d0
namespace f4m_14106c5d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c5d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c5d0

// @f4 0x14106c610
namespace f4m_14106c610 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c610(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c610

// @f4 0x14106c650
namespace f4m_14106c650 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c650(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c650

// @f4 0x14106c690
namespace f4m_14106c690 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c690(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c690

// @f4 0x14106c6d0
namespace f4m_14106c6d0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

class CombatMagicCaster
{
public:
    const void* const* vtable;  // 00
    uint32_t refCount;          // 08
    uint32_t unk0C;             // 0C
    NiRefObject* held;          // 10

    void FUN_14106c6d0();
};

extern const void* DAT_142d5cfb8[];

void FUN_14108a530(CombatMagicCaster* object);

// Destroys the caster: releases the held reference, then runs the NiRefObject base teardown.
void CombatMagicCaster::FUN_14106c6d0()
{
    vtable = DAT_142d5cfb8;
    NiRefObject* object = held;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    FUN_14108a530(this);
}
}   // namespace f4m_14106c6d0

// @f4 0x14106c710
namespace f4m_14106c710 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c710(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c710

// @f4 0x14106c750
namespace f4m_14106c750 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c750(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c750

// @f4 0x14106c790
namespace f4m_14106c790 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c790(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c790

// @f4 0x14106c7d0
namespace f4m_14106c7d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c7d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_14106c7d0

// @f4 0x14106c810
namespace f4m_14106c810 {
class Sub_14106c810 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

struct Target_14106c810 {
    char pad[0x20];
    Sub_14106c810 sub;
};

struct Holder_14106c810 {
    Target_14106c810* p;
    void* q;
};

Holder_14106c810* FUN_14106c810(Holder_14106c810* self, Holder_14106c810* other)
{
    Target_14106c810* n = other->p;
    Target_14106c810* old = self->p;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->sub.ref);
        self->p = n;
        if (old) {
            Sub_14106c810* s = &old->sub;
            if (((_InterlockedExchangeAdd(&s->ref, -1) - 1) & 0x3ff) == 0) s->FUN_Destroy();
        }
    }
    self->q = other->q;
    return self;
}
}   // namespace f4m_14106c810

// @f4 0x14106c870
namespace f4m_14106c870 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14106c870(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14106c870

// @f4 0x14106cc20
namespace f4m_14106cc20 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cc20(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cc20

// @f4 0x14106cc80
namespace f4m_14106cc80 {
// Deleting destructor of the bound-item combat magic caster auto-registration creator.
// Restores the base creator vtable on every subobject, then releases the instance
// through the memory manager when the destructor flags ask for it.
// src: PDB 1.10.155

extern void* DAT_142d096b8[];          // IBSTCreator<CombatObjectBase>::vftable  src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];  // memory manager initialization buffer
extern unsigned DAT_1438cce00;         // memory manager initialization fence

void FUN_141b0f2e0(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate  src: PDB 1.10.155
void FUN_141b0f450(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState  src: PDB 1.10.155

// AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>  src: PDB 1.10.155
struct CombatMagicCasterBoundItemCreator
{
    void** baseVftable0;  // +0x00
    void** baseVftable1;  // +0x08
    void** baseVftable2;  // +0x10
    void** baseVftable3;  // +0x18
    void** baseVftable4;  // +0x20
};

void* FUN_14106cc80(CombatMagicCasterBoundItemCreator* self, int flags)
{
    void** baseVftable = DAT_142d096b8;
    self->baseVftable4 = baseVftable;
    self->baseVftable3 = baseVftable;
    self->baseVftable2 = baseVftable;
    self->baseVftable1 = baseVftable;
    self->baseVftable0 = baseVftable;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14106cc80

// @f4 0x14106cce0
namespace f4m_14106cce0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cce0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cce0

// @f4 0x14106cd40
namespace f4m_14106cd40 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cd40(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cd40

// @f4 0x14106cda0
namespace f4m_14106cda0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cda0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cda0

// @f4 0x14106ce00
namespace f4m_14106ce00 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct CombatMagicCasterObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106ce00(CombatMagicCasterObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106ce00

// @f4 0x14106ce60
namespace f4m_14106ce60 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106ce60(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106ce60

// @f4 0x14106cec0
namespace f4m_14106cec0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cec0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cec0

// @f4 0x14106cf20
namespace f4m_14106cf20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

class CombatObjectBase;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct CombatCreatorRegistration
{
    IBSTCreator<CombatObjectBase> first;
    IBSTCreator<CombatObjectBase> second;
    IBSTCreator<CombatObjectBase> third;
    IBSTCreator<CombatObjectBase> fourth;
    IBSTCreator<CombatObjectBase> fifth;

    ~CombatCreatorRegistration() {}

    CombatCreatorRegistration* FUN_14106cf20(uint32_t flags);
};

CombatCreatorRegistration* CombatCreatorRegistration::FUN_14106cf20(uint32_t flags)
{
    this->CombatCreatorRegistration::~CombatCreatorRegistration();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14106cf20

// @f4 0x14106cf80
namespace f4m_14106cf80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cf80(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cf80

// @f4 0x14106cfe0
namespace f4m_14106cfe0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106cfe0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cfe0
