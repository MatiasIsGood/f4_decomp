// src/f4staging/f4blk_140130000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x14013f040
namespace f4m_14013f040 {
struct MemoryManager;
struct OwnedRecord;

struct RecordOwner
{
    const void* dispatch;
    OwnedRecord* record;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140139450(OwnedRecord* record);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeRecordMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

void FUN_14013f040(RecordOwner* owner)
{
    OwnedRecord* record = owner->record;
    if (record)
    {
        FUN_140139450(record);
        FreeRecordMemory(record);
    }
    owner->record = 0;
}
}   // namespace f4m_14013f040

// @f4 0x14013f0e0
namespace f4m_14013f0e0 {
struct Key {
    uint32_t id;
    Key(const Key& other) : id(other.id) {}
};

struct Node {
    Node* next;
    Key key;
    uint32_t value;
};

struct HashMapBase {
    virtual void Vfunc0();
    virtual uint32_t Hash(Key key);
    virtual bool Equals(Key a, Key b);
    virtual void ConstructNode(Node* node, Key key, uint32_t value);
    virtual void Vfunc4();
    virtual Node* AllocateNode();

    void Insert(const Key* key, uint32_t value);

    char pad[8];
    Node** buckets;
    uint32_t count;
};

void HashMapBase::Insert(const Key* key, uint32_t value)
{
    uint32_t hash = Hash(*key);
    Node* node = buckets[hash];
    while (node) {
        if (Equals(*key, node->key)) {
            node->value = value;
            return;
        }
        node = node->next;
    }
    Node* fresh = AllocateNode();
    ConstructNode(fresh, *key, value);
    fresh->next = buckets[hash];
    buckets[hash] = fresh;
    ++count;
}
}   // namespace f4m_14013f0e0

// @f4 0x14013f240
namespace f4m_14013f240 {
// A 32-bit id (copied by its own constructor).
struct FUN_14013f240_Id
{
    FUN_14013f240_Id& operator=(const FUN_14013f240_Id& o) { value = o.value; return *this; }
    uint32_t value;
};

struct FUN_14013f240_Pair
{
    uint64_t unk00;
    FUN_14013f240_Id first; // 0x08
    uint32_t second; // 0x0c
};

// Reasoned: a setter that does not use its own state.
struct FUN_14013f240_Writer
{
    void FUN_14013f240(FUN_14013f240_Pair* pair, const FUN_14013f240_Id& first, uint32_t second);
};

void FUN_14013f240_Writer::FUN_14013f240(FUN_14013f240_Pair* pair, const FUN_14013f240_Id& first, uint32_t second)
{
    pair->first = first;
    pair->second = second;
}
}   // namespace f4m_14013f240

// @f4 0x14013f250
namespace f4m_14013f250 {
struct Object;

struct Object
{
    uint8_t pad0[0x5b0];
    unsigned char m8; // +0x8
};

void FUN_1402f7c20(void*);

void FUN_14013f250(Object* apArg1)
{
    FUN_1402f7c20(&apArg1->m8);
}
}   // namespace f4m_14013f250

// @f4 0x14013f260
#pragma push_macro("NDEBUG")
namespace f4m_14013f260 {
#define NDEBUG

extern const __m128 DAT_142c48f50; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    explicit NiMatrix3(const DirectX::XMMATRIX& input)
    {
        _mm_store_ps(m_pEntry[0].m_pt, input.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, input.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, input.r[2]);
    }
    NiMatrix3 Transpose() const;
};

// src: PC_PDB_2019 0x14013f260
NiMatrix3 NiMatrix3::Transpose() const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DAT_142c48f50;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    return NiMatrix3(DirectX::XMMATRIX(
        _mm_shuffle_ps(lowXY, lowZW, 0x88),
        _mm_shuffle_ps(lowXY, lowZW, 0xdd),
        _mm_shuffle_ps(highXY, highZW, 0x88),
        identity));
}
}   // namespace f4m_14013f260
#pragma pop_macro("NDEBUG")

// @f4 0x14013f2c0
namespace f4m_14013f2c0 {
extern const __m128 DAT_142c48f50; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    NiMatrix3& Transpose(NiMatrix3& arTrans) const;
};

// src: PC_PDB_2019 0x14013f2c0
NiMatrix3& NiMatrix3::Transpose(NiMatrix3& arTrans) const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DAT_142c48f50;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    _mm_store_ps(arTrans.m_pEntry[0].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0x88));
    _mm_store_ps(arTrans.m_pEntry[1].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0xdd));
    _mm_store_ps(arTrans.m_pEntry[2].m_pt, _mm_shuffle_ps(highXY, highZW, 0x88));
    return arTrans;
}
}   // namespace f4m_14013f2c0

// @f4 0x14013f3b0
namespace f4m_14013f3b0 {
extern void* DAT_142c58068[];

void** FUN_14013f3b0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c58068;
	return apThis;
}
}   // namespace f4m_14013f3b0

// @f4 0x14013f3d0
namespace f4m_14013f3d0 {
struct Self14013f3d0 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void FUN_14013f3d0(Self14013f3d0* self)
{
    self->field08 = 0;
}
}   // namespace f4m_14013f3d0

// @f4 0x14013f3e0
namespace f4m_14013f3e0 {
// Does nothing (an empty override or callback).
void FUN_14013f3e0()
{
}
}   // namespace f4m_14013f3e0

// @f4 0x14013f3f0
namespace f4m_14013f3f0 {
extern "C" void* FUN_140153690(void* self, int index);
extern "C" void FUN_1401549f0(uint32_t* index, void* file);
extern "C" void* FUN_140152c90(uint32_t index);

struct Cls_14013f3f0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_14013f3f0(Cls_14013f3f0* self, void* arg)
{
    if (self->unk08 == nullptr || arg == nullptr) {
        return;
    }
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    void* file = FUN_140153690(arg, -1);
    FUN_1401549f0(&index, file);
    void* result = FUN_140152c90(index);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x7c) {
        self->unk08 = result;
        return;
    }
    self->unk08 = nullptr;
}
}   // namespace f4m_14013f3f0

// @f4 0x14013f460
namespace f4m_14013f460 {
// Copies the equip slot of another equip-type component, when the other component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSEquipSlot;
class TBO_InstanceData;

// src: RTTI (BGSEquipType); its slots and field after CommonLibF4 FormComponents.h.
class BGSEquipType : public BaseFormComponent
{
public:
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* data) const;   // slot 07
    virtual void SetEquipSlot(BGSEquipSlot* slot);                             // slot 08

    void FUN_14013f460(BaseFormComponent* copy);

    BGSEquipSlot* equipSlot;
};

void BGSEquipType::FUN_14013f460(BaseFormComponent* copy)
{
    BGSEquipType* type = dynamic_cast<BGSEquipType*>(copy);
    if (type)
        SetEquipSlot(type->GetEquipSlot(0));
}
}   // namespace f4m_14013f460

// @f4 0x14013f4c0
namespace f4m_14013f4c0 {
struct Form_14013f4c0 {
    char unk00[0x1a];
    unsigned char formType;
};

extern "C" {
    bool FUN_140154ee0(Form_14013f4c0* f);
}

// src: PC_PDB_2019 0x14013f4c0
void* fn_14013f4c0(Form_14013f4c0* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x30:
            res = (char*)f + 0x148;
            break;
        case 0x21:
            res = (char*)f + 0x130;
            break;
        case 0x2b:
            res = (char*)f + 0xf0;
            break;
        case 0x1d:
            res = (char*)f + 0x1d0;
            break;
        case 0x22:
            res = (char*)f + 0x100;
            break;
        case 0x7b:
            res = (char*)f + 0x40;
            break;
        default:
            if (FUN_140154ee0(f)) {
                res = (char*)f + 0xd0;
            }
            break;
        }
    }
    return res;
}
}   // namespace f4m_14013f4c0

// @f4 0x14013f630
namespace f4m_14013f630 {
// FUN_14013f630  // src: PDB 1.10.155 (BGSEquipType::GetEquipSlotForForm)
class TESForm;

class BGSEquipType {
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* form);

    virtual void   vn0() = 0;
    virtual void   vn1() = 0;
    virtual void   vn2() = 0;
    virtual void   vn3() = 0;
    virtual void   vn4() = 0;
    virtual void   vn5() = 0;
    virtual void   vn6() = 0;
    virtual void*  GetEquipSlot(TESForm* form) = 0;   // vtable slot 7, +0x38
};

void* FUN_14013f630(TESForm* form, TESForm* target)
{
    void* result = 0;
    BGSEquipType* equipType = BGSEquipType::GetFormAsEquipType(form);
    if (equipType)
        result = equipType->GetEquipSlot(target);
    return result;
}
}   // namespace f4m_14013f630

// @f4 0x14013f670
namespace f4m_14013f670 {
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

struct BGSObjectInstance
{
    TESForm* pObject;               // 0x00
    TBO_InstanceData* spInstanceData;   // 0x08
};

class BGSEquipType
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const BGSEquipSlot* GetEquipSlotFromInstance(TBO_InstanceData* instance);   // 0x38

    static BGSEquipType* GetFormAsEquipType(TESForm* form);
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arObject);
};

// src: PC_PDB_2019 0x14013f670
const BGSEquipSlot* BGSEquipType::GetEquipSlot(const BGSObjectInstance& arObject)
{
    TBO_InstanceData* instance = arObject.spInstanceData;
    const BGSEquipSlot* result = 0;
    if (BGSEquipType* type = GetFormAsEquipType(arObject.pObject))
        result = type->GetEquipSlotFromInstance(instance);
    return result;
}
}   // namespace f4m_14013f670

// @f4 0x14013f6b0
namespace f4m_14013f6b0 {
struct Node_14013f6b0;

struct Owner_14013f6b0
{
    void* unk00;
    Node_14013f6b0* unk08;
};

struct Node_14013f6b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38(void* arg);
};

void* FUN_14013f4c0(void* owner);
void* FUN_1405643b0(void* target, uint32_t value);

void* FUN_14013f6b0(Owner_14013f6b0* owner, uint32_t value)
{
    void* arg = owner->unk08;
    Node_14013f6b0* node = (Node_14013f6b0*)FUN_14013f4c0(owner->unk00);
    if (node)
    {
        void* target = node->unk38(arg);
        if (target)
            return FUN_1405643b0(target, value);
    }
    return 0;
}
}   // namespace f4m_14013f6b0

// @f4 0x14013f710
namespace f4m_14013f710 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t FUN_14013f4c0(uint64_t);
extern uint64_t FUN_1405642f0(uint64_t, uint64_t);

uint64_t FUN_14013f710(uint64_t *argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value3 = argument1[1];
  value1 = (int64_t *)FUN_14013f4c0((uint64_t)(*argument1));
  if (value1 != (int64_t *)0x0) {
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x38)))((uint64_t)(value1), (uint64_t)(value3));
    if ((value2 != 0) && (value2 != argument2)) {
      value3 = FUN_1405642f0((uint64_t)(value2), (uint64_t)(argument2));
      return value3;
    }
  }
  return 0;
}
}   // namespace f4m_14013f710

// @f4 0x14013f770
namespace f4m_14013f770 {
class BaseFormComponent_13f770
{
public:
    virtual ~BaseFormComponent_13f770();
};

enum ENUM_FORM_ID
{
    FORM_ID_ARMO = 0x1D,
    FORM_ID_LIGH = 0x22,
    FORM_ID_WEAP = 0x2B
};

class TESForm : public BaseFormComponent_13f770
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    uint64_t sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t pad20[0x2cf - 0x20];
    int8_t eWeaponType;
};

class BGSEquipSlot;

class BGSEquipType : public BaseFormComponent_13f770
{
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
    static short GetEquipTypeID(TESForm* apForm);

    BGSEquipSlot* pEquipSlot;
};

namespace TESFormUtils
{
    bool IsSpellForm(TESForm* apForm);
}

// src: PC_PDB_2019 0x14013f770
short BGSEquipType::GetEquipTypeID(TESForm* apForm)
{
    short result = 0;
    BGSEquipType* equipType = GetFormAsEquipType(apForm);
    if (apForm && equipType)
    {
        switch (apForm->GetFormType())
        {
        case FORM_ID_WEAP:
            result = ((TESObjectWEAP*)apForm)->eWeaponType;
            break;
        case FORM_ID_ARMO:
            result = 25;
            break;
        case FORM_ID_LIGH:
            result = 26;
            break;
        default:
            if (TESFormUtils::IsSpellForm(apForm))
            {
                result = 24;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14013f770

// @f4 0x14013f8d0
namespace f4m_14013f8d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013f8d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013f8d0

// @f4 0x14013f950
namespace f4m_14013f950 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013f950(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013f950

// @f4 0x14013f9e0
namespace f4m_14013f9e0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14013f9e0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14013f9e0

// @f4 0x14013fa00
namespace f4m_14013fa00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14013fa00(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14013fa00

// @f4 0x14013fa30
namespace f4m_14013fa30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013fa30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14013fa30

// @f4 0x14013fa80
namespace f4m_14013fa80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013fa80(ManagedObject* const& object)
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
}   // namespace f4m_14013fa80

// @f4 0x14013fb80
namespace f4m_14013fb80 {
struct Entry;

// Pair of values handed to every visit.
struct VisitArguments
{
    void* first;
    void* second;
};

int FUN_14013fc00(Entry* entry, void* first, void* second);

// BSTArray<Entry*>.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry** begin() const { return size == 0 ? 0 : static_cast<Entry**>(data); }
    Entry** end() const { return size == 0 ? 0 : static_cast<Entry**>(data) + size; }

    int FUN_14013fb80(const VisitArguments& arguments);
};

// Visits every entry; stops and returns the first result other than 1.
int EntryArray::FUN_14013fb80(const VisitArguments& arguments)
{
    Entry** it = begin();
    Entry** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_14013fc00(*it, arguments.first, arguments.second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14013fb80

// @f4 0x14013fc00
namespace f4m_14013fc00 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_14013fc00(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14013fc00(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14013fc00

// @f4 0x14013fcd0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_14013fcd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_14013fcd0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14013fcd0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x14013fdb0
namespace f4m_14013fdb0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14013fdb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013fdb0

// @f4 0x14013fe00
namespace f4m_14013fe00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14013fe00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14013fe00

// @f4 0x14013fe50
namespace f4m_14013fe50 {
// Constructs an empty idle collection.
// Written after the matched Skyrim SE source of the same constructor (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;
class TESIdleForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSIdleCollection), members after CommonLibF4 FormComponents.h
class BGSIdleCollection : public BaseFormComponent
{
public:
    BGSIdleCollection();

    void InitializeDataComponent();
    void ClearDataComponent();

    int8_t idleFlags;             // 08
    int8_t idleCount;             // 09
    TESIdleForm** idleArray;      // 10
    float timerCheckForIdle;      // 18
};

BGSIdleCollection::BGSIdleCollection() :
    idleFlags(0),
    idleCount(0),
    idleArray(NULL),
    timerCheckForIdle(0.0f)
{
}
}   // namespace f4m_14013fe50

// @f4 0x14013fe80
namespace f4m_14013fe80 {
// BGSIdleCollection destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSIdleCollection;

void FUN_14013fed0(BGSIdleCollection* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSIdleCollection : BaseFormComponent
{
    ~BGSIdleCollection();
};

BGSIdleCollection::~BGSIdleCollection()
{
    FUN_14013fed0(this);
}
}   // namespace f4m_14013fe80

// @f4 0x14013feb0
namespace f4m_14013feb0 {
// BGSIdleCollection virtual slot 2: resets the collection to empty. // src: RTTI

struct BGSIdleCollection {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();

    unsigned short unk08 : 8;
    unsigned short unk09 : 8;
    void* entries;
    unsigned int extra;
};

void BGSIdleCollection::Unk10()
{
    unk08 = 0;
    unk09 = 0;
    entries = 0;
    extra = 0;
}
}   // namespace f4m_14013feb0
