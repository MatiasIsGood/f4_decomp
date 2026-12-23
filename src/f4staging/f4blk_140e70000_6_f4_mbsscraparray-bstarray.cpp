// src/f4staging/f4blk_140e70000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "NiRefObject.h"

// @f4 0x140e76f60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e76f60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
enum MyWS { MWS_0 = 0, MWS_1 = 1, MWS_2 = 2, MWS_3 = 3 };
static __forceinline MyWS GetWS(const Actor* a) { return static_cast<MyWS>(a->nWeaponState); }

class BGSEquipSlot;
class NiNode;
struct BGSEquipTypeAccess {
    struct Methods {
        void* baseSlots[7];
        const BGSEquipSlot* (*GetEquipSlot)(const BGSEquipTypeAccess*, const void*);
    };
    const Methods* methods;
};
class TESObjectLIGH : public TESForm {
public:
    char boundObjectData[0xe0];
    BGSEquipTypeAccess equipType;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long count;

};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->count) == 0)
            delete data;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance item;
    char slotData[16];
    NiRefObject* equippedData;
    ~EquippedItem() {
        NiRefObject* data = equippedData;
        if (data)
            data->DecRefCount();
    }
};
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

template<class T> class ItemIterator {
public:
    explicit ItemIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    ItemIterator& operator++() { ++current; return *this; }
    bool operator!=(const ItemIterator& other) const { return current != other.current; }
private:
    T* current;
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() { Clear(); }
    void Clear() {
        T* element = static_cast<T*>(this->data);
        if (element) {
            DestroyElements(element, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
    static __forceinline void DestroyElements(T* element, unsigned int count) {
        for (unsigned int i = 0; i < count; ++i)
            element[i].~T();
    }
    ItemIterator<T> begin() { return ItemIterator<T>(!this->size ? 0 : static_cast<T*>(this->data)); }
    ItemIterator<T> end() { return ItemIterator<T>(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    template<class F> BSContainer::ForEachResult ForEach(F& visit) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        T* pCur = !this->size ? 0 : static_cast<T*>(this->data);
        T* pSpill;
        T** apSpill[1] = { &pSpill };
        *apSpill[0] = pCur;
        T* pEnd = !this->size ? 0 : static_cast<T*>(this->data) + this->size;
        for (; pCur != pEnd; ++pCur, *apSpill[0] = pCur) {
            result = visit(*pCur);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};
class ActorEquipManager {
public:
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, const BGSEquipSlot*, bool, bool, bool, bool, bool);
    void UnequipItems(Actor*, const BSScrapArray<EquippedItem>&, bool);
};
extern ActorEquipManager* DAT_1459d75c8;
extern Actor* DAT_145aa4388;
extern bool DAT_1437951a0;
extern float DAT_145b5b6d0;

struct MiddleHighProcessData {
    char pad0[0x3c0];
    void* torchBlocker;
    char pad3c8[0x7c];
    float torchTimer;
};
class AIProcess {
public:
    void ComputeShouldUseTorch(Actor* apActor);
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot*) const;
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

bool FUN_140d79b00(Actor*, bool);
bool FUN_1400243e0(const Actor*);
bool FUN_140da6f10(Actor*, Actor*);
bool FUN_140024370(const Actor*);
bool FUN_140d966c0(Actor*);
bool FUN_140e23070(const ActorState*, unsigned short);
TESObjectLIGH* FUN_1403ffbd0(const TESObjectREFR*);
void FUN_1403f6960(NiNode*, bool, bool);
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }

struct TorchCollector { BSScrapArray<EquippedItem>& items; };
void FUN_140e8a4a0(AIProcess*, unsigned char, const TorchCollector&);
class lambda_e232aac21399607187c788e62a77e6da {
public:
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
struct UnequipTorch {
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
BSContainer::ForEachResult FUN_140e87120(const UnequipTorch*, const EquippedItem&);
inline BSContainer::ForEachResult UnequipTorch::operator()(const EquippedItem& item) const {
    return FUN_140e87120(this, item);
}

struct SceneObjectAccess {
    struct Methods {
        void* baseSlots[4];
        NiNode* (*AsNode)(SceneObjectAccess*);
    };
    Methods* methods;
    NiNode* AsNode() { return methods->AsNode(this); }
};
struct ActorSceneAccess {
    struct Methods {
        void* prefix[140];
        SceneObjectAccess* (*Get3D)(const Actor*);
        void* actorSlots[113];
        bool (*CheckTorchState)(Actor*);
    };
    Methods* methods;
};
inline SceneObjectAccess* GetActor3D(const Actor* actor) {
    return reinterpret_cast<const ActorSceneAccess*>(actor)->methods->Get3D(actor);
}
// src: PC_PDB_2019 0x140e76f60
void AIProcess::ComputeShouldUseTorch(Actor* apActor) {
    if (!pMiddleHigh)
        return;

    if (!FUN_140d79b00(apActor, false) && !(pMiddleHigh && pMiddleHigh->torchBlocker) &&
        (!FUN_1400243e0(DAT_145aa4388) || !FUN_140da6f10(apActor, DAT_145aa4388))) {
        if (reinterpret_cast<ActorSceneAccess*>(apActor)->methods->CheckTorchState(apActor) ||
            FUN_140d79b00(apActor, false))
            return;

        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        FUN_140e8a4a0(this, 0x22, collect);
        lambda_e232aac21399607187c788e62a77e6da visitor = {apActor};
        if (torchArray.ForEach(visitor) == BSContainer::Stop)
            return;
        if (pMiddleHigh && !(pMiddleHigh->torchTimer >= 0.0f)) {

            bool useTorch = FUN_140d966c0(apActor);
            TESObjectLIGH* light = 0;
            if (useTorch && !torchArray.size && GetWS(apActor) >= MWS_3) {
                light = FUN_1403ffbd0(apActor);
                if (light && GetEquippedItem(light->equipType.methods->GetEquipSlot(&light->equipType, 0)).object)
                    useTorch = false;
            }
            if (useTorch) {
                if (!torchArray.size) {
                    if (!light)
                        light = FUN_1403ffbd0(apActor);
                    if (light)
                        { BGSObjectInstance inst(light, 0); DAT_1459d75c8->EquipObject(apActor, inst, 0, 1, 0, true, false, true, false, false); }
                }
                FUN_1403f6960(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, true, !DAT_1437951a0);
            } else {
                if (torchArray.size)
                    DAT_1459d75c8->UnequipItems(apActor, torchArray, false);
                FUN_1403f6960(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
            }
        } else if (pMiddleHigh) {
            pMiddleHigh->torchTimer -= DAT_145b5b6d0;
        }
    } else {
        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        FUN_140e8a4a0(this, 0x22, collect);
        UnequipTorch visitor = {apActor};
        torchArray.ForEach(visitor);

        Actor* player = DAT_145aa4388;
        if (player->nStance == 1 &&
            (!FUN_140e23070(player, 0x400) || PowerArmor::QActorInPowerArmor(*player)) &&
            !FUN_140024370(player) && FUN_140da6f10(apActor, DAT_145aa4388))
            FUN_1403f6960(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
    }
}
}   // namespace f4m_140e76f60
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
