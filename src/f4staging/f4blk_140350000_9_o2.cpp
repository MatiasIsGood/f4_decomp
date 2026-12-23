// src/f4staging/f4blk_140350000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include <type_traits>

// @f4 0x140359040
namespace f4m_140359040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponFiredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponFiredEvent*));
}
}   // namespace f4m_140359040

// @f4 0x140359080
namespace f4m_140359080 {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectWEAPPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectWEAP*));
}
}   // namespace f4m_140359080

// @f4 0x1403590c0
namespace f4m_1403590c0 {
struct NiPointerProjectile;  // NiPointer<Projectile>
class ScrapHeap;

// BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>
struct NiPointerProjectileArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerProjectileArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Projectile>) */);
}
}   // namespace f4m_1403590c0

// @f4 0x140359100
namespace f4m_140359100 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_140359100(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140359100

// @f4 0x140359150
namespace f4m_140359150 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140359150(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140359150

// @f4 0x1403591a0
namespace f4m_1403591a0 {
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

extern "C" void FUN_140355ed0(void* context, ArgList* args, void* value, bool flag);

void FUN_1403591a0(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    FUN_140355ed0(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1403591a0

// @f4 0x140359200
namespace f4m_140359200 {
extern "C" unsigned char DAT_1436e64c0[];

typedef void(__fastcall* SetFunc)(void*, const void*, const void*, unsigned char);

// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods  // src: PDB 1.10.155
void FUN_140359200(void* apThis, void* apData, const char* apMods,
                   const void* apObj, unsigned int auiCount)
{
    unsigned int count = auiCount;
    const void* obj = apObj;
    if (count != 0)
    {
        for (__int64 i = count; i != 0; --i)
        {
            unsigned int target = *(const unsigned int*)(apMods + 8);
            target &= 0x7ff;
            if (target < 0x5f)
            {
                unsigned __int64 index = (unsigned __int64)target * 6;
                SetFunc setter = ((SetFunc*)DAT_1436e64c0)[index];
                if (setter != nullptr)
                    setter(apData, apMods, obj, 1);
            }
            apMods += 16;
        }
    }
    if (apData != nullptr)
    {
        void** vtable = *(void***)apData;
        ((void(__fastcall*)(void*, const void*))vtable[0x12])(apData, obj);
    }
}
}   // namespace f4m_140359200

// @f4 0x1403592b0
namespace f4m_1403592b0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponFiredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403592b0

// @f4 0x1403592e0
namespace f4m_1403592e0 {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void FUN_141b114b0(ItemContainer* container);

void FUN_1403592e0(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            FUN_141b114b0(container);
        }
        container->count = 0;
    }
}
}   // namespace f4m_1403592e0

// @f4 0x140359370
namespace f4m_140359370 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void FUN_141b114b0(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void FUN_140359370(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            FUN_141b114b0(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_140359370

// @f4 0x1403593d0
namespace f4m_1403593d0 {
class MemoryManager;
class TESObjectWEAP;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectWEAP* FUN_14034aec0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectWEAP* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectWEAP* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x300;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14034aec0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403593d0

// @f4 0x140359420
namespace f4m_140359420 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140359420(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140359420

// @f4 0x140359480
namespace f4m_140359480 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void FUN_140359480(uint32_t startIdx, uint32_t count);
};

void Container::FUN_140359480(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_140359480

// @f4 0x140359520
namespace f4m_140359520 {
extern "C" bool FUN_140031680(void* self, void* key);
extern "C" void FUN_140355150(void* self, void* out);
extern "C" void FUN_14035af70(void* self, void* a, void* b);

struct Cls_140359520 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Cls_140359520_arg {
    uint8_t unk00[8];
    uint8_t unk08[0x48];
    uint32_t unk50;
};

extern "C" uint32_t FUN_140359520(Cls_140359520* self, Cls_140359520_arg* arg)
{
    if (arg->unk50 <= 1) {
        if (FUN_140031680(self->unk10, &arg->unk08)) {
            FUN_14035af70(self->unk08, arg, arg);
            return 1;
        }
    }
    if (arg->unk50 == 1) {
        uint8_t flag = 0;
        void* ptr = &flag;
        FUN_140355150(&arg->unk08, &ptr);
        if (flag == 0) {
            FUN_14035af70(self->unk08, arg, arg);
        }
    }
    return 1;
}
}   // namespace f4m_140359520

// @f4 0x1403595f0
namespace f4m_1403595f0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_1403595f0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_1403595f0

// @f4 0x140359720
namespace f4m_140359720 {
struct Obj { char m_pad[1]; };
Obj* FUN_140359720(Obj* self) { return (Obj*)((char*)self + 0x198); }
}   // namespace f4m_140359720

// @f4 0x140359730
namespace f4m_140359730 {
// src: reasoned — reads a nested scalar from instance data or the base object.
float GetNestedInstanceOrBaseScalar(const void *owner, const void *instance) {
  const void *data = 0;
  if (instance)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
  if (!data)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(owner) + 0x230);
  return data ? *reinterpret_cast<const float *>(
                    static_cast<const uint8_t *>(data) + 0x1C)
              : 0.0f;
}
}   // namespace f4m_140359730

// @f4 0x140359760
namespace f4m_140359760 {
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::RangedData, field read only)
struct RangedData_140359760 {
    uint8_t pad[0x1c];         // src: reasoned
    float fBoltChargeSeconds;  // src: reasoned
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::InstanceData, fields read only)
struct InstanceData_140359760 {
    uint8_t pad00[0x98];                // src: reasoned
    RangedData_140359760* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t padA0[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP, fields read only)
struct Weapon_140359760 {
    uint8_t pad00[0x230];               // src: reasoned
    RangedData_140359760* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t pad238[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
    float FUN_140359760(const InstanceData_140359760* apData) const;
};
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::GetBoltChargeTime)
float Weapon_140359760::FUN_140359760(const InstanceData_140359760* apData) const {
    float charge;
    const RangedData_140359760* instRanged = 0;
    if (apData) {
        instRanged = apData->pRangedData;
    }
    if (instRanged) {
        charge = instRanged->fBoltChargeSeconds;
    } else if (pRangedData) {
        charge = pRangedData->fBoltChargeSeconds;
    } else {
        charge = 0.0f;
    }
    float speed;
    if (apData) {
        speed = apData->fSpeed;
    } else {
        speed = fSpeed;
    }
    return charge / speed;
}
}   // namespace f4m_140359760

// @f4 0x1403597b0
namespace f4m_1403597b0 {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void FUN_1402e4ec0(unsigned __int64, void*);
void FUN_1403597b0(Obj* self, unsigned __int64 a) { FUN_1402e4ec0(a, self->m_arr); }
}   // namespace f4m_1403597b0

// @f4 0x1403597c0
namespace f4m_1403597c0 {
// The file that owns a weapon's description: the file of its template weapon when it has one, else its own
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

// src: RTTI (TESObjectWEAP)
class TESObjectWEAP : public TESForm
{
public:
    TESFile* FUN_1403597c0();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2B8];
    TESObjectWEAP* weaponTemplate;
};

TESFile* TESObjectWEAP::FUN_1403597c0()
{
    if (weaponTemplate)
        return weaponTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace f4m_1403597c0

// @f4 0x1403597e0
namespace f4m_1403597e0 {
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    BGSEquipSlot* FUN_1403597e0(const void* instanceData) const;
private:
    BGSEquipSlot* equipSlot;
};

BGSEquipSlot* BGSEquipType::FUN_1403597e0(const void* instanceData) const
{
    if (instanceData)
    {
        const char* data = static_cast<const char*>(instanceData);
        return *reinterpret_cast<BGSEquipSlot* const*>(data + 0x70);
    }
    return equipSlot;
}
}   // namespace f4m_1403597e0

// @f4 0x1403597f0
namespace f4m_1403597f0 {
float FUN_1403597f0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe4);
}
}   // namespace f4m_1403597f0

// @f4 0x140359800
namespace f4m_140359800 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x14.  src: reasoned name
struct Part {
    char unknown000[0x14];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float FUN_140359800() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140359800() const
{
    return part ? part->value : 0.33000001311302185f;
}
}   // namespace f4m_140359800

// @f4 0x140359820
namespace f4m_140359820 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0xc.  src: reasoned name
struct Part {
    char unknown000[0xc];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float FUN_140359820() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140359820() const
{
    return part ? part->value : 0.5f;
}
}   // namespace f4m_140359820

// @f4 0x140359840
namespace f4m_140359840 {
struct Obj {
    char m_pad_0x0[0x230];
    char* m_value;
};

int FUN_140359840(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x24) : 0; }
}   // namespace f4m_140359840

// @f4 0x140359860
namespace f4m_140359860 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x10.  src: reasoned name
struct Part {
    char unknown000[0x10];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float FUN_140359860() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140359860() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140359860

// @f4 0x140359880
namespace f4m_140359880 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectWEAPFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2b);
}
}   // namespace f4m_140359880

// @f4 0x140359890
namespace f4m_140359890 {
class TESObjectWEAP;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual const char* FUN_140359890() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::FUN_140359890() const
{
    return name;
}
}   // namespace f4m_140359890

// @f4 0x1403598a0
namespace f4m_1403598a0 {
struct Record_1403598a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int flags;
};
unsigned char FUN_1403598a0(const Record_1403598a0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403598a0

// @f4 0x1403598b0
namespace f4m_1403598b0 {
struct FUN_1403598b0_Item
{
    uint8_t unk00[0x58];
    void*    value; // 0x58
};

// Reasoned: the item's value, or this object's default (0x1f0) without an item.
struct FUN_1403598b0_Owner
{
    void* FUN_1403598b0(const FUN_1403598b0_Item* item) const;

    uint8_t unk000[0x1f0];
    void*    defaultValue; // 0x1f0
};

void* FUN_1403598b0_Owner::FUN_1403598b0(const FUN_1403598b0_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace f4m_1403598b0

// @f4 0x1403598d0
namespace f4m_1403598d0 {
struct FUN_1403598d0_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray at 0x08 (data at 0x08, size at 0x18); its last entry.
struct FUN_1403598d0_Owner
{
    FUN_1403598d0_Entry* FUN_1403598d0();

    uint64_t             unk00;
    FUN_1403598d0_Entry* data;     // 0x08
    uint64_t             capacity; // 0x10
    uint32_t             size;     // 0x18
};

FUN_1403598d0_Entry* FUN_1403598d0_Owner::FUN_1403598d0()
{
    return &data[size - 1];
}
}   // namespace f4m_1403598d0

// @f4 0x1403598e0
namespace f4m_1403598e0 {
struct HashEntry_1403598e0
{
    uint64_t value;     // 00
    HashEntry_1403598e0* next;    // 08
};

struct HashTable_1403598e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403598e0* FUN_1403598e0(HashTable_1403598e0* table, HashEntry_1403598e0* entries)
{
    HashEntry_1403598e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403598e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403598e0

// @f4 0x140359930
namespace f4m_140359930 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectWEAPFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140359930

// @f4 0x140359940
namespace f4m_140359940 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140359940(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140359940

// @f4 0x140359950
namespace f4m_140359950 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectWEAPFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xc);
}
}   // namespace f4m_140359950

// @f4 0x140359960
namespace f4m_140359960 {
extern const char* const DAT_1436e55b0[];

const char* FUN_140359960(const void* weapon)
{
    const char* record = static_cast<const char*>(weapon);
    const int8_t type = *reinterpret_cast<const int8_t*>(record + 0x2CF);
    return DAT_1436e55b0[type];
}
}   // namespace f4m_140359960

// @f4 0x140359980
namespace f4m_140359980 {
// src: reasoned — reads a nested pointer from instance data or the base object.
void *GetNestedInstanceOrBasePointer(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
    if (data)
      return *static_cast<void *const *>(data);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x230);
  if (data)
    return *static_cast<void *const *>(data);
  return 0;
}
}   // namespace f4m_140359980

// @f4 0x1403599b0
namespace f4m_1403599b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x110];
    uint32_t m110;
};

struct Object2
{
    uint8_t pad0[0x2a8];
    uint32_t m2a8;
};

bool FUN_1403599b0(Object2* apArg1, Object* apArg2)
{
    uint8_t playable;
    if (apArg2 != 0)
    {
        playable = (uint8_t)((apArg2->m110 >> 0x14) & 1);
    }
    else
    {
        playable = (uint8_t)((apArg1->m2a8 >> 0x14) & 1);
    }
    return playable == 0;
}
}   // namespace f4m_1403599b0

// @f4 0x1403599e0
namespace f4m_1403599e0 {
// An object with packed flags at +0x2a8.  src: reasoned name
struct Flags {
    char unknown000[0x2a8];
    uint32_t bits;

    uint32_t FUN_1403599e0() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::FUN_1403599e0() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_1403599e0

// @f4 0x1403599f0
namespace f4m_1403599f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1403599f0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1403599f0

// @f4 0x140359a00
namespace f4m_140359a00 {
// The form type this object reports.
int FUN_140359a00()
{
    return 0x5f;
}
}   // namespace f4m_140359a00

// @f4 0x140359a10
namespace f4m_140359a10 {
class TESBoundObject;
class TBO_InstanceData;
class TESObjectWEAP {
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
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry DAT_1436e64c0[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359a10
template <>
const char* Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = DAT_1436e64c0[auiIndex];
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
}   // namespace f4m_140359a10

// @f4 0x140359a50
namespace f4m_140359a50 {
extern "C" {
    extern const void* DAT_1436e64d8[];
}

void* FUN_140359a50(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e64d8[offset];
}
}   // namespace f4m_140359a50

// @f4 0x140359a70
namespace f4m_140359a70 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_140359a70
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_140359a70
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_140359a70* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_140359a70 DAT_1436e64c0[];

// The owner of the lookup (its members are not used here).
struct TableReader_140359a70
{
	float FUN_140359a70(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_140359a70::FUN_140359a70(uint32_t a_index) const
{
	return DAT_1436e64c0[a_index].GetFloat();
}
}   // namespace f4m_140359a70

// @f4 0x140359aa0
namespace f4m_140359aa0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e64e8[];

uint8_t FUN_140359aa0(void* object, uint32_t index)
{
    return DAT_1436e64e8[index].unknown000;
}
}   // namespace f4m_140359aa0

// @f4 0x140359ac0
namespace f4m_140359ac0 {
extern uint8_t DAT_1436e64d0[];

uint32_t FUN_140359ac0(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_1436e64d0);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 0x5f);

  return 0xffffffff;

}
}   // namespace f4m_140359ac0

// @f4 0x140359b30
namespace f4m_140359b30 {
extern "C" {
    extern const void* DAT_1436e64d0[];
}

void* FUN_140359b30(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e64d0[offset];
}
}   // namespace f4m_140359b30

// @f4 0x140359b50
namespace f4m_140359b50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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

extern "C" PropertyEntry DAT_1436e64c0[];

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
    virtual bool GetPropertyValue_140359b50(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359b50
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue_140359b50(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(DAT_1436e64c0[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140359b50

// @f4 0x140359b80
namespace f4m_140359b80 {
struct Arg1;
struct Type1_98;
struct Object;
struct Type3_230;

struct Arg1
{
	char pad00[0x98];
	Type1_98* p98;
};

struct Type1_98
{
	char pad00[0x18];
	float f18;
};

struct Object
{
	char pad00[0x230];
	Type3_230* p230;
};

struct Type3_230
{
	char pad00[0x18];
	float f18;
};



float FUN_140359b80(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_98* v0 = apArg1->p98;
	if (v0)
	{
	return v0->f18;
	}
	}
	Type3_230* v1 = apThis->p230;
	if (v1)
	{
	return v1->f18;
	}
	return 0.0f;
}
}   // namespace f4m_140359b80

// @f4 0x140359bb0
namespace f4m_140359bb0 {
struct Obj_140359bb0 {
    uint8_t unk00[0x25c];
    float value25c;
};

struct Sub_140359bb0 {
    uint8_t unk00[0xc4];
    float valuec4;
};

extern "C" float FUN_140359bb0(Obj_140359bb0* self, Sub_140359bb0* sub)
{
    if (sub != nullptr) {
        return sub->valuec4;
    }
    return self->value25c;
}
}   // namespace f4m_140359bb0

// @f4 0x140359bd0
namespace f4m_140359bd0 {
struct SpeedStats {
    uint8_t unk00[0x18];
    float value;
};

struct MovingActor {
    uint8_t unk00[0x98];
    SpeedStats* stats;
    uint8_t unka0[0x24];
    float scale;
};

struct MovementDefaults {
    float FUN_140359bd0(MovingActor* actor) const;

    uint8_t unk000[0x230];
    SpeedStats* stats;
    uint8_t unk238[0x24];
    float scale;
};

// The actor's (or the default) speed value divided by its scale.
float MovementDefaults::FUN_140359bd0(MovingActor* actor) const {
    float value = 0.0f;
    SpeedStats* source = (actor && actor->stats) ? actor->stats : stats;
    if (source) {
        value = source->value;
    }
    return value / (actor ? actor->scale : scale);
}
}   // namespace f4m_140359bd0

// @f4 0x140359c20
namespace f4m_140359c20 {
struct InnerRecord {
    char pad00[0x28];
    uint32_t value;
};

struct OuterRecord {
    char pad00[0x230];
    InnerRecord* inner;
};

int FUN_140359c20(OuterRecord* self)
{
    InnerRecord* inner = self->inner;
    if (inner)
        return (int)inner->value;
    return 0;
}
}   // namespace f4m_140359c20

// @f4 0x140359c40
namespace f4m_140359c40 {
extern int32_t DAT_145aa4258;

// Reasoned: whether the global counter is nonzero.
bool FUN_140359c40()
{
    return DAT_145aa4258 != 0;
}
}   // namespace f4m_140359c40

// @f4 0x140359c50
namespace f4m_140359c50 {
struct RefBase_140359c50 {
    virtual ~RefBase_140359c50();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_140359c50 {
    uint8_t pad[0x20];
    RefBase_140359c50 ref;
};

struct HandleEntry_140359c50 {
    uint32_t flags;
    uint32_t pad;
    RefBase_140359c50* objRef;
};

extern HandleEntry_140359c50 DAT_1438cd030[];

struct SmartPtr_140359c50 {
    TargetObj_140359c50* ptr;

    void Assign(TargetObj_140359c50* p) {
        TargetObj_140359c50* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj_140359c50* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle_140359c50(const uint32_t* handle, SmartPtr_140359c50& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry_140359c50* entry = &DAT_1438cd030[index];
        RefBase_140359c50* r = entry->objRef;
        TargetObj_140359c50* target = r ? reinterpret_cast<TargetObj_140359c50*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}
}   // namespace f4m_140359c50

// @f4 0x140359d90
namespace f4m_140359d90 {
struct WeaponPropertyBridge;
struct WeaponPropertyOperations
{
    std::aligned_storage<0x10, 8>::type baseOperations;
    const char* (*getEncodedName)(const WeaponPropertyBridge*);
};

struct WeaponPropertyBridge
{
    const WeaponPropertyOperations* operations;

    const char* FUN_140359d90() const;
};

const char* WeaponPropertyBridge::FUN_140359d90() const
{
    const char* name = operations->getEncodedName(this);
    switch (name[0])
    {
    case 'e':
    case 'p':
    case 'v':
        return name + 2;
    default:
        return name + 1;
    }
}
}   // namespace f4m_140359d90

// @f4 0x140359dc0
namespace f4m_140359dc0 {
// src: PC_PDB_2019 0x140359dc0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

struct LEVELED_OBJECT
{
    TESForm* pForm;
    char pad08[0x10];
};

struct Lambda_140359dc0
{
    unsigned int& raiFormID;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        return apForm->formID != raiFormID ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class TESLeveledList
{
public:
    virtual ~TESLeveledList();
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);
    BSContainer::ForEachResult FUN_140355e40(Lambda_140359dc0& arFunctor); // ForEachNonListFormRecursive<lambda>
    bool HasObject(unsigned int aiFormID);
    char pad08[0x10];
    LEVELED_OBJECT* pLeveledListA; // +0x18
    char pad20[0x09];
    unsigned char cNumLeveledList; // +0x29
};

bool TESLeveledList::HasObject(unsigned int aiFormID)
{
    Lambda_140359dc0 kFunctor = { aiFormID };
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < cNumLeveledList && eResult == BSContainer::kContinue; ++i)
    {
        TESForm* pForm = pLeveledListA[i].pForm;
        if (pForm)
        {
            TESLeveledList* pList = GetFormAsLeveledList(pForm);
            if (pList)
                eResult = pList->FUN_140355e40(kFunctor);
            else
                eResult = kFunctor(pLeveledListA[i].pForm);
        }
    }
    return eResult == BSContainer::kStop;
}
}   // namespace f4m_140359dc0

// @f4 0x140359ec0
namespace f4m_140359ec0 {
struct DispatchView140359ec0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView140359ec0* view, uint32_t index, uint32_t width);

void FUN_140359ec0(void* self, uint32_t index)
{
    DispatchView140359ec0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140359ec0

// @f4 0x140359f00
namespace f4m_140359f00 {
struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern uint8_t DAT_1458e3f10;
extern BSFixedString DAT_1458e3e20;
extern BSFixedString DAT_1458e3e28;
extern BSFixedString DAT_1458e3e30;
extern BSFixedString DAT_1458e3e38;
extern BSFixedString DAT_1458e3e40;
extern BSFixedString DAT_1458e3e48;
extern BSFixedString DAT_1458e3e50;
extern BSFixedString DAT_1458e3e58;
extern BSFixedString DAT_1458e3e60;
extern BSFixedString DAT_1458e3e68;
extern BSFixedString DAT_1458e3e70;
extern BSFixedString DAT_1458e3e78;
extern BSFixedString DAT_1458d4eb8;
extern BSFixedString DAT_1458d4ec8;
extern BSFixedString DAT_1458d4ed0;
extern BSFixedString DAT_1458d4ed8;
extern BSFixedString DAT_1458d4ee0;
extern BSFixedString DAT_1458d4ef0;
extern BSFixedString DAT_1458d4ef8;

extern BSFixedString DAT_1458e3e80;

void FUN_141b41ed0(BSFixedString* dst, BSFixedString* src);
BSFixedString* FUN_141b41ca0(BSFixedString* out);
void FUN_141b41fc0(BSFixedString* dst, BSFixedString* src);

void FUN_140359f00()
{
    if (!DAT_1458e3f10) {
        DAT_1458e3f10 = 1;
        FUN_141b41ed0(&DAT_1458e3e20, &DAT_1458d4eb8);
        FUN_141b41ed0(&DAT_1458e3e28, &DAT_1458d4ec8);
        FUN_141b41ed0(&DAT_1458e3e30, &DAT_1458d4ed0);
        FUN_141b41ed0(&DAT_1458e3e38, &DAT_1458d4ed8);
        FUN_141b41ed0(&DAT_1458e3e40, &DAT_1458d4ee0);
        FUN_141b41ed0(&DAT_1458e3e48, &DAT_1458d4ef0);
        FUN_141b41ed0(&DAT_1458e3e50, &DAT_1458d4ef0);
        FUN_141b41ed0(&DAT_1458e3e58, &DAT_1458d4ef8);
        FUN_141b41ed0(&DAT_1458e3e60, &DAT_1458d4eb8);
        FUN_141b41ed0(&DAT_1458e3e68, &DAT_1458d4eb8);
        FUN_141b41ed0(&DAT_1458e3e70, &DAT_1458d4eb8);
        FUN_141b41ed0(&DAT_1458e3e78, &DAT_1458d4eb8);
        void* storage[1];
        BSFixedString* temp = (BSFixedString*)storage;
        BSFixedString* value = FUN_141b41ca0(temp);
        FUN_141b41fc0(&DAT_1458e3e80, value);
        temp->~BSFixedString();
    }
}
}   // namespace f4m_140359f00
