// src/f4staging/f4blk_140710000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1407121d0
namespace f4m_1407121d0 {
struct Object;
class Type1_10;
class Type2_18;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Type2_18* p18;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
};

class Type2_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26(unsigned __int64);
};



void FUN_1407121d0(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V26();
	}
	Type2_18* v1 = apThis->p18;
	if (v1)
	{
	v1->V26(auiArg1);
	}
}
}   // namespace f4m_1407121d0

// @f4 0x140712230
namespace f4m_140712230 {
void FUN_140011500(void* target);

int32_t FUN_140712230(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140712230

// @f4 0x140712260
namespace f4m_140712260 {
void FUN_1400115b0(void* target);

int32_t FUN_140712260(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140712260

// @f4 0x140712280
namespace f4m_140712280 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140712280(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140712280

// @f4 0x1407122b0
namespace f4m_1407122b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1407122b0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1407122b0

// @f4 0x140712330
namespace f4m_140712330 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object3* m0;
    Object5* m8;
    void* m10;
    Object11* m18;
    Object8* m20;
    Object9* m28;
    Object10* m30;
    Object13* m38;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void* vf0(int);
    int m8;
};

struct Object7
{
    virtual void* vf0(int);
    int m8;
};

struct Object8
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object9
{
    unsigned char m0;
};

struct Object10
{
    int m0;
};

struct Object11
{
    Object12* m0;
};

struct Object12
{
    uint8_t pad0[0x2cf];
    unsigned char m2cf;
};

struct Object13
{
    unsigned char m0;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object7* m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object6* m8;
};

void FUN_1402f7c20(void*, void*);
unsigned char FUN_14071e0c0(void*, int);
void* FUN_140db4ea0(void*, int);
void* FUN_140dfdf90(void*, int);
Object4* FUN_140dff9a0(void*, void*, int);
void* FUN_140dffd00(void*, void*, int);

bool FUN_140712330(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    apArg1->m0->m0 = apArg2->m18;
    Object4* result = (Object4*)(FUN_140dff9a0(apArg1->m10, &tmp, apArg1->m0->m0));
    apArg1->m8->m0 = result->m0;
    Object6* value = tmp.m8;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf0(1);
        }
    }
    void* result3 = FUN_140dffd00(apArg1->m10, &tmp2, apArg1->m0->m0);
    FUN_1402f7c20((&apArg1->m18)[0], result3);
    Object6* value4 = (Object6 *)(tmp2.m8);
    if (0 != value4)
    {
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m20->m28 != 0)
    {
        apArg1->m28->m0 = ((void*)apArg1->m8->m0 == (void*)apArg1->m20->m28);
    }
    else
    {
        unsigned char result6 = FUN_14071e0c0(apArg1->m8->m0, apArg1->m30->m0);
        apArg1->m28->m0 = result6;
    }
    unsigned char flags = apArg1->m18->m0->m2cf;
    if (!((unsigned char)(flags - 7) & 0xFD))
    {
        void* result7 = FUN_140db4ea0(apArg1->m10, apArg1->m0->m0);
        if (result7 == 0)
        {
            FUN_140dfdf90(apArg1->m10, apArg1->m0->m0);
            void* result9 = FUN_140db4ea0(apArg1->m10, apArg1->m0->m0);
            if (result9 == 0)
            {
                apArg1->m28->m0 = 0;
                apArg1->m38->m0 = 1;
            }
        }
    }
    return apArg1->m28->m0 == 0;
}
}   // namespace f4m_140712330

// @f4 0x1407126f0
namespace f4m_1407126f0 {
struct BSFixedString_1407126f0 {
    const char* data;
};

struct _Obj_1407126f0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1407126f0 {
    void** vtbl;
    _Obj_1407126f0* GetObj() {
        typedef _Obj_1407126f0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1407126f0 {
    const char* key;
    _Val_1407126f0* val;
    _Entry_1407126f0* next;
};

extern "C" {
    extern BSFixedString_1407126f0 DAT_145a03220;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1407126f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1407126f0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1407126f0* entries;

    _Entry_1407126f0* Find(uint32_t h, const BSFixedString_1407126f0& key) {
        _Entry_1407126f0* res = 0;
        if (entries) {
            _Entry_1407126f0* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1407126f0* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1407126f0() {
    _Table_1407126f0* tbl = FUN_140012080();
    const BSFixedString_1407126f0& k = DAT_145a03220;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1407126f0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1407126f0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1407126f0

// @f4 0x1407127b0
namespace f4m_1407127b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407127b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407127b0

// @f4 0x140712830
namespace f4m_140712830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140712830(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140712830

// @f4 0x1407128e0
namespace f4m_1407128e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407128e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407128e0

// @f4 0x140712900
namespace f4m_140712900 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140712900(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140712900

// @f4 0x140712950
namespace f4m_140712950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140712950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140712950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140712950* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140712950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140712950(void* context, Entry140712950** item)
{
    EntryManager140712950* manager = DAT_1438ccfd0;
    Entry140712950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140712950

// @f4 0x1407129a0
namespace f4m_1407129a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407129a0(ManagedObject* const& object)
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
}   // namespace f4m_1407129a0

// @f4 0x140712a20
namespace f4m_140712a20 {
// src: modding community (TESForm_140712a20, formType at 0x1A)
struct TESForm_140712a20
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_140712a20* const& form);

struct FormTypeFilter_140712a20
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_140712a20(const FormTypeFilter_140712a20* filter, TESForm_140712a20* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140712a20

// @f4 0x140712a60
namespace f4m_140712a60 {
void FUN_1400115b0(void* apArg1);

int FUN_140712a60(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140712a60

// @f4 0x140712bc0
namespace f4m_140712bc0 {
struct Form_140712bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140712bc0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140712bc0** form);

struct Functor_140712bc0
{
    const uint8_t* formType;
    Collector_140712bc0** collector;

    uint32_t operator()(Form_140712bc0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140712bc0(Functor_140712bc0* self, Form_140712bc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140712bc0

// @f4 0x140712c50
namespace f4m_140712c50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    void* m0;
    float m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_140712c50(Object* aP0, Object2* aP1, float apArg1)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = aP0;
    int result = FUN_141b10d80(&aP0->m18, &tmp, aP0->m10, 0x10);
    if (result != -1)
    {
        Object3* value4 = aP1->m0;
        if (value4 != 0)
        {
            _InterlockedIncrement((long*)&value4->m8);
        }
        Object4* sub = (Object4*)((uint8_t*)aP0->m8 + ((uint64_t)(uint32_t)result << 4));
        if (sub != 0)
        {
            sub->m0 = value4;
            if (value4 != 0)
            {
                _InterlockedIncrement((long*)&value4->m8);
            }
            sub->m8 = apArg1;
            sub->m0 = value4;
        }
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    if (aP1->m0 != 0)
    {
        Object3* value7 = aP1->m0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    return result;
}
}   // namespace f4m_140712c50

// @f4 0x140712d70
namespace f4m_140712d70 {
struct Item
{
    uint8_t unknown000[0x18];
    uint64_t key;
    uint8_t unknown020[0x8];
};

struct List
{
    uint8_t unknown000[0x8];
    Item* items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Target
{
    uint64_t key;
};

int FUN_140712d70(List* object, Target* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint32_t index = startIndex; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->items[index].key == target->key)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140712d70

// @f4 0x140712dd0
namespace f4m_140712dd0 {
// FUN_140712dd0: hands each item of an array whose object has the filter's type to FUN_140712330 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140712330(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140712330(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140712dd0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140712dd0(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140712dd0

// @f4 0x140712e70
namespace f4m_140712e70 {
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

uint32_t FUN_14071eb10(void* owner, Target* target);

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
        result = FUN_14071eb10(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140712e70(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140712e70

// @f4 0x140712f00
namespace f4m_140712f00 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140712330(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140712f00(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140712330(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140712f00

// @f4 0x140712ff0
namespace f4m_140712ff0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140712f00(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140712ff0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140712f00(process, 0x2b, &slot);
}
}   // namespace f4m_140712ff0
