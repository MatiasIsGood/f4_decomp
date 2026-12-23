#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

class Actor;
class AIProcess;
class BipedAnim;
class BGSEquipSlot;
class BSFadeNode;
class TESObjectCELL;
struct ActorVTable;

struct NiMatrix3
{
    float entries[3][3];
    bool ToEulerAnglesXYZ(float& x, float& y, float& z) const;
};

struct NiTransform
{
    NiMatrix3 rotation;
    char alignment[12];
    NiPoint3 translation;
    float translationPad;
    float scale;
    char alignmentEnd[12];
};

class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* AsNiNode();
    virtual void* AsSwitchNode();
    virtual void* AsGeometry();
    virtual BSFadeNode* AsBSFadeNode();

    char sceneData[0x60];
    NiTransform world;
    char boundsData[0x48];
    uint64_t flags;
};

template <class T>
struct NiPointer
{
    T* object;

    NiPointer(T* object = nullptr) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    void operator=(T* replacement)
    {
        if (object != replacement)
        {
            T* old = object;
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (old)
                old->DecRefCount();
        }
    }
};

class NiNode : public NiAVObject
{
public:
    char nodeData[0x18];
    struct
    {
        NiPointer<NiAVObject>* data;
        unsigned short growBy;
        unsigned short size;
    } children;

    NiAVObject* GetChildAt(unsigned short index) const
    {
        if (children.size <= index)
            return nullptr;
        return children.data[index].object;
    }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
};

struct InstanceDataPtr
{
    TBO_InstanceData* object;

    ~InstanceDataPtr()
    {
        TBO_InstanceData* instance = object;
        if (instance && _InterlockedDecrement(reinterpret_cast<long*>(&instance->refCount)) == 0)
            delete instance;
    }
};

class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;

    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& other);
};

struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    NiPointer<NiRefObject> data;
};

template <class T>
struct BSTArrayConstIterator
{
    const T* current;

    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other.current) {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++()
    {
        BSTArrayConstIterator<T>::operator++();
        return *this;
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = static_cast<T*>(data);
        if (size == 0)
            first = nullptr;
        return BSTArrayIterator<T>(first);
    }

    const T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(data) + size;
    }

    template <class Visitor, int (*Visit)(const Visitor*, const T&)>
    void ForEach(const Visitor& visitor)
    {
        BSTArrayIterator<T> item = begin();
        const T* last = end();
        if (item.current != last)
        {
            do
            {
                if (Visit(&visitor, *item) != 1)
                    break;
            } while ((++item).current != last);
        }
    }

    ~BSScrapArray()
    {
        T* item = static_cast<T*>(data);
        if (item)
        {
            DestructItems(item, 0, size);
            Deallocate();
            size = 0;
        }
    }

private:
    static __forceinline void DestructItems(T* items, uint32_t first, uint32_t count)
    {
        if (count)
        {
            // Q14: Walk the slot records by their instance-data member during destruction.
            const size_t instanceOffset = offsetof(T, item) + offsetof(BGSObjectInstance, instanceData);
            unsigned char* cursor = reinterpret_cast<unsigned char*>(&items[first].item.instanceData);
            size_t remaining = count;
            do
            {
                T* item = reinterpret_cast<T*>(cursor - instanceOffset);
                item->data.~NiPointer();
                reinterpret_cast<InstanceDataPtr*>(cursor)->~InstanceDataPtr();
                cursor += sizeof(T);
            } while (--remaining);
        }
    }
};

struct EquippedWeapon : EquippedItem {};

struct BSPointerHandle
{
    unsigned int index;
};

enum BIPED_OBJECT { BO_NONE = -1 };

class TESObjectREFR
{
public:
    BSHandleRefObject& HandleRefObject() { return handleRefObject; }
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT slot, ENUM_FORM_ID formType) const;

    ActorVTable* vtable;
    char formData[0x18];
    BSHandleRefObject handleRefObject;
    char referenceData[0x90];
    NiPoint3 angle;
    float anglePad;
    NiPoint3 location;
    float locationPad;
    TESForm* baseObject;
};

struct ObjectRefPtr
{
    TESObjectREFR* object;
    explicit ObjectRefPtr(TESObjectREFR* object) : object(object) {}
    ~ObjectRefPtr()
    {
        if (object)
            object->HandleRefObject().DecRefCount();
    }
};

template <class T>
struct CollectEquipped
{
    BSScrapArray<T>* array;
};

struct CollectEquippedWeapon
{
    const CollectEquipped<EquippedWeapon>* collect;
};

struct DropEquipped
{
    Actor* actor;
    NiPointer<NiAVObject>* model;
    bool* dying;
};

struct ActorVTable
{
    char formVirtuals[0x460];
    NiAVObject* (*Get3D)(Actor*);
    char referenceVirtuals[0xa0];
    const BipedAnim* (*GetBiped)(Actor*, bool);
    char actorVirtuals[0xf0];
    bool (*IsDead)(Actor*, bool);
    char inventoryVirtuals[0x150];
    const BSPointerHandle* (*DropObject)(Actor*, BSPointerHandle*, const BGSObjectInstance*,
        TESObjectCELL*, int, const NiPoint3*, const NiPoint3*);
};

class Actor : public TESObjectREFR
{
public:
    char stateBase[0x48];
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned stateFlags : 11;
    char actorData[0x1cc];
    AIProcess* currentProcess;

    void DropAddOnObjects();
};

extern "C" {
extern TESObjectREFR* DAT_145aa4388;
extern NiPoint3 DAT_145c08da0;

BIPED_OBJECT FUN_1403f5f00(Actor*);
const BGSEquipSlot* FUN_14013f670(const BGSObjectInstance*);
bool FUN_1403fb640(Actor*, const BGSObjectInstance*, const BGSEquipSlot*);
void FUN_1403fded0(Actor*, TESForm*, TESObjectCELL*, TESForm*);
NiNode* FUN_140e70f80(AIProcess*, const BipedAnim*);
void FUN_141b906a0(const NiMatrix3*, float*, float*, float*);
void FUN_14000ac90(const BSPointerHandle*, TESObjectREFR**);
void FUN_140482d70(Actor*, TESObjectREFR*);
void FUN_140401970(TESObjectREFR*, NiAVObject*);
void FUN_140dd7370(AIProcess*, unsigned char, const CollectEquipped<EquippedItem>*);
void FUN_140dd7880(AIProcess*, unsigned char, const CollectEquippedWeapon*);
int FUN_140dc7c10(const DropEquipped*, const EquippedItem&);
int FUN_140dc7e70(const DropEquipped*, const EquippedWeapon&);
void FUN_1427d26b0(BSFadeNode*, unsigned int);
}

// src: PC_PDB_2019 0x140d78810
void Actor::DropAddOnObjects()
{
    if (currentProcess)
    {
        bool dying = lifeState == 1 || vtable->IsDead(this, true);
        NiPointer<NiAVObject> model;
        const BIPED_OBJECT shieldSlot = FUN_1403f5f00(this);
        BGSObjectInstance addon(nullptr, nullptr);
        if (shieldSlot != BO_NONE)
        {
            addon = GetEquippedObject(shieldSlot, static_cast<ENUM_FORM_ID>(0));
            if (addon.object && FUN_1403fb640(this, &addon, FUN_14013f670(&addon))
                && addon.object && (addon.object->cFormType != 0x1d
                    || addon.object->GetPlayable(addon.instanceData.object)))
            {
                const BipedAnim* biped = vtable->GetBiped(this, false);
                NiNode* shieldBone = FUN_140e70f80(currentProcess, biped);
                const NiPoint3& origin = shieldBone ? shieldBone->world.translation : location;
                NiPoint3 point;
                point.x = origin.x;
                point.y = origin.y;
                point.z = origin.z;
                NiPoint3 rotation;
                if (shieldBone)
                {
                    FUN_141b906a0(&shieldBone->world.rotation, &rotation.x, &rotation.y, &rotation.z);
                    model = shieldBone->GetChildAt(0);
                }
                else
                {
                    rotation.x = DAT_145c08da0.x;
                    rotation.y = DAT_145c08da0.y;
                    rotation.z = DAT_145c08da0.z;
                }

                if (dying)
                    FUN_1403fded0(this, addon.object, nullptr, DAT_145aa4388->baseObject);

                BSPointerHandle droppedHandle;
                const BSPointerHandle* handle =
                    vtable->DropObject(this, &droppedHandle, &addon, nullptr, 1, &point, &rotation);
                TESObjectREFR* reference = nullptr;
                FUN_14000ac90(handle, &reference);
                ObjectRefPtr dropped(reference);
                FUN_140482d70(this, dropped.object);
                if (dropped.object)
                    FUN_140401970(dropped.object, model.object);
            }
        }

        BSScrapArray<EquippedItem> torches;
        {
            const CollectEquipped<EquippedItem> collect = { &torches };
            FUN_140dd7370(currentProcess, 0x22, &collect);
        }
        const DropEquipped dropTorch = { this, &model, &dying };
        torches.ForEach<DropEquipped, FUN_140dc7c10>(dropTorch);

        BSScrapArray<EquippedWeapon> weapons;
        {
            const CollectEquipped<EquippedWeapon> collect = { &weapons };
            const CollectEquippedWeapon collectWeapon = { &collect };
            FUN_140dd7880(currentProcess, 0x2b, &collectWeapon);
        }
        const DropEquipped dropWeapon = { this, &model, &dying };
        weapons.ForEach<DropEquipped, FUN_140dc7e70>(dropWeapon);

        NiPointer<NiAVObject> scene(vtable->Get3D(this));
        if (scene.object)
        {
            scene.object->flags &= ~(1ull << 30);
            const uint64_t lowFlags = static_cast<int32_t>(scene.object->flags);
            if (static_cast<unsigned char>(lowFlags >> 14) & 1)
            {
                BSFadeNode* fade = scene.object->AsBSFadeNode();
                if (fade)
                    FUN_1427d26b0(fade, ~0u);
            }
        }
    }
}
