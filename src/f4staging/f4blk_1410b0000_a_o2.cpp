// src/f4staging/f4blk_1410b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1410ba040
namespace f4m_1410ba040 {
// A typed value read back by FUN_1410b7a30: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void FUN_1410b7a30(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba040
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		FUN_1410b7a30(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float FUN_1410ba040(ValueHolder_1410ba040** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba040

// @f4 0x1410ba260
namespace f4m_1410ba260 {
class TBO_InstanceData;

class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        bool IsFlag23Set() const { return (flags >> 23) & 1; }

        char pad000[0x110];
        uint32_t flags;  // 110
        char pad114[0x137 - 0x114];
        uint8_t type;  // 137
    };

    char pad01B[0x198 - 0x1B];
    InstanceData weaponData;  // 198
};

class BGSObjectInstance
{
public:
    TESForm* object;                 // 00
    TBO_InstanceData* instanceData;  // 08
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& instance);
};

bool FUN_1410ba260(void* owner, const BGSObjectInstance& instance)
{
    if (CombatUtilities::IsOffensiveItem(instance)) {
        TESForm* object = instance.object;
        if (object->formType == 0x2B) {
            TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(object);
            uint8_t type = weapon->weaponData.type;
            if (type == 10 || type == 11) {
                return false;
            }
            bool flagSet =
                instance.instanceData
                    ? reinterpret_cast<const TESObjectWEAP::InstanceData*>(instance.instanceData)->IsFlag23Set()
                    : weapon->weaponData.IsFlag23Set();
            if (flagSet) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1410ba260

// @f4 0x1410ba2d0
namespace f4m_1410ba2d0 {
struct Flags_1410ba2d0
{
	uint32_t low : 23;
	uint32_t bit23 : 1;
	uint32_t high : 8;
};

struct Base_1410ba2d0
{
	char pad00[0x1a];
	uint8_t type;			// 0x1a
};

struct Form_1410ba2d0 : Base_1410ba2d0
{
	char pad1b[0x2a8 - 0x1b];
	uint32_t flags;			// 0x2a8
	char pad2ac[0x2cf - 0x2ac];
	uint8_t kind;			// 0x2cf
};

struct Other_1410ba2d0
{
	char pad00[0x110];
	uint32_t flags;			// 0x110
};

struct Ref_1410ba2d0
{
	Form_1410ba2d0* form;	// 0x00
	Other_1410ba2d0* other;	// 0x08

	bool FUN_1410b8170();
	bool FUN_1410ba2d0();
};

static inline bool Flag_1410ba2d0(uint32_t flags)
{
	return (flags >> 23) & 1;
}

bool Ref_1410ba2d0::FUN_1410ba2d0()
{
	if (FUN_1410b8170())
	{
		Form_1410ba2d0* f = form;
		if (f->type != 0x2b || ((uint8_t)(f->kind - 10) > 1 && !(other ? Flag_1410ba2d0(other->flags) : Flag_1410ba2d0(f->flags))))
			return true;
	}
	return false;
}
}   // namespace f4m_1410ba2d0

// @f4 0x1410ba350
namespace f4m_1410ba350 {
// A typed value read back by FUN_1410b7a30: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void FUN_1410b7a30(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba350
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		FUN_1410b7a30(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float FUN_1410ba350(ValueHolder_1410ba350** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba350

// @f4 0x1410ba610
namespace f4m_1410ba610 {
struct ItemForm;

struct ItemFormDispatch
{
    void* formMethods[46];
    bool (*isUsable)(ItemForm* form);
};

struct ItemForm
{
    ItemFormDispatch* dispatch;
    uint64_t formFlags;
    uint32_t formId;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct ValuedItem : ItemForm
{
    uint8_t itemData[0x90];
    int32_t value;
};

struct LinkedItem : ItemForm
{
    uint8_t itemData[0xb0];
    ValuedItem* item;
    uint8_t itemProperties[0x1f7];
    uint8_t itemClass;
};

struct ItemVariant
{
    ValuedItem* item;
    void* conditions;
    uint64_t flags;
};

struct VariantItem : ItemForm
{
    uint8_t itemData[0x50];
    ItemVariant variants[3];
};

int32_t FUN_1405589d0(VariantItem* form);

struct ItemFilter
{
    bool FUN_1410ba610(ItemForm* const& candidate);
};

__forceinline bool HasValue(ItemForm* form)
{
    int type = form->type;
    switch (type)
    {
    case 0x18:
    case 0x19:
    case 0x1a:
        return static_cast<ValuedItem*>(form)->value > 0;

    case 0x2b:
    {
        LinkedItem* linked = static_cast<LinkedItem*>(form);
        if (linked->itemClass != 8)
            return true;
        if (!linked->item)
            return false;
        if (linked->item->value > 0)
            return true;
        return false;
    }

    case 0x2c:
        return true;

    case 0x7b:
    {
        VariantItem* variant = static_cast<VariantItem*>(form);
        ValuedItem* item = variant->variants[FUN_1405589d0(variant)].item;
        if (!item)
            return false;
        return item->value > 0;
    }
    }
    return false;
}

bool ItemFilter::FUN_1410ba610(ItemForm* const& candidate)
{
    if (!candidate->dispatch->isUsable(candidate))
        return false;
    if (!HasValue(candidate))
        return false;
    return true;
}
}   // namespace f4m_1410ba610

// @f4 0x1410ba6e0
namespace f4m_1410ba6e0 {
// A typed value read back by FUN_1410b7a30: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void FUN_1410b7a30(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410ba6e0
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		FUN_1410b7a30(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float FUN_1410ba6e0(ValueHolder_1410ba6e0** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410ba6e0

// @f4 0x1410ba990
namespace f4m_1410ba990 {
// addr: 0x1410ba990
// src: public symbol name, PC_PDB_2019 0x1410ba990
// CombatUtilities.cpp, lambda over the equipped items: operator()(arEquippedItem)

class Actor;
class TESForm;
class BGSObjectInstance;

// CombatRange
struct CombatRange_1410ba990
{
    float fMin;
    float fMax;
};

// CombatUtilities::IsOffensiveItem
bool FUN_1410b8170(const BGSObjectInstance& arItem);
// CombatUtilities::CalculateItemRanges
void FUN_1410b7a30(Actor* apActor, const BGSObjectInstance& arItem, CombatRange_1410ba990& arRange, TESForm* apAmmo);

extern float DAT_142c48d68;

// Captures of the lambda, both by reference.
struct Lambda_1410ba990
{
    Actor** ppActor;
    float* pfMinRange;

    static float GetMaxItemRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange_1410ba990 range = { 0.0f, 0.0f };
        FUN_1410b7a30(apActor, arItem, range, 0);
        return range.fMax;
    }

    int FUN_1410ba990(const BGSObjectInstance& arEquippedItem);
};

int Lambda_1410ba990::FUN_1410ba990(const BGSObjectInstance& arEquippedItem)
{
    float fRange;
    if (FUN_1410b8170(arEquippedItem)) {
        fRange = GetMaxItemRange(*ppActor, arEquippedItem);
    } else {
        fRange = DAT_142c48d68;
    }
    float* pfMin = pfMinRange;
    *pfMin = !(*pfMin >= fRange) ? *pfMin : fRange;
    return 1;
}
}   // namespace f4m_1410ba990

// @f4 0x1410baa30
namespace f4m_1410baa30 {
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
bool FUN_1410baa30(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410baa30

// @f4 0x1410baab0
namespace f4m_1410baab0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410baab0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410baab0

// @f4 0x1410bab30
namespace f4m_1410bab30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410bab30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bab30

// @f4 0x1410babc0
namespace f4m_1410babc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410babc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410babc0

// @f4 0x1410bac10
namespace f4m_1410bac10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410bac10(ManagedObject* const& object)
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
}   // namespace f4m_1410bac10

// @f4 0x1410bac90
namespace f4m_1410bac90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410bac90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410bac90

// @f4 0x1410bacb0
namespace f4m_1410bacb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410bacb0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410bacb0

// @f4 0x1410bad00
namespace f4m_1410bad00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410bad00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410bad00

// @f4 0x1410bad50
namespace f4m_1410bad50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410bad50(ManagedObject* const& object)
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
}   // namespace f4m_1410bad50

// @f4 0x1410bae10
namespace f4m_1410bae10 {
struct EntryFilter1410bae10 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1410bae10(const EntryFilter1410bae10* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1410bae10

// @f4 0x1410bae50
namespace f4m_1410bae50 {
void FUN_1400115b0(void* apArg1);

int FUN_1410bae50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1410bae50

// @f4 0x1410baf70
namespace f4m_1410baf70 {
// addr: 0x1410baf70
// src: PC_PDB_2019 0x1410baf70
// src: public symbol name, PC_PDB_2019 0x1410baf70
// src: reasoned from the code, the element stride and the capture layout

// One element of the avoid node array (20 bytes).
struct AvoidNode_1410baf70 { char data[0x14]; };

// The array iterates through a small iterator that wraps the element pointer.
struct AvoidNodeArray_1410baf70 {
    AvoidNode_1410baf70* pData;
    unsigned long long uiCapacity;
    unsigned int uiSize;

    struct Iterator_1410baf70 {
        const AvoidNode_1410baf70* p;
        Iterator_1410baf70(const AvoidNode_1410baf70* a) : p(a) {}
        const AvoidNode_1410baf70& operator*() const { return *p; }
        Iterator_1410baf70& operator++() { ++p; return *this; }
        bool operator!=(const Iterator_1410baf70& o) const { return p != o.p; }
    };

    Iterator_1410baf70 begin() const
    {
        const AvoidNode_1410baf70* p = 0;
        if (uiSize) p = pData;
        return Iterator_1410baf70(p);
    }
    Iterator_1410baf70 end() const
    {
        const AvoidNode_1410baf70* p = 0;
        if (uiSize) p = pData + uiSize;
        return Iterator_1410baf70(p);
    }
};

// The captured context, an 8-byte value passed by value.
struct Context_1410baf70 { void* p; };

int FUN_1410b9710(Context_1410baf70 aContext, const AvoidNode_1410baf70* apNode);

// <lambda_89419d5786a1edd332e79ab979e6da1c>: captures the result by pointer and the context by value.
struct Lambda_1410baf70 {
    int* pResult;
    Context_1410baf70 context;
    int FUN_1410baf70(void* __formal, const AvoidNodeArray_1410baf70* apAvoidNodeArray) const;
};

int Lambda_1410baf70::FUN_1410baf70(void* __formal, const AvoidNodeArray_1410baf70* apAvoidNodeArray) const
{
    Context_1410baf70 c = context;
    int result = 1;
    for (const AvoidNode_1410baf70& node : *apAvoidNodeArray) {
        result = FUN_1410b9710(c, &node);
        if (result != 1) break;
    }
    *pResult = result;
    return *pResult;
}
}   // namespace f4m_1410baf70
