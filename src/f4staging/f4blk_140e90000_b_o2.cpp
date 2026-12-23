// src/f4staging/f4blk_140e90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e9bde0
namespace f4m_140e9bde0 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    // Actor::SetCurrentAmmoCount(BGSEquipIndex,uint)  // src: modding community (Buffout 4 PDB)
    void FUN_140d8eb40(BGSEquipIndex equipIndex, uint32_t count);
};

// src: modding community (Buffout 4 PDB)
class PlayerCharacter : public Actor {
public:
    void SetCurrentAmmoCount(uint32_t count, BGSEquipIndex equipIndex);
};

// Sets the ammo count for one equip slot (the actor version takes the arguments the other way round).  src: modding
// community (Buffout 4 PDB)
void PlayerCharacter::SetCurrentAmmoCount(uint32_t count, BGSEquipIndex equipIndex)
{
    FUN_140d8eb40(equipIndex, count);
}
}   // namespace f4m_140e9bde0

// @f4 0x140e9be00
namespace f4m_140e9be00 {
struct Target_140e9be00
{
    uint8_t unk000[0x168];
    int32_t unk168;
};

struct Source_140e9be00
{
    uint8_t unk000[0x200];
    Target_140e9be00* target;
};

struct Holder_140e9be00
{
    uint8_t unk000[0x68];
    Target_140e9be00* target;
};

struct Handle_140e9be00
{
    Source_140e9be00* first;
    Holder_140e9be00* second;
};

struct Config_140e9be00
{
    uint8_t unk000[0x40];
    int32_t unk40;
};

struct BGSEquipIndex_140e9be00 { unsigned int uiIndex; };

struct Self_140e9be00
{
    uint8_t unk000[0xd80];
    void* callback;
    int32_t count;
};

extern void* DAT_1458d0898;
extern Config_140e9be00* DAT_1458e2a30;
extern Target_140e9be00* DAT_1458e3258;
extern int32_t DAT_1458e2998;

extern "C" bool FUN_14030d220(Target_140e9be00* target);
extern "C" void* FUN_14204c870();
extern "C" bool FUN_142042160(void* owner, void* item);
extern "C" void FUN_141264f40(void* callback, int32_t mode, int32_t flags);
extern "C" bool FUN_140dfd310(Self_140e9be00* self, Handle_140e9be00* handle, BGSEquipIndex_140e9be00 value);
extern "C" unsigned int FUN_140d8ea40(Self_140e9be00* self, int32_t id);
extern "C" void FUN_140d8eb40(Self_140e9be00* self, int32_t id, unsigned int count);
extern "C" void FUN_140ae20c0();

bool FUN_140e9be00(Self_140e9be00* self, Handle_140e9be00* handle, BGSEquipIndex_140e9be00 value)
{
    Source_140e9be00* first = handle->first;
    bool result = false;
    Target_140e9be00* target = first != nullptr
        ? (handle->second != nullptr ? handle->second->target : first->target)
        : nullptr;

    if (FUN_14030d220(target))
    {
        void* owner = DAT_1458d0898;
        void* item = FUN_14204c870();
        if (!FUN_142042160(owner, item) || DAT_1458e2a30->unk40 != 0)
        {
            int32_t mode = target == DAT_1458e3258 ? 5 : 7;
            FUN_141264f40(self->callback, mode, 0);
            result = true;
        }
    }
    else
    {
        result = FUN_140dfd310(self, handle, value);
        if (self->count >= 0 && target != nullptr && target->unk168 == 0)
        {
            unsigned int limit = FUN_140d8ea40(self, DAT_1458e2998);
            int32_t count = self->count;
            FUN_140d8eb40(self, DAT_1458e2998, limit < (unsigned int)count ? limit : (unsigned int)count);
            self->count = -1;
        }
    }

    FUN_140ae20c0();
    return result;
}
}   // namespace f4m_140e9be00

// @f4 0x140e9bf30
#pragma push_macro("RESERVED_VIRTUAL")
#pragma push_macro("RESERVED_VIRTUALS_16")
#pragma push_macro("RESERVED_VIRTUALS_2")
#pragma push_macro("RESERVED_VIRTUALS_32")
#pragma push_macro("RESERVED_VIRTUALS_4")
#pragma push_macro("RESERVED_VIRTUALS_64")
#pragma push_macro("RESERVED_VIRTUALS_8")
namespace f4m_140e9bf30 {
class ExtraDataList;
class NiAVObject;
class TBO_InstanceData;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum class ENUM_FORM_ID : uint8_t
{
    kArmor = 0x1D
};

enum class ITEM_REMOVE_REASON
{
    kRemove
};

// Unused vtable entries in these partial class declarations.
#define RESERVED_VIRTUAL(name) virtual void ReservedVirtual##name() = 0
#define RESERVED_VIRTUALS_2(name) RESERVED_VIRTUAL(name##0); RESERVED_VIRTUAL(name##1)
#define RESERVED_VIRTUALS_4(name) RESERVED_VIRTUALS_2(name##0); RESERVED_VIRTUALS_2(name##1)
#define RESERVED_VIRTUALS_8(name) RESERVED_VIRTUALS_4(name##0); RESERVED_VIRTUALS_4(name##1)
#define RESERVED_VIRTUALS_16(name) RESERVED_VIRTUALS_8(name##0); RESERVED_VIRTUALS_8(name##1)
#define RESERVED_VIRTUALS_32(name) RESERVED_VIRTUALS_16(name##0); RESERVED_VIRTUALS_16(name##1)
#define RESERVED_VIRTUALS_64(name) RESERVED_VIRTUALS_32(name##0); RESERVED_VIRTUALS_32(name##1)

class TESForm
{
public:
    RESERVED_VIRTUALS_16(a);
    RESERVED_VIRTUALS_8(b);
    RESERVED_VIRTUALS_4(c);
    RESERVED_VIRTUAL(d);
    virtual bool GetPlayable(const TBO_InstanceData* instanceData) const;
    RESERVED_VIRTUALS_16(e);
    virtual bool IsBoundObject() const;
    RESERVED_VIRTUALS_4(f);
    RESERVED_VIRTUALS_2(g);
    RESERVED_VIRTUAL(h);
    virtual void Copy(TESForm* source);

protected:
    uint8_t formData[0x12];

public:
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};

class TESNPC : public TESBoundObject
{
public:
    TESObjectARMO* GetSkin() const;
};

class TESContainer
{
public:
    void FreeObjectList();
};

TESContainer* FUN_140154b60(TESForm* form, uint32_t componentType);

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BIPOBJECT
{
    BGSObjectInstance item;
    uint8_t modelData[0x20];
    NiAVObject* partClone;
    uint8_t animationData[0x20];
};

class BipedAnim
{
public:
    static const unsigned kSlotCount = 44;

    uint8_t header[0x10];
    BIPOBJECT objects[kSlotCount];
};

class TESObjectREFR : public TESForm
{
protected:
    uint8_t referenceData[0xC0];
    TESBoundObject* baseObject;

public:
    RESERVED_VIRTUALS_64(i);
    RESERVED_VIRTUALS_2(j);
    RESERVED_VIRTUAL(k);
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList> extraData, int count,
                                      TESObjectREFR* source, ITEM_REMOVE_REASON reason);
    RESERVED_VIRTUALS_32(l);
    RESERVED_VIRTUALS_4(m);
    RESERVED_VIRTUALS_2(n);
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;
};

#undef RESERVED_VIRTUALS_64
#undef RESERVED_VIRTUALS_32
#undef RESERVED_VIRTUALS_16
#undef RESERVED_VIRTUALS_8
#undef RESERVED_VIRTUALS_4
#undef RESERVED_VIRTUALS_2
#undef RESERVED_VIRTUAL

class Actor : public TESObjectREFR
{
    friend class PlayerCharacter;

public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    void CopyToInventoryActor(Actor* inventoryActor);
};

// src: PC_PDB_2019 0x140e9bf30
void PlayerCharacter::CopyToInventoryActor(Actor* inventoryActor)
{
    TESBoundObject* inventoryBase = inventoryActor->baseObject;
    inventoryBase->Copy(baseObject);
    FUN_140154b60(inventoryBase, 'TNCC')->FreeObjectList();

    const BSTSmartPointer<BipedAnim>& biped = GetBiped(false);
    if (biped) {
        TESObjectARMO* skin = GetNPC()->GetSkin();
        for (unsigned slotIndex = 0; slotIndex < BipedAnim::kSlotCount; ++slotIndex) {
            const BIPOBJECT& slot = biped->objects[slotIndex];
            if (slot.item.object && slot.item.object->IsBoundObject() && slot.partClone && skin != slot.item.object &&
                (slot.item.object->formType != ENUM_FORM_ID::kArmor ||
                 slot.item.object->GetPlayable(slot.item.instanceData))) {
                inventoryActor->AddObjecttoContainer(static_cast<TESBoundObject*>(slot.item.object),
                                                     BSTSmartPointer<ExtraDataList>(), 1, nullptr,
                                                     ITEM_REMOVE_REASON::kRemove);
            }
        }
    }
}
}   // namespace f4m_140e9bf30
#pragma pop_macro("RESERVED_VIRTUAL")
#pragma pop_macro("RESERVED_VIRTUALS_16")
#pragma pop_macro("RESERVED_VIRTUALS_2")
#pragma pop_macro("RESERVED_VIRTUALS_32")
#pragma pop_macro("RESERVED_VIRTUALS_4")
#pragma pop_macro("RESERVED_VIRTUALS_64")
#pragma pop_macro("RESERVED_VIRTUALS_8")
