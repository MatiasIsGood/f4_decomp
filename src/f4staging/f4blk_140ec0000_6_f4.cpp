// src/f4staging/f4blk_140ec0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ec6ba0
namespace f4m_140ec6ba0 {
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    char components[0x148 - sizeof(TESBoundObject)];
    struct { int time; } data;
};
class NiLight : public NiRefObject {};
class BSLight : public NiRefObject {
public:
    char lightState[0xb8 - sizeof(NiRefObject)];
    NiLight* spLight;
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
};
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xc28 - sizeof(Actor)];
    BSLight* firstPersonLight;
    BSLight* thirdPersonLight;
};
struct NiAVObject { char nodeState[0x108]; unsigned flags; };
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance;
extern void FUN_1402f7b50(BGSObjectInstance*, TESForm*, TBO_InstanceData*);
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) {
        FUN_1402f7b50(this, form, data);
    }
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
class ActorEquipManager;
class BGSEquipSlot;
extern ActorEquipManager* DAT_1459d75c8;
extern PlayerCharacter* DAT_145aa4388;
extern float DAT_145b5b6d0;
extern float FUN_1401ac3e0(BGSInventoryList*, float);
extern bool FUN_140e1c0b0(ActorEquipManager*, Actor*, const BGSObjectInstance&, unsigned, const BGSEquipSlot*, unsigned, bool, bool, bool, bool, const BGSEquipSlot*);
extern bool FUN_1403f8b20(const TESObjectREFR*, REFR_LIGHT&);
extern void FUN_1403216b0(TESObjectLIGH*, const NiPointer<NiLight>&, TESObjectREFR*, float);
template <class T, unsigned N>
class StackIndexStorage {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T *heap;
    T buffer[N];
  };
  const T *GetData() const { return local ? buffer : heap; }
};
extern void FUN_141b11be0(StackIndexStorage<unsigned, 4> *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
struct SmallStackArray : StackIndexStorage<unsigned, 4>, BSTArrayBase {
  SmallStackArray() {
    capacity = 0;
    local = 1;
    FUN_141b10d00(this);
  }
  ~SmallStackArray() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct RemoveItemData {
  SmallStackArray StackDataA;
  TESBoundObject *pObject;
  int iNumber;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
  RemoveItemData(TESBoundObject *obj, int n, unsigned reason, TESObjectREFR *dst) : pObject(obj), iNumber(n), eReason(reason), pOtherContainer(dst), pDropLoc(0), pRotate(0) {}
};

struct PlayerMethods {
    void* formMethods[0x6d];
    unsigned* (*RemoveItem)(PlayerCharacter*, unsigned*, RemoveItemData&);
    void* referenceMethods[0x8b-0x6e];
    NiAVObject* (*Get3D)(PlayerCharacter*, bool);
};
inline const PlayerMethods& Methods(PlayerCharacter* actor) { return **reinterpret_cast<PlayerMethods**>(actor); }
struct EquippedItem {
    TESObjectLIGH* object;
    TBO_InstanceData* instanceData;
    BGSEquipSlot* slot;
};
struct lambda_a9a889ce7eb889ac65e5fa8e614b21d9 {
    PlayerCharacter* player;
    float* delta;
    int operator()(const EquippedItem& arEquippedItem) const;
};
// src: PC_PDB_2019 0x140ec6ba0
int lambda_a9a889ce7eb889ac65e5fa8e614b21d9::operator()(const EquippedItem& arEquippedItem) const {
    TESObjectLIGH* light = arEquippedItem.object;
    if (float(light->data.time) >= 0.0f &&
        (!player->pInventoryList || !(FUN_1401ac3e0(player->pInventoryList, -DAT_145b5b6d0) > 0.0f))) {
        FUN_140e1c0b0(DAT_1459d75c8, DAT_145aa4388, BGSObjectInstance(light, 0), 1, arEquippedItem.slot, ~0u, false, false, true, false, 0);
        RemoveItemData data(light, 1, 0, 0);
        unsigned removed;
        Methods(player).RemoveItem(player, &removed, data);
    }
    REFR_LIGHT lightData;
    if (FUN_1403f8b20(player, lightData) && player->firstPersonLight && player->thirdPersonLight) {
        if (lightData.spLight.m_pObject == player->firstPersonLight->spLight && (Methods(player).Get3D(player, true)->flags & 1))
            lightData.spLight = player->thirdPersonLight->spLight;
        else if (lightData.spLight.m_pObject == player->thirdPersonLight->spLight && (Methods(player).Get3D(player, false)->flags & 1))
            lightData.spLight = player->firstPersonLight->spLight;
        FUN_1403216b0(light, lightData.spLight, player, *delta);
    }
    return 1;
}
}   // namespace f4m_140ec6ba0
