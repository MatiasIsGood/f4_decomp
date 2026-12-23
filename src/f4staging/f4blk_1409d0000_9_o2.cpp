// src/f4staging/f4blk_1409d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1409d9010
namespace f4m_1409d9010 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_1409d9890(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_1409d7c30(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_1409d9010(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState2 = arg2;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_1409d7c30(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = FUN_1409d9890(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace f4m_1409d9010

// @f4 0x1409d90a0
namespace f4m_1409d90a0 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_1409d9400(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_1409d8600(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_1409d90a0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState2 = arg2;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_1409d8600(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = FUN_1409d9400(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace f4m_1409d90a0

// @f4 0x1409d9130
namespace f4m_1409d9130 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409db220(void* object, Holder** holder);

void FUN_1409d9130(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409db220(object, &holderPtr);
}
}   // namespace f4m_1409d9130

// @f4 0x1409d9160
namespace f4m_1409d9160 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409db310(void* object, Holder** holder);

void FUN_1409d9160(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409db310(object, &holderPtr);
}
}   // namespace f4m_1409d9160

// @f4 0x1409d9190
namespace f4m_1409d9190 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409db130(void* object, Holder** holder);

void FUN_1409d9190(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409db130(object, &holderPtr);
}
}   // namespace f4m_1409d9190

// @f4 0x1409d91c0
namespace f4m_1409d91c0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_1409db020(void* object, Holder** holder);

void FUN_1409d91c0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_1409db020(object, &holderPtr);
}
}   // namespace f4m_1409d91c0

// @f4 0x1409d91f0
namespace f4m_1409d91f0 {
// addr: 0x1409d91f0
// src: PC_PDB_2019 0x1409d91f0
// src: public symbol name NiNode::ForEachChild, PC_PDB_2019 0x1409d91f0

class BSFixedString_1409d91f0
{
public:
    const char* data;
};

class BSGeometry_1409d91f0;

enum ForEachResult_1409d91f0
{
    FER_STOP_1409d91f0 = 0,
    FER_CONTINUE_1409d91f0 = 1
};

// Extra data naming the mod a part of the model came from.
class ModPartExtraData_1409d91f0
{
public:
    void* __vftable;
    char m_pad[0x18];
    class NiAVObject_1409d91f0* pAttachedObject;    // +0x20
    unsigned int uiModID;                   // +0x28
    char m_pad2C;
    bool bHasAttachedObject;                // +0x2d
};

// Vtable up to the slot this function calls.
class NiAVObject_1409d91f0
{
public:
    virtual ~NiAVObject_1409d91f0();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual BSGeometry_1409d91f0* IsGeometry();
};

ModPartExtraData_1409d91f0* FUN_141b97a10(const NiAVObject_1409d91f0* apObject, const BSFixedString_1409d91f0& arName);

class Mod_1409d91f0;
Mod_1409d91f0* FUN_14003ca20(unsigned int auiModID);

class ObjectArray_1409d91f0;
unsigned int FUN_1409d7410(ObjectArray_1409d91f0& arArray, NiAVObject_1409d91f0* const& arItem);

template <class T>
class NiPointer_1409d91f0
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray_1409d91f0
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

extern BSFixedString_1409d91f0 DAT_146542bd8;

// Collects every geometry child, and its attached object, that came from the captured mod.
struct CollectModGeometryFunctor_1409d91f0
{
    Mod_1409d91f0* const& rpMod;
    ObjectArray_1409d91f0& rObjects;

    ForEachResult_1409d91f0 operator()(NiAVObject_1409d91f0* apChild) const
    {
        NiAVObject_1409d91f0* pObject = apChild;
        if (apChild->IsGeometry())
        {
            const ModPartExtraData_1409d91f0* pExtra = FUN_141b97a10(apChild, DAT_146542bd8);
            if (pExtra && pExtra->uiModID && FUN_14003ca20(pExtra->uiModID) == rpMod)
            {
                FUN_1409d7410(rObjects, pObject);
                if (pExtra->bHasAttachedObject)
                {
                    pObject = pExtra->pAttachedObject;
                    if (pObject)
                    {
                        FUN_1409d7410(rObjects, pObject);
                    }
                }
            }
        }
        return FER_CONTINUE_1409d91f0;
    }
};

class NiNode_1409d91f0 : public NiAVObject_1409d91f0
{
public:
    ForEachResult_1409d91f0 FUN_1409d91f0(const CollectModGeometryFunctor_1409d91f0& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray_1409d91f0<NiPointer_1409d91f0<NiAVObject_1409d91f0> > m_kChildren;  // +0x120
};

ForEachResult_1409d91f0 NiNode_1409d91f0::FUN_1409d91f0(const CollectModGeometryFunctor_1409d91f0& aFunctor) const
{
    ForEachResult_1409d91f0 eResult = FER_CONTINUE_1409d91f0;
    for (unsigned int i = 0; eResult == FER_CONTINUE_1409d91f0 && i < m_kChildren.GetSize(); ++i)
    {
        NiPointer_1409d91f0<NiAVObject_1409d91f0> spChild = m_kChildren.GetAt(i);
        if (spChild)
            eResult = aFunctor(spChild);
    }
    return eResult;
}
}   // namespace f4m_1409d91f0

// @f4 0x1409d92c0
namespace f4m_1409d92c0 {
class BSGeometry;
class NiExtraData;

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Vtable of NiObject/NiAVObject up to the slots this function calls; the other slots are not named here.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual BSGeometry* IsGeometry();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void SetAppCulled(bool abCulled);
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class TESForm
{
public:
    void* __vftable;
    char m_pad08[0x14 - 0x08];
    unsigned int formID;  // +0x14
};

// Extra data that tags a geometry with the form it belongs to.
class FormIDExtraData
{
public:
    char m_pad[0x28];
    unsigned int formID;  // +0x28
};

extern BSFixedString DAT_146542bd8;  // extra data name

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x1409d92c0
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
        {
            eResult = aFunctor(pChild);
        }
    }
    return eResult;
    return BSContainer::FER_CONTINUE;
}

// The lambda: culls every geometry child whose extra data names the captured form.
struct CullFormGeometryFunctor
{
    TESForm* const& pForm;

    BSContainer::ForEachResult operator()(NiAVObject* pChild) const
    {
        if (pChild->IsGeometry())
        {
            const FormIDExtraData* pExtra = (const FormIDExtraData*)pChild->GetExtraData(DAT_146542bd8);
            if (pExtra && pExtra->formID == pForm->formID)
            {
                pChild->SetAppCulled(true);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

template BSContainer::ForEachResult NiNode::ForEachChild<CullFormGeometryFunctor>(const CullFormGeometryFunctor&) const;
}   // namespace f4m_1409d92c0

// @f4 0x1409d9360
namespace f4m_1409d9360 {
struct Form
{
    uint8_t pad00[0x1a];
    uint8_t type;
    uint8_t pad1b[5];
};

struct ItemStack
{
    uint8_t pad00[0x20];
    uint32_t count;
};

// src: PDB 1.10.155
struct InventoryItem
{
    Form* object;
    ItemStack* stack;
};

struct InventoryItemEntry
{
    int32_t index;
    uint8_t pad04[4];
    Form* item;
};

struct InventoryItemList
{
    uint8_t pad00[8];
    InventoryItemEntry** entries;
    int32_t count;
    uint8_t pad14[4];
};

struct InventoryState
{
    InventoryItem* ritem;
    void** output;
};

extern "C" InventoryItem* FUN_1409dcab0(void* array, const InventoryItem* item);

// src: PDB 1.10.155
uint32_t FUN_1409d9360(InventoryItemList* list, InventoryState* state)
{
    uint32_t index = 0;
    uint32_t next = 1;
    if (static_cast<uint32_t>(list->count) > index)
    {
        next = index + 1;
        do
        {
            InventoryItemEntry* entry = list->entries[index];
            if (entry != nullptr)
            {
                int32_t itemIndex = entry->index;
                InventoryItem* ritem = state->ritem;
                ritem->object = entry->item;
                ItemStack* stack = ritem->stack;
                if (stack != nullptr)
                {
                    if (static_cast<uint32_t>(itemIndex) < next)
                        itemIndex = static_cast<int32_t>(next);
                    stack->count = static_cast<uint32_t>(itemIndex);
                }
                if (state->ritem->object->type == 0x1d)
                    FUN_1409dcab0(*state->output, state->ritem);
            }
            ++index;
        } while (index < static_cast<uint32_t>(list->count));
        return next;
    }
    return 1;
}
}   // namespace f4m_1409d9360

// @f4 0x1409d9400
namespace f4m_1409d9400 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
public:
    void* pFiles;  // meaning unknown
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct SetAddonTextureDegradeFunctor;
}

BGSKeyword* FUN_1401e2a10();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetAddonTextureDegradeFunctor>
void FUN_1409d7730(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const SetAddonTextureDegradeFunctor& arFunctor);

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    template<class F> BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// Visitor and capture names below are guesses from their use.
struct StackTextureDegradeVisitor {
    TESObjectARMO*& rArmor;
    const SetAddonTextureDegradeFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(FUN_1401e2a10(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            FUN_1409d7730(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemTextureDegradeVisitor {
    const SetAddonTextureDegradeFunctor& rFunctor;
};

struct ContainerTextureDegradeVisitor {
    BGSInventoryItem& item;
    ItemTextureDegradeVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackTextureDegradeVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1409d9400
// src: reasoned capture names for the current armor-addon visitor
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTextureDegradeVisitor>(const ContainerTextureDegradeVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_1409d9400

// @f4 0x1409d9530
namespace f4m_1409d9530 {
struct Form;

struct InventoryEntry
{
    uint32_t quantity;
    Form* form;
};

struct InventoryStack
{
    const void* methods;
    uint32_t references;
    InventoryStack* next;
    void* extraData;
    uint32_t quantity;

    uint32_t& Quantity()
    {
        return quantity;
    }
};

struct EntrySelection
{
    Form* form;
    InventoryStack* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
            stack->Quantity() = quantity < 1 ? 1 : quantity;
    }
};

struct VisitContext;

enum VisitStatus
{
    Stop,
    Continue
};

VisitStatus FUN_1409d4c70(VisitContext*, EntrySelection*);

struct EntryVisitor
{
    EntrySelection* selection;
    VisitContext* context;

    static VisitStatus Visit(const InventoryEntry* entry, EntryVisitor* visitor)
    {
        VisitStatus status = Continue;
        if (entry)
        {
            visitor->selection->Set(entry->form, entry->quantity);
            status = FUN_1409d4c70(visitor->context, visitor->selection);
        }
        return status;
    }
};

struct InventoryEntries
{
    void* allocator;
    InventoryEntry** entries;
    uint32_t count;
};

VisitStatus FUN_1409d9530(InventoryEntries* inventory, EntryVisitor* visitor)
{
    VisitStatus status = Continue;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        status = EntryVisitor::Visit(inventory->entries[index], visitor);
        if (status != Continue)
            index = inventory->count;
    }
    return status;
}
}   // namespace f4m_1409d9530

// @f4 0x1409d95c0
namespace f4m_1409d95c0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1409d34a0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1409d34a0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1409d95c0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d95c0

// @f4 0x1409d9650
namespace f4m_1409d9650 {
struct VisitTarget
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct VisitEntry
{
    uint32_t count;
    void* node;
};

struct VisitCursor
{
    void* node;
    VisitTarget* target;

    void Set(void* newNode, uint32_t newCount)
    {
        node = newNode;
        if (target)
            target->count = newCount < 1 ? 1 : newCount;
    }
};

struct NodeVisitor;
int FUN_1409d4e60(NodeVisitor* visitor, VisitCursor* cursor);

struct VisitClosure
{
    VisitCursor* cursor;
    NodeVisitor* visitor;

    int operator()(VisitEntry* entry) const
    {
        int result = 1;
        if (entry)
        {
            cursor->Set(entry->node, entry->count);
            result = FUN_1409d4e60(visitor, cursor);
        }
        return result;
    }
};

struct VisitEntryList
{
    void* unk00;
    VisitEntry** entries;
    uint32_t size;

    int FUN_1409d9650(VisitClosure& closure);
};

// Points the cursor at each entry's node in turn and runs the visitor on it until the visitor stops.
int VisitEntryList::FUN_1409d9650(VisitClosure& closure)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i)
    {
        result = closure(entries[i]);
        if (result != 1)
            i = size;
    }
    return result;
}
}   // namespace f4m_1409d9650

// @f4 0x1409d96e0
namespace f4m_1409d96e0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1409d4680(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1409d4680(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1409d96e0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d96e0

// @f4 0x1409d9770
namespace f4m_1409d9770 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1409d3c20(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1409d3c20(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1409d9770(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d9770

// @f4 0x1409d9800
namespace f4m_1409d9800 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1409d5ab0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1409d5ab0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1409d9800(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d9800

// @f4 0x1409d9890
namespace f4m_1409d9890 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
public:
    void* pFiles;  // meaning unknown
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct QueueAddonsFunctor;
}

BGSKeyword* FUN_1401e2a10();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::QueueAddonsFunctor>
void FUN_1409d76c0(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const QueueAddonsFunctor& arFunctor);

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visitor and capture names below are guesses from their use.
struct StackAddonVisitor {
    TESObjectARMO*& rArmor;
    const QueueAddonsFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(FUN_1401e2a10(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            FUN_1409d76c0(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemAddonVisitor {
    const QueueAddonsFunctor& rFunctor;
};

struct ContainerItemVisitor {
    BGSInventoryItem& item;
    ItemAddonVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackAddonVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: reasoned; TESContainer walk that queues the armor addons of every armor (form type 0x1d) item
BSContainer::ForEachResult FUN_1409d9890(TESContainer& arContainer, const ContainerItemVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < arContainer.uiNumContainerObjects; ++i) {
        result = arFunc(arContainer.pContainerObjectsA[i]);
        if (result != kContinue)
            i = arContainer.uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_1409d9890

// @f4 0x1409d99c0
namespace f4m_1409d99c0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1409d54e0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1409d54e0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1409d99c0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d99c0

// @f4 0x1409d9a50
namespace f4m_1409d9a50 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};
class TESBoundObject:public TESForm {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source lambda and its reference captures.
struct FindFlaggedArmorStack {
 BGSInventoryItem*& foundItem;BGSInventoryItem::Stack*& foundStack;
 BSContainer::ForEachResult operator()(BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x1d) {
   BGSInventoryItem*& itemOutput=foundItem;
   BGSInventoryItem::Stack*& stackOutput=foundStack;
   BGSInventoryItem::Stack* current=item.spStackData.get();
   do {
    if(!current)break;
    if(current->HasFlagBit(5)) {itemOutput=&item;stackOutput=current;}
    current=current->spNextStack.get();
   }while(itemOutput==0);
  }
  return BSContainer::kContinue;
 }
};
struct ContainerArmorStackVisitor {
 BGSInventoryItem& item;FindFlaggedArmorStack& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1409d9a50
// src: reasoned names for the armor stack visitor and its captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorStackVisitor>(const ContainerArmorStackVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1409d9a50

// @f4 0x1409d9e10
namespace f4m_1409d9e10 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9e10 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock1409d9e10* lock) throw();
void FUN_141b10bf0(EntryLock1409d9e10* lock) throw();

struct ReadLockGuard1409d9e10 {
    EntryLock1409d9e10* lock;
    ReadLockGuard1409d9e10(EntryLock1409d9e10* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1409d9e10()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9e10 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9e10 {
    uint8_t unk00[0x58];
    Entry1409d9e10* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9e10 lock;

    inline Entry1409d9e10* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9e10* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9e10 {
    uint8_t unk00[0xf8];
    EntryList1409d9e10* list;
};

struct EntryVisitor1409d9e10;

bool FUN_1401a6c20(Entry1409d9e10* entry, void* filter) throw();
uint32_t FUN_1409d1130(EntryVisitor1409d9e10* visitor, Entry1409d9e10* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9e10(EntryOwner1409d9e10* owner, EntryVisitor1409d9e10* visitor)
{
    EntryList1409d9e10* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9e10 guard(&list->lock);
    struct { Entry1409d9e10* p; } it;
    it.p = list->Begin();
    Entry1409d9e10* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1409d1130(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9e10

// @f4 0x1409d9ec0
namespace f4m_1409d9ec0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9ec0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock1409d9ec0* lock) throw();
void FUN_141b10bf0(EntryLock1409d9ec0* lock) throw();

struct ReadLockGuard1409d9ec0 {
    EntryLock1409d9ec0* lock;
    ReadLockGuard1409d9ec0(EntryLock1409d9ec0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1409d9ec0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9ec0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9ec0 {
    uint8_t unk00[0x58];
    Entry1409d9ec0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9ec0 lock;

    inline Entry1409d9ec0* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9ec0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9ec0 {
    uint8_t unk00[0xf8];
    EntryList1409d9ec0* list;
};

struct EntryVisitor1409d9ec0;

bool FUN_1401a6c20(Entry1409d9ec0* entry, void* filter) throw();
uint32_t FUN_1409d2d80(EntryVisitor1409d9ec0* visitor, Entry1409d9ec0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9ec0(EntryOwner1409d9ec0* owner, EntryVisitor1409d9ec0* visitor)
{
    EntryList1409d9ec0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9ec0 guard(&list->lock);
    struct { Entry1409d9ec0* p; } it;
    it.p = list->Begin();
    Entry1409d9ec0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1409d2d80(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9ec0

// @f4 0x1409d9f70
namespace f4m_1409d9f70 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9f70 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock1409d9f70* lock) throw();
void FUN_141b10bf0(EntryLock1409d9f70* lock) throw();

struct ReadLockGuard1409d9f70 {
    EntryLock1409d9f70* lock;
    ReadLockGuard1409d9f70(EntryLock1409d9f70* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1409d9f70()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9f70 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9f70 {
    uint8_t unk00[0x58];
    Entry1409d9f70* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9f70 lock;

    inline Entry1409d9f70* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9f70* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9f70 {
    uint8_t unk00[0xf8];
    EntryList1409d9f70* list;
};

struct EntryVisitor1409d9f70;

bool FUN_1401a6c20(Entry1409d9f70* entry, void* filter) throw();
uint32_t FUN_1409d0ae0(EntryVisitor1409d9f70* visitor, Entry1409d9f70* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9f70(EntryOwner1409d9f70* owner, EntryVisitor1409d9f70* visitor)
{
    EntryList1409d9f70* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9f70 guard(&list->lock);
    struct { Entry1409d9f70* p; } it;
    it.p = list->Begin();
    Entry1409d9f70* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1409d0ae0(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9f70
