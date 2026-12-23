// src/f4staging/f4blk_142720000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14272c020
namespace f4m_14272c020 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14272c020(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14272c020

// @f4 0x14272c080
namespace f4m_14272c080 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14272c080();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14272c080()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14272c080

// @f4 0x14272c0c0
namespace f4m_14272c0c0 {
struct BSScript_UnlinkedTypes_PropertyGroupInfo;  // BSScript::UnlinkedTypes::PropertyGroupInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_PropertyGroupInfo*));
}
}   // namespace f4m_14272c0c0

// @f4 0x14272c100
namespace f4m_14272c100 {
struct BSScript_UnlinkedTypes_StructOrderInfo;  // BSScript::UnlinkedTypes::StructOrderInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_StructOrderInfo*));
}
}   // namespace f4m_14272c100

// @f4 0x14272c320
namespace f4m_14272c320 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14272c320(bool enable);
};

void NiCamera::FUN_14272c320(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14272c320

// @f4 0x14272c350
namespace f4m_14272c350 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* data);

void FUN_14272c350(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_14272c350

// @f4 0x14272c390
namespace f4m_14272c390 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_14272c390(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14272c390

// @f4 0x14272c530
namespace f4m_14272c530 {
extern "C" void FUN_141b41d70(void* self, void* a);
extern "C" void FUN_142729eb0(void* self, void* a);

struct Cls_14272c530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void FUN_14272c530(Cls_14272c530* self, void* a, void* b, void* c)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, b);
    FUN_142729eb0(&self->unk08, c);
    self->ptr18 = a;
}
}   // namespace f4m_14272c530

// @f4 0x14272c640
namespace f4m_14272c640 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_14272c640(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_14272c640

// @f4 0x14272c670
namespace f4m_14272c670 {
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_14272c670(void* self)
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
}   // namespace f4m_14272c670

// @f4 0x14272c790
namespace f4m_14272c790 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14272c790(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c790

// @f4 0x14272c7e0
namespace f4m_14272c7e0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14272c7e0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c7e0

// @f4 0x14272c830
namespace f4m_14272c830 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14272c830(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14272c830(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14272c830

// @f4 0x14272c890
namespace f4m_14272c890 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14272c890(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14272c890(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14272c890

// @f4 0x14272c8f0
namespace f4m_14272c8f0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14272c8f0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c8f0

// @f4 0x14272c930
namespace f4m_14272c930 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_14272c930(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14272c930

// @f4 0x14272c9d0
namespace f4m_14272c9d0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_14272c9d0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c9d0

// @f4 0x14272ca10
namespace f4m_14272ca10 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14272ca10
{
    uint64_t key;
    uint64_t value;
    HashEntry_14272ca10* next;
};

struct HashMap_14272ca10
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14272ca10* sentinel;
    uint64_t unk18;
    HashEntry_14272ca10* entries;
};

bool FUN_14272ca10(HashMap_14272ca10* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14272ca10* found = nullptr;
    if (map->entries) {
        HashEntry_14272ca10* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14272ca10

// @f4 0x14272cab0
namespace f4m_14272cab0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int, int, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14272cab0(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Version number is too new. Expected %u.%u or lower, found %u.%u", 3, 9, apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272cab0

// @f4 0x14272cb80
namespace f4m_14272cb80 {
extern "C" void FUN_141b41d40(void* a, void* b);
extern "C" void FUN_142936bcc(void* a);
extern "C" void* FUN_141b41fe0(void* a);
extern "C" int FUN_1400431d0(char* buf, uint64_t size, const char* fmt, ...);
extern "C" void FUN_141b41e70(void* a, void* b);
extern "C" void FUN_141b41ed0(void* a, void* b);
extern "C" uint32_t DAT_1458d4178;
extern "C" void* DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b57d10;

struct Cls_14272cb80 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14272cb80(Cls_14272cb80* self, void* arg)
{
    if ((DAT_1458d4178 & 1U) == 0) {
        DAT_1458d4178 |= 1U;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    if (self->unk10 == DAT_1458d4170) {
        void* p = *static_cast<void**>(self->unk08);
        void* name = FUN_141b41fe0(static_cast<uint8_t*>(p) + 0xC0);
        char buf[0x400];
        FUN_1400431d0(buf, 0x400, "Object \"%s\" must have at least the empty state", name);
        FUN_141b41e70(&self->unk10, buf);
    }
    FUN_141b41ed0(arg, &self->unk10);
}
}   // namespace f4m_14272cb80

// @f4 0x14272cc40
namespace f4m_14272cc40 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142724a30(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272cc40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724a30(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272cc40

// @f4 0x14272ccc0
namespace f4m_14272ccc0 {
struct FixedString {
    const char* data;
};

struct NameHolder {
    FixedString* name;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
    FixedString* GetMessage(FixedString* result);
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
const char* FUN_141b41fe0(FixedString* string);
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

FixedString* CachedErrorMessage::GetMessage(FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FixedString* nameString = holder->name;
        const char* functionName = FUN_141b41fe0(nameString);
        FormatTextBuffer(buffer, 1024, "Native function\"%s\" cannot have locals", functionName);
        FUN_141b41e70(&message, buffer);
    }
    return FUN_141b41ed0(result, &message);
}
}   // namespace f4m_14272ccc0

// @f4 0x14272cd70
namespace f4m_14272cd70 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307c1d8[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>
class CachedErrorMessage_14272cd70 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_2f1b5f21...>; format "Cannot open store for class '%s', missing file?")
void CachedErrorMessage_14272cd70::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307c1d8, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_14272cd70

// @f4 0x14272cf80
namespace f4m_14272cf80 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142724bd0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272cf80(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724bd0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272cf80
