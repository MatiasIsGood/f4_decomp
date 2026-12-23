// src/f4staging/f4blk_141eb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ebd500
namespace f4m_141ebd500 {
class hclSimulateOperator;

unsigned int FUN_141ebd500(const hclSimulateOperator*)
{
    return 1u;
}
}   // namespace f4m_141ebd500

// @f4 0x141ebd510
namespace f4m_141ebd510 {
extern "C" uint8_t DAT_1465773a0;

extern "C" void FUN_141ebfbd0(uint8_t* flag);

struct Item_141ebd510;

struct BoolResult_141ebd510 {
    ~BoolResult_141ebd510() {}
    uint8_t value;                        
};

struct Info_141ebd510 {
    uint8_t unk00[0x10];                  
    int32_t type;                         
    uint8_t unk14[4];                     
    uint16_t size;                        
};

struct Inner_141ebd510 {
    uint8_t unk00[0x88];                  
    Info_141ebd510* info;                 
};

static inline bool isOverLimit_141ebd510(const Info_141ebd510* info)
{
    return info->type == 5 && info->size > 0x20;
}

struct Element_141ebd510 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual BoolResult_141ebd510 unk28(const Item_141ebd510* item);
};

struct Provider_141ebd510 {
    uint8_t unk00[0xb8];                  
    Element_141ebd510** elements;         
    int32_t elementCount;                 
};

struct Item_141ebd510 {
    uint8_t unk00[0x10];                  
    Provider_141ebd510* provider;         
    uint8_t unk18[8];                     
    int32_t maxValue;                     
    uint8_t unk24[0xac];                  
    Inner_141ebd510** groupA;             
    int32_t groupACount;                  
    Inner_141ebd510** groupB;             
    int32_t groupBCount;                  
};

struct ClothInstance_141ebd510 {
    uint8_t unk00[0x20];                  
    Item_141ebd510** items;               
};

struct Operator_141ebd510 {
    BoolResult_141ebd510 FUN_141ebd510(const ClothInstance_141ebd510* cloth) const;

    uint8_t unk00[0x20];                  
    int32_t clothIndex;                   
    uint8_t unk24[0xc];                   
    const int32_t* indices;               
    int32_t indexCount;                   
};

BoolResult_141ebd510 Operator_141ebd510::FUN_141ebd510(const ClothInstance_141ebd510* cloth) const
{
    BoolResult_141ebd510 result;

    if (DAT_1465773a0 == 0)
    {
        FUN_141ebfbd0(&DAT_1465773a0);
        if (DAT_1465773a0 == 0)
        {
            result.value = 0;
            return result;
        }
    }

    Item_141ebd510* item = cloth->items[clothIndex];
    if (item->maxValue > 0x400)
    {
        result.value = 0;
        return result;
    }

    for (int32_t i = 0; i < item->groupACount; ++i)
    {
        if (isOverLimit_141ebd510(item->groupA[i]->info))
        {
            result.value = 0;
            return result;
        }
    }

    for (int32_t i = 0; i < item->groupBCount; ++i)
    {
        if (isOverLimit_141ebd510(item->groupB[i]->info))
        {
            result.value = 0;
            return result;
        }
    }

    if (indexCount > 0)
    {
        for (int32_t i = 0; i < indexCount; ++i)
        {
            int32_t index = indices[i];
            if (index < 0)
                continue;
            Element_141ebd510* element = item->provider->elements[index];
            if (element->unk28(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }
    else
    {
        for (int32_t i = 0; i < item->provider->elementCount; ++i)
        {
            Element_141ebd510* element = item->provider->elements[i];
            if (element->unk28(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }

    result.value = 1;
    return result;
}
}   // namespace f4m_141ebd510

// @f4 0x141ebd6c0
namespace f4m_141ebd6c0 {
class hclBufferUsageTracker;

class hclSimClothOperator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void updateBufferUsage(hclBufferUsageTracker& a_tracker);  // 38
};

template <class T>
struct hkArray
{
	T*      m_data;      // 00
	int32_t m_size;      // 08
	int32_t m_capacity;  // 0C
};

class hclSimClothData  // src: RTTI
{
public:
	uint8_t                       unk00[0xB8];
	hkArray<hclSimClothOperator*> m_operators;  // B8
};

class hclClothData  // src: RTTI
{
public:
	uint8_t                   unk00[0x18];
	hkArray<hclSimClothData*> m_simClothDatas;  // 18
};

class hclBufferUsageTracker  // src: RTTI
{
public:
	const hclClothData* getClothData() const;
};

class hclOperatorSubset
{
public:
	void FUN_141ebd6c0(hclBufferUsageTracker& a_tracker);

	uint8_t          unk00[0x20];
	int32_t          m_simClothIndex;     // 20
	uint8_t          unk24[0xC];
	hkArray<int32_t> m_operatorIndices;   // 30
};

void hclOperatorSubset::FUN_141ebd6c0(hclBufferUsageTracker& a_tracker)
{
	int32_t simIndex = m_simClothIndex;
	const hclSimClothData* simCloth = a_tracker.getClothData()->m_simClothDatas.m_data[simIndex];
	if (m_operatorIndices.m_size > 0) {
		for (int32_t i = 0; i < m_operatorIndices.m_size; ++i) {
			int32_t index = m_operatorIndices.m_data[i];
			if (index >= 0)
				simCloth->m_operators.m_data[index]->updateBufferUsage(a_tracker);
		}
	} else {
		for (int32_t i = 0; i < simCloth->m_operators.m_size; ++i)
			simCloth->m_operators.m_data[i]->updateBufferUsage(a_tracker);
	}
}
}   // namespace f4m_141ebd6c0

// @f4 0x141ebd790
namespace f4m_141ebd790 {
class Element
{
public:
    virtual ~Element();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Apply(void* target);
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint16_t unk2C;
    bool hasExtra;
    uint8_t unk2F;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int32_t extraKey;
    uint32_t unk84;
    int32_t* extraValues;
    int32_t extraCount;
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    Element** elements;
    int32_t elementCount;
    uint32_t unkC4;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    int32_t finalKey;
    int32_t finalValue;
};

struct EntryTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry** entries;
};

struct Selector
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t entryIndex;
    uint32_t unk24;
    uint64_t unk28;
    int32_t* indices;
    int32_t indexCount;
};

EntryTable* FUN_141fb16c0(void* target);
void FUN_141fb1620(void* target, int32_t key, int32_t value, int32_t flags);

void FUN_141ebd790(Selector* self, void* target)
{
    int32_t entryIndex = self->entryIndex;
    Entry* entry = FUN_141fb16c0(target)->entries[entryIndex];
    int32_t i;
    if (self->indexCount > 0)
    {
        for (i = 0; i < self->indexCount; ++i)
        {
            int32_t index = self->indices[i];
            if (index >= 0)
                entry->elements[index]->Apply(target);
        }
    }
    else
    {
        for (i = 0; i < entry->elementCount; ++i)
            entry->elements[i]->Apply(target);
    }

    if (entry->extraKey > -1)
    {
        for (i = 0; i < entry->extraCount; ++i)
            FUN_141fb1620(target, entry->extraKey, entry->extraValues[i], 0);
    }

    if (entry->hasExtra)
        FUN_141fb1620(target, entry->finalKey, entry->finalValue, 0);
}
}   // namespace f4m_141ebd790

// @f4 0x141ebd8d0
namespace f4m_141ebd8d0 {
class hclSimulateOperator;

int FUN_141ebd8d0(const hclSimulateOperator*)
{
    return 0;
}
}   // namespace f4m_141ebd8d0

// @f4 0x141ebd8e0
namespace f4m_141ebd8e0 {
class hclSimulateOperator;

int FUN_141ebd8e0(const hclSimulateOperator*)
{
    return 0;
}
}   // namespace f4m_141ebd8e0

// @f4 0x141ebd8f0
namespace f4m_141ebd8f0 {
struct Inner_141ebd8f0 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Node_141ebd8f0 {
    uint8_t unk00[0x10];
    Inner_141ebd8f0* unk10;
};

struct Container_141ebd8f0 {
    uint8_t unk00[0x20];
    Node_141ebd8f0** items;
};

struct Owner_141ebd8f0 {
    uint8_t unk00[0x20];
    int index;
};

struct Info_141ebd8f0 {
    uint8_t unk00[0x1c];
    uint8_t flag;
};

struct Dims_141ebd8f0 {
    uint8_t unk00[0x128];
    uint16_t a;
    uint16_t b;
};

Info_141ebd8f0* FUN_141ddaf30(Node_141ebd8f0* node);
bool FUN_141ddb240(Node_141ebd8f0* node);

uint32_t FUN_141ebd8f0(Owner_141ebd8f0* owner, Container_141ebd8f0* container)
{
    Node_141ebd8f0* node = container->items[owner->index];
    Dims_141ebd8f0* dims = (Dims_141ebd8f0*)node->unk10;

    if (FUN_141ddaf30(node)->flag != 0 && FUN_141ddb240(node))
    {
        uint32_t count = (uint32_t)(uint16_t)(dims->b - dims->a) + 1;
        uint32_t a = (count * 3) << 4;
        uint32_t b = (count + 0xf) & 0xfffffff0;
        a = (a + 0x7f) & 0xffffff80;
        b = b * 3;
        return a + b;
    }
    return 0;
}
}   // namespace f4m_141ebd8f0

// @f4 0x141ebd970
namespace f4m_141ebd970 {
class hclClothData;

struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        hkReal m_globalDampingPerSecond;
        hkReal m_collisionTolerance;
        hkUint32 m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    hkUint8 unk00[0x128];
    hkUint16 m_minPinchedParticleIndex;
    hkUint16 m_maxPinchedParticleIndex;
};

class hclSimClothInstance
{
public:
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    bool isPinchDetectionRequired() const;

    hkUint8 unk00[0x10];
    const hclSimClothData* m_simClothData;
    hkUint8 unk18[0x170];
    hkVector4f* m_contactPoints;
    hkUint16* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    hkInt8* m_contactPinchPriority;
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
};

class hclSimulateOperator : public hkReferencedObject
{
public:
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const;

    hkStringPtr m_name;
    hkUint32 m_operatorID;
    hkUint32 unk1C;
    hkUint32 m_simClothIndex;
    hkUint32 m_subSteps;
    int m_numberOfSolveIterations;
    hkArray<int, hkContainerHeapAllocator> m_constraintExecution;
    hkBool m_adaptConstraintStiffness;
};

// src: PC_PDB_2019 0x141ebd970
unsigned int hclSimulateOperator::_prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const
{
    hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[m_simClothIndex];
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    if (!simClothInstance->getSimulationInfo().m_pinchDetectionEnabled || !simClothInstance->isPinchDetectionRequired())
    {
        return 0;
    }

    const hkPadSpu<hkUint32> numParticles(
        static_cast<hkUint16>(simClothData->m_maxPinchedParticleIndex - simClothData->m_minPinchedParticleIndex) + 1);
    simClothInstance->m_contactPoints = static_cast<hkVector4f*>(operatorBuffer);

    const hkUint32 contactPointsSize = HK_NEXT_MULTIPLE_OF(128, numParticles * 3 * sizeof(hkVector4f));
    const hkUint32 contactEnabledSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 particlePinchedSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 contactPinchPrioritySize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkInt8));

    operatorBuffer = hkAddByteOffset(operatorBuffer, contactPointsSize);
    simClothInstance->m_contactEnabled = static_cast<hkBool*>(operatorBuffer);
    operatorBuffer = hkAddByteOffset(operatorBuffer, contactEnabledSize);
    simClothInstance->m_particlePinched = static_cast<hkBool*>(operatorBuffer);
    simClothInstance->m_contactPinchPriority = static_cast<hkInt8*>(hkAddByteOffset(operatorBuffer, particlePinchedSize));

    return contactPointsSize + contactEnabledSize + particlePinchedSize + contactPinchPrioritySize;
}
}   // namespace f4m_141ebd970
