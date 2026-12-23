// src/f4staging/f4blk_142050000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1420532a0
namespace f4m_1420532a0 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_1420532a0(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_1420532a0(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_1420532a0

// @f4 0x142053310
namespace f4m_142053310 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053310(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053310(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053310

// @f4 0x142053380
namespace f4m_142053380 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053380(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053380(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053380

// @f4 0x142053460
namespace f4m_142053460 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053460(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053460(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053460

// @f4 0x142053540
namespace f4m_142053540 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053540(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053540(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053540

// @f4 0x1420535b0
namespace f4m_1420535b0 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_1420535b0(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_1420535b0(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_1420535b0

// @f4 0x142053690
namespace f4m_142053690 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053690(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053690(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053690

// @f4 0x142053700
namespace f4m_142053700 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053700(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053700(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053700

// @f4 0x142053770
namespace f4m_142053770 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053770(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053770(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053770

// @f4 0x1420537e0
namespace f4m_1420537e0 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_1420537e0(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_1420537e0(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_1420537e0

// @f4 0x1420538c0
namespace f4m_1420538c0 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_1420538c0(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_1420538c0(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_1420538c0

// @f4 0x142053930
namespace f4m_142053930 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053930(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053930(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053930

// @f4 0x142053a10
namespace f4m_142053a10 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053a10(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053a10(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053a10

// @f4 0x142053a80
namespace f4m_142053a80 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053a80(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053a80(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053a80

// @f4 0x142053af0
namespace f4m_142053af0 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053af0(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053af0(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053af0

// @f4 0x142053b60
namespace f4m_142053b60 {
struct Counted {
    uint8_t pad_000[0x18];
    int32_t refCount;
};

void FUN_1421aca00(Counted* counted);

// Releases its counted object when it goes out of scope.
struct CountedRef {
    Counted* counted;
    ~CountedRef()
    {
        Counted* object = counted;
        if (--object->refCount == 0)
            FUN_1421aca00(object);
    }
};

struct Source {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void* Lookup(CountedRef* ref);
    uint8_t pad_008[0xc0];
    void* field_0c8;
};

struct Subject {
    uint8_t pad_000[0xc8];
    Source* source;
};

struct Table {
    uint8_t pad_000[0x30];
    uint8_t entries;
};

struct Handle {
    Subject* subject;
};

struct Owner {
    uint8_t pad_000[0x198];
    Table* table;
    Handle FUN_142053b60(Subject* subject);
};

void FUN_14207a0f0(void* entries, void* key, void* value, Subject** subjectRef);

Handle Owner::FUN_142053b60(Subject* subject)
{
    Table* tableRef = table;
    Source* source = subject->source;
    void* value = source->field_0c8;
    {
        CountedRef ref;
        void* key = source->Lookup(&ref);
        Subject* subjectRef = subject;
        FUN_14207a0f0(&tableRef->entries, key, value, &subjectRef);
    }
    Handle handle;
    handle.subject = subject;
    return handle;
}
}   // namespace f4m_142053b60

// @f4 0x142053d50
namespace f4m_142053d50 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    HashsetNodeEntry(const HashsetNodeEntry& e);
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
namespace AS3 {
class MovieRoot {
public:
    struct LoadedMovieDefInfo {
        Resource* pDef;
        uint64_t unk08;
        __forceinline ~LoadedMovieDefInfo() {
            if (pDef) pDef->Release();
        }
    };
};
}
}
}

typedef Scaleform::HashNode<Scaleform::GFx::MovieDefImpl*, Scaleform::GFx::AS3::MovieRoot::LoadedMovieDefInfo, Scaleform::IdentityHash<Scaleform::GFx::MovieDefImpl*> > NodeT;
typedef Scaleform::HashsetNodeEntry<NodeT, NodeT::NodeHashF> EntryT;
typedef NodeT::NodeAltHashF AltHashF_T;
typedef Scaleform::HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::MovieDefImpl*, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142053d50
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::MovieDefImpl* >(Scaleform::GFx::MovieDefImpl* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_142053d50
