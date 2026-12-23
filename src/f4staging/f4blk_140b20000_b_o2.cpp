// src/f4staging/f4blk_140b20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b2b030
namespace f4m_140b2b030 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2b030 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2b030* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2b030* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2b030 {
    explicit ReadLockGuard140b2b030(ReadWriteLock140b2b030* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2b030() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2b030* lock;
};

struct Collection140b2b030 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2b030 lock;  // 78

    void FUN_140b2b030(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2afc0(void* items, void* argument) throw();

// Run FUN_140b2afc0 on the items under the read lock.
void Collection140b2b030::FUN_140b2b030(void* argument)
{
    ReadLockGuard140b2b030 guard(&lock);
    FUN_140b2afc0(items, argument);
}
}   // namespace f4m_140b2b030

// @f4 0x140b2b080
#pragma push_macro("Arr_140b2b080")
#pragma push_macro("BSTSmartPointer_140b2b080")
#pragma push_macro("Entry_140b2b080")
#pragma push_macro("TESObjectREFR_140b2b080")
namespace f4m_140b2b080 {
// addr: 0x140b2b080
// src: Fallout BSTArray ForEach inventory item add (PC_PDB_2019 0x140b2b080)

#define BSTSmartPointer_140b2b080 BSTSmartPointer
#define Entry_140b2b080 Entry140b2b080
#define Arr_140b2b080 Arr140b2b080
#define TESObjectREFR_140b2b080 TESObjectREFR

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;
class TESObjectREFR_140b2b080;

template <class T, class P>
class BSTSmartPointer_140b2b080
{
public:
    T* pPtr;
BSTSmartPointer_140b2b080(const BSTSmartPointer_140b2b080& o) : pPtr(o.pPtr) {}
BSTSmartPointer_140b2b080() : pPtr(0) {}
    ~BSTSmartPointer_140b2b080() {}
};

struct Entry_140b2b080
{
    TESBoundObject* obj;
    unsigned int count;
};

struct Arr_140b2b080
{
    Entry_140b2b080* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int n;
};

class TESObjectREFR_140b2b080
{
public:
    void AddInventoryItem(TESBoundObject* o, BSTSmartPointer_140b2b080<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, unsigned int count, TESObjectREFR_140b2b080* a, const INSTANCE_FILTER* b, const TESObjectREFR_140b2b080* c);
};

extern TESObjectREFR_140b2b080* DAT_145aa4388;

int FUN_140b2b080(Arr_140b2b080* self)
{
    Entry_140b2b080* p = 0;
    if (self->n) {
        p = self->data;
    }
    Entry_140b2b080* e = !self->n ? 0 : p + self->n;
    for (; p != e; ++p) {
        BSTSmartPointer_140b2b080<ExtraDataList, BSTSmartPointerIntrusiveRefCount> sp;
        DAT_145aa4388->AddInventoryItem(p->obj, sp, p->count, 0, 0, 0);
    }
    return 1;
}
}   // namespace f4m_140b2b080
#pragma pop_macro("Arr_140b2b080")
#pragma pop_macro("BSTSmartPointer_140b2b080")
#pragma pop_macro("Entry_140b2b080")
#pragma pop_macro("TESObjectREFR_140b2b080")

// @f4 0x140b2b100
namespace f4m_140b2b100 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t FUN_140b23ea0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140b2b100(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140b2b100(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140b23ea0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2b100

// @f4 0x140b2b170
namespace f4m_140b2b170 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b2f8f0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b2b170(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b2f8f0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2b170

// @f4 0x140b2b1e0
namespace f4m_140b2b1e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2b1e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b2b1e0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b2b1e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2b1e0 {
    explicit ReadLockGuard140b2b1e0(ReadWriteLock140b2b1e0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b2b1e0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b2b1e0* lock;
};

struct Collection140b2b1e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2b1e0 lock;  // 78

    void FUN_140b2b1e0(void* argument);
};
// Work on the items with `argument`.
void FUN_140b2b170(void* items, void* argument) throw();

// Run FUN_140b2b170 on the items under the read lock.
void Collection140b2b1e0::FUN_140b2b1e0(void* argument)
{
    ReadLockGuard140b2b1e0 guard(&lock);
    FUN_140b2b170(items, argument);
}
}   // namespace f4m_140b2b1e0

// @f4 0x140b2b230
namespace f4m_140b2b230 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2cc70(void* object, Holder** holder);

void FUN_140b2b230(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2cc70(object, &holderPtr);
}
}   // namespace f4m_140b2b230

// @f4 0x140b2b260
namespace f4m_140b2b260 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2cb80(void* object, Holder** holder);

void FUN_140b2b260(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2cb80(object, &holderPtr);
}
}   // namespace f4m_140b2b260

// @f4 0x140b2b290
namespace f4m_140b2b290 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2cab0(void* object, Holder** holder);

void FUN_140b2b290(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2cab0(object, &holderPtr);
}
}   // namespace f4m_140b2b290

// @f4 0x140b2b2c0
namespace f4m_140b2b2c0 {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* flag;
    Arg* arg;
};

void FUN_140b2c890(Object* object, Pack* pack);

// Runs the worker with the argument and flag.
void FUN_140b2b2c0(Object* object, Arg* arg, bool flag)
{
    Pack pack = { &flag, arg };
    FUN_140b2c890(object, &pack);
}
}   // namespace f4m_140b2b2c0

// @f4 0x140b2b2f0
namespace f4m_140b2b2f0 {
struct Actor;
struct RecordList;
struct RecordVisitor {
    const bool& skipFlagged;
    Actor* actor;
};
struct VisitorReference {
    RecordVisitor* visitor;
};

void FUN_140b2cd70(RecordList*, const VisitorReference&);

struct RecordList {
    void FUN_140b2b2f0(Actor* actor, bool skipFlagged);
};

void RecordList::FUN_140b2b2f0(Actor* actor, bool skipFlagged)
{
    RecordVisitor visitor = { skipFlagged, actor };
    const VisitorReference callback = { &visitor };
    FUN_140b2cd70(this, callback);
}
}   // namespace f4m_140b2b2f0

// @f4 0x140b2b320
namespace f4m_140b2b320 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2d280(void* object, Holder** holder);

void FUN_140b2b320(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2d280(object, &holderPtr);
}
}   // namespace f4m_140b2b320

// @f4 0x140b2b350
namespace f4m_140b2b350 {
// A small temporary record assembled on the stack before the worker is called.
struct Temp {
    char* bytePtr;
    void* arg;
};

void FUN_140b2c9c0(void* owner, Temp*& record);

void FUN_140b2b350(void* owner, void* arg, char byteValue)
{
    Temp t;
    t.arg = arg;
    t.bytePtr = &byteValue;
    Temp* p = &t;
    FUN_140b2c9c0(owner, p);
}
}   // namespace f4m_140b2b350

// @f4 0x140b2b380
namespace f4m_140b2b380 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2cfd0(void* object, Holder** holder);

void FUN_140b2b380(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2cfd0(object, &holderPtr);
}
}   // namespace f4m_140b2b380

// @f4 0x140b2b3b0
namespace f4m_140b2b3b0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2ce60(void* object, Holder** holder);

void FUN_140b2b3b0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2ce60(object, &holderPtr);
}
}   // namespace f4m_140b2b3b0

// @f4 0x140b2b3e0
namespace f4m_140b2b3e0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2d180(void* object, Holder** holder);

void FUN_140b2b3e0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2d180(object, &holderPtr);
}
}   // namespace f4m_140b2b3e0

// @f4 0x140b2b410
namespace f4m_140b2b410 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140b2d350(void* object, Holder** holder);

void FUN_140b2b410(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140b2d350(object, &holderPtr);
}
}   // namespace f4m_140b2b410

// @f4 0x140b2b440
namespace f4m_140b2b440 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b24e70(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b24e70(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b440(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b440

// @f4 0x140b2b4d0
namespace f4m_140b2b4d0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b2f8f0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b2f8f0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b4d0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b4d0

// @f4 0x140b2b560
namespace f4m_140b2b560 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b24630(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b24630(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b560(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b560

// @f4 0x140b2b5f0
namespace f4m_140b2b5f0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b23b60(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b23b60(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b5f0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b5f0

// @f4 0x140b2b680
namespace f4m_140b2b680 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b29160(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b29160(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b680(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b680

// @f4 0x140b2b710
namespace f4m_140b2b710 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b258a0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b258a0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b710(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b710

// @f4 0x140b2b7a0
namespace f4m_140b2b7a0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b26a80(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b26a80(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b2b7a0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b7a0

// @f4 0x140b2b830
namespace f4m_140b2b830 {
struct SearchState_140b2b830
{
    uint8_t unk00[0x60];    
    uint8_t* elements;      
    uint8_t unk68[8];       
    uint32_t count;         
    uint8_t unk74[4];       
    uint8_t stopFlag;       
};

struct MatchContext_140b2b830
{
    int32_t* expected;      
    int32_t* matchIndex;    
    int32_t* counter;       
};

int FUN_140aecaf0(uint8_t* element);

void FUN_140b2b830(SearchState_140b2b830* state, MatchContext_140b2b830* context)
{
    uint32_t n = state->count;

    uint8_t* end = 0;
    uint8_t* begin = end;
    if (n != 0)
    {
        begin = state->elements;
        end = begin + ((uint64_t)n << 5);
    }

    for (uint8_t* element = begin; element != end; element += 0x20)
    {
        if (state->stopFlag)
            break;

        int result = FUN_140aecaf0(element);
        if (result == *context->expected)
            *context->matchIndex = *context->counter;

        ++*context->counter;
        if (*context->matchIndex != -1)
            break;
    }
}
}   // namespace f4m_140b2b830

// @f4 0x140b2b8c0
namespace f4m_140b2b8c0 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int FUN_140b26e90(void* context, Entry32* entry);

void FUN_140b2b8c0(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (FUN_140b26e90(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b2b8c0

// @f4 0x140b2b930
namespace f4m_140b2b930 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int FUN_140b27370(void* context, Entry32* entry);

void FUN_140b2b930(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (FUN_140b27370(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b2b930

// @f4 0x140b2b9a0
namespace f4m_140b2b9a0 {
struct Node_140b2b9a0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    Node_140b2b9a0* next;              
    uint64_t unk18;                    
    uint32_t value;                    
};

struct Record_140b2b9a0 {
    uint64_t unk00;                    
    Node_140b2b9a0* nodes;             
};

union IndexStorage_140b2b9a0 {
    uint16_t* external;                
    uint16_t inPlace[4];               
};

struct Source_140b2b9a0 {
    uint64_t unk00;                    
    uint32_t flags;                    
    uint32_t unk0c;                    
    IndexStorage_140b2b9a0 indices;    
    uint32_t count;                    
};

struct Counter_140b2b9a0 {
    uint32_t* value;                   
};

struct LookupContext_140b2b9a0;

extern "C" {
extern LookupContext_140b2b9a0* DAT_1458d4980;
Record_140b2b9a0* FUN_1401a3650(LookupContext_140b2b9a0* context, const Source_140b2b9a0* source);
}

void FUN_140b2b9a0(const Source_140b2b9a0* source, Counter_140b2b9a0* counter)
{
    Record_140b2b9a0* record = FUN_1401a3650(DAT_1458d4980, source);
    if (record == 0)
        return;

    Node_140b2b9a0* node = record->nodes;
    uint32_t itemIndex = 0;
    uint32_t nodeIndex = 0;
    for (;;)
    {
        if (node == 0)
            break;

        uint32_t continueFlag = 1;
        const uint16_t* indices;
        if ((source->flags & 0x80000000u) != 0)
            indices = source->indices.inPlace;
        else
            indices = source->indices.external;

        if (indices[itemIndex] == nodeIndex)
        {
            *counter->value += node->value;
            continueFlag = *counter->value <= 1;
            ++itemIndex;
            if (continueFlag == 1 && itemIndex == source->count)
                continueFlag = 0;
        }

        node = node->next;
        ++nodeIndex;
        if (continueFlag == 1)
            continue;
        break;
    }
}
}   // namespace f4m_140b2b9a0

// @f4 0x140b2ba40
namespace f4m_140b2ba40 {
// src: PC_PDB_2019 0x140b2ba40

class BGSInventoryItem {
public:
	struct Stack {
		uint64_t unk00;
		uint64_t unk08;
		Stack* pNext;
		uint64_t unk18;
		uint32_t unk20;
		uint8_t uiFlags;
	};

	void* pObject;
	Stack* spStackData;
};

class BGSInventoryInterface {
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& aiHandle) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

struct StackIndexArray_140b2ba40 {
	uint32_t uiCapacity;
	union {
		uint16_t aInline[4];
		uint16_t* pData;
	};
	uint32_t uiSize;
	const uint16_t* data() const { return (uiCapacity & 0x80000000) ? aInline : pData; }
};

struct LoopState_140b2ba40 { uint32_t uiContinue; };

struct EntryStackLambda_140b2ba40 {
	uint32_t& riOut;
	void operator()(uint32_t aiIndex) const { riOut = aiIndex; }
};

class InventoryUserUIInterfaceEntry {
public:
	uint32_t hInvHandle;
	StackIndexArray_140b2ba40 usStackIndexA;

	void FUN_140b2ba40(const EntryStackLambda_140b2ba40& arFunctor) const;
};

void InventoryUserUIInterfaceEntry::FUN_140b2ba40(const EntryStackLambda_140b2ba40& arFunctor) const
{
	const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hInvHandle);
	if (!pItem)
		return;
	const BGSInventoryItem::Stack* pStack = pItem->spStackData;
	uint32_t uiStackIndex = 0;
	uint32_t uiItemIndex = 0;
	LoopState_140b2ba40 kState = { 0 };
	do {
		if (!pStack)
			break;
		kState.uiContinue = 1;
		const uint16_t* pIndices = usStackIndexA.data();
		if (pIndices[uiStackIndex] == uiItemIndex) {
			if (!(pStack->uiFlags & 7)) {
				arFunctor(uiItemIndex);
				kState.uiContinue = 0;
			}
			++uiStackIndex;
			if (kState.uiContinue == 1 && uiStackIndex == usStackIndexA.uiSize)
				kState.uiContinue = 0;
		}
		pStack = pStack->pNext;
		++uiItemIndex;
	} while (kState.uiContinue == 1);
}
}   // namespace f4m_140b2ba40

// @f4 0x140b2bad0
namespace f4m_140b2bad0 {
unsigned int FUN_140089600(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bad0
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bad0* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bad0
{
	void*      unk00;   // 00
	Node2bad0* m_head;  // 08

	int FUN_140b2bad0(unsigned int** a_out);
};

// Stores FUN_140089600 of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bad0::FUN_140b2bad0(unsigned int** a_out)
{
	int result = 1;
	Node2bad0* node = m_head;
	while (result == 1 && node) {
		**a_out = FUN_140089600(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bad0

// @f4 0x140b2bb20
namespace f4m_140b2bb20 {
unsigned int FUN_140089600(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bb20
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bb20* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bb20
{
	void*      unk00;   // 00
	Node2bb20* m_head;  // 08

	int FUN_140b2bb20(unsigned int** a_out);
};

// Stores FUN_140089600 of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bb20::FUN_140b2bb20(unsigned int** a_out)
{
	int result = 1;
	Node2bb20* node = m_head;
	while (result == 1 && node) {
		**a_out = FUN_140089600(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bb20

// @f4 0x140b2bb70
namespace f4m_140b2bb70 {
unsigned int FUN_140089600(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bb70
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bb70* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bb70
{
	void*      unk00;   // 00
	Node2bb70* m_head;  // 08

	int FUN_140b2bb70(unsigned int** a_out);
};

// Stores FUN_140089600 of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bb70::FUN_140b2bb70(unsigned int** a_out)
{
	int result = 1;
	Node2bb70* node = m_head;
	while (result == 1 && node) {
		**a_out = FUN_140089600(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bb70

// @f4 0x140b2bbc0
namespace f4m_140b2bbc0 {
unsigned int FUN_140089600(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bbc0
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bbc0* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bbc0
{
	void*      unk00;   // 00
	Node2bbc0* m_head;  // 08

	int FUN_140b2bbc0(unsigned int** a_out);
};

// Stores FUN_140089600 of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bbc0::FUN_140b2bbc0(unsigned int** a_out)
{
	int result = 1;
	Node2bbc0* node = m_head;
	while (result == 1 && node) {
		**a_out = FUN_140089600(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bbc0

// @f4 0x140b2bc80
namespace f4m_140b2bc80 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140b23960(void* context, void* item);

void FUN_140b2bc80(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140b23960(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bc80

// @f4 0x140b2bcf0
namespace f4m_140b2bcf0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140b23c50(void* context, void* item);

void FUN_140b2bcf0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140b23c50(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bcf0

// @f4 0x140b2bd60
namespace f4m_140b2bd60 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140b226c0(void* context, void* item);

void FUN_140b2bd60(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140b226c0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bd60

// @f4 0x140b2bdd0
namespace f4m_140b2bdd0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IdTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_97e1174ecee85f203e836bde3cd9e043_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b2bdd0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_97e1174ecee85f203e836bde3cd9e043_: the work done on each entry (its type has no name in C++).
struct Work97e1174e {
    // _lambda_97e1174ecee85f203e836bde3cd9e043_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_140b275f0(uint32_t key, uint32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& value) { return FUN_140b275f0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IdTable::FUN_140b2bdd0<Work97e1174e>(Work97e1174e& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b2bdd0
