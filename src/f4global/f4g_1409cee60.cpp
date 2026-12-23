#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

class Actor;
class BGSKeyword;
class BGSObjectInstanceExtra;
class BGSPrimitive;
class BSInputDeviceManager;
class INSTANCE_FILTER;
class NiAVObject;
class PlayerCharacter;
class TESDataHandler;
class TESFurniture;
class TESNPC;
class TESObjectARMO;
class TESObjectCELL;
class TESWorldSpace;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};

template<class T, class Bits>
class BSPointerHandle : public Bits {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

class ExtraDataList {
public:
    long refCount;
    ~ExtraDataList();

    __forceinline void Destroy()
    {
        this->~ExtraDataList();
        MemoryManager::Instance().Deallocate(this, false);
    }
};

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleReference()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[16];
        void* pExternal;
    } Buffer;
    BSTSmallArrayHeapAllocatorCore() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    void Deallocate();
};

struct RemoveItemStacks : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~RemoveItemStacks()
    {
        if (uiUsingInternalBuffer || Buffer.pExternal) {
            Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct __declspec(align(16)) RemoveItemData {
        __forceinline explicit RemoveItemData(TESBoundObject* object)
            : pObject(object), iNumber(1), eReason(0), pOtherContainer(nullptr),
              pDropLoc(nullptr), pRotate(nullptr) {}

        RemoveItemStacks StackDataA;
        TESBoundObject* pObject;
        int iNumber;
        int eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    struct ReferenceVTable {
        void* beforeRemoveItem[109];
        ReferenceHandle* (*RemoveItem)(TESObjectREFR*, ReferenceHandle*, const RemoveItemData&);
        void* beforeGetFullyLoaded3D[31];
        NiAVObject* (*GetFullyLoaded3D)(TESObjectREFR*);
        void* beforeGetHeading[57];
        float (*GetHeading)(const TESObjectREFR*);
    };

    const ReferenceVTable& VTable() const
    {
        return **reinterpret_cast<const ReferenceVTable* const*>(this);
    }

    unsigned char eventInterfaces[0x88];
    TESObjectCELL* pParentCell;
    struct {
        NiPoint3 Angle;
        float anglePadding;
        NiPoint3 Location;
        float locationPadding;
        TESBoundObject* pObjectReference;
        void* padding;
    } data;
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
};

class TESNPC {
public:
    TESFurniture* GetPowerArmorFurniture() const { return pPowerArmorFurn; }

    unsigned char npcData[0x2a8];
    TESFurniture* pPowerArmorFurn;
};

template<class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}

    void Assign(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* oldObject = m_pObject;
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (oldObject)
                oldObject->ReleaseHandleReference();
        }
    }

    void Assign(T* object)
    {
        if (m_pObject != object) {
            T* oldObject = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->ReleaseHandleReference();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->ReleaseHandleReference();
    }
};

typedef NiPointer<TESObjectREFR> ReferencePointer;
class HandleManager;

struct HandleEntry {
    unsigned flags;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle,
                                NiPointer<T>& result)
    {
        unsigned bits = handle.iBits;
        if (bits) {
            unsigned index = bits & 0x1fffff;
            unsigned generation = bits & 0x3e00000;
            const HandleEntry& entry = DAT_1438cd030[index];
            result.Assign(static_cast<T*>(entry.object));
            const unsigned flags = entry.flags;
            if ((flags & 0x4000000) && (flags & 0x3e00000) == generation
                && (static_cast<const BSHandleRefObject*>(result.m_pObject)->NiRefObject::GetRefCount() >> 11) == index)
                return result.m_pObject != nullptr;
            handle.iBits = 0;
        }
        result.Assign(nullptr);
        return result.m_pObject != nullptr;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandleManager;

extern const unsigned char DAT_142c56418[];

struct NEW_REFR_DATA {
    const void* vtable;
    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESFurniture* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    ExtraDataList* spExtra;
    INSTANCE_FILTER* pInstanceFilter;
    BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;

    __forceinline NEW_REFR_DATA(const NiPoint3& location, float heading, TESFurniture* object,
                  TESObjectCELL* cell, TESWorldSpace* world)
        : vtable(DAT_142c56418), kLocation(location), kDirection(0.0f, 0.0f, heading), pObject(object),
          pInterior(cell), pWorld(world), pReference(nullptr), pAddPrimitive(nullptr),
          pAdditionalData(nullptr), spExtra(nullptr), pInstanceFilter(nullptr), pModExtra(nullptr),
          uiMaxLevel(0), bForcePersist(false), bClearStillLoadingFlag(true),
          bInitializeScripts(true), bInitiallyDisabled(false)
    {}
};

extern const char DAT_142d11290[];
extern bool DAT_143758930;
extern ReferenceHandle DAT_1438cce04;
extern TESDataHandler* DAT_1458cf080;
extern Actor* DAT_1459d6fd0;
extern BSInputDeviceManager* DAT_145a5f668;
extern PlayerCharacter* DAT_145aa4388;
extern bool DAT_146732e05;
extern __declspec(thread) unsigned DAT_146a8c9c0;

class MemoryContextScope {
    unsigned previous;

public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

bool FUN_140023f30(const ExtraDataList*, unsigned char);
unsigned FUN_14003b9a0(const BGSObjectInstanceExtra*, unsigned);
BGSObjectInstanceExtra* FUN_1400436a0(const ExtraDataList*, unsigned char);
void FUN_140099b50(ExtraDataList*, const ReferenceHandle&);
bool FUN_140099b90(const ExtraDataList*, ReferenceHandle&);
unsigned char FUN_140099c90(const ExtraDataList*);
void FUN_140099cc0(ExtraDataList*, unsigned char);
ReferenceHandle* FUN_1401140b0(TESDataHandler*, ReferenceHandle*, NEW_REFR_DATA&);
BGSKeyword* FUN_1401e2990();
bool FUN_1403f4d70(const TESObjectREFR*);
void FUN_1403f7520(TESObjectREFR*, const char*, unsigned);
TESBoundObject* FUN_14040bc80(const TESObjectREFR*);
void FUN_14040bf90(TESObjectREFR*, float);
void FUN_14040c060(TESObjectREFR*, const NiPoint3&);
void FUN_14040c190(TESObjectREFR*, float);
void FUN_14040d170(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void FUN_14040da90(TESObjectREFR*, bool);
TESWorldSpace* FUN_14040f290(const TESObjectREFR*);
void FUN_14047c6e0(TESObjectREFR*, TESObjectREFR*, bool);
void FUN_14047f0e0(TESObjectREFR*, TESForm*);
TESObjectREFR* FUN_140481000(const TESObjectREFR*, BGSKeyword*);
void FUN_140481020(TESObjectREFR*, TESObjectREFR*, BGSKeyword*);
TESObjectARMO* FUN_1409cb3f0(Actor&, bool);
void FUN_1409ce020(Actor&, TESObjectREFR&);
void FUN_1409ce860(Actor&, int);
TESBoundObject* FUN_1409d18c0(TESObjectREFR&);
ExtraDataList* FUN_1409d1a20(Actor&, TESObjectARMO*);
int FUN_140db8920(const Actor*);
void FUN_140eb5da0(PlayerCharacter*, Actor*);
void FUN_141b2c080(BSInputDeviceManager*, int, bool);

namespace PowerArmor {
TESFurniture* GetDefaultFrameFurniture();

// src: PC_PDB_2019 0x1409cee60
void SwitchFromPowerArmorStart(Actor& arWearer)
{
    bool createdFurniture = false;
    ReferenceHandle hArmorFurniture = DAT_1438cce04;
    const unsigned char armorState = FUN_140099c90(arWearer.spExtraList);
    FUN_140099b90(arWearer.spExtraList, hArmorFurniture);
    ReferencePointer sparmorFurniture;
    ReferenceHandleManager::GetSmartPointer(hArmorFurniture, sparmorFurniture);

    TESObjectREFR*& furniture = sparmorFurniture.m_pObject;
    if (armorState != 2 || (furniture && furniture->VTable().GetFullyLoaded3D(furniture)))
        return;

    if (&arWearer == DAT_1459d6fd0) {
        FUN_141b2c080(DAT_145a5f668, 1, false);
        DAT_146732e05 = false;
        FUN_140eb5da0(DAT_145aa4388, nullptr);
    }

    // Q14: The two requests occupy adjoining, independently aligned storage.
    struct {
        __declspec(align(16)) unsigned char removal[sizeof(TESObjectREFR::RemoveItemData)];
        __declspec(align(16)) unsigned char creation[sizeof(NEW_REFR_DATA)];
    } requests;
    if (hArmorFurniture.iBits == DAT_1438cce04.iBits) {
        TESFurniture* frame = arWearer.GetNPC() ? arWearer.GetNPC()->GetPowerArmorFurniture() : NULL;
        if (frame || (frame = GetDefaultFrameFurniture())) {
            const float heading = arWearer.VTable().GetHeading(&arWearer);
            TESObjectCELL* cell = arWearer.pParentCell;
            TESWorldSpace* world = FUN_14040f290(&arWearer);
            NEW_REFR_DATA& refData =
                *new (requests.creation) NEW_REFR_DATA(arWearer.data.Location, heading, frame, cell, world);
            ReferenceHandle result;
            hArmorFurniture = *FUN_1401140b0(DAT_1458cf080, &result, refData);
            if (hArmorFurniture.iBits != DAT_1438cce04.iBits) {
                {
                    ReferencePointer newFurniture;
                    ReferenceHandleManager::GetSmartPointer(hArmorFurniture, newFurniture);
                    sparmorFurniture.Assign(newFurniture);
                }
                FUN_140099b50(arWearer.spExtraList, hArmorFurniture);
                createdFurniture = true;
                FUN_14047f0e0(furniture,
                    reinterpret_cast<TESForm*>(FUN_14040bc80(&arWearer)));
                if (!FUN_140481000(&arWearer, FUN_1401e2990()) && furniture)
                    FUN_140481020(&arWearer, furniture, FUN_1401e2990());
            }
            ExtraDataList* extra = refData.spExtra;
            if (extra) {
                if (_InterlockedDecrement(&extra->refCount) == 0)
                    extra->Destroy();
            }
        }
        if (hArmorFurniture.iBits == DAT_1438cce04.iBits)
            return;
    }

    MemoryContextScope memoryContext(101);
    if (furniture) {
        FUN_14047c6e0(furniture, &arWearer, true);
        TESObjectARMO* armor = FUN_1409cb3f0(arWearer, false);
        ExtraDataList* stack = FUN_1409d1a20(arWearer, armor);
        BGSObjectInstanceExtra* instance = stack ? FUN_1400436a0(stack, 0x35) : nullptr;
        if (!instance || !FUN_14003b9a0(instance, 0)) {
            TESBoundObject* battery = FUN_1409d18c0(*furniture);
            if (battery) {
                TESObjectREFR::RemoveItemData& data =
                    *new (requests.removal) TESObjectREFR::RemoveItemData(battery);
                ReferenceHandle removed;
                furniture->VTable().RemoveItem(furniture, &removed, data);
                data.~RemoveItemData();
            }
        }

        if (FUN_140db8920(&arWearer) <= 0 && DAT_143758930 && FUN_1403f4d70(&arWearer)
            && !FUN_140023f30(arWearer.spExtraList, 0xce))
            FUN_1409ce020(arWearer, *furniture);

        if (!createdFurniture) {
            NiPoint3 pos = arWearer.data.Location;
            FUN_14040c060(furniture, pos);
            if (&arWearer == DAT_1459d6fd0)
                FUN_14040c190(furniture, pos.z + 200.0f);
            FUN_14040bf90(furniture, arWearer.VTable().GetHeading(&arWearer));
            TESObjectCELL* cell = arWearer.pParentCell;
            if (furniture->pParentCell != cell) {
                FUN_14040d170(furniture, cell, FUN_14040f290(&arWearer));
                furniture->AddChange(0x400);
            }
            FUN_14040da90(furniture, true);
        }
        if (&arWearer == DAT_1459d6fd0)
            FUN_1403f7520(furniture, DAT_142d11290, 1509);
        FUN_140099cc0(arWearer.spExtraList, 3);
        if (FUN_140db8920(&arWearer) > 1)
            FUN_1409ce860(arWearer, 4);
    }
}
}
