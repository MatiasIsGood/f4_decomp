// src/f4staging/f4blk_1405c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1405c10b0
namespace f4m_1405c10b0 {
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
int FUN_1405c10b0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405c10b0

// @f4 0x1405c10e0
namespace f4m_1405c10e0 {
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
int FUN_1405c10e0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405c10e0

// @f4 0x1405c1160
namespace f4m_1405c1160 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405c1160(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1405c1160

// @f4 0x1405c1190
namespace f4m_1405c1190 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405c1190(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1405c1190

// @f4 0x1405c11b0
namespace f4m_1405c11b0 {
void FUN_140141880();

void FUN_1405c11b0(void)
{
    FUN_140141880();
    return;
}
}   // namespace f4m_1405c11b0

// @f4 0x1405c11c0
namespace f4m_1405c11c0 {
// The constructors, destructors and InitialReserve of the BSTArray parts are not declared in BSTArray.h yet; they are
// called by placeholder with the address of the part.
void FUN_141b10d00(void* apArray);                       // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(void* apArray);                       // BSTArrayBase::~BSTArrayBase
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
bool FUN_141b10d50(void* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity,
                   uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

void FUN_141b0f450(char* buffer, uint32_t* fence); // MemoryManager::UpdateInitState

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

inline void ConstructAllocator(BSTArrayHeapAllocator* apAllocator) {
    FUN_141b10fd0(apAllocator);
}
inline void ConstructAllocator(BSScrapArrayAllocator*) {
}
inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator) {
    FUN_141b11250(apAllocator);
}
inline void DestroyAllocator(BSScrapArrayAllocator*) {
}

struct CALCED_OBJECT;

template <class T>
inline void DestroyArrayItem(T& item) {
    item.~T();
}

inline void DestroyArrayItem(CALCED_OBJECT& item);

// src: PC_PDB_2019 array iterator symbols.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    T& operator*() const { return *item; }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Initialize() {
        ConstructAllocator(this);
        FUN_141b10d00(&size);
    }
    void Destroy() {
        Clear();
        FUN_141b10fc0(&size);
        DestroyAllocator(this);
    }

    BSTArrayIterator<T> begin() {
        T* items = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(size == 0 ? nullptr : items);
    }

    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    void Clear() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                DestroyArrayItem(items[i]);
            }
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem);

    uint32_t Add(T&& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<T*>(this->data)[index]) T(arItem);
        }
        return index;
    }
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiInitialCapacity) {
        this->Initialize();
        FUN_141b10d50(&this->size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialCapacity, sizeof(T));
    }
};

template <class T, class Allocator, class Key>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const Key& arItem);

class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
};

// src: PC_PDB_2019 component layouts.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {

class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> items;
};

} // namespace Template
} // namespace BGSMod

class BGSTransform;

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* transform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    struct BOUND_POINT {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct BOUND_DATA {
        BOUND_POINT minimum;
        BOUND_POINT maximum;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject size");

class TESGlobal;
struct INSTANCE_FILTER;

// src: reasoned from the ownership and condition data on leveled entries.
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* owner;
    union {
        TESGlobal* global;
        int32_t requiredRank;
    } ownershipCondition;
    float healthMultiplier;
    const char* displayName;
};

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pForm;
    int32_t count;
    uint16_t level;
    const INSTANCE_FILTER* filter;
    ContainerItemExtra itemExtra;
    BSScrapArray<TESForm*> forms;
};

static_assert(sizeof(CALCED_OBJECT) == 88, "CALCED_OBJECT size");

inline void DestroyArrayItem(CALCED_OBJECT& item) {
    item.forms.Destroy();
    item.itemExtra.~ContainerItemExtra();
}

enum LeveledListAllBelowForce {
    LEVELED_LIST_ALL_BELOW_FORCE_NONE
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abUseFilters,
                                  INSTANCE_FILTER* apFilter, const char* apOverrideName);

    virtual ~TESLeveledList();
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};

class Actor {
public:
    uint16_t GetLevel() const;
};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t uiRefCount;
};

class TESNPC {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        BSTArray<TESBoundObject*, BSTArrayHeapAllocator>* pForcedInventory;
    };
};

namespace BGSMod {
namespace Property {

enum OP {
    OP_SET,
    OP_REM,
    OP_ADD
};

class Mod {
public:
    union DATATYPE {
        TESForm* pForm;
    };

    DATATYPE Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};

}  // namespace Property
}  // namespace BGSMod

enum {
    FORM_TYPE_LVLI = 0x38
};

namespace {

// src: PC_PDB_2019 0x1405c11c0
void ModForcedInventory(TESNPC::InstanceData& arData, const BGSMod::Property::Mod& arMod, const TESBoundObject*,
                        unsigned char) {
    TESForm* form = arMod.Data.pForm;
    if (form && form->IsBoundObject()) {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(form);
        if (!arData.pForcedInventory && arMod.eOp != BGSMod::Property::OP_REM) {
            typedef BSTArray<TESBoundObject*, BSTArrayHeapAllocator> InventoryArray;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            auto* manager = reinterpret_cast<MemoryManager*>(DAT_1438cc980);
            void* memory = manager->Allocate(sizeof(InventoryArray), 0, false);
            InventoryArray* inventory;
            if (memory) {
                inventory = new (memory) InventoryArray;
                inventory->Initialize();
            } else {
                inventory = nullptr;
            }
            arData.pForcedInventory = inventory;
        }
        if (arData.pForcedInventory) {
            switch (static_cast<int>(arMod.eOp)) {
            case BGSMod::Property::OP_REM:
                RemoveFirstEqual(*arData.pForcedInventory, pobject);
                break;
            case BGSMod::Property::OP_SET:
                arData.pForcedInventory->Clear();
                // A replacement clears the inventory before adding its new entries.
            case BGSMod::Property::OP_ADD:
                if (form->ucFormType == FORM_TYPE_LVLI) {
                    BSScrapArray<CALCED_OBJECT> calcobjA(16);
                    const uint16_t level = DAT_145aa4388->GetLevel();
                    static_cast<TESLevItem*>(form)->CalculateCurrentFormList(
                        level, 1, calcobjA, LEVELED_LIST_ALL_BELOW_FORCE_NONE, true, nullptr, nullptr);
                    for (const auto& calced : calcobjA) {
                        arData.pForcedInventory->Add(calced.pForm);
                    }
                    calcobjA.Destroy();
                } else {
                    arData.pForcedInventory->Add(static_cast<TESBoundObject*>(form));
                }
                break;
            }
            if (arData.pForcedInventory->size == 0) {
                auto* inventory = arData.pForcedInventory;
                if (inventory) {
                    inventory->Clear();
                    FUN_141b10fc0(&inventory->size);
                    FUN_141b11250(inventory);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(inventory, false);
                }
                arData.pForcedInventory = nullptr;
            }
        }
    }
}

}  // namespace
}   // namespace f4m_1405c11c0

// @f4 0x1405c14b0
namespace f4m_1405c14b0 {
void FUN_140073ab0();

void FUN_1405c14b0(void)
{
    FUN_140073ab0();
    return;
}
}   // namespace f4m_1405c14b0

// @f4 0x1405c14c0
namespace f4m_1405c14c0 {
void FUN_1402d6cf0();

void FUN_1405c14c0(void)
{
    FUN_1402d6cf0();
    return;
}
}   // namespace f4m_1405c14c0

// @f4 0x1405c14d0
namespace f4m_1405c14d0 {
extern "C" uint16_t FUN_1402fbcc0(void* a, int32_t b, int32_t c, uint8_t d);

struct Cls_1405c14d0 {
    uint8_t unk00[0x34];
    int16_t unk34;
};

struct Vtbl_1405c14d0 {
    uint8_t unk00[0x2b8];
    void* (*fn2b8)(void* self);
};

extern "C" void FUN_1405c14d0(Cls_1405c14d0* self, void* a2, void* a3, uint8_t a4)
{
    int16_t cx;
    if (a3 != nullptr) {
        Vtbl_1405c14d0* vtbl = *reinterpret_cast<Vtbl_1405c14d0**>(a3);
        void* r = vtbl->fn2b8(a3);
        if (r != nullptr) {
            Vtbl_1405c14d0* vtbl2 = *reinterpret_cast<Vtbl_1405c14d0**>(a3);
            void* r2 = vtbl2->fn2b8(a3);
            cx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(r2) + 0x34);
        } else {
            cx = 0;
        }
    } else {
        cx = 0;
    }
    uint16_t result = FUN_1402fbcc0(a2, self->unk34, cx, a4);
    self->unk34 = static_cast<int16_t>(result);
}
}   // namespace f4m_1405c14d0

// @f4 0x1405c1550
namespace f4m_1405c1550 {
struct FUN_1405c1550_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    int32_t  value; // 0x08
};

// Reasoned: reports the 16-bit value at 0x34 as a kind-1 result.
struct FUN_1405c1550_Object
{
    bool FUN_1405c1550(FUN_1405c1550_Result* result) const;

    uint8_t unk00[0x34];
    int16_t value; // 0x34
};

bool FUN_1405c1550_Object::FUN_1405c1550(FUN_1405c1550_Result* result) const
{
    int32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_1405c1550

// @f4 0x1405c1570
namespace f4m_1405c1570 {
// A small record whose interesting member is a float at +0x30.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float value;
};

// Provider of a ValueHolder through vtable slot 0x2B8.
struct ValueProvider
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual ValueHolder* GetValueHolder();
};

float FUN_1402fbc50(void* source, float current, float delta, bool flag);

// Recomputes the holder's value from the source and the provider's entry.
void FUN_1405c1570(ValueHolder* holder, void* source, ValueProvider* provider, bool flag)
{
    float delta = provider && provider->GetValueHolder() ? provider->GetValueHolder()->value : 0.0f;
    holder->value = FUN_1402fbc50(source, holder->value, delta, flag);
}
}   // namespace f4m_1405c1570

// @f4 0x1405c15f0
namespace f4m_1405c15f0 {
struct FUN_1405c15f0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x30 as a kind-0 result.
struct FUN_1405c15f0_Object
{
    bool FUN_1405c15f0(FUN_1405c15f0_Result* result) const;

    uint8_t unk00[0x30];
    float   value; // 0x30
};

bool FUN_1405c15f0_Object::FUN_1405c15f0(FUN_1405c15f0_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_1405c15f0

// @f4 0x1405c1610
namespace f4m_1405c1610 {
struct Subsystem_1405c1610;

struct QueryableObject_1405c1610 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190();
    virtual void* unk198();
    virtual void* unk1a0();
    virtual void* unk1a8();
    virtual void* unk1b0();
    virtual void* unk1b8();
    virtual void* unk1c0();
    virtual void* unk1c8();
    virtual void* unk1d0();
    virtual void* unk1d8();
    virtual void* unk1e0();
    virtual void* unk1e8();
    virtual void* unk1f0();
    virtual void* unk1f8();
    virtual void* unk200();
    virtual void* unk208();
    virtual void* unk210();
    virtual void* unk218();
    virtual void* unk220();
};

void* FUN_1405c1610(QueryableObject_1405c1610* object, uint32_t kind)
{
    void* result = 0;
    if (kind == 0x544e4343) {
        if (object != 0)
            result = (char*)object + 0xd0;
    }
    else if (kind == 0x544a424f) {
        return object->unk220();
    }
    else if (kind == 0x41505041) {
        result = (char*)object + 0x220;
    }
    else if (kind == 0x53525043) {
        if (object != 0)
            result = (char*)object + 0x1a0;
    }
    else if (kind == 0x524c4643) {
        if (object != 0)
            result = (char*)object + 0x1f8;
    }
    else if (kind == 0x52544e43) {
        if (object != 0)
            result = (char*)object + 0x208;
    }
    return result;
}
}   // namespace f4m_1405c1610

// @f4 0x1405c1690
namespace f4m_1405c1690 {
void* FUN_1405c1690(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405c1690

// @f4 0x1405c16a0
namespace f4m_1405c16a0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140054d90(unsigned __int64, unsigned __int64, float);

unsigned int FUN_1405c16a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140054d90(apThis->u0 + 0x1a0, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_1405c16a0

// @f4 0x1405c16f0
namespace f4m_1405c16f0 {
void FUN_140054d90(void* target, void* key, float value);

struct Owner_1405c16f0
{
    uint8_t unk000[0x1a0];
    uint8_t target[8]; // 0x1a0
};

struct Values_1405c16f0
{
    uint8_t unk00[0x12];
    uint8_t values[1]; // 0x12
};

// Reads the next byte value and applies it as a float.
struct Reader_1405c16f0
{
    int FUN_1405c16f0(void* key);

    Owner_1405c16f0*  owner;  // 0x00
    Values_1405c16f0* values; // 0x08
    uint32_t*         index;  // 0x10
};

int Reader_1405c16f0::FUN_1405c16f0(void* key)
{
    int value = values->values[(*index)++];
    FUN_140054d90(owner->target, key, (float)value);
    return 1;
}
}   // namespace f4m_1405c16f0

// @f4 0x1405c1740
namespace f4m_1405c1740 {
class BGSLocalizedStringBase_1405c1740 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual const char* GetString();   // 0x30? placeholder
    virtual const char* GetName();     // 0x40
};

class TESNPC {
public:
    char pad000[0x120];
    BGSLocalizedStringBase_1405c1740 fullName;   // 0x120
};

// src: PC_PDB_2019 0x1405c1740
int PresetIndexSortFunction(TESNPC* const& apPtr1, TESNPC* const& apPtr2)
{
    if (!apPtr1 || !apPtr2)
        return 0;
    const char* name2 = apPtr2->fullName.GetName();
    const char* name1 = apPtr1->fullName.GetName();
    return strcmp(name1, name2);
}
}   // namespace f4m_1405c1740

// @f4 0x1405c17c0
namespace f4m_1405c17c0 {
struct Actor_1405c17c0;

struct Node_1405c17c0
{
    Actor_1405c17c0* actor;     // 0x00
    int32_t priority;           // 0x08
    Node_1405c17c0* prev;       // 0x10
    Node_1405c17c0* next;       // 0x18
};

struct Source_1405c17c0
{
    char pad00[0x58];
    char part[8];               // 0x58
};

float FUN_140054d70(void* part, Actor_1405c17c0* actor) throw();

class List_1405c17c0
{
public:
    Node_1405c17c0* head;       // 0x00

    int32_t FUN_1405c17c0(Node_1405c17c0* node, Actor_1405c17c0* actor, Source_1405c17c0* source);
};

int32_t List_1405c17c0::FUN_1405c17c0(Node_1405c17c0* node, Actor_1405c17c0* actor, Source_1405c17c0* source)
{
    node->actor = actor;
    node->priority = source ? (int64_t)FUN_140054d70(source->part, actor) : 0;
    Node_1405c17c0* current = head;
    if (!current)
    {
        node->next = current;
        node->prev = current;
        head = node;
        return node->priority;
    }

    bool pending = true;
    Node_1405c17c0* last = 0;
    bool done = false;
    while (!done)
    {
        if (!pending)
            done = true;
        else
        {
            Node_1405c17c0* next = current->next;
            last = current;
            if (current->priority <= node->priority)
            {
                if (current == head)
                    head = node;
                node->prev = current->prev;
                node->next = current;
                if (current->prev)
                    current->prev->next = node;
                current->prev = node;
                pending = false;
            }
            current = next;
            if (!current)
                done = true;
        }
    }
    if (pending && last)
    {
        last->next = node;
        node->prev = last;
        node->next = current;
    }
    return node->priority;
}
}   // namespace f4m_1405c17c0

// @f4 0x1405c1b20
namespace f4m_1405c1b20 {
// One node of the global pending list.  src: reasoned name
struct PendingNode {
    PendingNode* m_pNext;       // 0x00
};

// The head of the global pending list.  src: reasoned name
extern "C" PendingNode* DAT_1459dacd8;

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

extern "C" void FUN_141b0f450(void* manager, void* mode);
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool flag);

// Releases every pending node through the memory manager.  src: reasoned name
void FUN_1405c1b20()
{
    while (DAT_1459dacd8 != 0) {
        PendingNode* node = DAT_1459dacd8;
        DAT_1459dacd8 = node->m_pNext;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1405c1b20

// @f4 0x1405c1ba0
namespace f4m_1405c1ba0 {
extern "C" {
    void FUN_1405d24f0(void* param_rcx);
}

int32_t FUN_1405c1ba0(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    FUN_1405d24f0(param_rcx_offset);

    return 1;
}
}   // namespace f4m_1405c1ba0

// @f4 0x1405c1be0
namespace f4m_1405c1be0 {
extern "C" {
    void FUN_1405ce410(void* param_rcx);
}

int32_t FUN_1405c1be0(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    FUN_1405ce410(param_rcx_offset);

    return 1;
}
}   // namespace f4m_1405c1be0

// @f4 0x1405c1c30
namespace f4m_1405c1c30 {
struct Part_1405c1c30
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Reset(int arg);        // 0x38
};

struct Entry_1405c1c30
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x4d];
    Part_1405c1c30 part;                // 0x68
};

struct Owner_1405c1c30
{
    char pad00[0x68];
    Part_1405c1c30 part;                // 0x68
};

struct EntryList_1405c1c30
{
    Entry_1405c1c30** entries;          // 0x00
};

Entry_1405c1c30* FUN_140148890(Part_1405c1c30* part, int index) throw();
bool FUN_140148a90(Part_1405c1c30* part) throw();
Entry_1405c1c30* FUN_1405c07b0() throw();
unsigned int ShiftRightWordAt16ByF(const unsigned short* word) throw();

struct Closure_1405c1c30
{
    Owner_1405c1c30* owner;             // 0x00
    Entry_1405c1c30** result;           // 0x08
    EntryList_1405c1c30* list;          // 0x10

    Entry_1405c1c30* FUN_1405c1c30(int index);
};

// src: PC_PDB_2019 0x1405c1c30 (TESNPC.cpp lambda operator(); callees TESActorBaseData::GetTemplateForm/GetUsesTemplate, TESNPC::GetDefaultNPC)
Entry_1405c1c30* Closure_1405c1c30::FUN_1405c1c30(int index)
{
    Entry_1405c1c30* found = FUN_140148890(&owner->part, index);
    if (found && found->type == 0x2d)
        *result = found;
    Entry_1405c1c30** entries = list->entries;
    if (entries)
    {
        Entry_1405c1c30* e = entries[index];
        if (e && e->type == 0x2d)
            *result = e;
    }
    if (!*result)
    {
        *result = FUN_1405c07b0();
    }
    else
    {
        uint8_t shifted = ShiftRightWordAt16ByF((const unsigned short*)&(*result)->part);
        if (!shifted && FUN_140148a90(&(*result)->part))
            (*result)->part.Reset(0);
    }
    return *result;
}
}   // namespace f4m_1405c1c30

// @f4 0x1405c1d10
namespace f4m_1405c1d10 {
// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019, SaveData overloads
    template <class T>
    void SaveData(const T* source, uint32_t count)
    {
        if (count != 1)
        {
            SaveDataToBuffer(source, count * sizeof(T), 0, false);
            return;
        }

        const T value = *source;
        const uint32_t end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(uint32_t size);
    void SaveDataToBuffer(const void* source, uint32_t size, uint32_t version, bool swapBytes);

    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// src: reasoned name for the callback that writes an ID and its value
struct SaveValueCallback
{
    BGSSaveGameBuffer*& buffer;
};

// src: PC_PDB_2019 0x1405c1d10
int FUN_1405c1d10(const SaveValueCallback& callback, uint32_t auiID, float afValue)
{
    callback.buffer->SaveData(&auiID, 1);
    callback.buffer->SaveData(&afValue, 1);
    return 1;
}
}   // namespace f4m_1405c1d10

// @f4 0x1405c1dd0
namespace f4m_1405c1dd0 {
// addr: 0x1405c1dd0
// src: reasoned name, PC_PDB_2019 0x1405c1dd0, save game transform writer lambda

struct NiTransformData_1405c1dd0
{
    float m_afData[9];    // +0x00
};

struct SaveBufferLayout_1405c1dd0
{
    void* m_pUnk00;                 // +0x00
    unsigned char* m_pData;         // +0x08
    unsigned int m_uiCapacity;      // +0x10
    unsigned int m_uiPosition;      // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_1405c1dd0
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const unsigned int*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct SaveTransformClosure_1405c1dd0
{
    BGSSaveGameBuffer** m_ppBuffer;    // +0x00

    int FUN_1405c1dd0(unsigned int auiID, const NiTransformData_1405c1dd0& akTransform) const;
};

int SaveTransformClosure_1405c1dd0::FUN_1405c1dd0(unsigned int auiID, const NiTransformData_1405c1dd0& akTransform) const
{
    (*m_ppBuffer)->SaveData(&auiID, 4, 1, 0);
    (*m_ppBuffer)->SaveData(&akTransform, sizeof(akTransform), 1, 0);
    return 1;
}
}   // namespace f4m_1405c1dd0

// @f4 0x1405c1f20
namespace f4m_1405c1f20 {
namespace BSStreamer {
class ScrapStreamer
{
public:
    char pad0[0x10];
    uint8_t* pCurrent;

    template <class T> void Write(const T& aValue)
    {
        const uint8_t* p = (const uint8_t*)&aValue;
        for (int i = 0; i < (int)sizeof(T); ++i)
        {
            *pCurrent = p[i];
            ++pCurrent;
        }
    }
};
}

class BGSCharacterMorph
{
public:
    class Transform
    {
    public:
        void SaveTo(BSStreamer::ScrapStreamer& arStream) const;
    };
};

struct SaveTransformFunctor
{
    BSStreamer::ScrapStreamer* pStream;

    int operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const;
};

// src: PC_PDB_2019 0x1405c1f20
int SaveTransformFunctor::operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const
{
    pStream->Write(auiID);
    akTransform.SaveTo(*pStream);
    return 1;
}
}   // namespace f4m_1405c1f20
