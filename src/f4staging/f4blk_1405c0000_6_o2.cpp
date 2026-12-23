// src/f4staging/f4blk_1405c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x1405c6040
namespace f4m_1405c6040 {
struct Form;
struct FormVisitor;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Form** Iterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct FormVisitorRef
{
    FormVisitor* visitor;
};

void FUN_1405b52e0(FormVisitor* visitor, Form* form, bool includeChildren,
                    uint32_t depth, bool includeDisabled);

uint32_t FUN_1405c6040(const FormArray* forms, const FormVisitorRef* visitor)
{
    Form** current = forms->Iterator(0);
    Form** end = forms->Iterator(forms->count);
    for (; current != end; ++current)
        FUN_1405b52e0(visitor->visitor, *current, true, 0, true);

    return 1;
}
}   // namespace f4m_1405c6040

// @f4 0x1405c60b0
namespace f4m_1405c60b0 {
class TESForm {}; // Partial base declaration.
class ActorValueInfo;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType { kType5 = 5, kAllTypes = 10 };
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    // Partial layout: one ActorValueInfo* per named actor value, then unnamed fields up to the array.
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t uiUnknown3C0; // meaning unknown
    uint64_t uiUnknown3C8; // meaning unknown
    uint64_t uiUnknown3D0; // meaning unknown
    uint64_t uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0; // meaning unknown
    uint64_t uiUnknown3E8; // meaning unknown
    uint64_t uiUnknown3F0; // meaning unknown
    uint64_t uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400; // meaning unknown
    uint64_t uiUnknown408; // meaning unknown
    uint64_t uiUnknown410; // meaning unknown
    uint64_t uiUnknown418; // meaning unknown
    uint64_t uiUnknown420; // meaning unknown
    uint64_t uiUnknown428; // meaning unknown
    uint64_t uiUnknown430; // meaning unknown
    BSTArray<ActorValueInfo*> type5Values; // name guessed
};

class ActorValueInfo : public TESForm
{
public:
    bool HasFlag(unsigned int bit) const { return ((uFlags >> bit) & 1) != 0; } // name guessed
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    uint64_t uiUnknownF0; // meaning unknown
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint32_t uiUnknown168; // meaning unknown
    uint32_t uFlags;
    ActorValue::AVType eAVType;
};

class TESDataHandler
{
public:
    // Partial layout: one array per form type, starting at +0x68 in the full class.
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    BSTArray<TESForm*> formArrays[159];
};

extern TESDataHandler* DAT_1458cf080; // pinstanceS

class BGSPropertySheet
{
public:
    void SetPropertyValue(const ActorValueInfo&, float);
};

// Partial layout: the property sheet sub-object is at +0x1A0 in the full class.
class TESNPC
{
public:
    uint64_t uiUnknown000; // meaning unknown
    uint64_t uiUnknown008; // meaning unknown
    uint64_t uiUnknown010; // meaning unknown
    uint64_t uiUnknown018; // meaning unknown
    uint64_t uiUnknown020; // meaning unknown
    uint64_t uiUnknown028; // meaning unknown
    uint64_t uiUnknown030; // meaning unknown
    uint64_t uiUnknown038; // meaning unknown
    uint64_t uiUnknown040; // meaning unknown
    uint64_t uiUnknown048; // meaning unknown
    uint64_t uiUnknown050; // meaning unknown
    uint64_t uiUnknown058; // meaning unknown
    uint64_t uiUnknown060; // meaning unknown
    uint64_t uiUnknown068; // meaning unknown
    uint64_t uiUnknown070; // meaning unknown
    uint64_t uiUnknown078; // meaning unknown
    uint64_t uiUnknown080; // meaning unknown
    uint64_t uiUnknown088; // meaning unknown
    uint64_t uiUnknown090; // meaning unknown
    uint64_t uiUnknown098; // meaning unknown
    uint64_t uiUnknown0A0; // meaning unknown
    uint64_t uiUnknown0A8; // meaning unknown
    uint64_t uiUnknown0B0; // meaning unknown
    uint64_t uiUnknown0B8; // meaning unknown
    uint64_t uiUnknown0C0; // meaning unknown
    uint64_t uiUnknown0C8; // meaning unknown
    uint64_t uiUnknown0D0; // meaning unknown
    uint64_t uiUnknown0D8; // meaning unknown
    uint64_t uiUnknown0E0; // meaning unknown
    uint64_t uiUnknown0E8; // meaning unknown
    uint64_t uiUnknown0F0; // meaning unknown
    uint64_t uiUnknown0F8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    uint64_t uiUnknown198; // meaning unknown
    BGSPropertySheet kPropertySheet;
};

// The lambda in TESNPC.cpp that clears one property; it captures the TESNPC (this).
class lambda_52269e97c076955c498720647ab1a299
{
public:
    void operator()(const ActorValueInfo& arInfo) const
    {
        pThis->kPropertySheet.SetPropertyValue(arInfo, 0.0f);
    }

    TESNPC* pThis;
};

// src: PC_PDB_2019 0x1405c60b0
template <>
void ActorValue::ForEachActorValue<lambda_52269e97c076955c498720647ab1a299>(const lambda_52269e97c076955c498720647ab1a299& arFunctor, AVType aeType)
{
    if (aeType == kType5)
    {
        auto& values = QInstance().type5Values;
        for (auto it = values.begin(), end = values.end(); it != end; ++it)
        {
            if (*it)
                arFunctor(**it);
        }
    }
    else
    {
        const unsigned int actorValueInfoFormType = 98;
        auto& forms = DAT_1458cf080->formArrays[actorValueInfoFormType];
        for (auto it = forms.begin(), end = forms.end(); it != end; ++it)
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(*it);
            if (info && (aeType == kAllTypes || info->eAVType == aeType) &&
                !info->HasFlag(1))
                arFunctor(*info);
        }
    }
}
}   // namespace f4m_1405c60b0

// @f4 0x1405c61b0
namespace f4m_1405c61b0 {
template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Item;

struct Settings {
    uint8_t unk000[0x438];
    Array<Item*> items;
};
Settings* FUN_14006b1f0();

struct Graph {
    uint8_t unk000[0x1a0];
    uint8_t values[8];
};
void FUN_140054d90(void* values, Item* item, float weight);

struct ByteBuffer {
    uint8_t unk00[0x12];
    uint8_t bytes[1];
};

struct Loader;
struct LoadCallback {
    int32_t* type;
    Loader* loader;
};
struct Queue;
extern Queue* DAT_1458cf080;
void FUN_1405c6b60(Queue* queue, int32_t id, LoadCallback* callback);

struct Loader {
    void FUN_1405c61b0(int32_t type);

    Graph* graph;
    ByteBuffer* buffer;
    uint32_t* cursor;
};

// Reads one weight per item, or defers to the queue.
void Loader::FUN_1405c61b0(int32_t type) {
    if (type == 5) {
        Settings* settings = FUN_14006b1f0();
        for (Array<Item*>::It it = settings->items.begin(), last = settings->items.end(); it != last; ++it) {
            Item* item = *it;
            if (item) {
                float weight = buffer->bytes[(*cursor)++];
                FUN_140054d90(graph->values, item, weight);
            }
        }
    } else {
        LoadCallback callback = { &type, this };
        FUN_1405c6b60(DAT_1458cf080, 0x62, &callback);
    }
}
}   // namespace f4m_1405c61b0

// @f4 0x1405c6270
namespace f4m_1405c6270 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1405c7950(void* object, Holder** holder);

void FUN_1405c6270(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1405c7950(object, &holderPtr);
}
}   // namespace f4m_1405c6270

// @f4 0x1405c62a0
namespace f4m_1405c62a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1405c7880(void* object, Holder** holder);

void FUN_1405c62a0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1405c7880(object, &holderPtr);
}
}   // namespace f4m_1405c62a0

// @f4 0x1405c62d0
namespace f4m_1405c62d0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1405c62d0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1405c62d0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1405c62d0

// @f4 0x1405c6450
namespace f4m_1405c6450 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class NiAVObject;
class NiNode;
class BSGeometry;
class NiExtraData;
class BSGeometrySegmentData;
class BGSBodyPartData;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const
    {
        for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild && aFunctor(pChild) == BSContainer::FER_STOP)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    unsigned char m_aucAVObjectData[0x120 - 0x30];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometrySegmentData
{
public:
    unsigned int GetNumPrimitives(unsigned int uiStart, unsigned int uiCount) const;
    void SetSegToZeroMap(unsigned int uiSegment) { uiSegToZeroMap = uiSegment; }

    unsigned char m_aucData[0x38];
    unsigned int uiSegToZeroMap;
};

class BSGeometry : public NiAVObject
{
public:
    virtual void VirtualSlot09();
    virtual void VirtualSlot0A();
    virtual void VirtualSlot0B();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot0D();
    virtual void VirtualSlot0E();
    virtual void VirtualSlot0F();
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
    virtual void VirtualSlot1A();
    virtual void VirtualSlot1B();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot1D();
    virtual void VirtualSlot1E();
    virtual void VirtualSlot1F();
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
    virtual void VirtualSlot2A();
    virtual void VirtualSlot2B();
    virtual void VirtualSlot2C();
    virtual void VirtualSlot2D();
    virtual void VirtualSlot2E();
    virtual void VirtualSlot2F();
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
    virtual void VirtualSlot3A();
    virtual BSGeometrySegmentData* GetSegmentData() const;
};

class BGSBodyPart
{
public:
    BSFixedString NodeName;
    unsigned char m_aucData[0x120 - 8];
    unsigned char cGeometrySegmentIndex;
};

class BGSBodyPartData
{
public:
    template <class T>
    void ForEachPart(T& aFunctor) const
    {
        bool bContinue = true;
        for (unsigned int i = 0; i < 26 && bContinue; ++i)
        {
            if (pPartArray[i])
                bContinue = aFunctor(pPartArray[i]);
        }
    }

    unsigned char m_aucFormData[0x58];
    BGSBodyPart* pPartArray[26];
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
};

class BoneExtraData : public NiExtraData
{
public:
    void* m_pOwner;
    NiAVObject* m_pBone;
};

extern BSFixedString DAT_146542bd8;

struct FindSegmentForBone
{
    TESRace*& rpRace;
    int& riSegment;

    bool operator()(const NiAVObject* apObject) const
    {
        int& iSegment = riSegment;
        bool bNotFound = true;
        const BSFixedString& kBoneName = apObject->GetName();
        rpRace->GetBodyPartData()->ForEachPart([&](BGSBodyPart* apPart) -> bool
        {
            bNotFound = apPart->NodeName.pData != kBoneName.pData;
            if (!bNotFound)
                iSegment = apPart->cGeometrySegmentIndex;
            return bNotFound;
        });
        return bNotFound;
    }
};

// CheckUpSceneGraph: walks up from apObject while the functor asks to keep going
const NiAVObject* FUN_1405c4710(const NiAVObject* apObject, const FindSegmentForBone& TFunc)
{
    if (!apObject)
        return 0;
    if (TFunc(apObject))
        return FUN_1405c4710(apObject->GetParent(), TFunc);
    return apObject;
}

struct SetSegmentFromBodyPart
{
    TESRace*& rpRace;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && pSegmentData->GetNumPrimitives(0, 0xff))
            {
                BoneExtraData* pExtraData = (BoneExtraData*)pGeometry->GetExtraData(DAT_146542bd8);
                if (pExtraData)
                {
                    int iSegment = -1;
                    FindSegmentForBone kFindSegment = { rpRace, iSegment };
                    FUN_1405c4710(pExtraData->m_pBone, kFindSegment);
                    if (iSegment >= 0)
                        pSegmentData->SetSegToZeroMap(iSegment > 0 ? iSegment : 0);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// NiNode::ForEachChild over the TESNPC body-part segment lambda
BSContainer::ForEachResult FUN_1405c6450(const NiNode* apNode, const SetSegmentFromBodyPart& aFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_1405c6450

// @f4 0x1405c65b0
namespace f4m_1405c65b0 {
struct Item_1405c65b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Item_1405c65b0* unk50();
    uint64_t unk08Data;              
    void* key;                       
    uint8_t unk018[0x14C];           
    uint16_t typeId;                 
};

struct Container_1405c65b0
{
    uint8_t unk000[0x128];           
    Item_1405c65b0** entries;        
    uint8_t unk130[0x2];             
    uint16_t count;                  
};

struct Target_1405c65b0
{
    uint8_t unk000[0x10];            
    void* key;                       
    uint8_t unk018[0x14C];           
    uint16_t typeId;                 
};

struct Wrapper_1405c65b0
{
    Target_1405c65b0* target;        
};

struct Context_1405c65b0
{
    Wrapper_1405c65b0* wrapper;      
    Item_1405c65b0** out;            
};

uint32_t FUN_1405c65b0(Container_1405c65b0* container, Context_1405c65b0* context)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->count)
            break;
        Item_1405c65b0* item = container->entries[index];
        if (item != 0)
        {
            if (item->key == context->wrapper->target->key)
            {
                Item_1405c65b0* match = item->unk50();
                if (match != 0)
                {
                    if (match->typeId == context->wrapper->target->typeId)
                        *context->out = match;
                }
            }
            result = (*context->out == 0);
        }
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1405c65b0

// @f4 0x1405c67e0
namespace f4m_1405c67e0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1405c67e0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock1405c67e0* lock) throw();
void FUN_141b10bf0(EntryLock1405c67e0* lock) throw();

struct ReadLockGuard1405c67e0 {
    EntryLock1405c67e0* lock;
    ReadLockGuard1405c67e0(EntryLock1405c67e0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1405c67e0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1405c67e0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1405c67e0 {
    uint8_t unk00[0x58];
    Entry1405c67e0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1405c67e0 lock;

    inline Entry1405c67e0* Begin() { return !count ? 0 : entries; }
    inline Entry1405c67e0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1405c67e0 {
    uint8_t unk00[0xf8];
    EntryList1405c67e0* list;
};

struct EntryVisitor1405c67e0;

bool FUN_1401a6c20(Entry1405c67e0* entry, void* filter) throw();
uint32_t FUN_1405c2980(EntryVisitor1405c67e0* visitor, Entry1405c67e0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1405c67e0(EntryOwner1405c67e0* owner, EntryVisitor1405c67e0* visitor)
{
    EntryList1405c67e0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1405c67e0 guard(&list->lock);
    struct { Entry1405c67e0* p; } it;
    it.p = list->Begin();
    Entry1405c67e0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1405c2980(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1405c67e0

// @f4 0x1405c68a0
namespace f4m_1405c68a0 {
class BGSHeadPart;

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* part, bool remove);
};

class HeadPartList
{
public:
    uint8_t unknown000[0x78];
    BGSHeadPart** parts;
    uint8_t unknown080[0x8];
    uint32_t count;
};

void FUN_1405c68a0(HeadPartList* object, TESNPC* const& character)
{
    BGSHeadPart** current = object->count == 0 ? 0 : object->parts;
    BGSHeadPart** end = object->count == 0 ? 0 : object->parts + object->count;
    for (; current != end; ++current)
        character->RemoveHeadPart(*current, true);
}
}   // namespace f4m_1405c68a0

// @f4 0x1405c6910
namespace f4m_1405c6910 {
struct TESForm;

struct FormProcessor {
    void FUN_1405b52e0(TESForm* form, bool a, uint32_t b, bool c);
};

struct FormIterator {
    __forceinline FormIterator() : position(0) {}
    __forceinline bool operator!=(const FormIterator& other) const {
        return position != other.position;
    }
    __forceinline FormIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline TESForm*& operator*() const {
        return *position;
    }

    TESForm** position;
};

struct FormList {
    __forceinline FormIterator begin() {
        FormIterator it;
        if (count) {
            it.position = forms;
        }
        return it;
    }
    __forceinline FormIterator end() {
        FormIterator it;
        if (count) {
            it.position = forms + count;
        }
        return it;
    }

    void FUN_1405c6910(FormProcessor** processor);

    uint8_t unk00[0x78];
    TESForm** forms;
    uint64_t capacity;
    uint32_t count;
};

// Processes every form in the list.
void FormList::FUN_1405c6910(FormProcessor** processor) {
    for (TESForm* form : *this) {
        (*processor)->FUN_1405b52e0(form, true, 0, true);
    }
}
}   // namespace f4m_1405c6910

// @f4 0x1405c6980
namespace f4m_1405c6980 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1405cd170(void* context, void* item);

void FUN_1405c6980(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1405cd170(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405c6980

// @f4 0x1405c69f0
namespace f4m_1405c69f0 {
struct UpdateState;

struct SceneEntry
{
    unsigned char sceneState[0x16c];
    uint32_t flags;
    int32_t category;

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

struct SceneObject
{
    unsigned char objectState[0x1a0];

    UpdateState* GetUpdateState()
    {
        return reinterpret_cast<UpdateState*>(this + 1);
    }
};

struct CategoryFilter
{
    int32_t category;
};

struct ApplyUpdate
{
    const CategoryFilter* filter;
    SceneObject* const* object;

    void Visit(SceneEntry* entry) const;
};
void FUN_140054d90(UpdateState* state, SceneEntry* entry, float weight);

inline void ApplyUpdate::Visit(SceneEntry* entry) const
{
    const int32_t anyCategory = 10;
    if (entry && (filter->category == anyCategory || entry->category == filter->category)
        && !entry->IsExcluded())
        FUN_140054d90((*object)->GetUpdateState(), entry, 0.0f);
}

struct SceneEntryArray
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneEntry** IteratorAt(uint32_t index) const
    {
        SceneEntry** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct SceneEntryGroups
{
    unsigned char groupState[0x68];
    SceneEntryArray groups[1];

    void FUN_1405c69f0(int32_t group, const ApplyUpdate& update);
};

void SceneEntryGroups::FUN_1405c69f0(int32_t group, const ApplyUpdate& update)
{
    const SceneEntryArray& entries = groups[group];
    SceneEntry** current = entries.IteratorAt(0);
    SceneEntry** end = entries.IteratorAt(entries.count);
    while (current != end)
    {
        update.Visit(*current);
        ++current;
    }
}
}   // namespace f4m_1405c69f0

// @f4 0x1405c6a90
namespace f4m_1405c6a90 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;

        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }
};

struct TESForm {
    uint64_t vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t pad1B[5];
};

struct TESActorBaseData {
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void CopyFromTemplateForms(bool a_arg);
};

struct TESNPC : TESForm {
    uint64_t unk20[9];
    TESActorBaseData actorBaseData;
};

TESForm* FUN_140148890(TESActorBaseData* actorBaseData, int32_t templateFlag);
void FUN_140148800(TESActorBaseData* actorBaseData, bool flag);

class TESDataHandler {
public:
    uint64_t unk00[13];
    BSTArray<TESForm*> formArrays[159];

    // src: reasoned
    void ResetNPCTemplateForms(int32_t formType, TESForm** target);
};

// src: reasoned
void TESDataHandler::ResetNPCTemplateForms(int32_t formType, TESForm** target) {
    for (TESForm* form : formArrays[formType]) {
        if (form) {
            TESNPC* npc = (form->formType == 0x2d) ? static_cast<TESNPC*>(form) : nullptr;
            for (uint32_t i = 0; i < 13; ++i) {
                if (FUN_140148890(&npc->actorBaseData, i) == *target) {
                    FUN_140148800(&npc->actorBaseData, false);
                    npc->actorBaseData.CopyFromTemplateForms(false);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1405c6a90

// @f4 0x1405c6b60
namespace f4m_1405c6b60 {
struct Item {
    uint8_t pad[0x16c];
    uint32_t flags;
    int32_t type;
};

struct InnerCtx {
    uint8_t* target;
    uint8_t* table;
    uint32_t* index;
};

struct Context {
    int32_t* filter;
    InnerCtx* inner;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(int idx, Context* ctx);

    uint8_t pad[0x68];
    ItemArray arrays[1];
};

void FUN_140054d90(void* a, Item* b, float c);

void Holder::Run(int idx, Context* ctx)
{
    for (Item* item : arrays[idx]) {
        if (item) {
            int32_t f = *ctx->filter;
            if (f == 10 || item->type == f) {
                bool bit = (item->flags >> 1) & 1;
                if (!bit) {
                    InnerCtx* inner = ctx->inner;
                    float val = (inner->table + 0x12)[(*inner->index)++];
                    FUN_140054d90(inner->target + 0x1a0, item, val);
                }
            }
        }
    }
}
}   // namespace f4m_1405c6b60

// @f4 0x1405c6c20
namespace f4m_1405c6c20 {
struct Container {
    uint8_t pad0[0x2d0];
    void** items;
    uint8_t pad2d8[0x10];
    uint8_t smallCount;
};

bool FUN_1405c0110(Container* c);
void** FUN_1405c0230(Container* c);
uint32_t FUN_1405c02e0(Container* c);
uint32_t FUN_1405cd410(void* target, void* item);

void FUN_1405c6c20(Container* c, void* target)
{
    void** items = c->items;
    uint32_t count = c->smallCount;
    if (FUN_1405c0110(c))
    {
        items = FUN_1405c0230(c);
        count = FUN_1405c02e0(c);
    }
    uint32_t ok = 1;
    uint32_t i = 0;
    while (count != 0 && ok == 1)
    {
        ok = FUN_1405cd410(target, *items);
        ++i;
        ++items;
        if (!(i < count))
            break;
    }
}
}   // namespace f4m_1405c6c20

// @f4 0x1405c6cc0
namespace f4m_1405c6cc0 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_1405c9a50(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void FUN_1405d1450(void* tbl);
}

struct Entry_1405c6cc0 {
    uint32_t key;
    uint32_t val;
    Entry_1405c6cc0* next;
};

struct Table_1405c6cc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6cc0* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_1405c9a50(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_1405d1450(this);
            } while (!FUN_1405c9a50(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1405c6cc0 {
    uint64_t pad0;
    Table_1405c6cc0 tbl;
};

struct DstWrap_1405c6cc0 {
    Outer_1405c6cc0* inner;
};


struct SrcTable_1405c6cc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6cc0* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_1405c6cc0(DstWrap_1405c6cc0* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_1405c6cc0::ScatterTable_CopyTo_1405c6cc0(DstWrap_1405c6cc0* dst)
{
    Entry_1405c6cc0* cur = NULL;
    Entry_1405c6cc0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c6cc0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1405c6cc0

// @f4 0x1405c6de0
namespace f4m_1405c6de0 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_1405c9bc0(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void FUN_1405d1560(void* tbl);
}

struct Val_1405c6de0 {
    uint8_t data[36];
};

struct Entry_1405c6de0 {
    uint32_t key;
    Val_1405c6de0 val;
    Entry_1405c6de0* next;
};

struct Table_1405c6de0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6de0* entries;

    void InsertOrGrow(const uint32_t& k, const Val_1405c6de0& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_1405c9bc0(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_1405d1560(this);
            } while (!FUN_1405c9bc0(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1405c6de0 {
    uint64_t pad0;
    Table_1405c6de0 tbl;
};

struct DstWrap_1405c6de0 {
    Outer_1405c6de0* inner;
};

struct SrcTable_1405c6de0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6de0* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x1405c6de0
    void ForEachImpl_1405c6de0(DstWrap_1405c6de0* dst);
};

void SrcTable_1405c6de0::ForEachImpl_1405c6de0(DstWrap_1405c6de0* dst)
{
    Entry_1405c6de0* cur = NULL;
    Entry_1405c6de0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c6de0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1405c6de0

// @f4 0x1405c6f00
namespace f4m_1405c6f00 {
struct ByteBufferWriter {
    uint64_t pad00;
    uint64_t pad08;
    uint8_t* pCurrent;

    template <class T>
    void Write(const T& arValue) {
        T copy = arValue;
        const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&copy);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *pCurrent = pBytes[i];
            ++pCurrent;
        }
    }
};

struct WriteEntryFunctor {
    ByteBufferWriter* pWriter;

    void operator()(uint32_t auiKey, float afValue) const {
        pWriter->Write(auiKey);
        pWriter->Write(afValue);
    }
};

struct ScatterTableEntry {
    uint32_t key;
    float value;
    ScatterTableEntry* pNext;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    ScatterTableEntry* pEntries;

    struct const_iterator {
        const ScatterTableEntry* pCur;
        const ScatterTableEntry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const ScatterTableEntry* apCur, const ScatterTableEntry* apEnd)
            : pCur(apCur), pEnd(apEnd) {}

        void Start(const ScatterTableEntry* apFirst, const ScatterTableEntry* apLast) {
            pCur = apFirst;
            pEnd = apLast;
            bool bFound = false;
            while (!bFound && pCur < pEnd) {
                if (pCur->pNext) {
                    bFound = true;
                } else {
                    ++pCur;
                }
            }
        }

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.Start(pEntries, pEntries + uiCapacity);
        }
        return it;
    }

    const_iterator end() const {
        const ScatterTableEntry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    void FUN_1405c6f00(const WriteEntryFunctor& aFunctor) const;
};

void ScatterTable::FUN_1405c6f00(const WriteEntryFunctor& aFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it) {
        aFunctor(it.pCur->key, it.pCur->value);
    }
}
}   // namespace f4m_1405c6f00
