// src/f4staging/f4blk_141060000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14106b680
namespace f4m_14106b680 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141083600(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14106b680(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141083600(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14106b680

// @f4 0x14106b7a0
namespace f4m_14106b7a0 {
// FUN_14106b7a0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b7a0 {
public:
    virtual ~Shared_14106b7a0();

    volatile long refCount;  // 08
};

struct Object_14106b7a0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b7a0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b7a0* shared;  // 18
};

void Object_14106b7a0::FUN_14106b7a0()
{
    Shared_14106b7a0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b7a0

// @f4 0x14106b7d0
namespace f4m_14106b7d0 {
// FUN_14106b7d0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b7d0 {
public:
    virtual ~Shared_14106b7d0();

    volatile long refCount;  // 08
};

struct Object_14106b7d0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b7d0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b7d0* shared;  // 18
};

void Object_14106b7d0::FUN_14106b7d0()
{
    Shared_14106b7d0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b7d0

// @f4 0x14106b800
namespace f4m_14106b800 {
// FUN_14106b800: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b800 {
public:
    virtual ~Shared_14106b800();

    volatile long refCount;  // 08
};

struct Object_14106b800 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b800();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b800* shared;  // 18
};

void Object_14106b800::FUN_14106b800()
{
    Shared_14106b800* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b800

// @f4 0x14106b830
namespace f4m_14106b830 {
// FUN_14106b830: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b830 {
public:
    virtual ~Shared_14106b830();

    volatile long refCount;  // 08
};

struct Object_14106b830 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b830();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b830* shared;  // 18
};

void Object_14106b830::FUN_14106b830()
{
    Shared_14106b830* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b830

// @f4 0x14106b860
namespace f4m_14106b860 {
// FUN_14106b860: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b860 {
public:
    virtual ~Shared_14106b860();

    volatile long refCount;  // 08
};

struct Object_14106b860 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b860();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b860* shared;  // 18
};

void Object_14106b860::FUN_14106b860()
{
    Shared_14106b860* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b860

// @f4 0x14106b890
namespace f4m_14106b890 {
// FUN_14106b890: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b890 {
public:
    virtual ~Shared_14106b890();

    volatile long refCount;  // 08
};

struct Object_14106b890 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b890();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b890* shared;  // 18
};

void Object_14106b890::FUN_14106b890()
{
    Shared_14106b890* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b890

// @f4 0x14106b8c0
namespace f4m_14106b8c0 {
// FUN_14106b8c0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b8c0 {
public:
    virtual ~Shared_14106b8c0();

    volatile long refCount;  // 08
};

struct Object_14106b8c0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b8c0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b8c0* shared;  // 18
};

void Object_14106b8c0::FUN_14106b8c0()
{
    Shared_14106b8c0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b8c0

// @f4 0x14106b8f0
namespace f4m_14106b8f0 {
// FUN_14106b8f0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b8f0 {
public:
    virtual ~Shared_14106b8f0();

    volatile long refCount;  // 08
};

struct Object_14106b8f0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b8f0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b8f0* shared;  // 18
};

void Object_14106b8f0::FUN_14106b8f0()
{
    Shared_14106b8f0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b8f0

// @f4 0x14106b920
namespace f4m_14106b920 {
// FUN_14106b920: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b920 {
public:
    virtual ~Shared_14106b920();

    volatile long refCount;  // 08
};

struct Object_14106b920 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b920();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b920* shared;  // 18
};

void Object_14106b920::FUN_14106b920()
{
    Shared_14106b920* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b920

// @f4 0x14106b950
namespace f4m_14106b950 {
// FUN_14106b950: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b950 {
public:
    virtual ~Shared_14106b950();

    volatile long refCount;  // 08
};

struct Object_14106b950 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b950();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b950* shared;  // 18
};

void Object_14106b950::FUN_14106b950()
{
    Shared_14106b950* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b950

// @f4 0x14106b980
namespace f4m_14106b980 {
// FUN_14106b980: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b980 {
public:
    virtual ~Shared_14106b980();

    volatile long refCount;  // 08
};

struct Object_14106b980 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b980();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b980* shared;  // 18
};

void Object_14106b980::FUN_14106b980()
{
    Shared_14106b980* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b980

// @f4 0x14106b9b0
namespace f4m_14106b9b0 {
// FUN_14106b9b0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b9b0 {
public:
    virtual ~Shared_14106b9b0();

    volatile long refCount;  // 08
};

struct Object_14106b9b0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b9b0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b9b0* shared;  // 18
};

void Object_14106b9b0::FUN_14106b9b0()
{
    Shared_14106b9b0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b9b0

// @f4 0x14106b9e0
namespace f4m_14106b9e0 {
// FUN_14106b9e0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106b9e0 {
public:
    virtual ~Shared_14106b9e0();

    volatile long refCount;  // 08
};

struct Object_14106b9e0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106b9e0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106b9e0* shared;  // 18
};

void Object_14106b9e0::FUN_14106b9e0()
{
    Shared_14106b9e0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106b9e0

// @f4 0x14106ba10
namespace f4m_14106ba10 {
// FUN_14106ba10: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106ba10 {
public:
    virtual ~Shared_14106ba10();

    volatile long refCount;  // 08
};

struct Object_14106ba10 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106ba10();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106ba10* shared;  // 18
};

void Object_14106ba10::FUN_14106ba10()
{
    Shared_14106ba10* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106ba10

// @f4 0x14106ba40
namespace f4m_14106ba40 {
// FUN_14106ba40: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106ba40 {
public:
    virtual ~Shared_14106ba40();

    volatile long refCount;  // 08
};

struct Object_14106ba40 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106ba40();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106ba40* shared;  // 18
};

void Object_14106ba40::FUN_14106ba40()
{
    Shared_14106ba40* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106ba40

// @f4 0x14106ba70
namespace f4m_14106ba70 {
// FUN_14106ba70: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106ba70 {
public:
    virtual ~Shared_14106ba70();

    volatile long refCount;  // 08
};

struct Object_14106ba70 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106ba70();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106ba70* shared;  // 18
};

void Object_14106ba70::FUN_14106ba70()
{
    Shared_14106ba70* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106ba70

// @f4 0x14106baa0
namespace f4m_14106baa0 {
// FUN_14106baa0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106baa0 {
public:
    virtual ~Shared_14106baa0();

    volatile long refCount;  // 08
};

struct Object_14106baa0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106baa0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106baa0* shared;  // 18
};

void Object_14106baa0::FUN_14106baa0()
{
    Shared_14106baa0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106baa0

// @f4 0x14106bad0
namespace f4m_14106bad0 {
// FUN_14106bad0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bad0 {
public:
    virtual ~Shared_14106bad0();

    volatile long refCount;  // 08
};

struct Object_14106bad0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bad0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bad0* shared;  // 18
};

void Object_14106bad0::FUN_14106bad0()
{
    Shared_14106bad0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bad0

// @f4 0x14106bb00
namespace f4m_14106bb00 {
// FUN_14106bb00: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bb00 {
public:
    virtual ~Shared_14106bb00();

    volatile long refCount;  // 08
};

struct Object_14106bb00 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bb00();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bb00* shared;  // 18
};

void Object_14106bb00::FUN_14106bb00()
{
    Shared_14106bb00* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bb00

// @f4 0x14106bb30
namespace f4m_14106bb30 {
// FUN_14106bb30: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bb30 {
public:
    virtual ~Shared_14106bb30();

    volatile long refCount;  // 08
};

struct Object_14106bb30 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bb30();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bb30* shared;  // 18
};

void Object_14106bb30::FUN_14106bb30()
{
    Shared_14106bb30* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bb30

// @f4 0x14106bb60
namespace f4m_14106bb60 {
// FUN_14106bb60: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bb60 {
public:
    virtual ~Shared_14106bb60();

    volatile long refCount;  // 08
};

struct Object_14106bb60 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bb60();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bb60* shared;  // 18
};

void Object_14106bb60::FUN_14106bb60()
{
    Shared_14106bb60* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bb60

// @f4 0x14106bb90
namespace f4m_14106bb90 {
// FUN_14106bb90: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bb90 {
public:
    virtual ~Shared_14106bb90();

    volatile long refCount;  // 08
};

struct Object_14106bb90 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bb90();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bb90* shared;  // 18
};

void Object_14106bb90::FUN_14106bb90()
{
    Shared_14106bb90* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bb90

// @f4 0x14106bbc0
namespace f4m_14106bbc0 {
// FUN_14106bbc0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bbc0 {
public:
    virtual ~Shared_14106bbc0();

    volatile long refCount;  // 08
};

struct Object_14106bbc0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bbc0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bbc0* shared;  // 18
};

void Object_14106bbc0::FUN_14106bbc0()
{
    Shared_14106bbc0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bbc0

// @f4 0x14106bbf0
namespace f4m_14106bbf0 {
// FUN_14106bbf0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bbf0 {
public:
    virtual ~Shared_14106bbf0();

    volatile long refCount;  // 08
};

struct Object_14106bbf0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bbf0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bbf0* shared;  // 18
};

void Object_14106bbf0::FUN_14106bbf0()
{
    Shared_14106bbf0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bbf0

// @f4 0x14106bc20
namespace f4m_14106bc20 {
// FUN_14106bc20: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bc20 {
public:
    virtual ~Shared_14106bc20();

    volatile long refCount;  // 08
};

struct Object_14106bc20 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bc20();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bc20* shared;  // 18
};

void Object_14106bc20::FUN_14106bc20()
{
    Shared_14106bc20* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bc20

// @f4 0x14106bc50
namespace f4m_14106bc50 {
// FUN_14106bc50: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bc50 {
public:
    virtual ~Shared_14106bc50();

    volatile long refCount;  // 08
};

struct Object_14106bc50 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bc50();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bc50* shared;  // 18
};

void Object_14106bc50::FUN_14106bc50()
{
    Shared_14106bc50* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bc50

// @f4 0x14106bc80
namespace f4m_14106bc80 {
// FUN_14106bc80: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bc80 {
public:
    virtual ~Shared_14106bc80();

    volatile long refCount;  // 08
};

struct Object_14106bc80 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bc80();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bc80* shared;  // 18
};

void Object_14106bc80::FUN_14106bc80()
{
    Shared_14106bc80* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bc80

// @f4 0x14106bcb0
namespace f4m_14106bcb0 {
// FUN_14106bcb0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bcb0 {
public:
    virtual ~Shared_14106bcb0();

    volatile long refCount;  // 08
};

struct Object_14106bcb0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bcb0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bcb0* shared;  // 18
};

void Object_14106bcb0::FUN_14106bcb0()
{
    Shared_14106bcb0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bcb0

// @f4 0x14106bce0
namespace f4m_14106bce0 {
// FUN_14106bce0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bce0 {
public:
    virtual ~Shared_14106bce0();

    volatile long refCount;  // 08
};

struct Object_14106bce0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bce0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bce0* shared;  // 18
};

void Object_14106bce0::FUN_14106bce0()
{
    Shared_14106bce0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bce0

// @f4 0x14106bd10
namespace f4m_14106bd10 {
// FUN_14106bd10: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bd10 {
public:
    virtual ~Shared_14106bd10();

    volatile long refCount;  // 08
};

struct Object_14106bd10 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bd10();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bd10* shared;  // 18
};

void Object_14106bd10::FUN_14106bd10()
{
    Shared_14106bd10* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bd10

// @f4 0x14106bd40
namespace f4m_14106bd40 {
// FUN_14106bd40: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bd40 {
public:
    virtual ~Shared_14106bd40();

    volatile long refCount;  // 08
};

struct Object_14106bd40 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bd40();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bd40* shared;  // 18
};

void Object_14106bd40::FUN_14106bd40()
{
    Shared_14106bd40* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bd40

// @f4 0x14106bd70
namespace f4m_14106bd70 {
// FUN_14106bd70: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bd70 {
public:
    virtual ~Shared_14106bd70();

    volatile long refCount;  // 08
};

struct Object_14106bd70 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bd70();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bd70* shared;  // 18
};

void Object_14106bd70::FUN_14106bd70()
{
    Shared_14106bd70* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bd70

// @f4 0x14106bda0
namespace f4m_14106bda0 {
// FUN_14106bda0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bda0 {
public:
    virtual ~Shared_14106bda0();

    volatile long refCount;  // 08
};

struct Object_14106bda0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bda0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bda0* shared;  // 18
};

void Object_14106bda0::FUN_14106bda0()
{
    Shared_14106bda0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bda0

// @f4 0x14106bdd0
namespace f4m_14106bdd0 {
// FUN_14106bdd0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bdd0 {
public:
    virtual ~Shared_14106bdd0();

    volatile long refCount;  // 08
};

struct Object_14106bdd0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bdd0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bdd0* shared;  // 18
};

void Object_14106bdd0::FUN_14106bdd0()
{
    Shared_14106bdd0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bdd0

// @f4 0x14106be00
namespace f4m_14106be00 {
// FUN_14106be00: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106be00 {
public:
    virtual ~Shared_14106be00();

    volatile long refCount;  // 08
};

struct Object_14106be00 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106be00();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106be00* shared;  // 18
};

void Object_14106be00::FUN_14106be00()
{
    Shared_14106be00* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106be00

// @f4 0x14106be30
namespace f4m_14106be30 {
// FUN_14106be30: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106be30 {
public:
    virtual ~Shared_14106be30();

    volatile long refCount;  // 08
};

struct Object_14106be30 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106be30();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106be30* shared;  // 18
};

void Object_14106be30::FUN_14106be30()
{
    Shared_14106be30* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106be30

// @f4 0x14106be60
namespace f4m_14106be60 {
// FUN_14106be60: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106be60 {
public:
    virtual ~Shared_14106be60();

    volatile long refCount;  // 08
};

struct Object_14106be60 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106be60();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106be60* shared;  // 18
};

void Object_14106be60::FUN_14106be60()
{
    Shared_14106be60* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106be60

// @f4 0x14106be90
namespace f4m_14106be90 {
// FUN_14106be90: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106be90 {
public:
    virtual ~Shared_14106be90();

    volatile long refCount;  // 08
};

struct Object_14106be90 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106be90();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106be90* shared;  // 18
};

void Object_14106be90::FUN_14106be90()
{
    Shared_14106be90* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106be90

// @f4 0x14106bec0
namespace f4m_14106bec0 {
// FUN_14106bec0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bec0 {
public:
    virtual ~Shared_14106bec0();

    volatile long refCount;  // 08
};

struct Object_14106bec0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bec0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bec0* shared;  // 18
};

void Object_14106bec0::FUN_14106bec0()
{
    Shared_14106bec0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bec0

// @f4 0x14106bef0
namespace f4m_14106bef0 {
// FUN_14106bef0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bef0 {
public:
    virtual ~Shared_14106bef0();

    volatile long refCount;  // 08
};

struct Object_14106bef0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bef0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bef0* shared;  // 18
};

void Object_14106bef0::FUN_14106bef0()
{
    Shared_14106bef0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bef0

// @f4 0x14106bf20
namespace f4m_14106bf20 {
// FUN_14106bf20: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bf20 {
public:
    virtual ~Shared_14106bf20();

    volatile long refCount;  // 08
};

struct Object_14106bf20 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bf20();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bf20* shared;  // 18
};

void Object_14106bf20::FUN_14106bf20()
{
    Shared_14106bf20* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bf20

// @f4 0x14106bf50
namespace f4m_14106bf50 {
// FUN_14106bf50: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bf50 {
public:
    virtual ~Shared_14106bf50();

    volatile long refCount;  // 08
};

struct Object_14106bf50 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bf50();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bf50* shared;  // 18
};

void Object_14106bf50::FUN_14106bf50()
{
    Shared_14106bf50* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bf50

// @f4 0x14106bf80
namespace f4m_14106bf80 {
// FUN_14106bf80: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bf80 {
public:
    virtual ~Shared_14106bf80();

    volatile long refCount;  // 08
};

struct Object_14106bf80 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bf80();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bf80* shared;  // 18
};

void Object_14106bf80::FUN_14106bf80()
{
    Shared_14106bf80* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bf80

// @f4 0x14106bfb0
namespace f4m_14106bfb0 {
class RefObject_14106bfb0
{
public:
    virtual void Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Object_14106bfb0
{
    char pad00[0x18];
    RefObject_14106bfb0* held;      // 0x18
};

void FUN_14108a530(Object_14106bfb0* object) throw();

void FUN_14106bfb0(Object_14106bfb0* object)
{
    RefObject_14106bfb0* held = object->held;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->Destroy(1);
    FUN_14108a530(object);
}
}   // namespace f4m_14106bfb0

// @f4 0x14106bfe0
namespace f4m_14106bfe0 {
// FUN_14106bfe0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_14108a530).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_14106bfe0 {
public:
    virtual ~Shared_14106bfe0();

    volatile long refCount;  // 08
};

struct Object_14106bfe0 {
    void FUN_14108a530();  // the base destructor
    void FUN_14106bfe0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_14106bfe0* shared;  // 18
};

void Object_14106bfe0::FUN_14106bfe0()
{
    Shared_14106bfe0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_14108a530();
}
}   // namespace f4m_14106bfe0
