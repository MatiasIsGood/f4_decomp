// src/f4staging/f4blk_140eb0000_1_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"

// @f4 0x140eb1070
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140eb1070 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
// Partial views. The light transform and the two ownership roles are inferred.
class NiLight : public NiRefObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extra;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};
struct PlayerLight {
    NiLight* light;
    bool relativeToPlayer;
};
class EquippedItemInstance {
public:
    virtual ~EquippedItemInstance();
    long refCount;
};
struct EquipmentRefs {
    EquippedItemInstance* instance;
    const void* equipSlot;
    const void* equipData;
    NiRefObject* model;

    void Release() {
        NiRefObject* currentModel = model;
        if (currentModel) currentModel->DecRefCount();
        EquippedItemInstance* old = instance;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
};
struct EquippedItem { TESBoundObject* object; EquipmentRefs refs; };
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
struct TorchArray : BSScrapArrayAllocator, BSTArrayBase {
    void Initialize() {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        FUN_141b10d00(this);
    }
    void Clear() {
        EquippedItem* item = static_cast<EquippedItem*>(data);
        if (item) {
            if (size) {
                uintptr_t refs = reinterpret_cast<uintptr_t>(&item->refs);
                size_t remaining = size;
                do {
                    reinterpret_cast<EquipmentRefs*>(refs)->Release();
                    refs += sizeof(EquippedItem); // Q14: iterate over the same subobject at the item stride.
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template<class T>
struct LightIterator {
    T* cursor;
    LightIterator(T* p) : cursor(p) {}
    T*& unwrap() { return cursor; }
    LightIterator(const LightIterator& other) : cursor(other.cursor) {}
};

class PlayerCharacter;
struct CollectTorches {
    TorchArray& items;
};
struct UpdateTorch {
    PlayerCharacter* player;
    float& delta;
};
void FUN_140ecfa80(AIProcess*, unsigned char, const CollectTorches&);
int FUN_140ec6ba0(const UpdateTorch*, const EquippedItem&);

class PlayerCharacter : public Actor {
public:
    virtual void UpdateRefLight(float afDelta);

    // src: PC_PDB_2019 PlayerCharacter::PlayerLights, not in the shared headers yet.
    BSTArray<PlayerLight,BSTArrayHeapAllocator>& GetPlayerLights() {
        return *reinterpret_cast<BSTArray<PlayerLight,BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0x7b0);
    }

    bool SkipLightTranslation() {
        typedef bool (*Query)(PlayerCharacter*);
        return (*reinterpret_cast<Query**>(this))[142](this);
    }
};

// src: PC_PDB_2019 0x140eb1070
void PlayerCharacter::UpdateRefLight(float afDelta) {
    TorchArray torchArray;
    torchArray.Initialize();
    CollectTorches collect = {torchArray};
    FUN_140ecfa80(pCurrentProcess, 0x22, collect);
    UpdateTorch update = {this, afDelta};
    EquippedItem* first = static_cast<EquippedItem*>(torchArray.data);
    LightIterator<EquippedItem> it = torchArray.size == 0 ? nullptr : first;
    LightIterator<EquippedItem> end = torchArray.size == 0 ? nullptr : first + torchArray.size;
    // Q14: keep both advancing iterators by reference.
    EquippedItem*& itRef = it.unwrap();
    while (itRef != end.cursor) {
        if (FUN_140ec6ba0(&update, *itRef) != 1) break;
        ++itRef;
    }
    const NiPoint3 location = data.Location;
    if (!SkipLightTranslation()) {
        auto& lights = GetPlayerLights();
        LightIterator<PlayerLight> light = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data);
        LightIterator<PlayerLight> last = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data) + lights.size;
        for (PlayerLight*& entry = light.unwrap(); entry != last.cursor; ++entry) {
            if (entry->relativeToPlayer) {
                NiLight* ref = entry->light;
                ref->world.m_Translate = location + ref->world.m_Translate;
            }
        }
    }
    torchArray.Clear();
}
}   // namespace f4m_140eb1070
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
