// src/f4staging/f4blk_1400a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x1400a7050
namespace f4m_1400a7050 {
struct LoadBuffer;

// Dialogue branch form.  src: RTTI
class BGSDialogueBranch : public TESForm
{
public:
};

bool FUN_140d06bc0(LoadBuffer* buffer, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form ID from the save and resolves it to a dialogue branch (null when it is not one); returns whether the read worked.
bool FUN_1400a7050(LoadBuffer* buffer, BGSDialogueBranch** branch)
{
    uint32_t formID = 0;
    bool read = FUN_140d06bc0(buffer, &formID);
    *branch = dynamic_cast<BGSDialogueBranch*>(FUN_140152c90(formID));
    return read;
}
}   // namespace f4m_1400a7050

// @f4 0x1400a70b0
namespace f4m_1400a70b0 {
class BGSEncounterZone : public TESForm
{
};

bool FUN_140d06bc0(void* stream, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI (BGSEncounterZone): reads a form ID and resolves it to an encounter zone.
bool ReadEncounterZone(void* stream, BGSEncounterZone** zone)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(stream, &formID);
    *zone = dynamic_cast<BGSEncounterZone*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1400a70b0

// @f4 0x1400a7110
namespace f4m_1400a7110 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d13f0;
uint8_t FUN_1400a7110(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d13f0, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7110

// @f4 0x1400a7170
namespace f4m_1400a7170 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436ce060;
uint8_t FUN_1400a7170(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce060, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7170

// @f4 0x1400a71d0
namespace f4m_1400a71d0 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436ce038;
uint8_t FUN_1400a71d0(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce038, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a71d0

// @f4 0x1400a7230
namespace f4m_1400a7230 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d1578;
uint8_t FUN_1400a7230(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1578, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7230

// @f4 0x1400a7290
namespace f4m_1400a7290 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436cfcd8;

bool FUN_1400a7290(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cfcd8, 0);
    return ok;
}
}   // namespace f4m_1400a7290

// @f4 0x1400a72f0
namespace f4m_1400a72f0 {
class TESActorBase : public TESForm
{
};

struct FormReader;
bool FUN_140d06bc0(FormReader* reader, uint32_t* formId);
TESForm* FUN_140152c90(uint32_t formId);

bool FUN_1400a72f0(FormReader* reader, TESActorBase** actor)
{
    uint32_t formId = 0;
    bool read = FUN_140d06bc0(reader, &formId);
    *actor = dynamic_cast<TESActorBase*>(FUN_140152c90(formId));
    return read;
}
}   // namespace f4m_1400a72f0

// @f4 0x1400a7350
namespace f4m_1400a7350 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1528;

bool FUN_1400a7350(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1528, 0);
    return ok;
}
}   // namespace f4m_1400a7350

// @f4 0x1400a73b0
namespace f4m_1400a73b0 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1500;

bool FUN_1400a73b0(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1500, 0);
    return ok;
}
}   // namespace f4m_1400a73b0

// @f4 0x1400a7410
namespace f4m_1400a7410 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cb140;

bool FUN_1400a7410(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    *out = FUN_140152c90(x);
    return ok;
}
}   // namespace f4m_1400a7410

// @f4 0x1400a7450
namespace f4m_1400a7450 {
// src: PDB 1.10.155
class TESGlobal : public TESForm {
public:
    virtual ~TESGlobal();
};

struct BGSLoadGameBuffer;

// Callees
extern bool FUN_140d06bc0(BGSLoadGameBuffer* buffer, uint32_t* formID); // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID
extern TESForm* FUN_140152c90(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// FUN_1400a7450 // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID<TESGlobal>
bool FUN_1400a7450(BGSLoadGameBuffer* buffer, TESGlobal** form) {
    uint32_t formID = 0;
    bool success = FUN_140d06bc0(buffer, &formID);
    TESForm* formObj = FUN_140152c90(formID);
    *form = dynamic_cast<TESGlobal*>(formObj);
    return success;
}
}   // namespace f4m_1400a7450

// @f4 0x1400a74b0
namespace f4m_1400a74b0 {
struct TESForm; // src: PDB 1.10.155
struct TESKey; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t __fastcall FUN_140d06bc0(void *thisPtr, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * __fastcall FUN_140152c90(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESKey * __fastcall FUN_142936c62(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// RTTI type descriptors
extern void * DAT_1436cb140; // TESForm RTTI Type Descriptor
extern void * DAT_1436d12f8; // TESKey RTTI Type Descriptor

// Load a TESKey form ID from the save buffer and dynamic-cast the result // src: PDB 1.10.155
int8_t __fastcall FUN_1400a74b0(void *thisPtr, TESKey **arpForm) // src: PDB 1.10.155
{
    uint32_t iformID;
    iformID = 0;
    int8_t result = FUN_140d06bc0(thisPtr, &iformID);
    TESForm *formByNumericID = FUN_140152c90(iformID);
    *arpForm = FUN_142936c62(formByNumericID, 0, (void *)&DAT_1436cb140, (void *)&DAT_1436d12f8, 0);
    return result;
}
}   // namespace f4m_1400a74b0

// @f4 0x1400a7510
namespace f4m_1400a7510 {
// src: RTTI (the cast target's type descriptor)
class TESPackage : public TESForm {};

struct FormReader;

bool FUN_140d06bc0(FormReader* reader, unsigned int* formId);
TESForm* FUN_140152c90(unsigned int formId);

// Reads a form id and resolves it as a package, reporting whether the read succeeded.
bool FUN_1400a7510(FormReader* reader, TESPackage** result)
{
    unsigned int formId = 0;
    bool success = FUN_140d06bc0(reader, &formId);
    *result = dynamic_cast<TESPackage*>(FUN_140152c90(formId));
    return success;
}
}   // namespace f4m_1400a7510

// @f4 0x1400a7570
namespace f4m_1400a7570 {
extern bool FUN_140d06bc0(void*, uint32_t*);
extern void* FUN_140152c90(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1598;

bool FUN_1400a7570(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1598, 0);
    return ok;
}
}   // namespace f4m_1400a7570

// @f4 0x1400a75d0
namespace f4m_1400a75d0 {
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

bool FUN_140d06bc0(void* stream, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id from the stream and resolves it to a topic.
bool FUN_1400a75d0(void* stream, TESTopic*& topic)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(stream, &formID);
    topic = dynamic_cast<TESTopic*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1400a75d0

// @f4 0x1400a7630
namespace f4m_1400a7630 {
struct FormReader;

class TESTopicInfo : public TESForm
{
};

bool FUN_140d06bc0(FormReader* reader, uint32_t* formId);
TESForm* FUN_140152c90(uint32_t formId);

bool FUN_1400a7630(FormReader* reader, TESTopicInfo*& topicInfo)
{
    uint32_t formId = 0;
    const bool read = FUN_140d06bc0(reader, &formId);
    topicInfo = dynamic_cast<TESTopicInfo*>(FUN_140152c90(formId));
    return read;
}
}   // namespace f4m_1400a7630

// @f4 0x1400a7690
namespace f4m_1400a7690 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1400a7690(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7690

// @f4 0x1400a7730
namespace f4m_1400a7730 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1400a7730(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7730

// @f4 0x1400a77d0
namespace f4m_1400a77d0 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1400a77d0(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a77d0

// @f4 0x1400a7870
namespace f4m_1400a7870 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1400a7870(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7870

// @f4 0x1400a7910
namespace f4m_1400a7910 {
struct BufferHolder;

// Grows the holder's block so that it can hold at least requiredCount bytes.
void FUN_140d0a110(BufferHolder* holder, uint32_t requiredCount);

// A growable block of bytes with the element count it currently holds.
struct BufferHolder {
    void* unk00;
    char* data;
    uint32_t capacity;
    uint32_t count;
};

// src: reasoned name (appends one byte to a growing byte buffer)
void FUN_1400a7910(BufferHolder* holder, unsigned char value)
{
    uint32_t nextCount = holder->count + 1;
    if (nextCount > holder->capacity)
        FUN_140d0a110(holder, nextCount);
    holder->data[holder->count] = value;
    holder->count = nextCount;
}
}   // namespace f4m_1400a7910

// @f4 0x1400a7960
namespace f4m_1400a7960 {
// FUN_1400a7960: appends a 16-bit value to a byte buffer, growing it first when needed.

struct ByteBuffer
{
    void FUN_1400a7960(unsigned short a_value);
    void FUN_140d0a110(unsigned int a_size);

    void* unk00;
    unsigned char* data;
    unsigned int capacity;
    unsigned int size;
};

void ByteBuffer::FUN_1400a7960(unsigned short a_value)
{
    unsigned int newSize = size + 2;
    if (newSize > capacity) {
        FUN_140d0a110(newSize);
    }
    *reinterpret_cast<unsigned short*>(data + size) = a_value;
    size = newSize;
}
}   // namespace f4m_1400a7960

// @f4 0x1400a79b0
namespace f4m_1400a79b0 {
struct ScatterEntry_1400a79b0 {
    uint32_t key;
    ScatterEntry_1400a79b0* next;
    ScatterEntry_1400a79b0(const uint32_t& newKey, ScatterEntry_1400a79b0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1400a79b0;
extern ScatterEntry_1400a79b0* FUN_1400b30b0(ScatterTable_1400a79b0* table, ScatterEntry_1400a79b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1400a79b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400a79b0* sentinel;
    bool SetAt(ScatterEntry_1400a79b0* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x1400a79b0
bool ScatterTable_1400a79b0::SetAt(ScatterEntry_1400a79b0* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400a79b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400a79b0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400a79b0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400a79b0* freeEntry = FUN_1400b30b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1400a79b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1400a79b0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400a79b0), entry, sizeof(ScatterEntry_1400a79b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1400a79b0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400a79b0

// @f4 0x1400a7ae0
namespace f4m_1400a7ae0 {
void FUN_1400a68f0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1400a7ae0(void* first, void* second, void* third, void* fourth)
{
    FUN_1400a68f0(first, second, third, fourth, 1);
}
}   // namespace f4m_1400a7ae0

// @f4 0x1400a7b00
namespace f4m_1400a7b00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1400a79b0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1400b3e50(Object* object);

// Retries an operation until it succeeds.
void FUN_1400a7b00(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1400a79b0(object, object->field_20, value, id, arg, extra))
        FUN_1400b3e50(object);
}
}   // namespace f4m_1400a7b00

// @f4 0x1400a7ca0
namespace f4m_1400a7ca0 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* FUN_1400a7ca0(BSTArray_1400a7ca0* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    FUN_141b10d50(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_1400a7ca0

// @f4 0x1400a7d00
namespace f4m_1400a7d00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7d00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7d00

// @f4 0x1400a7d20
namespace f4m_1400a7d20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7d20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7d20

// @f4 0x1400a7d40
namespace f4m_1400a7d40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7d40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7d40

// @f4 0x1400a7d60
namespace f4m_1400a7d60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7d60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7d60

// @f4 0x1400a7d80
namespace f4m_1400a7d80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7d80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7d80

// @f4 0x1400a7da0
namespace f4m_1400a7da0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7da0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7da0

// @f4 0x1400a7dc0
namespace f4m_1400a7dc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7dc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7dc0

// @f4 0x1400a7de0
namespace f4m_1400a7de0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7de0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7de0

// @f4 0x1400a7e00
namespace f4m_1400a7e00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7e00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7e00

// @f4 0x1400a7e20
namespace f4m_1400a7e20 {
extern "C" void FUN_141b10d00(void* a);
char* FUN_1400a7e20(char* self)
{
    *(uint32_t*)self = 0x80000000;
    FUN_141b10d00(self + 0x10);
    return self;
}
}   // namespace f4m_1400a7e20

// @f4 0x1400a7e50
namespace f4m_1400a7e50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7e50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7e50

// @f4 0x1400a7e70
namespace f4m_1400a7e70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7e70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7e70

// @f4 0x1400a7e90
namespace f4m_1400a7e90 {
extern "C" void FUN_141b10d00(void* a);
char* FUN_1400a7e90(char* self)
{
    *(uint32_t*)self = 0x80000000;
    FUN_141b10d00(self + 0x78);
    return self;
}
}   // namespace f4m_1400a7e90

// @f4 0x1400a7ec0
namespace f4m_1400a7ec0 {
extern "C" void FUN_141b10d00(void* a);
char* FUN_1400a7ec0(char* self)
{
    *(uint32_t*)self = 0x80000000;
    FUN_141b10d00(self + 0x10);
    return self;
}
}   // namespace f4m_1400a7ec0

// @f4 0x1400a7ef0
namespace f4m_1400a7ef0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7ef0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7ef0

// @f4 0x1400a7f10
namespace f4m_1400a7f10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7f10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7f10

// @f4 0x1400a7f30
namespace f4m_1400a7f30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7f30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7f30

// @f4 0x1400a7f50
namespace f4m_1400a7f50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7f50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7f50

// @f4 0x1400a7f70
namespace f4m_1400a7f70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400a7f70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400a7f70
