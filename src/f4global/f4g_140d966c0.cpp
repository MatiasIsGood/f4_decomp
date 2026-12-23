#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "NiPointer.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "ActorValue.h"
#include "AIProcess.h"

class TESObjectCELL : public TESForm {
public:
    char cellComponents[0x20];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return ((sCellFlags >> bit) & 1) != 0; }
    TESForm* GetOwner() const;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};
class EquippedItemData : public NiRefObject {
public:
    virtual ~EquippedItemData();
};
class BGSEquipSlot;
struct EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline void destroyItems(unsigned count) {
        T* item = static_cast<T*>(data);
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            destroyItems(size);
            Deallocate();
            size = 0;
        }
    }
};
struct TorchCollector { BSScrapArray<EquippedItem>& items; };
extern float FUN_140e460c0(const AIProcess*);
extern void FUN_140dd7370(AIProcess*, unsigned char, TorchCollector*);
extern void FUN_140e768b0(AIProcess*, float);
class Calendar;
extern Calendar* DAT_1458d0ac0;
extern float FUN_140d1dae0(const Calendar*);
struct SkyColor { float red, green, blue; };
struct Sky {
    char skyState[0xcc];
    SkyColor ambient;
};
class TES {
public:
    char worldState[0x98];
    Sky* pSky;
};
extern TES* DAT_145aa4288;
extern float DAT_14372b3a0, DAT_14372b028, DAT_14372aff8, DAT_14372b010, DAT_14372a620;
// The receiver supplies both the actor value base and the process. Actor has no declaration for this method.
// src: PC_PDB_2019 0x140d966c0
bool CalculateDarkEnoughForTorch(Actor* actor) {
    bool dark = false;
    bool keepTorch = false;
    float hour = FUN_140d1dae0(DAT_1458d0ac0);
    const ActorValueInfo& nightEye = *ActorValue::QInstance().pNIGHT_EYE_BONUS;
    float bonus = actor->GetActorValue(nightEye) > 0.0f ? DAT_14372b3a0 : 0.0f;
    if (actor->pParentCell && actor->pParentCell->HasFlag(0)) {
        if (!actor->pParentCell->HasFlag(5) && !actor->pParentCell->GetOwner()) {
            float light = FUN_140e460c0(actor->pCurrentProcess);
            if (light > 100.0f) light = 100.0f;
            light -= bonus;
            if (light >= DAT_14372b028) {
                BSScrapArray<EquippedItem> torchArray;
                TorchCollector collector = {torchArray};
                FUN_140dd7370(actor->pCurrentProcess, 0x22, &collector);
                if (torchArray.size && !(light >= DAT_14372b028 + 2.0 * DAT_14372b028)) {
                    dark = true;
                    keepTorch = true;
                }
            } else {
                dark = true;
            }
        }
    } else {
        SkyColor color = DAT_145aa4288->pSky->ambient;
        if (hour > 20.0f || !(hour >= 6.0f)) {
            if (!(color.red + color.green + color.blue - bonus >= DAT_14372b010))
                dark = true;
        } else {
            if (!(color.red + color.green + color.blue - bonus >= DAT_14372aff8))
                dark = true;
        }
    }
    if (keepTorch)
        FUN_140e768b0(actor->pCurrentProcess, DAT_14372a620 * 5.0f);
    else
        FUN_140e768b0(actor->pCurrentProcess, DAT_14372a620);
    return dark;
}
