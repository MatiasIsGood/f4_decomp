// src/f4staging/f4blk_1401c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401c31a0
namespace f4m_1401c31a0 {
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void Va0();
    virtual void Va8();
    virtual void Vb0();
    virtual void Vb8();
    virtual void Vc0();
    virtual void Vc8();
    virtual void Vd0();
    virtual void Vd8();
    virtual void Ve0();
    virtual void Ve8();
    virtual void Vf0();
    virtual void Vf8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual bool IsPlayable() const;
};

class TBO_InstanceData;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& arRHS) const { return pObject == arRHS.pObject && pInstanceData == arRHS.pInstanceData; }

    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = 0; i < size && uiIndex == 0xffffffff; ++i) {
            if (arItem == static_cast<T*>(data)[i])
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct BIPOBJECT {
    BGSObjectInstance kItem;
    unsigned char pad10[0x48];
};

class BipedAnim {
public:
    void BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjects);

    unsigned char pad00[0x10];
    BIPOBJECT kObjects[44];
};

// src: PC_PDB_2019 0x1401c31a0
void BipedAnim::BuildObjectArray(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>& arObjects)
{
    for (int i = 0; i < 44; ++i) {
        BGSObjectInstance& rItem = kObjects[i].kItem;
        if (rItem.pObject && rItem.pObject->IsPlayable()) {
            if (arObjects.Find(rItem) == 0xffffffff)
                arObjects.Add(rItem);
        }
    }
}
}   // namespace f4m_1401c31a0

// @f4 0x1401c3470
namespace f4m_1401c3470 {
struct Node_1401c3470;

class Object_1401c3470
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1401c3470* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50();
};

struct Node_1401c3470
{
    uint8_t unk00[0x128];
    Object_1401c3470** children;   
    uint8_t unk130[2];
    uint16_t childCount;           
};

void FUN_1401c3530(void* ctx, void* leaf, uint32_t flags, uint8_t mode);

void FUN_1401c3470(void* ctx, Object_1401c3470* object, uint32_t flags, uint8_t mode)
{
    if (object == 0)
        return;

    Node_1401c3470* node = object->unk20();
    if (node != 0)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            Object_1401c3470* child = node->children[i];
            FUN_1401c3470(ctx, child, flags, mode);
        }
    }
    else
    {
        void* leaf = object->unk50();
        FUN_1401c3530(ctx, leaf, flags, mode);
    }
}
}   // namespace f4m_1401c3470

// @f4 0x1401c39e0
namespace f4m_1401c39e0 {
// Consumes the value through the pointer.  src: reasoned name
extern "C" void FUN_1401c6de0(void* aObject, int** aValue);

// Forwards the parameter by address to the callee.
// src: reasoned name
void FUN_1401c39e0(void* aUnused, void* aObject, int aCount)
{
    int* pCount = &aCount;
    FUN_1401c6de0(aObject, &pCount);
}
}   // namespace f4m_1401c39e0
