// src/f4staging/f4blk_1406a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1406af110
namespace f4m_1406af110 {
// src: PC_PDB_2019 BGSPackageDataValidationContext
class BGSPackageDataValidationContext;

struct PackageDataEntry_1406af110 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(BGSPackageDataValidationContext& arContext);
};

struct Object_1406af110 {
    uint64_t unk00;
    PackageDataEntry_1406af110 entry;
    char unk10[0x20];
};

struct ObjectListRange_1406af110 {
    ObjectListRange_1406af110(const BSTArrayHeapAllocator& arAllocator, const BSTArrayBase& arBase)
    {
        first = last = 0;
        if (arBase.size) {
            first = static_cast<Object_1406af110*>(arAllocator.data);
            last = first + arBase.size;
        }
    }

    Object_1406af110* first;
    Object_1406af110* last;
};

struct ObjectArray_1406af110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BGSPackageDataObjectList {
public:
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;

    char unk08[0x10];
    ObjectArray_1406af110 Array;
};

// src: PC_PDB_2019 0x1406af110
bool BGSPackageDataObjectList::Validate(BGSPackageDataValidationContext& arContext) const
{
    ObjectListRange_1406af110 range(Array.allocator, Array.base);
    bool result = false;
    for (Object_1406af110* it = range.first; it != range.last; ++it) {
        if (it->entry.unk28(arContext)) {
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1406af110

// @f4 0x1406af360
namespace f4m_1406af360 {
extern int32_t DAT_1438cce04;

struct Link {
    uint8_t pad0[0x10];
    int32_t value;
};

struct Object {
    uint8_t pad0[0x20];
    Link* link;
    uint8_t pad28[0x8];
    int32_t flag;
};

int32_t* FUN_1406af360(Object* object, int32_t* result)
{
    int32_t* source;
    if (object->flag == 0) {
        source = &DAT_1438cce04;
    } else {
        source = &object->link->value;
    }
    *result = *source;
    return result;
}
}   // namespace f4m_1406af360

// @f4 0x1406af410
namespace f4m_1406af410 {
struct TargetStruct_1406af410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct SubStruct_1406af410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" int32_t FUN_1406af410(TargetStruct_1406af410* self)
{
    if (self->unk30 == 0)
    {
        return -1;
    }

    SubStruct_1406af410* sub = (SubStruct_1406af410*)self->unk20;
    return (int32_t)sub->unk24;
}
}   // namespace f4m_1406af410

// @f4 0x1406af430
namespace f4m_1406af430 {
struct Table1406af430 {
    uint64_t value;
};
struct Owner1406af430 {
    uint8_t pad00[0x20];
    Table1406af430 table;   // 0x20
};
int FUN_1406b0060(Table1406af430* table, void* key, void* hint, void* out);

bool FUN_1406af430(Owner1406af430* owner, void* b, void* c)
{
    uint64_t out;
    return FUN_1406b0060(&owner->table, c, NULL, &out) != -1;
}
}   // namespace f4m_1406af430

// @f4 0x1406af460
namespace f4m_1406af460 {
// FUN_1406af460: whether the 32-bit value at +0x30 is not zero.
// src: reasoned (name unknown)
struct Object_1406af460 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool FUN_1406af460();
};

bool Object_1406af460::FUN_1406af460()
{
    return value != 0;
}
}   // namespace f4m_1406af460

// @f4 0x1406af470
namespace f4m_1406af470 {
struct FUN_1406af470_Target
{
    uint8_t unk00[0x30];
    uint32_t flag_30;
};

extern "C" void FUN_1406b0df0(FUN_1406af470_Target* rcx, uint32_t edx, uint32_t r8d);

extern "C" void FUN_1406af470(FUN_1406af470_Target* rcx)
{
    if (rcx->flag_30 != 0)
    {
        struct FUN_1406af470_RCX_Adjusted
        {
            uint8_t unk00[0x20];
            FUN_1406af470_Target target;
        };

        FUN_1406af470_RCX_Adjusted* rcx_adj = (FUN_1406af470_RCX_Adjusted*)rcx;
        FUN_1406b0df0(&rcx_adj->target, 0, 1);
    }
}
}   // namespace f4m_1406af470

// @f4 0x1406af490
namespace f4m_1406af490 {
// The object behind the owner; only the virtual getter is modelled.
// src: reasoned name
class Base {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Get();  // vtable slot 0x50

    uint8_t m_pad08[8];
};

// The owner of the object.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x20];
    Base* m_object;     // +0x20
    uint8_t m_pad28[8];
    uint32_t m_count;   // +0x30
};

// Returns the object's value, or NULL when the owner has no entries.
// src: reasoned name
void* GetValue(Owner* self)
{
    if (self->m_count == 0)
        return 0;

    return self->m_object->Get();
}
}   // namespace f4m_1406af490

// @f4 0x1406af4b0
namespace f4m_1406af4b0 {
// FUN_1406af4b0: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_1406af4b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool FUN_1406af4b0();
};

bool Object_1406af4b0::FUN_1406af4b0()
{
    return value == 0;
}
}   // namespace f4m_1406af4b0

// @f4 0x1406af4f0
namespace f4m_1406af4f0 {
// One stored element; its destructor is virtual and the object is 0x30 bytes.
// src: reasoned name
struct Element {
    virtual ~Element();
    char pad8[0x28];
};

// The array hangs off the owner at +0x20.
// src: reasoned name
struct Array {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

struct Owner {
    char pad0[0x20];
    Array array;  // +0x20
};

// Destroys every element and releases the array's block.
// src: reasoned name
void DestroyElements(Owner* self)
{
    Array* array = &self->array;
    Element* data = static_cast<Element*>(array->allocator.data);
    if (data != NULL) {
        uint32_t size = array->base.size;
        if (size != 0) {
            size_t count = size;
            do {
                data->~Element();
                ++data;
            } while (--count);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_1406af4f0

// @f4 0x1406af550
namespace f4m_1406af550 {
extern uint32_t DAT_1438cce04;
extern float DAT_14371b438;

int FUN_141b12de0(int minValue, int maxValue);

struct Object_1406af550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual int unk30();

    void* field08;    
    uint32_t field10; 
    void* field18;    
    uint32_t field20; 
    uint32_t unk24; 
    uint32_t field28; 
    float unk2c;    

    Object_1406af550& operator=(const Object_1406af550& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            field18 = other.field18;
            unk24 = other.unk24;
            (&unk2c)[0] = (&other.unk2c)[0];
            (&field20)[0] = (&other.field20)[0];
        }
        return *this;
    }

    void CopyFrom_1406af550(const Object_1406af550& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            field18 = other.field18;
            unk24 = other.unk24;
            (&field20)[0] = (&other.field20)[0];
            (&unk2c)[0] = (&other.unk2c)[0];
        }
    }

    void StoreFrom_1406af550(const Object_1406af550& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            (&unk2c)[0] = (&other.unk2c)[0];
            field18 = other.field18;
            unk24 = other.unk24;
            (&field20)[0] = (&other.field20)[0];
        }
    }
};

struct ObjectList_1406af550
{
    void* unk00;              
    void* field08;              
    void* field10;              
    void* field18;              
    Object_1406af550* entries; 
    void* field28;              
    uint32_t count;           
};

void FUN_1406af550(ObjectList_1406af550* list)
{
    if (list->count <= 1)
        return;

    uint32_t first = 0;
    while (first < list->count)
    {
        if (list->entries[first].unk30() != 0)
            break;
        ++first;
    }

    Object_1406af550 temp;
    temp.field10 = DAT_1438cce04;
    temp.field18 = 0;
    temp.field20 = 1;
    temp.unk24 = 0xffffffff;
    temp.unk2c = DAT_14371b438;

    for (uint32_t i = list->count - 1; i > first; --i)
    {
        uint32_t j = (uint32_t)FUN_141b12de0((int)first, (int)i);
        if (i != j)
        {
            temp = list->entries[i];
            list->entries[i].CopyFrom_1406af550(list->entries[j]);
            list->entries[j].StoreFrom_1406af550(temp);
        }
    }
}
}   // namespace f4m_1406af550

// @f4 0x1406af6c0
namespace f4m_1406af6c0 {
struct SaveBuffer;

// Package data value; slot 7 writes it to a save buffer.
class PackageData
{
public:
    virtual ~PackageData();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void SaveGame(SaveBuffer* buffer);

    uint8_t valueData[0x20];
};

// One entry of the list: a key and its value object.
struct ObjectListEntry
{
    uint64_t key;
    PackageData data;  // 0x08
};

// BSTArray<ObjectListItem,BSTArrayHeapAllocator>.
struct ObjectListArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ObjectListEntry* items() const { return static_cast<ObjectListEntry*>(data); }
    uint32_t count() const { return size; }
};

// List-valued package data (BGSPackageDataObjectList).
struct PackageDataObjectList
{
    uint8_t headerData[0x18];
    ObjectListArray entries;  // 0x18

    void FUN_1406af6c0(SaveBuffer* buffer);
};

void FUN_140d09c70(SaveBuffer* buffer, uint32_t count);
// Writes the entry count, then each entry's value.
void PackageDataObjectList::FUN_1406af6c0(SaveBuffer* buffer)
{
    const ObjectListArray* list = &entries;
    uint32_t count = list ? entries.count() : 0;
    FUN_140d09c70(buffer, count);
    for (uint32_t i = 0; i < count; ++i)
        list->items()[i].data.SaveGame(buffer);
}
}   // namespace f4m_1406af6c0

// @f4 0x1406af740
namespace f4m_1406af740 {
extern "C" uint32_t FUN_140d06dc0(void* self);
extern "C" void FUN_1406b0f10(void* self, uint32_t count);

struct Cls_1406af740 {
    uint8_t unk00[0x18];
    void** unk18;
};

extern "C" void FUN_1406af740(Cls_1406af740* self, void* arg)
{
    uint32_t count = FUN_140d06dc0(arg);
    FUN_1406b0f10(&self->unk18, count);
    if (count != 0) {
        uint64_t n = count;
        uint64_t offset = 0;
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk18) + 8 + offset;
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[8])(p, arg);
            offset += 0x30;
            --n;
        } while (n != 0);
    }
}
}   // namespace f4m_1406af740

// @f4 0x1406af7c0
namespace f4m_1406af7c0 {
// src: RTTI .?AVBGSPackageDataObjectList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataObjectList {
public:
    virtual void FUN_1406aef40();  // vtable slot 1
    virtual void FUN_1406af7c0();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataObjectList::FUN_1406af7c0()
{
}
}   // namespace f4m_1406af7c0

// @f4 0x1406af7d0
namespace f4m_1406af7d0 {
class TESObjectREFR;
struct BGSPackageDataList { char pad[0x20]; };
struct IPackageDataBase {
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Load(void* out, void* ctx);
	virtual void Finish(void* ctx);
};
struct IPackageDataTag {
	virtual void Slot0();
};
struct IPackageData : IPackageDataBase, IPackageDataTag {};
struct IPackageDataCreator {
	virtual void Slot0();
	virtual IPackageDataTag* Create();
};
struct FixedName {
	const void* p;
	bool operator==(const FixedName& o) const { return p == o.p; }
};
struct FactoryEntry {
	FixedName key;
	IPackageDataCreator* creator;
	FactoryEntry* next;
};
struct PackageFactoryManager {
	char pad0[0xc];
	unsigned int count;
	char pad1[4];
	FactoryEntry* sentinel;
	char pad2[0x1800];
	FactoryEntry* table;
};
struct PackageDataContext {
	TESObjectREFR* ref;
	void* data;
};

extern FixedName DAT_145a03000;
void FUN_1406a6b70(void* list);
PackageFactoryManager& FUN_1406a90b0();
void FUN_141b10830(unsigned int* crc, const void* key, unsigned int init);
void FUN_1406a7660(void* list);
void FUN_1406a6b90(void* list);

inline FactoryEntry* FindEntry(PackageFactoryManager& factory, const FixedName& key, unsigned int crc)
{
	FactoryEntry* entry = 0;
	if (factory.table) {
		entry = &factory.table[(factory.count - 1) & crc];
		if (entry && entry->next) {
			while (entry && !(entry->key == key)) {
				entry = entry->next;
				if (entry && entry == factory.sentinel)
					entry = 0;
			}
		} else
			entry = 0;
	}
	return entry;
}

// src: PC_PDB_2019 0x1406af7d0
void UnitTestBGSPackageDataObjectListFactory(TESObjectREFR& arRef)
{
	BGSPackageDataList list;
	PackageDataContext context;
	unsigned int crc;
	char out[8];
	FUN_1406a6b70(&list);
	context.ref = &arRef;
	context.data = 0;
	PackageFactoryManager& factory = FUN_1406a90b0();
	FUN_141b10830(&crc, DAT_145a03000.p, 0);
	IPackageData* data = 0;
	FactoryEntry* entry = FindEntry(factory, DAT_145a03000, crc);
	if (entry && entry->creator) {
		IPackageDataTag* tag = entry->creator->Create();
		if (tag)
			data = static_cast<IPackageData*>(tag);
	}
	data->Load(&out, &context);
	data->Finish(&context);
	FUN_1406a7660(&list);
	FUN_1406a6b90(&list);
}
}   // namespace f4m_1406af7d0

// @f4 0x1406af8d0
namespace f4m_1406af8d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406af8d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406af8d0

// @f4 0x1406af950
namespace f4m_1406af950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406af950(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406af950

// @f4 0x1406afa00
namespace f4m_1406afa00 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406afa00(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406afa00

// @f4 0x1406afa50
namespace f4m_1406afa50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406afa50(ManagedObject* const& object)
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
}   // namespace f4m_1406afa50

// @f4 0x1406afad0
namespace f4m_1406afad0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406afad0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406afad0

// @f4 0x1406afaf0
namespace f4m_1406afaf0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406afaf0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406afaf0

// @f4 0x1406afb40
namespace f4m_1406afb40 {
class TESForm;
class FormEntryArray;

struct FormEntry1406afb40 {
    TESForm* form;
};

struct FormTypeCollector1406afb40 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406afb40* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406afb40(FormTypeCollector1406afb40* collector, const FormEntry1406afb40& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406afb40

// @f4 0x1406afb80
namespace f4m_1406afb80 {
void FUN_1400115b0(void* apArg1);

int FUN_1406afb80(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406afb80

// @f4 0x1406afbc0
namespace f4m_1406afbc0 {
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
int FUN_1406afbc0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406afbc0

// @f4 0x1406afbf0
namespace f4m_1406afbf0 {
// ObjectListItem: 48 bytes // src: reasoned (from index calculation: ebx*48)
struct ObjectListItem {
    char _pad[0x30];
};

// BSTArray layout: pBuffer(0x00), capacity(0x08), pad(0x0C), iSize(0x10) // src: reasoned
struct BSTArray_ObjectListItem {
    ObjectListItem* pBuffer;
    uint32_t capacity;
    char _pad[4];
    uint32_t iSize;
};

// ObjectListItem::operator== // src: PDB 1.10.155
bool FUN_1406aea40(const ObjectListItem* a, const ObjectListItem* b);

// CompareArrays<ObjectListItem,ArrayEqualFunctor<...>,BSTArrayHeapAllocator,BSTArrayHeapAllocator> // src: PDB 1.10.155
bool FUN_1406afbf0(const BSTArray_ObjectListItem* arArray, const BSTArray_ObjectListItem* arOtherArray) {
    uint32_t iSize = arArray->iSize;
    bool result = false;
    if (arOtherArray->iSize == iSize) {
        result = true;
        for (uint32_t i = 0; i < iSize; i++) {
            if (!result) break;
            result = FUN_1406aea40(
                arArray->pBuffer + i,
                arOtherArray->pBuffer + i);
        }
    }
    return result;
}
}   // namespace f4m_1406afbf0

// @f4 0x1406afc70
namespace f4m_1406afc70 {
// Compares two arrays of package object-list items: equal when they have the same count and each pair of items at the
// same index compares equal (the comparison stops at the first difference).
// Names from the PDB (src: PDB 1.10.155): CompareArrays, ObjectListItem and its equality operator (in a comment),
// QBuffer. The array and the item are private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155 (size)
class ObjectListItem
{
public:
    bool FUN_1406aea40(const ObjectListItem& other) const;   // operator== (src: PDB 1.10.155)

    uint8_t unknown000[0x30];
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
    uint32_t QSize() const { return size; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& array, const BSTArray<T, OtherAllocator>& otherArray);

template <>
bool CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& array,
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& otherArray)
{
    uint32_t count = array.QSize();
    if (otherArray.QSize() == count)
    {
        bool same = true;
        for (uint32_t i = 0; i < count && same; ++i)
            same = array[i].FUN_1406aea40(otherArray[i]);
        return same;
    }
    return false;
}
}   // namespace f4m_1406afc70

// @f4 0x1406afcf0
namespace f4m_1406afcf0 {
// src: PC_PDB_2019 0x1406afcf0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::ConstructItems<ObjectListItem const&>
// (Shared/AI/BGSPackageDataObjectList.cpp)

class TESBoundObject;

struct RefHandle {
    unsigned int iBits;
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

class ObjectListItem : public IAITarget {
public:
    RefHandle hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructItems<const ObjectListItem&>(unsigned int, unsigned int, const ObjectListItem&);
}   // namespace f4m_1406afcf0

// @f4 0x1406afeb0
namespace f4m_1406afeb0 {
class ObjectListItem
{
public:
    ObjectListItem& operator=(const ObjectListItem& arOther)
    {
        if (this != &arOther)
        {
            unk10 = arOther.unk10;
            unk18 = arOther.unk18;
            unk24 = arOther.unk24;
            unk20 = arOther.unk20;
            unk2C = arOther.unk2C;
        }
        return *this;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1406afeb0
template <>
template <>
bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::CopyTo<ObjectListItem, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ObjectListItem)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1406afeb0
