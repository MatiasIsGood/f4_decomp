// src/f4staging/f4blk_140e20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e2c3e0
namespace f4m_140e2c3e0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
class BGSEquipSlot;
class BGSEquipIndex {
public:
    unsigned uiIndex;
};
class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0) delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class TESObjectWEAP;
class EquippedItemData : public NiRefObject {};
class EquippedWeaponData : public EquippedItemData {
public:
    char weaponState[0x98];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    EquippedWeaponData(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex);
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object) {
        if (object != m_pObject) {
            if (object) object->IncRefCount();
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};
class EquippedItem {
public:
    EquippedItem(const BGSObjectInstance& item, const BGSEquipSlot* slot, BGSEquipIndex index, EquippedItemData* data)
        : Item(item), pEquipSlot(slot), EquipIndex(index), spData(data) {}
    bool operator>(const EquippedItem& rhs) const { return EquipIndex.uiIndex > rhs.EquipIndex.uiIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    bool Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;

    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

class MiddleHighProcessData {
public:
    char processData[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};
class AIProcess;
extern BSSpinLock* FUN_140e7ace0(const AIProcess*);
class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    void NotifyItemEquipped(Actor*, const EquippedItem&);
    void SetEquippedItem(Actor*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
};

// src: PC_PDB_2019 0x140e2c3e0
void AIProcess::SetEquippedItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) throw() {
    MemoryContextScope context(0x70);
    if (pMiddleHigh) {
        BGSEquipIndex equipIndex = apActor->GetEquipIndex(apSlot);
        NiPointer<EquippedItemData> data;
        if (arItem.pObject->cFormType == 0x2b)
            data = new EquippedWeaponData(apActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem), equipIndex);
        EquippedItem insertedItem(arItem, apSlot, equipIndex, data.m_pObject);
        {
            BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(this));
            SortedInsert(pMiddleHigh->EquippedItems, insertedItem);
        }
        NotifyItemEquipped(apActor, insertedItem);
    }
}
}   // namespace f4m_140e2c3e0

// @f4 0x140e2ca00
namespace f4m_140e2ca00 {
class NiAVObject { public: char pad[0xa0]; NiPoint3 worldTranslate; };
class BSISoundDescriptor { public: struct ExtraResolutionData; virtual ~BSISoundDescriptor(); };
class TESForm { public: virtual ~TESForm(); char pad08[0x12]; unsigned char formType; };
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class TESAmmo;
class TESBoundObject : public TESForm {};
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); };

class BGSEquipIndex { public: unsigned int uiIndex; };

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad08[8];
        BGSSoundDescriptorForm* pAttackSound;      // 10
        BGSSoundDescriptorForm* pAttackSound2D;    // 18
        char pad20[8];
        BGSSoundDescriptorForm* pEquipSound;       // 28
        char pad30[0x38];
        TESAmmo* pAmmo;                             // 68
    };
    char padWeap[0x198 - 0x20];
    InstanceData weaponData;                        // 198

    TESAmmo* GetAmmo(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAmmo : weaponData.pAmmo; }
    BGSSoundDescriptorForm* GetAttackSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound : weaponData.pAttackSound; }
    BGSSoundDescriptorForm* GetAttackSound2D(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound2D : weaponData.pAttackSound2D; }
    BGSSoundDescriptorForm* GetEquipSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pEquipSound : weaponData.pEquipSound; }
};

struct BGSObjectInstance {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    BGSEquipIndex EquipIndex;
    void* spData;
};

class Actor {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& arEmitterPosition) const;
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};
class BSAudio : public BSAudioManager {};
extern BSAudio& FUN_141ac9a70();
static inline float GetListenerDistance(const NiPoint3& arPosition) { return FUN_141ac9a70().GetListenerDistance(arPosition); }

struct ActorInventoryEvent {
    unsigned int eType;
    BGSEquipIndex EquipIndex;
};

class AIProcess;
extern void FUN_140e79aa0(AIProcess* self, const ActorInventoryEvent& arEvent);
class AIProcess {
public:
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
    void NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem);
};

// src: PC_PDB_2019 0x140e2ca00
void AIProcess::NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem)
{
    if (arEquippedItem.Item.pObject->formType == 0x2b) {
        SetCurrentAmmo(arEquippedItem.EquipIndex, static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAmmo(arEquippedItem.Item.pInstanceData));
        float fDistance = apActor->Get3D() ? GetListenerDistance(apActor->Get3D()->worldTranslate) : 0.0f;
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData)) {
            FUN_141ac9a70().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData)) {
            FUN_141ac9a70().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData), fDistance, 0x12, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData)) {
            FUN_141ac9a70().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        ActorInventoryEvent Event;
        Event.eType = 0;
        Event.EquipIndex = arEquippedItem.EquipIndex;
        FUN_140e79aa0(this, Event);
    }
}
}   // namespace f4m_140e2ca00

// @f4 0x140e2cbe0
namespace f4m_140e2cbe0 {
extern "C" void FUN_140e6f680(void* self, int value);
extern "C" void FUN_140e79aa0(void* self, void* data);

struct Cls_140e2cbe0 {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint8_t unk1c[0x04];
    void* f20;
};

extern "C" void FUN_140e2cbe0(void* self, void* unused, Cls_140e2cbe0* obj)
{
    uint8_t* p = *reinterpret_cast<uint8_t**>(obj);
    if (p[0x1a] == 0x2b) {
        FUN_140e6f680(obj->f20, 0);
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = obj->f18;
        FUN_140e79aa0(self, &local);
    }
}
}   // namespace f4m_140e2cbe0

// @f4 0x140e2cc60
namespace f4m_140e2cc60 {
// movzx eax, byte ptr [rcx + 0xe2]. // src: reasoned name

unsigned char FUN_140e2cc60(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe2);
}
}   // namespace f4m_140e2cc60

// @f4 0x140e2cc70
namespace f4m_140e2cc70 {
struct Obj {
    char m_pad[0xe2];
    unsigned char m_value;
};

void FUN_140e2cc70(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2cc70

// @f4 0x140e2cc80
namespace f4m_140e2cc80 {
class Actor;
class TESPackage;
class BSFixedString;
class UI;

extern void* DAT_1458d0898;
extern Actor* DAT_1459d6fd0;
extern float DAT_142c48d60;

bool FUN_140d8a610(Actor* actor);
int FUN_140718fa0(TESPackage* package);
const BSFixedString& FUN_14204baf0();
bool FUN_142042160(UI* ui, const BSFixedString& menu);
void FUN_140daeda0(Actor* actor, float value);
bool FUN_140dff2b0(const Actor* actor);

struct TESPackage140e2cc80
{
    uint8_t pad00[0x24];
    int8_t kind;
};

class AIProcess
{
public:
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
};

// src: PC_PDB_2019 0x140e2cc80
bool AIProcess::CanProcessPackage(Actor* apActor, TESPackage* apPackage) const
{
    bool result = true;

    if (apActor != nullptr)
    {
        if (FUN_140d8a610(apActor))
        {
            UI* ui = (UI*)DAT_1458d0898;
            if (FUN_142042160(ui, FUN_14204baf0()))
            {
                FUN_140daeda0(apActor, DAT_142c48d60);
                result = false;
            }
        }

        if (result)
        {
            if (apActor != DAT_1459d6fd0)
            {
                if (FUN_140dff2b0(apActor))
                {
                    if (FUN_140718fa0(apPackage) != 4)
                    {
                        int kind = (int)((TESPackage140e2cc80*)apPackage)->kind;
                        result = ((kind - 0x1a) == 0) || ((kind - 0x1a) == 0x10);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140e2cc80

// @f4 0x140e2cd40
namespace f4m_140e2cd40 {
extern int8_t DAT_145ac73e1;
extern uint32_t DAT_145ac73e8;
extern uint32_t DAT_145ac73ec;

uint32_t FUN_140e2cd40()
{
    return (DAT_145ac73ec << 4 | DAT_145ac73e8) << 9 | DAT_145ac73e1;
}
}   // namespace f4m_140e2cd40

// @f4 0x140e2cd70
namespace f4m_140e2cd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
    uint8_t pad28[0x94];
    int mbc;
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void FUN_14000ab60(void*, void*);
Object3* FUN_14072a210(void*, void*);
int FUN_140e701e0(void*, void*, void*);
void* FUN_140e72bb0(void*);

void FUN_140e2cd70(Object* apArg1, void* apArg2)
{
    unsigned char tmp[4];
    int tmp2;
    Object4* tmp3;
    int tmp4;
    void* result = FUN_140e72bb0(apArg1);
    Object2* value2;
    if (result != 0)
    {
        value2 = (Object2*)result;
    }
    else
    {
        value2 = (Object2*)apArg1->m20;
    }
    void* value16 = value2;
    if (value2 != 0 && value2->m40 != 0)
    {
        Object3* result2 = (Object3*)(FUN_14072a210(value2->m40, tmp));
        void* value15 = value2;
        if (result2->m0 != 0)
        {
            (Object3*)(FUN_14072a210(value2->m40, &tmp2));
            tmp3 = 0;
            FUN_14000ab60(&tmp2, &tmp3);
            void* value14 = tmp3;
            if (tmp3 != 0)
            {
                Object5* value10 = (Object5*)tmp3;
                if ((((uint8_t)(tmp3->m10 >> 5) & 1)) == 0 && tmp2 != apArg1->mbc)
                {
                    void* value9;
                    if (apArg1->m8 != 0)
                    {
                        tmp4 = tmp2;
                        void* value6 = tmp3;
                        FUN_140e701e0(apArg1, apArg2, &tmp4);
                        value9 = value6;
                    }
                    else
                    {
                        apArg1->mbc = tmp2;
                        value9 = tmp3;
                    }
                    value10 = (Object5*)value9;
                }
                Object6* sub = (Object6*)&value10->m20;
                long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result6 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value14 = value10;
            }
            value15 = value14;
        }
        value16 = value15;
    }
}
}   // namespace f4m_140e2cd70
