// src/f4staging/f4blk_1401c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1401c5120
namespace f4m_1401c5120 {
enum BIPED_OBJECT
{
    BO_NONE = -1
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class BSGeometrySegmentData
{
public:
    void DisableSegment(unsigned int segmentIndex, unsigned int subSegmentIndex, bool disable);
    unsigned int GetSubSegmentIndex(unsigned int segmentIndex, unsigned int userIndex) const;
};

extern "C" unsigned int FUN_140043820(BSGeometrySegmentData* segmentData);

class BSGeometry
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual BSGeometrySegmentData* GetSegmentData();
};

struct HideHeadTriLambda
{
    BIPED_OBJECT* aeBipedObject;
};

// src: PC_PDB_2019 0x1401c5120
BSVisit::BSVisitControl FUN_1401c5120(HideHeadTriLambda* self, BSGeometry* apGeom)
{
    BSGeometrySegmentData* segmentData = apGeom->GetSegmentData();
    if (segmentData)
    {
        int object = *self->aeBipedObject;
        for (unsigned int i = 0; i < FUN_140043820(segmentData); ++i)
        {
            unsigned int subSegmentIndex = segmentData->GetSubSegmentIndex(i, object + 30);
            if (subSegmentIndex != 0xff)
                segmentData->DisableSegment(i, subSegmentIndex, false);
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_1401c5120

// @f4 0x1401c5610
namespace f4m_1401c5610 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void FUN_1401c1d50(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1401c5610(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1401c1d50(apThis->p0->u0, auiArg1, apThis->p8->u0);
	return 1;
}
}   // namespace f4m_1401c5610

// @f4 0x1401c5650
namespace f4m_1401c5650 {
struct Vtbl_1401c5650 {
    uint64_t unk_field_1[8];
    void* (__fastcall* func40)(void*);
};

struct Obj_1401c5650 {
    Vtbl_1401c5650* vtable;
};

struct Result_1401c5650 {
    uint8_t unk000[0x140];
    uint64_t unk140;
};

extern "C" bool FUN_1401c5650(uint8_t** out, Obj_1401c5650* obj)
{
    Result_1401c5650* result = static_cast<Result_1401c5650*>(obj->vtable->func40(obj));
    if (result != nullptr) {
        uint8_t* p = *out;
        *p = (result->unk140 != 0) ? 1 : 0;
    }
    uint8_t* p = *out;
    return *p != 0;
}
}   // namespace f4m_1401c5650

// @f4 0x1401c56a0
namespace f4m_1401c56a0 {
// The table this lookup reads and its first-stage lookup.  src: reasoned name
extern "C" uint8_t DAT_1458d4eb0[];
extern "C" void* FUN_141b97a10(const void* pKey, void* pTable);

// Looks an entry up by key and reports whether the destination received one.
// src: reasoned name
bool FUN_1401c56a0(void*** pppDest, const void* pKey)
{
    *(*pppDest) = FUN_141b97a10(pKey, DAT_1458d4eb0);
    return *(*pppDest) != NULL;
}
}   // namespace f4m_1401c56a0

// @f4 0x1401c5700
namespace f4m_1401c5700 {
// Saves the record to a stream: its pointer through slot +0x168, its value through slot +0x180, then a type-2
// trailer. Always reports success (0).
// src: reasoned name unknown; kept as the placeholder.

struct Stream1401c5700 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void WritePointer(void* value);   // +0x168
    virtual void unk170();
    virtual void unk178();
    virtual void WriteUInt(uint32_t value);   // +0x180
};

struct Record1401c5700 {
    void* pointer;
    uint32_t value;
};

void FUN_141d7ebe0(Stream1401c5700* stream, uint32_t kind);

uint32_t FUN_1401c5700(Record1401c5700* record, Stream1401c5700* stream)
{
    stream->WritePointer(record->pointer);
    stream->WriteUInt(record->value);
    FUN_141d7ebe0(stream, 2);
    return 0;
}
}   // namespace f4m_1401c5700

// @f4 0x1401c5760
namespace f4m_1401c5760 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c5760(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c5760

// @f4 0x1401c57e0
namespace f4m_1401c57e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c57e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c57e0

// @f4 0x1401c5830
namespace f4m_1401c5830 {
// Same code as 0x141a02b80 (matched). Original name unknown.

bool FUN_1401c5830()
{
    return false;
}
}   // namespace f4m_1401c5830

// @f4 0x1401c5840
namespace f4m_1401c5840 {
// src: reasoned name

extern unsigned char DAT_1401c5830[];

void* FUN_1401c5840()
{
    return DAT_1401c5830;
}
}   // namespace f4m_1401c5840

// @f4 0x1401c5850
namespace f4m_1401c5850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401c5850(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401c5850

// @f4 0x1401c5860
namespace f4m_1401c5860 {
extern void* DAT_1458d08a0;

void FUN_1400f2d90(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c5860(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2d90(static_cast<char*>(DAT_1458d08a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c5860

// @f4 0x1401c58e0
namespace f4m_1401c58e0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c58e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c58e0

// @f4 0x1401c5970
namespace f4m_1401c5970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c5970(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5970

// @f4 0x1401c59c0
namespace f4m_1401c59c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c59c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c59c0

// @f4 0x1401c5a60
namespace f4m_1401c5a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401c5a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401c5a60

// @f4 0x1401c5a80
namespace f4m_1401c5a80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1401c5a80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401c5a80

// @f4 0x1401c5ad0
namespace f4m_1401c5ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c5ad0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5ad0

// @f4 0x1401c5b20
namespace f4m_1401c5b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c5b20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5b20

// @f4 0x1401c5ba0
namespace f4m_1401c5ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c5ba0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5ba0

// @f4 0x1401c5bf0
namespace f4m_1401c5bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c5bf0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401c5bf0

// @f4 0x1401c5cb0
namespace f4m_1401c5cb0 {
class TESForm;
class FormEntryArray;

struct FormEntry1401c5cb0 {
    TESForm* form;
};

struct FormTypeCollector1401c5cb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1401c5cb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1401c5cb0(FormTypeCollector1401c5cb0* collector, const FormEntry1401c5cb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1401c5cb0

// @f4 0x1401c5cf0
namespace f4m_1401c5cf0 {
void FUN_1400115b0(void* apArg1);

int FUN_1401c5cf0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1401c5cf0

// @f4 0x1401c5d30
namespace f4m_1401c5d30 {
// src: PC_PDB_2019 0x1401c5d30 (declaration types; members are read and written at byte offsets)

struct Item_1401c5d30 {
    uint64_t pad0[2];
    uint32_t flags;
    bool IsFlag7() const { return ((flags >> 7) & 1) != 0; }
};

struct Stack_1401c5d30 {
    uint8_t pad0[4];
    uint8_t b4;
    uint8_t pad5;
    uint8_t b6;
};

struct Args_1401c5d30 {
    Item_1401c5d30* item;
    uint8_t* value;
    uint64_t* list;
    uint64_t extra;
};

void FUN_1401c64b0(uint64_t*, Args_1401c5d30*);

struct Tree_1401c5d30 {
    uint64_t* head;
    void Visit(Item_1401c5d30* item, uint8_t v, uint64_t* list, uint64_t extra)
    {
        Args_1401c5d30 args;
        args.item = item;
        args.value = &v;
        args.list = list;
        args.extra = extra;
        FUN_1401c64b0(head, &args);
    }
};

struct Owner_1401c5d30 {
    Tree_1401c5d30* root;
    uint64_t list;
    uint64_t extra;
};

struct Outer_1401c5d30 {
    uint8_t* enabled;
    Owner_1401c5d30* owner;
};

int FUN_1401c5d30(Outer_1401c5d30* a0, Item_1401c5d30* a1, Stack_1401c5d30* a2)
{
    if (!a2->b6) {
        if (!*a0->enabled || !a1->IsFlag7()) {
            Owner_1401c5d30* o = a0->owner;
            o->root->Visit(a1, a2->b4, &o->list, o->extra);
        }
    }
    return 1;
}
}   // namespace f4m_1401c5d30

// @f4 0x1401c5dc0
namespace f4m_1401c5dc0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1401c5dc0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1401c5dc0

// @f4 0x1401c5e10
namespace f4m_1401c5e10 {
void* FUN_14003ca20(uint32_t value);
int FUN_1401c5d30(void* object, void* found, uint32_t* source);

int FUN_1401c5e10(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_1401c5d30(*object, found, source);
    return 1;
}
}   // namespace f4m_1401c5e10

// @f4 0x1401c5ee0
namespace f4m_1401c5ee0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_1401c5ee0(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_1401c5ee0

// @f4 0x1401c5f50
namespace f4m_1401c5f50 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool FUN_141b10f40(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void FUN_1401c5f50(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_1401c5f50

// @f4 0x1401c5fb0
namespace f4m_1401c5fb0 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" bool FUN_1401c4510(void* self, uint32_t index, void* out);
extern "C" void* FUN_1400f3000(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_141b41e60(void* self);

struct BSFixedString_1401c5fb0 {
    void* data;
};

extern "C" bool FUN_1401c5fb0(void* self, void* arg)
{
    BSFixedString_1401c5fb0 str;
    bool found = false;
    uint32_t i;
    FUN_141b41ca0(&str);
    i = 0;
    do {
        if (FUN_1401c4510(self, i, &str)) {
            void* p = FUN_1400f3000(arg);
            if (p != nullptr) {
                FUN_141b41d70(p, &str);
            }
            found = true;
        }
        ++i;
    } while (i < 0x2c);
    FUN_141b41e60(&str);
    return found;
}
}   // namespace f4m_1401c5fb0
