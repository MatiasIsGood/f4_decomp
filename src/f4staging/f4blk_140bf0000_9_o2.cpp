// src/f4staging/f4blk_140bf0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140bf9380
namespace f4m_140bf9380 {
struct Holder {
    uint8_t* ptr;
};

bool FUN_14020d7f0(uint32_t* out, uint32_t a, uint32_t b);
void FUN_140bf3240(void* obj, void* sub, void* b, uint16_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g);

uint32_t FUN_140bf9380(Holder* self, void* b, uint16_t c, uint32_t d, uint32_t e, bool f)
{
    uint32_t out = 0;
    uint32_t val = f ? (d + 5) : 12;
    uint8_t* obj = self->ptr;
    uint32_t x;
    if (!FUN_14020d7f0(&out, c, d))
    {
        x = 1;
    }
    else
    {
        x = out;
    }
    FUN_140bf3240(obj, obj + 0x2f0, b, (uint16_t)(c + 2), val, x, d, e);
    return 1;
}
}   // namespace f4m_140bf9380

// @f4 0x140bf9580
namespace f4m_140bf9580 {
// addr: 0x140bf9580
// src: public PC_PDB_2019 0x140bf9580

struct Point_140bf9580
{
    float x, y, z;
    Point_140bf9580& operator=(const Point_140bf9580& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Task_140bf9580 { char pad0[0xd0]; void* node; char pad1[0x10]; uint32_t value; };
struct Entry_140bf9580 { Task_140bf9580* task; Point_140bf9580 pos; };
struct EntryArray_140bf9580 { Entry_140bf9580* data; };
struct Lambda_140bf9580 { EntryArray_140bf9580* array; };
struct FindFunc_140bf9580 { char pad; };
extern unsigned int FUN_140bfc1f0(EntryArray_140bf9580* a, Entry_140bf9580* item, unsigned int start, FindFunc_140bf9580* out);

int FUN_140bf9580(Lambda_140bf9580* self, Entry_140bf9580* aItem, bool* abRemove)
{
    FindFunc_140bf9580 findFunc;
    unsigned int idx = FUN_140bfc1f0(self->array, aItem, 0, &findFunc);
    *abRemove = idx == 0xFFFFFFFF || !aItem->task || !aItem->task->node;
    if (!*abRemove) {
        Entry_140bf9580& src = self->array->data[idx];
        aItem->task->value = src.task->value;
        aItem->pos = src.pos;
    }
    return 1;
}
}   // namespace f4m_140bf9580

// @f4 0x140bf96d0
namespace f4m_140bf96d0 {
struct Item;
struct Arg;

// src: reasoned name
struct Part {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x2f0];
    Part part;
};

// Captured state.  src: reasoned name
struct Capture {
    Owner* owner;
    Arg* arg;
};

void FUN_140bfbb40(Part* part, Item* item, Arg* arg);

// Hands each item to the owner's part; always continues.
int FUN_140bf96d0(Capture* capture, Item* item)
{
    FUN_140bfbb40(&capture->owner->part, item, capture->arg);
    return 1;
}
}   // namespace f4m_140bf96d0

// @f4 0x140bf9830
namespace f4m_140bf9830 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x9c];
    void* md0; // +0xd0
    uint8_t padd8[0x14];
    int mec; // +0xec
};

struct Object4
{
    virtual void* vf0(int, Object2*);
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x9c];
    void* md0; // +0xd0
    uint8_t padd8[0x14];
    int mec; // +0xec
};



unsigned char FUN_140bf9830(void* apArg1, Object* apArg2, Object2* apArg3)
{
    unsigned char value;
    if (((apArg2->m0 != 0 && apArg3->m0 != 0) && (void*)apArg2->m0->md0 == (void*)apArg3->m0->md0) && apArg2->m0->mec == apArg3->m0->mec)
    {
        value = 1;
    }
    else
    {
        value = 0;
    }
    if (apArg2->m0 != 0)
    {
        Object4* value2 = apArg2->m0;
        long result = _InterlockedExchangeAdd((long*)&apArg2->m0->m30, -1);
        if ((result - 1) == 0)
        {
            value2->vf0(-1 + 2, apArg3);
        }
    }
    if (apArg3->m0 != 0)
    {
        Object3* value6 = apArg3->m0;
        long count0 = _InterlockedDecrement((long*)&apArg3->m0->m30);
        if (count0 == 0)
        {
            value6->vf0(1);
        }
    }
    return value;
}
}   // namespace f4m_140bf9830

// @f4 0x140bf98d0
namespace f4m_140bf98d0 {
extern "C" bool FUN_140bf9830(void* self, void* a, void* b);

struct Cls_140bf98d0 {
    void* ptr00;
    float f08;
    float f0c;
    float f10;
};

struct Ref_140bf98d0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Pair_140bf98d0 {
    void* ptr;
    float f08;
    float f0c;
    float f10;
};

extern "C" bool FUN_140bf98d0(Cls_140bf98d0* self, Cls_140bf98d0* other)
{
    void* a = other->ptr00;
    if (a != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<Ref_140bf98d0*>(a)->refCount);
    }
    Pair_140bf98d0 p1;
    p1.ptr = a;
    p1.f08 = other->f08;
    p1.f0c = other->f0c;
    p1.f10 = other->f10;

    void* b = self->ptr00;
    if (b != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<Ref_140bf98d0*>(b)->refCount);
    }
    Pair_140bf98d0 p2;
    p2.ptr = b;
    p2.f08 = self->f08;
    p2.f0c = self->f0c;
    p2.f10 = self->f10;

    bool result = FUN_140bf9830(nullptr, &p2, &p1);

    void* c = self->ptr00;
    if (c != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<Ref_140bf98d0*>(c)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(c);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(c, 1);
        }
    }
    void* d = other->ptr00;
    if (d != nullptr) {
        long count57 = _InterlockedDecrement(&reinterpret_cast<Ref_140bf98d0*>(d)->refCount);
        if (count57 == 0) {
            void** vtbl = *reinterpret_cast<void***>(d);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(d, 1);
        }
    }
    return result;
}
}   // namespace f4m_140bf98d0

// @f4 0x140bf99e0
namespace f4m_140bf99e0 {
struct TESForm_140bf99e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk168();
    virtual bool unk170();
    uint64_t data08;                  
    uint64_t data10;                  
    uint16_t data18;                  
    uint8_t data1a;                   
};

struct TESObjectREFR_140bf99e0
{
    uint32_t FUN_1403fb480(const TESForm_140bf99e0* apObject) const;
    uint32_t FUN_140400370(TESForm_140bf99e0* apComponent, bool abFlag) const;
};

struct FavoritesManager_140bf99e0
{
    bool FUN_141270710(const TESForm_140bf99e0* apObject) const;
};

extern FavoritesManager_140bf99e0* DAT_145a5fc90;

struct Lambda_140bf99e0
{
    TESObjectREFR_140bf99e0** ppRef;
    uint32_t* pFlags;
};

// addr: 0x140bf99e0
// src: PC_PDB_2019 0x140bf99e0
// src: public symbol name, PC_PDB_2019 0x140bf99e0
uint32_t FUN_140bf99e0(Lambda_140bf99e0* self, TESForm_140bf99e0* apForm, uint32_t auiCount)
{
    uint32_t count = 0;
    if (*self->ppRef) {
        if (apForm->unk170())
        {
            TESObjectREFR_140bf99e0* ref = *self->ppRef;
            count = ref->FUN_1403fb480(apForm);
        }
        if (apForm->data1a == 8)
            count += (*self->ppRef)->FUN_140400370(apForm, true);
    }
    if (DAT_145a5fc90->FUN_141270710(apForm)) {
        *self->pFlags |= 1;
    } else if (count < auiCount) {
        *self->pFlags |= 2;
    }
    return *self->pFlags == 0 ? 1 : 0;
}
}   // namespace f4m_140bf99e0

// @f4 0x140bf9ab0
namespace f4m_140bf9ab0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140bf9ab0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bf9ab0

// @f4 0x140bf9b30
namespace f4m_140bf9b30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bf9b30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9b30

// @f4 0x140bf9bb0
namespace f4m_140bf9bb0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bf9bb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9bb0

// @f4 0x140bf9c30
namespace f4m_140bf9c30 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bf9c30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9c30

// @f4 0x140bf9cb0
namespace f4m_140bf9cb0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bf9cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9cb0

// @f4 0x140bf9d40
namespace f4m_140bf9d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bf9d40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bf9d40

// @f4 0x140bf9d90
namespace f4m_140bf9d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bf9d90(ManagedObject* const& object)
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
}   // namespace f4m_140bf9d90

// @f4 0x140bf9df0
namespace f4m_140bf9df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bf9df0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bf9df0

// @f4 0x140bf9e40
namespace f4m_140bf9e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bf9e40(ManagedObject* const& object)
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
}   // namespace f4m_140bf9e40

// @f4 0x140bf9ea0
namespace f4m_140bf9ea0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140bf9ea0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bf9ea0

// @f4 0x140bf9ec0
namespace f4m_140bf9ec0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bf9ec0(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bf9ec0

// @f4 0x140bf9ef0
namespace f4m_140bf9ef0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140bf9ef0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bf9ef0

// @f4 0x140bf9f10
namespace f4m_140bf9f10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bf9f10(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bf9f10

// @f4 0x140bf9f60
namespace f4m_140bf9f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bf9f60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bf9f60

// @f4 0x140bf9f80
namespace f4m_140bf9f80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bf9f80(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bf9f80
