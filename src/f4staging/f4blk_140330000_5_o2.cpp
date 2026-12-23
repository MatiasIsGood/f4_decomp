// src/f4staging/f4blk_140330000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <atomic>

// @f4 0x140335060
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140335060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectARMO;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMO, 29>* FUN_140335060(ConcreteFormFactory<TESObjectARMO, 29>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140335060
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403350d0
namespace f4m_1403350d0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c7c1e8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectARMO; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectARMO(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7c1e8;
    FUN_140151c30(29);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403350d0

// @f4 0x140335140
namespace f4m_140335140 {
extern const unsigned char DAT_142c7b788[];
extern void (*DAT_142c7b7b0)(void* thisPtr);
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_140155450(void* pair);                        // BGSTypedFormValuePair::Clear  // src: PDB 1.10.155
extern void FUN_140324160(void* instance);                    // TBO_InstanceData::~TBO_InstanceData  // src: PDB 1.10.155
extern void FUN_141b0f450(void* cbuffer, void* initFence);    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

struct BGSTypedFormValuePair  // src: PDB 1.10.155
{
    void* data;
};

// TESObjectARMO::InstanceData  // src: PDB 1.10.155
struct InstanceData
{
    virtual void slot0();
    virtual void slot1();
    virtual void DeleteKeywordData();        // slot 2
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void DeleteEnchantmentArray();   // slot 8
    virtual void slot9();
    virtual void slot10();
    virtual void DeleteMaterialSwapArray();  // slot 11

    unsigned char gap[0x28];
    BGSTypedFormValuePair pDamageTypesA;     // 0x30
    BGSTypedFormValuePair pActorValuesA;     // 0x38
};

// TESObjectARMO::InstanceData::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_140335140(InstanceData* self, int flags)
{
    *reinterpret_cast<const void**>(self) = DAT_142c7b788;
    DAT_142c7b7b0(self);
    self->DeleteEnchantmentArray();
    self->DeleteMaterialSwapArray();
    self->DeleteKeywordData();
    FUN_140155450(&self->pDamageTypesA);
    FUN_140155450(&self->pActorValuesA);
    FUN_140324160(self);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140335140

// @f4 0x1403351e0
namespace f4m_1403351e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140331950(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403351e0(void* object, uint32_t flags)
{
    FUN_140331950(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403351e0

// @f4 0x140335240
namespace f4m_140335240 {
// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::Add(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace f4m_140335240

// @f4 0x1403352a0
namespace f4m_1403352a0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1403352a0(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1403352a0

// @f4 0x140335310
namespace f4m_140335310 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectARMO_ArmorAddonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
}
}   // namespace f4m_140335310

// @f4 0x140335350
namespace f4m_140335350 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void FUN_1403343d0(void* context, ArgList* args, void* value, bool flag);

void FUN_140335350(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    FUN_1403343d0(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_140335350

// @f4 0x1403353b0
namespace f4m_1403353b0 {
class TESBoundObject;

struct TESObjectARMO
{
    struct InstanceData
    {
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual void vf78();
        virtual void vf80();
        virtual void vf88();
        virtual void PostApplyMods(TESBoundObject const* apObj);
    };
};

namespace BGSMod {
namespace Property {

class Mod
{
public:
    uint64_t Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    int16_t sStep;
};

struct PropertyEntry
{
    void (*pApplyFn)(TESObjectARMO::InstanceData*, Mod const*, TESBoundObject const*, bool);
    uint64_t pad08[5];
};

template <class T>
class BridgeI
{
public:
    virtual ~BridgeI();
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

template <class T>
class Bridge : public BridgeI<T>
{
public:
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

}
}

extern BGSMod::Property::PropertyEntry DAT_1436e42c0[];

// src: PC_PDB_2019 0x1403353b0
void BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods(
    void* apData,
    BGSMod::Property::Mod const* aModA,
    TESBoundObject const* apObj,
    unsigned int auiCount) const
{
    TESObjectARMO::InstanceData* pData = static_cast<TESObjectARMO::InstanceData*>(apData);
    for (unsigned int i = 0; i < auiCount; ++i, ++aModA)
    {
        unsigned int uiTarget = aModA->uiTarget;
        if (uiTarget < 14)
        {
            if (DAT_1436e42c0[uiTarget].pApplyFn)
            {
                DAT_1436e42c0[uiTarget].pApplyFn(pData, aModA, apObj, true);
            }
        }
    }
    if (pData)
    {
        pData->PostApplyMods(apObj);
    }
}
}   // namespace f4m_1403353b0

// @f4 0x140335450
namespace f4m_140335450 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectARMO_ArmorAddonArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140335450

// @f4 0x1403354a0
namespace f4m_1403354a0 {
class MemoryManager;
class TESObjectARMO;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMO* FUN_140331710(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMO* ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2e0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140331710(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403354a0

// @f4 0x140335570
namespace f4m_140335570 {
struct Obj { char m_pad[1]; };
Obj* FUN_140335570(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_140335570

// @f4 0x140335580
namespace f4m_140335580 {
struct FUN_140335580_Item
{
    uint8_t unk00[0x54];
    uint16_t    value; // 0x54
};

// Reasoned: the item's value, or this object's default (0x2a4) without an item.
struct FUN_140335580_Owner
{
    uint16_t FUN_140335580(const FUN_140335580_Item* item) const;

    uint8_t unk000[0x2a4];
    uint16_t    defaultValue; // 0x2a4
};

uint16_t FUN_140335580_Owner::FUN_140335580(const FUN_140335580_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace f4m_140335580

// @f4 0x1403355a0
namespace f4m_1403355a0 {
// The file that owns an armor's description: the file of its template armor when it has one, else its own
// (the last file that changed it).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class TESFile;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);   // src: the shared symbol map; -1 is the last file

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm
{
public:
    TESFile* FUN_1403355a0();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2A0];
    TESObjectARMO* armorTemplate;
};

TESFile* TESObjectARMO::FUN_1403355a0()
{
    if (armorTemplate)
        return armorTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace f4m_1403355a0

// @f4 0x1403355c0
namespace f4m_1403355c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1d);
}
}   // namespace f4m_1403355c0

// @f4 0x1403355d0
namespace f4m_1403355d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403355d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403355d0

// @f4 0x1403355e0
namespace f4m_1403355e0 {
// src: RTTI (TESObjectARMO); its armor-addon array (TESObjectARMO_ArmorAddonArray) sits at +0x2a8
class TESObjectARMO
{
public:
    // src: reasoned name (returns the armor-addon array member).
    BSTArrayBase* GetArmorAddons();

    char unknown[0x2a8];
    BSTArrayBase armorAddons;  // 2a8
};

BSTArrayBase* TESObjectARMO::GetArmorAddons()
{
    return &armorAddons;
}
}   // namespace f4m_1403355e0

// @f4 0x1403355f0
namespace f4m_1403355f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1403355f0

// @f4 0x140335600
namespace f4m_140335600 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140335600(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140335600

// @f4 0x140335610
namespace f4m_140335610 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectARMOFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1);
}
}   // namespace f4m_140335610

// @f4 0x140335620
namespace f4m_140335620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140335620(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140335620

// @f4 0x140335630
namespace f4m_140335630 {
// Returns the element type of this object.
int FUN_140335630(void* self)
{
    return 0xe;
}
}   // namespace f4m_140335630

// @f4 0x140335640
namespace f4m_140335640 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry DAT_1436e42c0[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName_140335640(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335640
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName_140335640(unsigned int auiIndex) const
{
    const PropertyEntry& property = DAT_1436e42c0[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_140335640

// @f4 0x140335680
namespace f4m_140335680 {
extern "C" {
    extern const void* DAT_1436e42d8[];
}

void* FUN_140335680(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e42d8[offset];
}
}   // namespace f4m_140335680

// @f4 0x1403356a0
namespace f4m_1403356a0 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_1403356a0
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_1403356a0
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_1403356a0* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_1403356a0 DAT_1436e42c0[];

// The owner of the lookup (its members are not used here).
struct TableReader_1403356a0
{
	float FUN_1403356a0(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_1403356a0::FUN_1403356a0(uint32_t a_index) const
{
	return DAT_1436e42c0[a_index].GetFloat();
}
}   // namespace f4m_1403356a0

// @f4 0x1403356d0
namespace f4m_1403356d0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e42e8[];

uint8_t FUN_1403356d0(void* object, uint32_t index)
{
    return DAT_1436e42e8[index].unknown000;
}
}   // namespace f4m_1403356d0

// @f4 0x1403356f0
namespace f4m_1403356f0 {
extern uint8_t DAT_1436e42d0[];

uint32_t FUN_1403356f0(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_1436e42d0);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 0xe);

  return 0xffffffff;

}
}   // namespace f4m_1403356f0

// @f4 0x140335760
namespace f4m_140335760 {
extern "C" {
    extern const void* DAT_1436e42d0[];
}

void* FUN_140335760(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e42d0[offset];
}
}   // namespace f4m_140335760

// @f4 0x140335780
namespace f4m_140335780 {
class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry DAT_1436e42c0[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335780
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(DAT_1436e42c0[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140335780

// @f4 0x1403357b0
namespace f4m_1403357b0 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* FUN_1403357b0(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_1403357b0

// @f4 0x1403357e0
namespace f4m_1403357e0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1403357e0

// @f4 0x140335920
namespace f4m_140335920 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140335920(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectARMO_ArmorAddonArray::FUN_140335920(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
    size -= count;
}
}   // namespace f4m_140335920

// @f4 0x1403359c0
namespace f4m_1403359c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1403359c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1403359c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1403359c0

// @f4 0x140335a00
namespace f4m_140335a00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140335a00(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140335a00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140335a00

// @f4 0x140335a50
namespace f4m_140335a50 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335a50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140335a50(PointerArray_140335a50* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140335a50

// @f4 0x140335ae0
namespace f4m_140335ae0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335ae0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140335ae0(PointerArray_140335ae0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140335ae0

// @f4 0x140335c80
namespace f4m_140335c80 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140335c80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140335c80

// @f4 0x140335cd0
namespace f4m_140335cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140335cd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140335cd0

// @f4 0x140335d20
namespace f4m_140335d20 {
struct Object;
struct Owner;
Owner* FUN_140337230(Object* object);
void FUN_140338570(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140335d20(Object* object)
{
    FUN_140338570(FUN_140337230(object), object);
}
}   // namespace f4m_140335d20

// @f4 0x140335d50
namespace f4m_140335d50 {
struct Object;
struct Owner;
Owner* FUN_140337230(Object* object);
void FUN_1403389b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140335d50(Object* object)
{
    FUN_1403389b0(FUN_140337230(object), object);
}
}   // namespace f4m_140335d50

// @f4 0x140335d80
namespace f4m_140335d80 {
struct Cls_140335d80 {
    uint8_t unk00;
    uint8_t unk01[7];
    uint64_t unk08;
    uint8_t unk10[8];
};

struct Reader_140335d80 {
    uint8_t unk00[0x10];
    uint8_t* pos;
    uint16_t unk18;
};

extern "C" void FUN_140335d80(Cls_140335d80* self, Reader_140335d80* reader)
{
    uint32_t local = 0;
    uint8_t* p = reader->pos;
    uint8_t b0 = *p;
    self->unk00 = b0;
    ++reader->pos;

    uint8_t* q = reader->pos;
    uint8_t b1 = *q;
    ++q;
    reader->pos = q;
    ++q;
    *reinterpret_cast<uint8_t*>(&local) = b1;
    uint8_t b2 = *(q - 1);
    reader->pos = q;
    ++q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 1) = b2;
    uint8_t b3 = *(q - 1);
    reader->pos = q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 2) = b3;
    uint8_t b4 = *q;
    ++q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 3) = b4;
    reader->pos = q;

    if (reader->unk18 >= 0x81) {
        uint8_t* r = reader->pos;
        self->unk10[0] = *r;
        ++reader->pos;
        uint8_t* r1 = reader->pos;
        self->unk10[1] = *r1;
        ++reader->pos;
        uint8_t* r2 = reader->pos;
        self->unk10[2] = *r2;
        ++reader->pos;
        uint8_t* r3 = reader->pos;
        self->unk10[3] = *r3;
        ++reader->pos;
        uint8_t* r4 = reader->pos;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk10[4] = *r4;
        ++reader->pos;
        uint8_t* r5 = reader->pos;
        self->unk10[5] = *r5;
        ++reader->pos;
        uint8_t* r6 = reader->pos;
        self->unk10[6] = *r6;
        ++reader->pos;
        uint8_t* r7 = reader->pos;
        self->unk10[7] = *r7;
        ++reader->pos;
    }

    uint8_t flags = self->unk00;
    if ((flags & 4) != 0 || (flags & 1) != 0 || (flags & 0x10) != 0) {
        self->unk08 = local;
    }
}
}   // namespace f4m_140335d80

// @f4 0x140335e80
namespace f4m_140335e80 {
extern void* DAT_142c4c1b8[];
extern void* DAT_142c7c428[];
extern void* DAT_142c7c768[];
extern void* DAT_142c7c7b8[];
extern void* DAT_142c7c818[];
extern void* DAT_142c7c878[];
extern void* DAT_142c7c8b8[];
extern void* DAT_142c7c8f8[];
extern void* DAT_142c7c938[];
extern void* DAT_142c7c978[];
extern void* DAT_142c7c9b8[];
extern void* DAT_142c7c9f8[];
extern void* DAT_142c7ca40[];
extern void* DAT_142c7ca68[];

// Embedded components; each is set up by its own out-of-line routine.
struct Part1401b2cf0 { void* field00; void FUN_1401b2cf0(); };
struct Part140052c50 {
    void* field00; void* field08; void* field10; void* field18;
    void* field20; void* field28; void* field30; void* field38;
    void FUN_140052c50();
};
struct Part14015aed0 { void* field00; void* field08; void FUN_14015aed0(); };
struct Part140169a30 { void* field00; void* field08; void FUN_140169a30(); };
struct Part14016a1e0 { void* field00; void* field08; void FUN_14016a1e0(); };
struct Part14014fa00 { void* field00; void* field08; void* field10; void FUN_14014fa00(); };
struct Part140139560 { void* field00; void* field08; void FUN_140139560(); };
struct Part140142540 { void* field00; void* field08; void* field10; void FUN_140142540(); };
struct Part140146df0 { void* field00; void* field08; void* field10; void FUN_140146df0(); };
struct Part140140f00 { void* field00; void* field08; void* field10; void* field18; void FUN_140140f00(); };
struct Part140049b10 { void* field00; void* field08; void FUN_140049b10(); };

// Three pointers at 0x170 that start out empty.
struct Values170 {
    void* value00;
    void* value08;
    void* value10;
    void Clear() { value00 = 0; value08 = 0; value10 = 0; }
};

struct Form {
    void* vtable;                 // 0x00
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned short unk18;
    unsigned char type;           // 0x1a
    unsigned char unk1b;
    unsigned unk1c;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    void* vt068;                  // 0x68
    Part1401b2cf0 part70;
    Part140052c50 part78;
    Part14015aed0 partb8;
    Part140169a30 partc8;
    Part14016a1e0 partd8;
    Part14014fa00 parte8;
    Part140139560 part100;
    Part140142540 part110;
    Part140146df0 part128;
    Part140140f00 part140;
    Part140049b10 part160;
    Values170 values170;          // 0x170
    void* value188;               // 0x188
    Part14014fa00 part190;        // 0x190

    void FUN_140324310();
    void FUN_140152130();
    Form* FUN_140335e80();
};

// Builds a form of type 0x1e: base setup, the embedded components, then the final vtables.
Form* Form::FUN_140335e80()
{
    FUN_140324310();
    vt068 = DAT_142c4c1b8;
    part70.FUN_1401b2cf0();
    part78.FUN_140052c50();
    partb8.FUN_14015aed0();
    partc8.FUN_140169a30();
    partd8.FUN_14016a1e0();
    parte8.FUN_14014fa00();
    part100.FUN_140139560();
    part110.FUN_140142540();
    part128.FUN_140146df0();
    part140.FUN_140140f00();
    part160.FUN_140049b10();

    vtable = DAT_142c7c428;
    vt068 = DAT_142c7c768;
    part78.field00 = DAT_142c7c7b8;
    partb8.field00 = DAT_142c7c818;
    partc8.field00 = DAT_142c7c878;
    partd8.field00 = DAT_142c7c8b8;
    parte8.field00 = DAT_142c7c8f8;
    part100.field00 = DAT_142c7c938;
    part110.field00 = DAT_142c7c978;
    part128.field00 = DAT_142c7c9b8;
    part140.field00 = DAT_142c7c9f8;
    part140.field08 = DAT_142c7ca40;
    part160.field00 = DAT_142c7ca68;

    part190.FUN_14014fa00();
    type = 0x1e;
    values170.Clear();
    value188 = 0;
    FUN_140152130();
    return this;
}
}   // namespace f4m_140335e80
