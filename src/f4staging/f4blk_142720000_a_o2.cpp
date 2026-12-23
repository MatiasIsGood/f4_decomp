// src/f4staging/f4blk_142720000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14272a0e0
namespace f4m_14272a0e0 {
void FUN_141b41d70(void*, void*);

void* FUN_14272a0e0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_14272a0e0

// @f4 0x14272a110
namespace f4m_14272a110 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* FUN_14272a110(TargetObject* self) {
    FUN_141b41ca0(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_14272a110

// @f4 0x14272a140
namespace f4m_14272a140 {
struct InternedName
{
    const void* entry;
};

struct NamedRequest
{
    uint32_t type;
    InternedName name;
    void* source;
    void* target;
    InternedName sourceName;
    InternedName targetName;
    uint32_t flags;

    NamedRequest* FUN_14272a140();
};

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41ca0(InternedName* name);
void FUN_141b41d40(InternedName* name, const char* text);
void FUN_141b41d70(InternedName* name, const InternedName& source);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

NamedRequest* NamedRequest::FUN_14272a140()
{
    type = 3;
    FUN_141b41ca0(&name);
    source = 0;
    target = 0;
    FUN_141b41ca0(&sourceName);

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }

    FUN_141b41d70(&targetName, DAT_1458d4170);
    flags = 0;
    return this;
}
}   // namespace f4m_14272a140

// @f4 0x14272a1d0
namespace f4m_14272a1d0 {
// Scrap-heap block of the array below: the heap, its block and the block's size.  src: PDB 1.10.155
struct ScrapHeap;
// Array that allocates from the scrap heap.  src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b41ca0(BSFixedString* self);
void FUN_141b10d00(uint32_t* count);  // BSTArrayBase::BSTArrayBase

namespace BSScript {
namespace UnlinkedTypes {

// One named group of property descriptions of a compiled script; the loader fills the names and flags
// while reading the group's byte code.  src: PDB 1.10.155
struct PropertyGroupInfo {
    PropertyGroupInfo();

    BSFixedString sObjName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> PropertyNamesA;
};

// Starts empty: three empty names, no user flags, an unallocated, empty property-name array.
PropertyGroupInfo::PropertyGroupInfo()
{
    FUN_141b41ca0(&sObjName);
    FUN_141b41ca0(&sGroupName);
    FUN_141b41ca0(&sDocString);
    uiUserFlags = 0;
    PropertyNamesA.heap = 0;
    PropertyNamesA.data = 0;
    PropertyNamesA.capacity = 0;
    FUN_141b10d00(&PropertyNamesA.size);
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace f4m_14272a1d0

// @f4 0x14272a220
namespace f4m_14272a220 {
struct Object_14272a220 {
    char a[8];       // 00
    char b[8];       // 08
    void* first;     // 10
    void* second;    // 18
    uint32_t count;  // 20
    char pad24[4];
    char array[8];   // 28
};
void FUN_141b41ca0(void* member);
void FUN_141b10d00(void* member);

// Constructs the object: both names, the cleared fields at +0x10, then the array at +0x28.
Object_14272a220* FUN_14272a220(Object_14272a220* object)
{
    FUN_141b41ca0(object->a);
    FUN_141b41ca0(object->b);
    object->first = 0;
    object->second = 0;
    object->count = 0;
    FUN_141b10d00(object->array);
    return object;
}
}   // namespace f4m_14272a220

// @f4 0x14272a320
namespace f4m_14272a320 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_14272de90(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_14272a320(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_14272de90(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a320

// @f4 0x14272a3c0
namespace f4m_14272a3c0 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_14272dea0(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_14272a3c0(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_14272dea0(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a3c0

// @f4 0x14272a460
namespace f4m_14272a460 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_14272deb0(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_14272a460(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_14272deb0(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a460

// @f4 0x14272a500
namespace f4m_14272a500 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_14272dec0(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_14272a500(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_14272dec0(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a500

// @f4 0x14272a5a0
namespace f4m_14272a5a0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_14272a5a0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_14272a5a0* next;       // 0x18
};

// src: reasoned name
struct HashMap_14272a5a0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14272a5a0* buckets;    // 0x20
};

void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(void* string);
void FUN_14272ded0(MapEntry_14272a5a0* entry, uint64_t* value);

void FUN_14272a5a0(HashMap_14272a5a0* map)
{
    MapEntry_14272a5a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_14272ded0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(&entry->value);
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_14272a5a0

// @f4 0x14272a660
namespace f4m_14272a660 {
struct ScrapHeap;
extern void FUN_141b14580(ScrapHeap* heap, void* ptr);
extern void FUN_141b41e60(BSFixedString* str);

namespace BSScript {
namespace ByteCode {

struct Argument {
    enum Type : uint32_t {
        kNone = 0,
        kString = 1,
        kIdentifier = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kLocal = 6,
        kNull = 7,
        kVarName = 8
    };

    Type type;
    char valueBuffer[8];

    void Destroy() {
        switch (type) {
        case kString:
        case kIdentifier:
        case kVarName:
            FUN_141b41e60(reinterpret_cast<BSFixedString*>(valueBuffer));
            break;
        default:
            break;
        }
    }
};

}
}

struct ScatterEntry {
    BSFixedString key;
    BSScript::ByteCode::Argument value;
    ScatterEntry* next;
};

extern void FUN_14272dee0(const BSFixedString& key, const BSScript::ByteCode::Argument& value);

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* table;

    void FUN_14272a660();
};

void ScatterTable::FUN_14272a660()
{
    ScatterEntry* entries = table;
    if (entries) {
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entries->next) {
                FUN_14272dee0(entries->key, entries->value);
                entries->next = 0;
                entries->value.Destroy();
                FUN_141b41e60(&entries->key);
            }
            ++entries;
        }
        FUN_141b14580(heap, table);
        capacity = 0;
        freeCount = 0;
        table = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
    }
}
}   // namespace f4m_14272a660

// @f4 0x14272a780
namespace f4m_14272a780 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_14272a780(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_14272a780

// @f4 0x14272a7a0
namespace f4m_14272a7a0 {
struct Object_14272a7a0 {
    char name[8];     // 00
    uint32_t kind;    // 08
    char text[8];     // 0C
};
void FUN_141b41e60(void* member);

// Releases the text at +0xc for kinds 1, 2 and 8, then the name.
void FUN_14272a7a0(Object_14272a7a0* object)
{
    uint32_t kind = object->kind;
    if (kind - 1 <= 1 || kind == 8) {
        FUN_141b41e60(object->text);
    }
    FUN_141b41e60(object);
}
}   // namespace f4m_14272a7a0

// @f4 0x14272a810
namespace f4m_14272a810 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_14272a810(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_14272a810

// @f4 0x14272a840
namespace f4m_14272a840 {
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_14272a840(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        FUN_141b41e60(p + 0xC);
    }
    FUN_141b41e60(p);
}
}   // namespace f4m_14272a840

// @f4 0x14272a9a0
namespace f4m_14272a9a0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272a9a0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272a9a0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272a9a0

// @f4 0x14272a9c0
namespace f4m_14272a9c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272a9c0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272a9c0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272a9c0

// @f4 0x14272a9e0
namespace f4m_14272a9e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272a9e0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272a9e0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272a9e0

// @f4 0x14272aa00
namespace f4m_14272aa00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aa00();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aa00()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aa00

// @f4 0x14272aa20
namespace f4m_14272aa20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aa20();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aa20()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aa20

// @f4 0x14272aa40
namespace f4m_14272aa40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aa40();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aa40()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aa40

// @f4 0x14272aa60
namespace f4m_14272aa60 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aa60();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aa60()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aa60

// @f4 0x14272aa80
namespace f4m_14272aa80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aa80();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aa80()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aa80

// @f4 0x14272aaa0
namespace f4m_14272aaa0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aaa0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aaa0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aaa0

// @f4 0x14272aac0
namespace f4m_14272aac0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aac0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aac0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aac0

// @f4 0x14272aae0
namespace f4m_14272aae0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aae0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aae0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aae0

// @f4 0x14272ab00
namespace f4m_14272ab00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ab00();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ab00()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ab00

// @f4 0x14272ab20
namespace f4m_14272ab20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ab20();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ab20()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ab20

// @f4 0x14272ab40
namespace f4m_14272ab40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ab40();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ab40()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ab40

// @f4 0x14272ab60
namespace f4m_14272ab60 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ab60();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ab60()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ab60

// @f4 0x14272ab80
namespace f4m_14272ab80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ab80();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ab80()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ab80

// @f4 0x14272aba0
namespace f4m_14272aba0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272aba0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272aba0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272aba0

// @f4 0x14272abc0
namespace f4m_14272abc0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272abc0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272abc0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272abc0

// @f4 0x14272abe0
namespace f4m_14272abe0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272abe0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272abe0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272abe0

// @f4 0x14272ac00
namespace f4m_14272ac00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ac00();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ac00()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ac00

// @f4 0x14272ac20
namespace f4m_14272ac20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ac20();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ac20()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ac20

// @f4 0x14272ac40
namespace f4m_14272ac40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ac40();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ac40()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ac40

// @f4 0x14272ac60
namespace f4m_14272ac60 {
extern void FUN_141b41e60(void* member);
extern void FUN_14270a140(void* object);

// src: reasoned name (no symbol known)
void FUN_14272ac60(char* object)
{
    FUN_141b41e60(object + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_14272ac60

// @f4 0x14272ac80
namespace f4m_14272ac80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14272ac80();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14272ac80()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14272ac80

// @f4 0x14272ace0
namespace f4m_14272ace0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct ScrapArray_14272ace0 : BSScrapArrayAllocator {
    BSTArrayBase entries;

    ~ScrapArray_14272ace0() throw()
    {
        if (data) {
            Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
    }
};

struct Record_14272ace0 {
    char pad00[8];
    BSFixedString first;                // 0x08
    BSFixedString second;               // 0x10
    BSFixedString third;                // 0x18
    ScrapArray_14272ace0 values;        // 0x20

    ~Record_14272ace0() throw();
};

// src: destructor of a record of three names and a scrap array
Record_14272ace0::~Record_14272ace0() throw() {}

void FUN_14272ace0(Record_14272ace0* self) throw()
{
    self->~Record_14272ace0();
}
}   // namespace f4m_14272ace0

// @f4 0x14272ad70
namespace f4m_14272ad70 {
struct Object_14272ad70 {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void FUN_14278eb00(Object_14272ad70* object);
void FUN_141b41e60(void* member);

// Tears down the object: FUN_14278eb00, then its strings at +0x28, +0x20 and +8.
void FUN_14272ad70(Object_14272ad70* object)
{
    FUN_14278eb00(object);
    FUN_141b41e60(object->c);
    FUN_141b41e60(object->b);
    FUN_141b41e60(object->a);
}
}   // namespace f4m_14272ad70

// @f4 0x14272ae30
namespace f4m_14272ae30 {
// Destructor of a record with two names and a scrap-allocated array of names (class name unknown): destroys the
// array's strings, frees its block, then the two names.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator14272ae30
{
public:
    void FUN_141b114b0() throw();   // Deallocate

    void* heap;          // 00
    void* data;          // 08
    uint32_t capacity;   // 10
};

void FUN_141b10fc0(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct NameScrapArray14272ae30
{
    ~NameScrapArray14272ae30() throw()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~BSFixedString();
                ++items;
            }
            allocator.FUN_141b114b0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator14272ae30 allocator;   // 00
    BSTArrayBase base;                          // 18
};

struct NamedRecord14272ae30
{
    ~NamedRecord14272ae30();

    BSFixedString first;               // 00
    BSFixedString second;              // 08
    NameScrapArray14272ae30 names;     // 10
};

NamedRecord14272ae30::~NamedRecord14272ae30()
{
}
}   // namespace f4m_14272ae30

// @f4 0x14272aeb0
namespace f4m_14272aeb0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_14272aeb0(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272aeb0

// @f4 0x14272af20
namespace f4m_14272af20 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_14272af20(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272af20

// @f4 0x14272af90
namespace f4m_14272af90 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_14272af90(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272af90
