// src/f4staging/f4blk_140280000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14028c020
namespace f4m_14028c020 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14028c020 {
    explicit ListNode14028c020(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14028c020* next;  // 08

    void FUN_14028c020(void* const& value, ListNode14028c020* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14028c020::FUN_14028c020(void* const& value, ListNode14028c020* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14028c020* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode14028c020), 0, false);
        node->next = memory ? new (memory) ListNode14028c020(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14028c020

// @f4 0x14028c0f0
namespace f4m_14028c0f0 {
struct Region;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
Region* FUN_14028ad10(void* memory);

Region* FUN_14028c0f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    return memory ? FUN_14028ad10(memory) : 0;
}
}   // namespace f4m_14028c0f0

// @f4 0x14028c150
namespace f4m_14028c150 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESRegion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESRegionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3d);
}
}   // namespace f4m_14028c150

// @f4 0x14028c160
namespace f4m_14028c160 {
class TESRegionFactory
{
public:
    virtual ~TESRegionFactory();
    virtual const char* FUN_14028c160() const;

private:
    const char* formName;
};

const char* TESRegionFactory::FUN_14028c160() const
{
    return formName;
}
}   // namespace f4m_14028c160

// @f4 0x14028c170
namespace f4m_14028c170 {
// Returns the object itself.
void* FUN_14028c170(void* self) { return self; }
}   // namespace f4m_14028c170

// @f4 0x14028c180
namespace f4m_14028c180 {
// Returns the object itself.
void* FUN_14028c180(void* self) { return self; }
}   // namespace f4m_14028c180

// @f4 0x14028c190
namespace f4m_14028c190 {
struct PointerField {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* FUN_14028c190(PointerField* self)
{
    return self->value;
}
}   // namespace f4m_14028c190

// @f4 0x14028c1a0
namespace f4m_14028c1a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14028c1a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14028c1a0

// @f4 0x14028c1b0
namespace f4m_14028c1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14048f660(void*);

void FUN_14028c1b0(Object* apArg1)
{
    FUN_14048f660(&apArg1->m10);
}
}   // namespace f4m_14028c1b0

// @f4 0x14028c1c0
namespace f4m_14028c1c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_14028c1c0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14028c1c0

// @f4 0x14028c1d0
namespace f4m_14028c1d0 {
struct Obj {
    char m_pad_0x0[0x1018];
    void* m_value;
};

void* FUN_14028c1d0(Obj* self) { return self->m_value; }
}   // namespace f4m_14028c1d0

// @f4 0x14028c1e0
namespace f4m_14028c1e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_14028c1e0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14028c1e0

// @f4 0x14028c1f0
namespace f4m_14028c1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14048f730(void*);

void FUN_14028c1f0(Object* apArg1)
{
    FUN_14048f730(&apArg1->m10);
}
}   // namespace f4m_14028c1f0

// @f4 0x14028c200
namespace f4m_14028c200 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_14028c200(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14028c200

// @f4 0x14028c210
namespace f4m_14028c210 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_14028c210(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_14028c210

// @f4 0x14028c230
namespace f4m_14028c230 {
struct ListNode {
    void* item;
    ListNode* next;
};

void FUN_14028bd60(ListNode* node);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void FUN_14028c230(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            FUN_14028bd60(second);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        FUN_14028bd60(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_14028c230

// @f4 0x14028c360
namespace f4m_14028c360 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_14028be30(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_14028c360(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_14028be30(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14028c360

// @f4 0x14028c3f0
namespace f4m_14028c3f0 {
extern "C" void FUN_14028bd60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void FUN_14028c3f0(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        FUN_14028bd60(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14028c3f0

// @f4 0x14028c480
namespace f4m_14028c480 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct TESRegionData { virtual ~TESRegionData(); unsigned char m8; unsigned char m9; unsigned char ma; TESRegionData(); };
// src: RTTI
TESRegionData::TESRegionData() : m8(0), m9(0), ma(50) {}
}   // namespace f4m_14028c480

// @f4 0x14028c4a0
namespace f4m_14028c4a0 {
extern void* DAT_142c6a098[];struct Object{void* vtable;bool overrideValue,hasRegion;unsigned char priority;Object* FUN_14028c4a0(const Object&);};Object* Object::FUN_14028c4a0(const Object& other){vtable=DAT_142c6a098;overrideValue=other.overrideValue;priority=other.priority;hasRegion=other.hasRegion;return this;}
}   // namespace f4m_14028c4a0

// @f4 0x14028c4d0
namespace f4m_14028c4d0 {
// Object whose vtable is installed here (src: RTTI TESRegionData).
struct TESRegionData {
    const void* const* vtable;
};

// vtable of TESRegionData (src: RTTI .?AVTESRegionData@@)
extern const void* const DAT_142c6a098[];

// src: RTTI (constructor of TESRegionData with nothing to do but install its vtable)
void ConstructTESRegionData(TESRegionData* object)
{
    object->vtable = DAT_142c6a098;
}
}   // namespace f4m_14028c4d0

// @f4 0x14028c4f0
namespace f4m_14028c4f0 {
// Takes a region data entry's header from a plugin record: its flags, and its priority when that is at most 100;
// fails without a header.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The region data header (RDAT) as the modding community documents the REGN record (UESP, xEdit).
struct RDAT
{
    uint32_t type;
    uint8_t flags;
    uint8_t priority;
};

// Private stand-in until include/ has the type.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    bool FUN_14028c4f0(const RDAT* header);

    uint8_t flags;
    unsigned char unknown009[0x1];
    uint8_t priority;
};

bool TESRegionData::FUN_14028c4f0(const RDAT* header)
{
    if (!header)
        return false;
    flags = header->flags;
    if (header->priority <= 100)
        priority = header->priority;
    return true;
}
}   // namespace f4m_14028c4f0

// @f4 0x14028c520
namespace f4m_14028c520 {
struct Record_14028c520
{
    unsigned __int64 field00;
    unsigned short field08;
    unsigned char value;
};

// src: reasoned - stores a percentage up to one hundred and returns whether it was accepted.
bool SetPercentageIfValid(Record_14028c520* record, unsigned char value)
{
    bool accepted = value <= 100;
    if (accepted)
        record->value = value;
    return accepted;
}
}   // namespace f4m_14028c520

// @f4 0x14028c530
namespace f4m_14028c530 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a098;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14028c530(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a098;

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
}   // namespace f4m_14028c530

// @f4 0x14028c580
namespace f4m_14028c580 {
// Does nothing (an empty override or callback).
void FUN_14028c580()
{
}
}   // namespace f4m_14028c580

// @f4 0x14028c590
namespace f4m_14028c590 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14028c590 {
    uint8_t unknown0[8];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14028c590(Owner_14028c590* p, bool value) { p->value = value; }
}   // namespace f4m_14028c590

// @f4 0x14028c5a0
namespace f4m_14028c5a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for TESRegionData (src: RTTI); its default constructor is FUN_14028c480.
class TESRegionData_FUN_14028c480
{
public:
    TESRegionData_FUN_14028c480() throw();
    virtual ~TESRegionData_FUN_14028c480();

    char pad08[0x10 - 0x8];
};

struct GrassList_14028c5a0;
GrassList_14028c5a0* FUN_140291550(void* memory, bool flag) throw();

// src: RTTI (class name)
class TESRegionDataGrass : public TESRegionData_FUN_14028c480
{
public:
    TESRegionDataGrass() throw();
    virtual ~TESRegionDataGrass();

    GrassList_14028c5a0* grass;     // 0x10
};

TESRegionDataGrass::TESRegionDataGrass() throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    grass = memory ? FUN_140291550(memory, true) : 0;
}
}   // namespace f4m_14028c5a0

// @f4 0x14028c620
namespace f4m_14028c620 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern void* DAT_142c6a0e8[];
void FUN_14028c4a0();
unsigned __int64 FUN_140291a40(unsigned __int64, unsigned int);

Object* FUN_14028c620(Object* apThis, Arg1* apArg1)
{
	FUN_14028c4a0();
	apThis->pVtable = DAT_142c6a0e8;
	unsigned __int64 r1 = FUN_140291a40(apArg1->u10, 0);
	apThis->u10 = r1;
	return apThis;
}
}   // namespace f4m_14028c620

// @f4 0x14028c670
namespace f4m_14028c670 {
extern "C" void FUN_14028c4a0(void* self);
extern "C" void* FUN_140291a40(void* self, uint32_t flags);
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* FUN_140291550(void* self, bool flag);
extern "C" uint8_t DAT_142c6a0e8;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14028c670 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void* FUN_14028c670(Cls_14028c670* self, void* arg)
{
    FUN_14028c4a0(self);
    self->vtable = &DAT_142c6a0e8;
    void** vtbl = *reinterpret_cast<void***>(arg);
    uint32_t type = reinterpret_cast<uint32_t(*)(void*)>(vtbl[3])(arg);
    if (type == 6) {
        self->unk10 = FUN_140291a40(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x10), 0);
        return self;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    void* result;
    if (mem != nullptr) {
        result = FUN_140291550(mem, true);
    } else {
        result = mem;
    }
    self->unk10 = result;
    return self;
}
}   // namespace f4m_14028c670

// @f4 0x14028c730
namespace f4m_14028c730 {
extern "C" void* DAT_142c6a0e8;
extern "C" void FUN_14028c4d0(void* self);

struct TESRegionDataGrass_14028c730 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_14028c730(TESRegionDataGrass_14028c730* self)
{
    self->vtable = &DAT_142c6a0e8;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void (*)(void*, int)>(vt[0])(p, 1);
    }
    FUN_14028c4d0(self);
}
}   // namespace f4m_14028c730

// @f4 0x14028c8f0
namespace f4m_14028c8f0 {
struct MemoryManager;
class TESRegionGrassObjectList;

struct TESRegionDataGrass
{
    const void* const* vtable;
    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    TESRegionGrassObjectList* grassObjects;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c6a0e8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESRegionDataGrass* FUN_14028c4a0(TESRegionDataGrass* data, const TESRegionDataGrass& source);
TESRegionGrassObjectList* FUN_140291a40(const TESRegionGrassObjectList* source, TESRegionGrassObjectList* destination);

inline TESRegionDataGrass* CopyGrassData(TESRegionDataGrass* data, const TESRegionDataGrass& source)
{
    FUN_14028c4a0(data, source);
    data->vtable = DAT_142c6a0e8;
    data->grassObjects = FUN_140291a40(source.grassObjects, 0);
    return data;
}

TESRegionDataGrass* FUN_14028c8f0(const TESRegionDataGrass& source)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    TESRegionDataGrass* data = static_cast<TESRegionDataGrass*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(TESRegionDataGrass), 0, false));
    return data ? CopyGrassData(data, source) : 0;
}
}   // namespace f4m_14028c8f0

// @f4 0x14028c980
namespace f4m_14028c980 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual Object* unknown020();
    virtual void unknown028();
    virtual void unknown030(void* source, int value);
};

Object* FUN_14028c980(Object* object, void* source)
{
    Object* result = object->unknown020();
    result->unknown030(source, 2);
    return result;
}
}   // namespace f4m_14028c980

// @f4 0x14028cba0
namespace f4m_14028cba0 {
class TESRegionDataGrass;

bool FUN_14028cba0(const TESRegionDataGrass*)
{
    return true;
}
}   // namespace f4m_14028cba0

// @f4 0x14028cbb0
namespace f4m_14028cbb0 {
extern "C" void* DAT_142c6a0e8;
extern "C" void FUN_14028c4d0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct TESRegionDataGrass_14028cbb0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void* FUN_14028cbb0(TESRegionDataGrass_14028cbb0* self, uint32_t flags)
{
    self->vtable = &DAT_142c6a0e8;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    FUN_14028c4d0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14028cbb0

// @f4 0x14028cc30
namespace f4m_14028cc30 {
class TESRegionDataGrass;

unsigned int FUN_14028cc30(const TESRegionDataGrass*)
{
    return 0x6u;
}
}   // namespace f4m_14028cc30

// @f4 0x14028cc40
namespace f4m_14028cc40 {
struct Object_14028cc40
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t FUN_14028cc40(const Object_14028cc40* object)
{
    return object->value;
}
}   // namespace f4m_14028cc40

// @f4 0x14028cc50
namespace f4m_14028cc50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_14028cc50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14028cc50

// @f4 0x14028cc60
namespace f4m_14028cc60 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
};

unsigned int FUN_14028cc60(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_14028cc60

// @f4 0x14028cc70
namespace f4m_14028cc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1438cce00;
extern unsigned char DAT_142c6a148[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_140169080(void*);
void* FUN_14028c480(void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e70(void*, const char*);

void* FUN_14028cc70(Object* apArg1)
{
    FUN_14028c480(apArg1);
    apArg1->m0 = DAT_142c6a148;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x10, 0, 0);
    Object2* value6;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)FUN_140169080(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    apArg1->m10 = value6;
    int value7 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    FUN_141b41e70(&value6->m8, "Trees\\CanopyShadow.dds");
    DAT_146a8c9c0 = value7;
    return apArg1;
}
}   // namespace f4m_14028cc70

// @f4 0x14028cee0
namespace f4m_14028cee0 {
extern "C" void* DAT_142c6a148;
extern "C" void FUN_14028c4d0(void* self);

struct Cls_14028cee0 {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_14028cee0(Cls_14028cee0* self)
{
    self->vtable = &DAT_142c6a148;
    void* p = self->ptr10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    FUN_14028c4d0(self);
}
}   // namespace f4m_14028cee0

// @f4 0x14028cf20
namespace f4m_14028cf20 {
struct TESFile;
struct RegionIcon;

uint32_t FUN_1401316e0(TESFile* file);
void FUN_140169570(RegionIcon* icon, TESFile* file);

struct TESRegionDataLandscape
{
    const void* vtable;
    uint32_t regionFlags;
    RegionIcon* icon;

    bool FUN_14028cf20(TESFile* file);
};

bool TESRegionDataLandscape::FUN_14028cf20(TESFile* file)
{
    if (!file)
    {
        return false;
    }

    const uint32_t iconChunk = 'I' | ('C' << 8) | ('O' << 16) | ('N' << 24);
    if (FUN_1401316e0(file) == iconChunk)
    {
        FUN_140169570(icon, file);
    }
    return true;
}
}   // namespace f4m_14028cf20

// @f4 0x14028cf70
namespace f4m_14028cf70 {
class TESRegionDataLandscape;

unsigned int FUN_14028cf70(const TESRegionDataLandscape*)
{
    return 0x5u;
}
}   // namespace f4m_14028cf70

// @f4 0x14028cf80
namespace f4m_14028cf80 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_140044040(void* self, const char* str, uint32_t flag);
extern "C" const char DAT_142c4bb83;

extern "C" void FUN_14028cf80(void* self, void* out)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (ptr == nullptr) {
        FUN_140044040(out, &DAT_142c4bb83, 0);
        return;
    }
    void* result = FUN_141b41fe0(reinterpret_cast<uint8_t*>(ptr) + 8);
    FUN_140044040(out, static_cast<const char*>(result), 0);
}
}   // namespace f4m_14028cf80

// @f4 0x14028cfd0
namespace f4m_14028cfd0 {
// Stand-in owner for the RTTI class of virtual slot 10 (Q5 flagged until include/ has it).
class TESRegionDataLandscape_14028cfd0 {
public:
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    char* unk10;    // +0x10

    bool FUN_14028cfd0(const char** arg);
};

extern "C" int FUN_141b42170(char*);
extern "C" const char* FUN_141b41fe0(char*);
extern "C" void FUN_141b41e70(char*, const char*);

extern "C" __declspec(thread) int DAT_146a8c9c0;

bool TESRegionDataLandscape_14028cfd0::FUN_14028cfd0(const char** arg)
{
    if (!this->unk10
        || (FUN_141b42170(this->unk10 + 8)
            && _stricmp(FUN_141b41fe0(this->unk10 + 8), *arg ? *arg : "") == 0))
        return false;

    const char* name = *arg ? *arg : "";
    char* lock = this->unk10;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    FUN_141b41e70(lock + 8, name);
    DAT_146a8c9c0 = saved;
    return true;
}
}   // namespace f4m_14028cfd0
