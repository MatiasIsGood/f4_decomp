// src/f4staging/f4blk_140f40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f461b0
namespace f4m_140f461b0 {
extern "C" void* DAT_145aa4388;
extern "C" bool FUN_140e00a20(void* self, uint32_t value);

struct FUN_140f461b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" int FUN_140f461b0(void* self, FUN_140f461b0_Struct* param)
{
    void* ptr = reinterpret_cast<void*>(param->unk00);
    if (ptr != nullptr) {
        uint8_t v = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x2CF);
        if (static_cast<uint8_t>(v - 0xA) <= 1) {
            if (FUN_140e00a20(DAT_145aa4388, param->unk18)) {
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f461b0

// @f4 0x140f46200
namespace f4m_140f46200 {
extern "C" void* DAT_145aa4388;
extern "C" bool FUN_140e00a20(void* self, uint32_t value);

struct Cls_140f46200 {
    void* ptr;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" int FUN_140f46200(Cls_140f46200* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        uint8_t v = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x2cf);
        if (v == 0xa || v == 0xb) {
            if (FUN_140e00a20(DAT_145aa4388, self->unk18)) {
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f46200

// @f4 0x140f46480
namespace f4m_140f46480 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f46480(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46480

// @f4 0x140f46500
namespace f4m_140f46500 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f46500(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46500

// @f4 0x140f46580
namespace f4m_140f46580 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f46580(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46580

// @f4 0x140f46600
namespace f4m_140f46600 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f46600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46600

// @f4 0x140f46680
namespace f4m_140f46680 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f46680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46680

// @f4 0x140f46710
namespace f4m_140f46710 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f46710(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f46710

// @f4 0x140f46730
namespace f4m_140f46730 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f46730(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f46730

// @f4 0x140f46760
namespace f4m_140f46760 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f46760 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f46760 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f46760* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f46760* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f46760(void* context, Entry140f46760** item)
{
    EntryManager140f46760* manager = DAT_1458cd0a0;
    Entry140f46760* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f46760

// @f4 0x140f467b0
namespace f4m_140f467b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f467b0(ManagedObject* const& object)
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
}   // namespace f4m_140f467b0

// @f4 0x140f46830
namespace f4m_140f46830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f46830(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f46830

// @f4 0x140f46880
namespace f4m_140f46880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f46880(ManagedObject* const& object)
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
}   // namespace f4m_140f46880

// @f4 0x140f46900
namespace f4m_140f46900 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140f46900(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140f46900

// @f4 0x140f46920
namespace f4m_140f46920 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_140f46920(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_140f46920

// @f4 0x140f46950
namespace f4m_140f46950 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140f46950(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140f46950

// @f4 0x140f46970
namespace f4m_140f46970 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_140f46970(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_140f46970

// @f4 0x140f469c0
namespace f4m_140f469c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f469c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f469c0

// @f4 0x140f46a00
namespace f4m_140f46a00 {
struct EquippedWeapon;

// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::Add
extern "C" void FUN_1400115b0(void* aArray, const EquippedWeapon* aItem);

// An equipped item holds its weapon object at offset 0.
struct EquippedItem {
    void* pObject;
};

// <lambda_47f804386400cda8f7c0a7d7dcd8ec72>::operator()  // src: PDB 1.10.155
__int64 FUN_140f46a00(EquippedItem* arEquippedItem, const EquippedWeapon* a2)
{
    FUN_1400115b0(*(void**)arEquippedItem->pObject, a2);
    return 1;
}
}   // namespace f4m_140f46a00

// @f4 0x140f46a30
namespace f4m_140f46a30 {
extern "C" unsigned __int64 DAT_145aa4388;

struct BGSEquipIndex {
    unsigned int uiIndex;
};

extern "C" bool FUN_140e00a20(void* apActor, BGSEquipIndex aEquipIndex);  // Actor::IsAttacking  // src: PDB 1.10.155

// src: PDB 1.10.155 (TESObjectWEAP::Data::eType sits at offset 0x2cf)
struct TESObjectWEAP {
    unsigned char pad[0x2cf];
    char type;
};

struct BGSObjectInstance {
    void* pObject;
    void* spInstanceData;
};

struct EquippedItem {
    BGSObjectInstance Item;
    const void* pEquipSlot;
    BGSEquipIndex EquipIndex;
    void* spData;
};

// <lambda_e75f3b231a2440cb42b1ad1732580a28>::operator()  // src: PDB 1.10.155
int FUN_140f46a30(const void* pLambda, const EquippedItem* arEquippedItem)
{
    TESObjectWEAP* pWeapon = (TESObjectWEAP*)arEquippedItem->Item.pObject;
    return pWeapon == nullptr
        || (unsigned char)(pWeapon->type - 10) > 1
        || !FUN_140e00a20((void*)DAT_145aa4388, arEquippedItem->EquipIndex);
}
}   // namespace f4m_140f46a30

// @f4 0x140f46ac0
namespace f4m_140f46ac0 {
struct Form_140f46ac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f46ac0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f46ac0** form);

struct Functor_140f46ac0
{
    const uint8_t* formType;
    Collector_140f46ac0** collector;

    uint32_t operator()(Form_140f46ac0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f46ac0(Functor_140f46ac0* self, Form_140f46ac0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f46ac0

// @f4 0x140f46b20
namespace f4m_140f46b20 {
// Visitor: stops (0) at the first entry whose form has the wanted form type, whose state (+0x2cf) is 10 or 11 and
// whose ID (+0x18 of the entry) the manager in DAT_145aa4388 accepts (FUN_140e00a20); otherwise continues (1).
// Real names unknown.

struct Form140f46b20
{
    char unk000[0x1a];
    uint8_t formType;   // 01a
    char unk01b[0x2cf - 0x1b];
    uint8_t state;      // 2cf
};

struct Entry140f46b20
{
    Form140f46b20* form;   // 00
    char unk08[0x18 - 0x08];
    uint32_t id;           // 18
};

struct Manager140f46b20;
extern Manager140f46b20* DAT_145aa4388;
bool FUN_140e00a20(Manager140f46b20* manager, uint32_t id);

struct Visitor140f46b20
{
    uint32_t operator()(const Entry140f46b20& entry) const;

    const uint8_t* formType;   // 00
};

uint32_t Visitor140f46b20::operator()(const Entry140f46b20& entry) const
{
    Form140f46b20* form = entry.form->formType == *formType ? entry.form : 0;
    if (form && (form->state == 10 || form->state == 11) && FUN_140e00a20(DAT_145aa4388, entry.id))
        return 0;
    return 1;
}
}   // namespace f4m_140f46b20

// @f4 0x140f46c40
namespace f4m_140f46c40 {
struct VirtualObject
{
    virtual void unknown000(int value);
};

struct ObjectHolder
{
    VirtualObject* object;
};

void FUN_140f46c40(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
        object->unknown000(1);
    holder->object = NULL;
}
}   // namespace f4m_140f46c40

// @f4 0x140f46c70
namespace f4m_140f46c70 {
// FUN_140f46c70: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46c70 {
public:
    virtual ~Inner_140f46c70();
};

struct Object_140f46c70 {
    Inner_140f46c70* object;  // 00

    void FUN_140f46c70();
};

void Object_140f46c70::FUN_140f46c70()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46c70

// @f4 0x140f46ca0
namespace f4m_140f46ca0 {
// Object owned through a base pointer; deleted through its virtual destructor.
class OwnedObject
{
public:
    virtual ~OwnedObject();
};

// Sole owner of an object.
struct OwnedObjectPtr
{
    OwnedObject* object;

    void FUN_140f46ca0();
};

// Deletes the owned object, if any, and clears the pointer.
void OwnedObjectPtr::FUN_140f46ca0()
{
    if (object)
        delete object;
    object = 0;
}
}   // namespace f4m_140f46ca0

// @f4 0x140f46cd0
namespace f4m_140f46cd0 {
// FUN_140f46cd0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46cd0 {
public:
    virtual ~Inner_140f46cd0();
};

struct Object_140f46cd0 {
    Inner_140f46cd0* object;  // 00

    void FUN_140f46cd0();
};

void Object_140f46cd0::FUN_140f46cd0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46cd0

// @f4 0x140f46d00
namespace f4m_140f46d00 {
// FUN_140f46d00: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d00 {
public:
    virtual ~Inner_140f46d00();
};

struct Object_140f46d00 {
    Inner_140f46d00* object;  // 00

    void FUN_140f46d00();
};

void Object_140f46d00::FUN_140f46d00()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d00

// @f4 0x140f46d30
namespace f4m_140f46d30 {
// FUN_140f46d30: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d30 {
public:
    virtual ~Inner_140f46d30();
};

struct Object_140f46d30 {
    Inner_140f46d30* object;  // 00

    void FUN_140f46d30();
};

void Object_140f46d30::FUN_140f46d30()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d30

// @f4 0x140f46d60
namespace f4m_140f46d60 {
// An object owned through a single pointer and destroyed through its virtual destructor.
class OwnedObject140f46d60
{
public:
    virtual ~OwnedObject140f46d60();
};

// Deletes the owned object, if any, and clears the owning pointer.
void FUN_140f46d60(OwnedObject140f46d60** owner)
{
    if (*owner)
        delete *owner;
    *owner = 0;
}
}   // namespace f4m_140f46d60

// @f4 0x140f46d90
namespace f4m_140f46d90 {
// FUN_140f46d90: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d90 {
public:
    virtual ~Inner_140f46d90();
};

struct Object_140f46d90 {
    Inner_140f46d90* object;  // 00

    void FUN_140f46d90();
};

void Object_140f46d90::FUN_140f46d90()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d90

// @f4 0x140f46dc0
namespace f4m_140f46dc0 {
// FUN_140f46dc0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46dc0 {
public:
    virtual ~Inner_140f46dc0();
};

struct Object_140f46dc0 {
    Inner_140f46dc0* object;  // 00

    void FUN_140f46dc0();
};

void Object_140f46dc0::FUN_140f46dc0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46dc0

// @f4 0x140f46df0
namespace f4m_140f46df0 {
// FUN_140f46df0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46df0 {
public:
    virtual ~Inner_140f46df0();
};

struct Object_140f46df0 {
    Inner_140f46df0* object;  // 00

    void FUN_140f46df0();
};

void Object_140f46df0::FUN_140f46df0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46df0

// @f4 0x140f46e20
namespace f4m_140f46e20 {
// FUN_140f46e20: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e20 {
public:
    virtual ~Inner_140f46e20();
};

struct Object_140f46e20 {
    Inner_140f46e20* object;  // 00

    void FUN_140f46e20();
};

void Object_140f46e20::FUN_140f46e20()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e20

// @f4 0x140f46e50
namespace f4m_140f46e50 {
// FUN_140f46e50: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e50 {
public:
    virtual ~Inner_140f46e50();
};

struct Object_140f46e50 {
    Inner_140f46e50* object;  // 00

    void FUN_140f46e50();
};

void Object_140f46e50::FUN_140f46e50()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e50

// @f4 0x140f46e80
namespace f4m_140f46e80 {
// FUN_140f46e80: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e80 {
public:
    virtual ~Inner_140f46e80();
};

struct Object_140f46e80 {
    Inner_140f46e80* object;  // 00

    void FUN_140f46e80();
};

void Object_140f46e80::FUN_140f46e80()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e80

// @f4 0x140f46eb0
namespace f4m_140f46eb0 {
// FUN_140f46eb0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46eb0 {
public:
    virtual ~Inner_140f46eb0();
};

struct Object_140f46eb0 {
    Inner_140f46eb0* object;  // 00

    void FUN_140f46eb0();
};

void Object_140f46eb0::FUN_140f46eb0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46eb0

// @f4 0x140f46ee0
namespace f4m_140f46ee0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140f46ee0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f46ee0

// @f4 0x140f46f30
namespace f4m_140f46f30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140f46f30(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f46f30

// @f4 0x140f46f80
namespace f4m_140f46f80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140f46f80(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f46f80

// @f4 0x140f46fd0
namespace f4m_140f46fd0 {
// A qword array with its element count.  The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int FUN_140f46fd0(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace f4m_140f46fd0
