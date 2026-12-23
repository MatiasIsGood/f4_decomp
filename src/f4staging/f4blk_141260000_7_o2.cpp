// src/f4staging/f4blk_141260000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x141267110
namespace f4m_141267110 {
void FUN_140aa08d0(void* target);

int32_t FUN_141267110(void** owner)
{
    FUN_140aa08d0(*owner);
    return true;
}
}   // namespace f4m_141267110

// @f4 0x141267140
namespace f4m_141267140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult FUN_141267140(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::FUN_141267140(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace f4m_141267140

// @f4 0x141267230
namespace f4m_141267230 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

template <class T, class Allocator> class BSTArray;
class BSTArrayHeapAllocator;
template <class T1, class T2> struct BSTTuple;
namespace BGSTypedFormValuePair
{
union SharedVal;
}

class TESObjectMISC : public TESBoundObject
{
public:
    enum
    {
        kFormType = 0x23
    };

    unsigned char pad_0020[0x158 - sizeof(TESBoundObject)];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;
    unsigned char* pDisplayIndexA;
};

struct ComponentArrayHeader
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* pVTable;
        unsigned int uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& ahHandle) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const T*>(LocalBuffer) : pHeapBuffer)[auiIndex];
    }

    unsigned int uiCapacityAndFlags;
    union
    {
        T* pHeapBuffer;
        unsigned char LocalBuffer[sizeof(T) * N];
    };
    unsigned int uiSize;
};

class InventoryUserUIInterfaceEntry
{
public:
    unsigned int hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class ContainerMenu
{
public:
    enum TRANSFER_RESULT
    {
        TR_FAILED
    };

    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& arEntry, unsigned int auiCount, bool abTakeAll);

protected:
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& arItem, unsigned int auiStackIndex) const;

    friend struct FUN_141267230;
};

struct FUN_141267230
{
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const;

    ContainerMenu* pThis;
};

// <lambda_93da2d36e23b39daac013e5d6cc4ebb1>::operator() in ContainerMenu.cpp
BSContainer::ForEachResult FUN_141267230::operator()(const InventoryUserUIInterfaceEntry& arEntry) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (pItem)
    {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.usStackIndexA[0]);
        if (pStack && !pStack->spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = pItem->pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && !pThis->IsPlantedExplosiveWeapon(*pItem, arEntry.usStackIndexA[0]) && pMisc->pComponentDataA &&
                reinterpret_cast<const ComponentArrayHeader*>(pMisc->pComponentDataA)->uiSize != 0)
            {
                if (pThis->TransferItem(arEntry, 0xFFFFFFFF, false) == ContainerMenu::TR_FAILED)
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_141267230

// @f4 0x141267360
namespace f4m_141267360 {
void FUN_140aa08d0(void* target);

int32_t FUN_141267360(void** owner)
{
    FUN_140aa08d0(*owner);
    return true;
}
}   // namespace f4m_141267360

// @f4 0x1412673a0
namespace f4m_1412673a0 {
struct Visitor_1412673a0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t field08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t type;   
};

struct Handler_1412673a0
{
    virtual bool unk00();
    virtual bool unk08(Visitor_1412673a0* visitor, void* arg);
};

struct Context_1412673a0
{
    void** objectSlot;          
    uint8_t* resultFlag;        
    void** argSlot;             
};

void* FUN_1401414d0(void* object);

bool FUN_1412673a0(Context_1412673a0* context, Visitor_1412673a0* visitor)
{
    if (visitor->type != 4)
    {
        *context->resultFlag = (*context->objectSlot == visitor);
    }
    else
    {
        void* object = FUN_1401414d0(*context->objectSlot);
        if (object != 0)
        {
            void* resolved = FUN_1401414d0(*context->objectSlot);
            Handler_1412673a0* handler = (Handler_1412673a0*)((uint8_t*)resolved + 8);
            *context->resultFlag = handler->unk08(visitor, *context->argSlot);
        }
    }

    return *context->resultFlag == 0;
}
}   // namespace f4m_1412673a0

// @f4 0x141267460
namespace f4m_141267460 {
// src: PC_PDB_2019 0x141267460

class TESObjectREFR
{
public:
    uint8_t pad00[0x43d];
    bool bFlag43d;
};

class ExtraDataList
{
public:
    uint8_t pad00[0x18];
    void* pData;
};

class BSExtraData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arOwner, const ExtraDataList& arExtraData, NiPointer<TESObjectREFR>& arDroppedRef);
}

BSExtraData* FUN_1400985c0(const ExtraDataList* apExtraData);

struct StackIDArray
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

bool FUN_141269c30(StackIDArray* apArray, uint32_t auiIndex, const uint32_t& auiStackID);

struct InventoryStack
{
    uint8_t pad00[0x18];
    ExtraDataList* pExtraData;
    uint32_t uiCount;
    uint8_t cFlags;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_ddaa98aa32d5d4bf21938e7fed09bc7a
{
    int32_t* piTotalCount;
    TESObjectREFR* pOwner;
    NiPointer<TESObjectREFR>* pDroppedRef;
    NiPointer<TESObjectREFR>* pContainerRef;
    BSExtraData** ppAliasExtraData;
    uint8_t* pbFlag;
    StackIDArray* pStackIDs;

    BSContainer::ForEachResult operator()(const InventoryStack& arStack, uint32_t auiStackID) const;
};

// src: PC_PDB_2019 0x141267460
BSContainer::ForEachResult lambda_ddaa98aa32d5d4bf21938e7fed09bc7a::operator()(const InventoryStack& arStack, uint32_t auiStackID) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    *piTotalCount += static_cast<int32_t>(arStack.uiCount);

    if (pOwner->bFlag43d && !pDroppedRef->m_pObject)
    {
        InventoryUserUIUtils::FindDroppedItemReference(*pContainerRef->m_pObject, *arStack.pExtraData, *pDroppedRef);
    }

    if (!*ppAliasExtraData)
    {
        *ppAliasExtraData = FUN_1400985c0(arStack.pExtraData);
    }

    *pbFlag |= (arStack.cFlags >> 5) & 1;

    uint32_t uiIndex = 0xffffffffu;
    StackIDArray* pArray = pStackIDs;
    if (pArray->uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(pArray->uiSize) - 1;
        while (iLow <= iHigh && uiIndex == 0xffffffffu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = (arStack.cFlags & 7) ? 1 : -1;
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
                uiIndex = static_cast<uint32_t>(iMid);
        }
        if (uiIndex == 0xffffffffu)
            uiIndex = static_cast<uint32_t>(iLow);
    }

    if (uiIndex != 0xffffffffu)
    {
        FUN_141269c30(pArray, uiIndex, auiStackID);
    }

    return eResult;
}
}   // namespace f4m_141267460

// @f4 0x1412677d0
namespace f4m_1412677d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412677d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412677d0

// @f4 0x141267850
namespace f4m_141267850 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141267850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141267850

// @f4 0x1412678d0
namespace f4m_1412678d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412678d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412678d0

// @f4 0x141267950
namespace f4m_141267950 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141267950(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141267950

// @f4 0x1412679d0
namespace f4m_1412679d0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412679d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412679d0

// @f4 0x141267a60
namespace f4m_141267a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141267a60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141267a60

// @f4 0x141267a80
namespace f4m_141267a80 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141267a80(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141267a80

// @f4 0x141267ad0
namespace f4m_141267ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141267ad0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141267ad0

// @f4 0x141267b20
namespace f4m_141267b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141267b20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141267b20

// @f4 0x141267b80
namespace f4m_141267b80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141267b80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141267b80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141267b80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141267b80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141267b80(void* context, Entry141267b80** item)
{
    EntryManager141267b80* manager = DAT_1458cd0a0;
    Entry141267b80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141267b80

// @f4 0x141267bd0
namespace f4m_141267bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141267bd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141267bd0

// @f4 0x141267c30
namespace f4m_141267c30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141267c30(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141267c30

// @f4 0x141267c50
namespace f4m_141267c50 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141267c50(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141267c50

// @f4 0x141267c80
namespace f4m_141267c80 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141267c80(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141267c80

// @f4 0x141267ca0
namespace f4m_141267ca0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141267ca0(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_141267ca0

// @f4 0x141267d10
namespace f4m_141267d10 {
// src: modding community (TESForm_141267d10, formType at 0x1A)
struct TESForm_141267d10
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141267d10* const& form);

struct FormTypeFilter_141267d10
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141267d10(const FormTypeFilter_141267d10* filter, TESForm_141267d10* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141267d10

// @f4 0x141267d50
namespace f4m_141267d50 {
void FUN_1400115b0(void* apArg1);

int FUN_141267d50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141267d50

// @f4 0x141267d90
namespace f4m_141267d90 {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray_141267d90 {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner_141267d90 {
    void* vtable;
    SmallIndexArray_141267d90 indices;
};

int FUN_141267460(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor_141267d90 {
    int operator()(void* item);

    IndexListOwner_141267d90* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor_141267d90::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = FUN_141267460(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace f4m_141267d90

// @f4 0x141267ea0
namespace f4m_141267ea0 {
struct Form_141267ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141267ea0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141267ea0** form);

struct Functor_141267ea0
{
    const uint8_t* formType;
    Collector_141267ea0** collector;

    uint32_t operator()(Form_141267ea0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141267ea0(Functor_141267ea0* self, Form_141267ea0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141267ea0

// @f4 0x141267ed0
namespace f4m_141267ed0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
};



unsigned int FUN_141267ed0(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141267ed0
