// src/f4staging/f4blk_140b00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140b0c100
namespace f4m_140b0c100 {
class BarterMenu;

// src: RTTI (slot 31 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b0c100(BarterMenu* object)
{
}
}   // namespace f4m_140b0c100

// @f4 0x140b0c2d0
namespace f4m_140b0c2d0 {
struct FUN_140b0c2d0_Part
{
    void FUN_140b096d0(void* a, void* b, void* c, void* d, bool flag);
    uint8_t data[8];
};

// Reasoned: forwards to the part at 0x418.
struct FUN_140b0c2d0_Owner
{
    void FUN_140b0c2d0(void* a, void* b, void* c, void* d, bool flag);

    uint8_t            unk000[0x418];
    FUN_140b0c2d0_Part part; // 0x418
};

void FUN_140b0c2d0_Owner::FUN_140b0c2d0(void* a, void* b, void* c, void* d, bool flag)
{
    part.FUN_140b096d0(a, b, c, d, flag);
}
}   // namespace f4m_140b0c2d0

// @f4 0x140b0c2f0
namespace f4m_140b0c2f0 {
struct Target_140b0c2f0 {
    uint8_t unk00[0x78];
    uint8_t dirty;                  // 78
};

struct Source_140b0c2f0 {
    void* first;                    // 00
    uint64_t unk08;
    uint64_t second;                // 10
};

struct PointerArray_140b0c2f0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;              // 10
};

struct Context_140b0c2f0 {
    uint8_t unk000[0xf0];
    uint8_t first[0x3c];            // f0
    uint8_t second[4];              // 12c
};

void FUN_140b0fab0(Target_140b0c2f0* target, PointerArray_140b0c2f0* array, uint64_t key, void* slot);
void FUN_1420c74f0(void* first, uint64_t second, uint32_t a, uint32_t b);
void FUN_140aed4c0(Target_140b0c2f0* target);
void FUN_140b0e6d0(Target_140b0c2f0* target, uint64_t key, void* slot);

void FUN_140b0c2f0(Context_140b0c2f0* context, Target_140b0c2f0* target, PointerArray_140b0c2f0* array, Source_140b0c2f0* source, uint64_t key, bool useFirst)
{
    if (array->base.size != 0) {
        FUN_140b0fab0(target, array, key, useFirst ? context->first : context->second);
        if (array->allocator.data) {
            array->allocator.Deallocate();
            array->base.size = 0;
        }
    } else {
        FUN_1420c74f0(source->first, source->second, 0, 0xffffffff);
        void* slot = useFirst ? context->first : context->second;
        FUN_140aed4c0(target);
        FUN_140b0e6d0(target, key, slot);
        target->dirty = 0;
    }
}
}   // namespace f4m_140b0c2f0

// @f4 0x140b0c3c0
namespace f4m_140b0c3c0 {
extern "C" void FUN_14128be80(void* self);
extern "C" void FUN_14128a810(void* self, void* ptr);
extern "C" float DAT_145a670b0;

struct Cls_140b0c3c0 {
    void* vtable;
};

extern "C" void FUN_140b0c3c0(Cls_140b0c3c0* self, int index, uint8_t flag)
{
    void* rbx;
    if (index != -1) {
        void** vtbl = *reinterpret_cast<void***>(self);
        rbx = reinterpret_cast<void*(*)(Cls_140b0c3c0*, uint8_t, int)>(vtbl[0x1b])(self, flag, index);
    } else {
        rbx = nullptr;
    }
    FUN_14128be80(reinterpret_cast<uint8_t*>(self) + 0x2a0);
    if (rbx != nullptr) {
        FUN_14128a810(reinterpret_cast<uint8_t*>(self) + 0x2a0, rbx);
    }
    DAT_145a670b0 = 0.0f;
}
}   // namespace f4m_140b0c3c0

// @f4 0x140b0c630
namespace f4m_140b0c630 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b0c630(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140b0c630

// @f4 0x140b0c660
namespace f4m_140b0c660 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b0c660(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140b0c660

// @f4 0x140b0c680
namespace f4m_140b0c680 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140b0c680: notify the optional object, then report success.
int FUN_140b0c680(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b0c680

// @f4 0x140b0c6b0
namespace f4m_140b0c6b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140b0c6b0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b0c6b0

// @f4 0x140b0c6e0
namespace f4m_140b0c6e0 {
uint64_t FUN_1401a6510(uint64_t, uint32_t);

uint32_t FUN_140b0c6e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint32_t result;
    const uint64_t callResult191 = FUN_1401a6510(arg2, static_cast<uint32_t>(arg3));
    const uint64_t callResult341 = FUN_1401a6510(arg4, static_cast<uint32_t>(arg5));
    if (!(callResult191 == 0)) {
        if (!(callResult341 == 0)) {
            result = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(callResult341), static_cast<size_t>(0x104)));
        } else {
            result = (static_cast<uint32_t>(callResult341) | 0xffffffffu);
        }
    } else {
        result = static_cast<uint32_t>(callResult341 != 0);
    }
    return result;
}
}   // namespace f4m_140b0c6e0

// @f4 0x140b0c760
namespace f4m_140b0c760 {
// Returns the display text stored in an extra-data list at the given index, or NULL.
extern "C" const char* FUN_1401a6510(const void* list, int index);

// FUN_140b0c760: compare the display text of two extra-data entries.
// A missing left entry is ordered by whether the right entry has text; a missing
// right entry sorts after a present left entry; otherwise compare up to 260 chars.
int FUN_140b0c760(const void* left, int leftIndex, const void* right, int rightIndex)
{
    const char* leftText = FUN_1401a6510(left, leftIndex);
    const char* rightText = FUN_1401a6510(right, rightIndex);
    if (leftText)
    {
        if (rightText)
            return strncmp(leftText, rightText, 260);
        return -1;
    }
    return rightText != 0;
}
}   // namespace f4m_140b0c760

// @f4 0x140b0c800
namespace f4m_140b0c800 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned int m20;
};

Object* FUN_1401a7c70(void*, uint32_t);

int FUN_140b0c800(void* apArg1, void* apArg2, uint32_t apArg3, void* apArg4, uint32_t apArg5)
{
    int result = 0;
    Object* stack1 = FUN_1401a7c70(apArg2, apArg3);
    Object* stack2 = FUN_1401a7c70(apArg4, apArg5);
    if (stack1 != 0 && stack2 != 0)
    {
        unsigned int count2 = stack2->m20;
        unsigned int count1 = stack1->m20;
        if (count2 > count1)
        {
            result = result + 1;
        }
        else
        {
            int neg = -1;
            if (count1 > count2)
            {
                result = neg;
            }
        }
    }
    return result;
}
}   // namespace f4m_140b0c800

// @f4 0x140b0c880
namespace f4m_140b0c880 {
struct Item_140b0c880 { char pad00[0x20]; uint32_t value; };
Item_140b0c880* FUN_1401a7c70(void* container, uint32_t key);
int FUN_140b0c880(void* a, uint32_t keyA, void* b, uint32_t keyB)
{
    int result = 0;
    Item_140b0c880* first = FUN_1401a7c70(a, keyA);
    Item_140b0c880* second = FUN_1401a7c70(b, keyB);
    if (first && second) { if (second->value > first->value) result = 1; else if (first->value > second->value) result = -1; }
    return result;
}
}   // namespace f4m_140b0c880

// @f4 0x140b0c970
namespace f4m_140b0c970 {
extern "C" int FUN_1401a7550(void* self, uint32_t a, uint32_t b);

extern "C" int FUN_140b0c970(void* self, void* a, uint32_t b, void* c, uint32_t d)
{
    int r1 = FUN_1401a7550(a, b, 0);
    int r2 = FUN_1401a7550(c, d, 0);
    if (r2 > r1) {
        return 1;
    }
    return (r1 <= r2) ? 0 : -1;
}
}   // namespace f4m_140b0c970

// @f4 0x140b0c9d0
namespace f4m_140b0c9d0 {
// FUN_140b0c9d0: sort comparator. Looks up the value of each side under its own key and orders
// by descending value: 1 when the right side's value is greater, -1 when the left side's is,
// and 0 when they are equal.

struct ValueSource;

int FUN_1401a7550(ValueSource* a_source, unsigned int a_key, int a_unk);

int FUN_140b0c9d0(ValueSource* a_lhs, unsigned int a_lhsKey, ValueSource* a_rhs, unsigned int a_rhsKey)
{
    int lhs = FUN_1401a7550(a_lhs, a_lhsKey, 0);
    int rhs = FUN_1401a7550(a_rhs, a_rhsKey, 0);
    if (rhs > lhs) {
        return 1;
    }
    return lhs > rhs ? -1 : 0;
}
}   // namespace f4m_140b0c9d0

// @f4 0x140b0cc40
namespace f4m_140b0cc40 {
void FUN_140b0ca50(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b0cc40(void* p0, uint32_t p1, void* p2, uint32_t p3)
{
    FUN_140b0ca50(0, p0, p1, p2, p3);
}
}   // namespace f4m_140b0cc40

// @f4 0x140b0cc80
namespace f4m_140b0cc80 {
// addr: 0x140b0cc80
// src: reasoned, PC_PDB_2019 0x140b0cc80
// ContainerMenuBase sort comparator lambda, orders two inventory items by an instance data value


class TBO_InstanceData_140b0cc80
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual uint32_t GetValue() const;   // 0x78
};

class BGSInventoryItem_140b0cc80
{
public:
    TBO_InstanceData_140b0cc80* FUN_1401a61f0(uint32_t auiStackID) const;
};

struct ContainerMenuBaseLambda_140b0cc80
{
    int FUN_140b0cc80(const BGSInventoryItem_140b0cc80* apItem1, uint32_t auiStackID1, const BGSInventoryItem_140b0cc80* apItem2, uint32_t auiStackID2) const;
};

int ContainerMenuBaseLambda_140b0cc80::FUN_140b0cc80(const BGSInventoryItem_140b0cc80* apItem1, uint32_t auiStackID1, const BGSInventoryItem_140b0cc80* apItem2, uint32_t auiStackID2) const
{
    TBO_InstanceData_140b0cc80* pData1 = apItem1 ? apItem1->FUN_1401a61f0(auiStackID1) : 0;
    TBO_InstanceData_140b0cc80* pData2 = apItem2 ? apItem2->FUN_1401a61f0(auiStackID2) : 0;
    int iResult = 0;
    if (pData1 && pData2)
    {
        uint32_t uiValue1 = pData1->GetValue();
        uint32_t uiValue2 = pData2->GetValue();
        if (uiValue2 > uiValue1)
            return 1;
        if (uiValue1 > uiValue2)
            iResult = -1;
    }
    return iResult;
}
}   // namespace f4m_140b0cc80

// @f4 0x140b0cd20
namespace f4m_140b0cd20 {
void FUN_140b0cc80(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b0cd20(void* p0, uint32_t p1, void* p2, uint32_t p3)
{
    FUN_140b0cc80(0, p0, p1, p2, p3);
}
}   // namespace f4m_140b0cd20

// @f4 0x140b0cdb0
namespace f4m_140b0cdb0 {
namespace BSContainer {
	enum ForEachResult {
		kStop = 0,
		kContinue = 1
	};
}

bool FUN_1400989a0(const ExtraDataList* a_list);

struct Stack {
	void* dispatch;
	uint64_t referenceState;
	Stack* next;
	ExtraDataList* extra;
};

struct ComponentCount;
class MiscItem;

template<class T>
T* CheckedCast(TESForm* form)
{
	if (form && form->cFormType == T::kFormType)
		return static_cast<T*>(form);
	return nullptr;
}

class MiscItem : public TESForm {
public:
	static const uint8_t kFormType = 0x23;
	uint8_t pad20[0x138];
	BSTArray<ComponentCount, BSTArrayHeapAllocator>* componentData;
};

struct InventoryItem {
	TESForm* object;
	Stack* extraDataList;
};

struct ContainerItemLambda {
	bool* result;

	BSContainer::ForEachResult operator()(const InventoryItem& arItem);
};

// src: PC_PDB_2019 0x140b0cdb0
BSContainer::ForEachResult ContainerItemLambda::operator()(const InventoryItem& arItem)
{
	bool* flag = result;
	Stack* entry = arItem.extraDataList;
	while (entry) {
		if (!FUN_1400989a0(entry->extra)) {
			TESForm* form = arItem.object;
			MiscItem* misc = (form && form->cFormType == 0x23) ? CheckedCast<MiscItem>(form) : nullptr;
			if (misc && misc->componentData && misc->componentData->size != 0)
				*flag = true;
		}
		entry = entry->next;
		if (*flag == false)
			continue;
		break;
	}
	return *result ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b0cdb0

// @f4 0x140b0ce80
namespace f4m_140b0ce80 {
// addr: 0x140b0ce80
// src: public symbol PC_PDB_2019 0x140b0ce80
// <lambda_007edd8bc19650df6939ae95c9b3146a>::operator()
// ContainerMenuBase: flags a misc item that carries components unless the
// stack is a quest object alias, and keeps iterating while the flag is clear.

class ExtraDataList_140b0ce80
{
public:
    // ExtraDataList::HasQuestObjectAlias
    bool FUN_1400989a0() const;
};

// component array header of a misc item
struct ComponentArray_140b0ce80
{
    char pad00[0x10];
    unsigned int uiSize;
};

struct TESForm_140b0ce80
{
    char pad00[0x1a];
    unsigned char ucFormType;
};

struct TESObjectMISC_140b0ce80 : TESForm_140b0ce80
{
    char pad1b[0x158 - 0x1b];
    ComponentArray_140b0ce80* pComponents;
};

// null-preserving downcast
inline TESObjectMISC_140b0ce80* StaticCastMisc_140b0ce80(TESForm_140b0ce80* apForm)
{
    if (!apForm)
        return 0;
    return (TESObjectMISC_140b0ce80*)apForm;
}

struct ItemStack_140b0ce80
{
    char pad00[0x18];
    ExtraDataList_140b0ce80* pExtra;
};

// lambda capture block
struct ContainerLambda_140b0ce80
{
    TESForm_140b0ce80** ppForm;
    bool* pbFound;

    unsigned int FUN_140b0ce80(ItemStack_140b0ce80* arStack);
};

unsigned int ContainerLambda_140b0ce80::FUN_140b0ce80(ItemStack_140b0ce80* arStack)
{
    if (!arStack->pExtra->FUN_1400989a0())
    {
        TESForm_140b0ce80* pForm = *ppForm;
        TESObjectMISC_140b0ce80* pMisc = (pForm && pForm->ucFormType == 0x23) ? StaticCastMisc_140b0ce80(pForm) : 0;
        if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
            *pbFound = true;
    }
    return *pbFound == false;
}
}   // namespace f4m_140b0ce80

// @f4 0x140b0cf00
namespace f4m_140b0cf00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b0cf00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0cf00

// @f4 0x140b0cf80
namespace f4m_140b0cf80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b0cf80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0cf80
