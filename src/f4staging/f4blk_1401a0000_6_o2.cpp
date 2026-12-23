// src/f4staging/f4blk_1401a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1401a6070
namespace f4m_1401a6070 {
struct InventoryForm;

struct InventoryStack
{
    virtual void DeleteThis(uint32_t flags);
    long references;
};

struct StackReference
{
    InventoryStack* stack;

    static void ReleaseStack(InventoryStack* stack)
    {
        if (stack && !_InterlockedDecrement(&stack->references))
            stack->DeleteThis(1);
    }

    void TakeFrom(StackReference& source)
    {
        stack = nullptr;
        if (source.stack)
        {
            stack = source.stack;
            source.stack = nullptr;
        }
    }

    void Adopt(InventoryStack* replacement)
    {
        InventoryStack* previous = stack;
        if (previous != replacement)
        {
            stack = replacement;
            replacement = previous;
        }
        ReleaseStack(replacement);
    }

    void Release()
    {
        if (stack && !_InterlockedDecrement(&stack->references))
            stack->DeleteThis(1);
    }
};

void FUN_1401a5760(const InventoryStack* source, StackReference* result);

struct InventoryItem
{
    InventoryForm* form;
    StackReference stacks;

    InventoryItem& FUN_1401a6070(const InventoryItem& source);
};

InventoryItem& InventoryItem::FUN_1401a6070(const InventoryItem& source)
{
    InventoryItem copy = {source.form, {nullptr}};
    FUN_1401a5760(source.stacks.stack, &copy.stacks);

    InventoryStack* replacement = copy.stacks.stack;
    form = copy.form;
    copy.stacks.TakeFrom(stacks);
    stacks.Adopt(replacement);
    copy.stacks.Release();
    return *this;
}
}   // namespace f4m_1401a6070

// @f4 0x1401a6120
namespace f4m_1401a6120 {
struct RefCounted_1401a6120 {
    void** vtable;
    volatile long refCount;
};

struct Holder_1401a6120 {
    void* ptr;
    RefCounted_1401a6120* ref;
};

extern "C" Holder_1401a6120* FUN_1401a6120(Holder_1401a6120* self, Holder_1401a6120* other)
{
    void* tmp = self->ptr;
    void* otherPtr = other->ptr;
    other->ptr = tmp;
    self->ptr = otherPtr;

    RefCounted_1401a6120* oldRef = other->ref;
    other->ref = nullptr;

    RefCounted_1401a6120* selfRef = self->ref;
    if (selfRef != nullptr) {
        other->ref = selfRef;
        self->ref = nullptr;
    }

    RefCounted_1401a6120* cur = self->ref;
    if (cur != oldRef) {
        self->ref = oldRef;
        oldRef = cur;
    }

    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->refCount) == 0) {
            void** vt = oldRef->vtable;
            reinterpret_cast<void(__fastcall*)(RefCounted_1401a6120*, int)>(vt[0])(oldRef, 1);
        }
    }

    return self;
}
}   // namespace f4m_1401a6120

// @f4 0x1401a6190
namespace f4m_1401a6190 {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int flags);
    long refCount;
};

struct Wrapper
{
    void* unknown000;
    RefCounted* unknown008;
};

void FUN_1401a6190(Wrapper* source, Wrapper* destination)
{
    destination->unknown000 = source->unknown000;

    RefCounted* newValue = source->unknown008;
    RefCounted* oldValue = destination->unknown008;

    if (newValue == oldValue)
        return;

    if (newValue != NULL)
        _InterlockedIncrement(&newValue->refCount);

    destination->unknown008 = newValue;

    if (oldValue == NULL)
        return;

    if (_InterlockedDecrement(&oldValue->refCount) == 0)
        oldValue->unknown000(1);
}
}   // namespace f4m_1401a6190

// @f4 0x1401a61d0
namespace f4m_1401a61d0 {
struct InventoryStack {
  uint8_t pad00[0x10];
  InventoryStack* next;
  uint8_t pad18[0x08];
  uint32_t count;
};

struct InventoryItem {
  uint8_t pad00[0x08];
  InventoryStack* stack;
};

struct Sum {
  uint32_t value;
};

static bool HasNext(const InventoryStack* stack)
{
  if (stack) {
    return true;
  }
  return false;
}

uint32_t FUN_1401a61d0(const InventoryItem* item)
{
  Sum total = { 0 };
  const InventoryStack* cur = item->stack;
  while (HasNext(cur)) {
    total.value += cur->count;
    cur = cur->next;
  }
  return total.value;
}
}   // namespace f4m_1401a61d0

// @f4 0x1401a61f0
namespace f4m_1401a61f0 {
class TESBoundObject;
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    TBO_InstanceData* GetInstanceData(unsigned int stackIndex) const;

private:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> nextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    };

    const Stack* GetStack(unsigned int index) const
    {
        for (const Stack* stack = stackData.get(); stack; stack = stack->nextStack.get()) {
            if (!index--)
                return stack;
        }
        return 0;
    }

    TESBoundObject* object;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> stackData;
};

// src: PC_PDB_2019 0x1401a61f0
TBO_InstanceData* BGSInventoryItem::GetInstanceData(unsigned int stackIndex) const
{
    const Stack* stack = GetStack(stackIndex);
    return stack ? stack->extra.get()->GetInstanceData() : 0;
}
}   // namespace f4m_1401a61f0

// @f4 0x1401a6230
namespace f4m_1401a6230 {
// FUN_1401a6230: returns the position of the first node whose entry resolves to a_target,
// or -1 when no node in the list does.

struct ListNode
{
    unsigned char pad00[0x10];
    ListNode* next;
    void* entry;
};

struct NodeList
{
    void* unk00;
    ListNode* head;
};

void* FUN_14008a430(void* a_entry);

int FUN_1401a6230(NodeList* a_list, void* a_target)
{
    int index = 0;
    for (ListNode* node = a_list->head; node != 0; node = node->next) {
        if (FUN_14008a430(node->entry) == a_target) {
            return index;
        }
        ++index;
    }
    return -1;
}
}   // namespace f4m_1401a6230

// @f4 0x1401a62a0
namespace f4m_1401a62a0 {
class TESForm;
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class TESBoundObject;

// src: PC_PDB_2019 (class and member names, layout)
class BGSInventoryItem {
public:
    // One stack of the item: its extra data and count, linked to the next stack.
    struct Stack {
        char pad00[0x10];
        Stack* pNextStack;          // 10
        ExtraDataList* pExtra;      // 18
        unsigned int iCount;        // 20
    };

    float GetTotalWeight() const;

    enum ForEachResult { kStop = 0, kContinue = 1 };

    template <class F>
    ForEachResult ForEachStack(F& arFunctor) const
    {
        ForEachResult eResult = kContinue;
        const Stack* pStack = pStackData;
        while (eResult == kContinue) {
            if (!pStack)
                break;
            eResult = arFunctor(*pStack);
            pStack = pStack->pNextStack;
        }
        return eResult;
    }

    TESBoundObject* pObject;  // 00
    Stack* pStackData;        // 08 (BSTSmartPointer<Stack>)
};

// Adds each stack's weight (the object's weight for that stack's instance data, times its count) to a total.
struct StackWeightFunctor {
    const TESForm* pForm;
    float& fTotal;

    BGSInventoryItem::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        const unsigned int uiCount = arStack.iCount;
        fTotal += TESWeightForm::GetFormWeight(pForm, arStack.pExtra->GetInstanceData()) * uiCount;
        return BGSInventoryItem::kContinue;
    }
};

// src: PC_PDB_2019 0x1401a62a0
float BGSInventoryItem::GetTotalWeight() const
{
    float fTotal = 0.0f;
    StackWeightFunctor kFunctor = { reinterpret_cast<const TESForm*>(pObject), fTotal };
    ForEachStack(kFunctor);
    return fTotal;
}
}   // namespace f4m_1401a62a0

// @f4 0x1401a6320
namespace f4m_1401a6320 {
// addr: 0x1401a6320
// src: reasoned

struct Node_1401a6320
{
    char pad00[0x10];
    Node_1401a6320* next;       // 0x10
    void* item;                 // 0x18
    int count;                  // 0x20
};

void* FUN_14008a430(void* item);
int FUN_140169b10(void* owner, void* value);

inline bool AccumulateNode_1401a6320(Node_1401a6320*& node, void* owner, int& total)
{
    if (!node)
    {
        return false;
    }
    void* item = node->item;
    int count = node->count;
    void* value = FUN_14008a430(item);
    int weight = FUN_140169b10(owner, value);
    node = node->next;
    total += weight * count;
    return true;
}

struct Closure_1401a6320
{
    void* owner;                // 0x00
    Node_1401a6320* head;       // 0x08

    int FUN_1401a6320();
};

int Closure_1401a6320::FUN_1401a6320()
{
    void* o = owner;
    Node_1401a6320* node = head;
    int total = 0;
    while (AccumulateNode_1401a6320(node, o, total))
    {
    }
    return total;
}
}   // namespace f4m_1401a6320

// @f4 0x1401a6390
namespace f4m_1401a6390 {
class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
};
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> nextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    };
    TESBoundObject* object;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> stackData;
    const Stack* GetStack(unsigned int index) const {
        for (const Stack* stack = stackData.get(); stack; stack = stack->nextStack.get()) {
            if (!index--)
                return stack;
        }
        return 0;
    }
    bool IsQuestObject(unsigned int stackIndex) const;
};

// src: PC_PDB_2019 0x1401a6390
bool BGSInventoryItem::IsQuestObject(unsigned int stackIndex) const
{
    const Stack* stack = GetStack(stackIndex);
    return stack && stack->extra.get()->HasQuestObjectAlias();
}
}   // namespace f4m_1401a6390

// @f4 0x1401a63e0
namespace f4m_1401a63e0 {
class TBO_InstanceData;

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

struct BGSInventoryItemStack
{
    uint8_t pad00[0x10];
    BGSInventoryItemStack* pNext;
    ExtraDataList* pExtraData;
};

class TESBoundObject
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void vfC0();
    virtual void vfC8();
    virtual void vfD0();
    virtual void vfD8();
    virtual void vfE0();
    virtual bool CanBePickedUp(TBO_InstanceData* apInstanceData) const;

    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[0x28D];
    uint32_t uiFlags;
};

class BGSInventoryItem
{
public:
    const BGSInventoryItemStack* GetStackByID(uint32_t auiID) const
    {
        const BGSInventoryItemStack* pStack = spStackData;
        while (pStack)
        {
            if (auiID-- == 0)
            {
                break;
            }
            pStack = pStack->pNext;
        }
        return pStack;
    }

    bool CanBePickedUp() const;

    TESBoundObject* pObject;
    BGSInventoryItemStack* spStackData;
};

// src: PC_PDB_2019 0x1401a63e0
bool BGSInventoryItem::CanBePickedUp() const
{
    if (pObject)
    {
        const BGSInventoryItemStack* pStack = GetStackByID(0);
        if (pStack && pStack->pExtraData->HasQuestObjectAlias())
        {
            return false;
        }

        TESBoundObject* pObj = pObject;
        if (pObj->cFormType == 0x2B && (static_cast<uint8_t>(pObj->uiFlags >> 19) & 1) != 0)
        {
            return false;
        }

        const BGSInventoryItemStack* pStack2 = GetStackByID(0);
        if (pObj->CanBePickedUp(pStack2 ? pStack2->pExtraData->GetInstanceData() : 0))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401a63e0

// @f4 0x1401a64c0
namespace f4m_1401a64c0 {
extern "C" void* FUN_1400892e0(void* extraDataList);
extern "C" void* FUN_1400c0a00(void* self, void* a);
extern "C" void* FUN_141b42900(void* self);
extern "C" void* FUN_1401599b0(void* self);
extern "C" void* DAT_14372f1d0;

extern "C" void* FUN_1401a64c0(void* self, void* extraDataList)
{
    void* result = FUN_1400892e0(extraDataList);
    if (result != nullptr) {
        void* p = FUN_1400c0a00(result, self);
        result = FUN_141b42900(p);
    } else {
        result = FUN_1401599b0(self);
    }
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        return result;
    }
    return DAT_14372f1d0;
}
}   // namespace f4m_1401a64c0

// @f4 0x1401a6510
namespace f4m_1401a6510 {
class BSExtraData;
class ExtraDataList;
class TESBoundObject;
class BSFixedStringCS;

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);
const BSFixedStringCS& FUN_1400c0a00(BSExtraData* extra, TESBoundObject* object);
const char* FUN_141b42900(const BSFixedStringCS* s);
const char* FUN_1401599b0(const TESBoundObject* form);

extern const char* DAT_14372f1d0;

class BGSInventoryItem
{
public:
    struct Stack
    {
        char pad00[0x10];
        Stack* pNext;                   // 0x10
        ExtraDataList* pExtra;          // 0x18
    };

    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;            // 0x00
    Stack* spStackData;                 // 0x08
};

// src: PC_PDB_2019 0x1401a6510
const char* BGSInventoryItem::GetDisplayFullName(unsigned int auiStackID) const
{
    const Stack* stack = spStackData;
    while (stack)
    {
        if (auiStackID-- == 0)
            break;
        stack = stack->pNext;
    }
    if (!stack)
        return 0;
    ExtraDataList* list = stack->pExtra;
    TESBoundObject* object = pObject;
    BSExtraData* extra = GetTextDisplayDataExtraData(list);
    const char* text;
    if (extra)
        text = FUN_141b42900(&FUN_1400c0a00(extra, object));
    else
        text = FUN_1401599b0(object);
    if (!text || !*text)
        text = DAT_14372f1d0;
    return text;
}
}   // namespace f4m_1401a6510

// @f4 0x1401a6590
namespace f4m_1401a6590 {
class BSExtraData;
class ExtraDataList;

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

extern const char* DAT_14372f1d0;

void* FUN_1400c0a00(BSExtraData* extra, void* name);
const char* FUN_141b42900(void* object);
const char* FUN_1401599b0(void* name);

const char* FUN_1401a6590(void** namePtr, const ExtraDataList* list)
{
    void* name = *namePtr;
    BSExtraData* extra = GetTextDisplayDataExtraData(list);
    const char* text;
    if (extra)
        text = FUN_141b42900(FUN_1400c0a00(extra, name));
    else
        text = FUN_1401599b0(name);
    if (!text || !*text)
        text = DAT_14372f1d0;
    return text;
}
}   // namespace f4m_1401a6590

// @f4 0x1401a65e0
namespace f4m_1401a65e0 {
class TESBoundObject : public TESForm
{
};

class BGSSaveFormBuffer;

class ExtraDataList
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElemSize, uint32_t auiUnk);

    template <typename T>
    void SaveDataValue(T aValue)
    {
        uint32_t newSize = uiBufferPosition + sizeof(T);
        if (newSize > uiBufferSize)
        {
            ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(&pBuffer[uiBufferPosition]) = aValue;
        uiBufferPosition = newSize;
    }

    void SaveData(const void* apData, uint32_t auiSize)
    {
        if (auiSize == 4)
        {
            SaveDataValue(*reinterpret_cast<const uint32_t*>(apData));
        }
        else if (auiSize == 2)
        {
            SaveDataValue(*reinterpret_cast<const uint16_t*>(apData));
        }
        else
        {
            SaveDataEndian(apData, auiSize, auiSize, 0);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void* pVftable;
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t kHeaderLow;
    uint64_t kHeaderHigh;
    TESForm* pForm;
};

template <typename T>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        void* pVftable;
        uint64_t uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    uint32_t GetStackCount() const
    {
        uint32_t count = 0;
        for (const Stack* stack = spStackData.pObject; stack; stack = stack->spNextStack.pObject)
        {
            ++count;
        }
        return count;
    }

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 0x1401a65e0
void BGSInventoryItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pObject, 0);

    uint32_t istackCount = GetStackCount();
    apSaveGameBuffer->SaveData(&istackCount, sizeof(istackCount));
    apSaveGameBuffer->pForm = pObject;

    const Stack* stack = spStackData.pObject;
    stack->spExtra.pObject->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataValue(stack->uiCount);
    apSaveGameBuffer->SaveDataValue(stack->usFlags);
    if (stack->spNextStack.pObject)
    {
        stack->spNextStack.pObject->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->pForm = 0;
}
}   // namespace f4m_1401a65e0

// @f4 0x1401a66e0
namespace f4m_1401a66e0 {
struct ExtraDataList;

extern "C" {
extern const unsigned char DAT_142c5cad8[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cecb8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
__int64 FUN_142936c62(__int64, int, __int64, __int64, int);
void FUN_140d06bc0(void*, unsigned int*);
void* FUN_140152c90(unsigned int);
void FUN_140d06e20(void*, unsigned int*, unsigned int, unsigned int);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, unsigned int, int, int);
ExtraDataList* FUN_140080750(ExtraDataList*);
void FUN_1401a5aa0(void*, void*);
}

struct ExtraDataList {
    volatile long refCount;
};

struct LoadBuffer {
    char pad[0x38];
    void* pForm;
};

struct InventoryStack {
    void** vtable;
    volatile long refCount;
    InventoryStack* next;
    void* extra;
    unsigned int count;
    unsigned short flags;
};

struct InventoryItem {
    void* pObject;
    InventoryStack* pStack;
};

static void ReleaseStack(InventoryStack* stack) {
    ((void(__fastcall*)(InventoryStack*, int))stack->vtable[0])(stack, 1);
}

// BGSInventoryItem::LoadGame  // src: PDB 1.10.155
void FUN_1401a66e0(InventoryItem* thisPtr, LoadBuffer* loadBuffer) {
    unsigned int formId = 0;
    FUN_140d06bc0(loadBuffer, &formId);
    void* boundObject = (void*)FUN_142936c62((__int64)FUN_140152c90(formId), 0,
                                            (__int64)DAT_1436cb140,
                                            (__int64)DAT_1436cecb8, 0);
    unsigned int stackCount = 0;
    thisPtr->pObject = boundObject;
    FUN_140d06e20(loadBuffer, &stackCount, 4, 4);
    loadBuffer->pForm = thisPtr->pObject;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    InventoryStack* firstStack = (InventoryStack*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
    if (firstStack != nullptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ExtraDataList* extraMem = (ExtraDataList*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
        ExtraDataList* extra = extraMem != nullptr ? FUN_140080750(extraMem) : nullptr;
        firstStack->refCount = 0;
        firstStack->vtable = (void**)DAT_142c5cad8;
        firstStack->next = nullptr;
        firstStack->extra = extra;
        if (extra != nullptr)
            _InterlockedIncrement(&extra->refCount);
        firstStack->count = 1;
        firstStack->flags = 0;
    } else {
        firstStack = nullptr;
    }

    InventoryStack* oldStack = thisPtr->pStack;
    if (firstStack != oldStack) {
        if (firstStack != nullptr)
            _InterlockedIncrement(&firstStack->refCount);
        thisPtr->pStack = firstStack;
        if (oldStack != nullptr && _InterlockedDecrement(&oldStack->refCount) == 0)
            ReleaseStack(oldStack);
    }

    for (InventoryStack* stack = thisPtr->pStack; stack != nullptr; stack = stack->next) {
        FUN_1401a5aa0(stack, loadBuffer);
        if (--stackCount != 0) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            InventoryStack* newStack = (InventoryStack*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
            if (newStack != nullptr) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                ExtraDataList* extraMem = (ExtraDataList*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
                ExtraDataList* extra = extraMem != nullptr ? FUN_140080750(extraMem) : nullptr;
                newStack->refCount = 0;
                newStack->vtable = (void**)DAT_142c5cad8;
                newStack->next = nullptr;
                newStack->extra = extra;
                if (extra != nullptr)
                    _InterlockedIncrement(&extra->refCount);
                newStack->count = 1;
                newStack->flags = 0;

                _InterlockedIncrement(&newStack->refCount);
                InventoryStack* tailAfter = stack->next;
                InventoryStack* oldTail = newStack->next;
                if (tailAfter != oldTail) {
                    if (tailAfter != nullptr)
                        _InterlockedIncrement(&tailAfter->refCount);
                    newStack->next = tailAfter;
                    if (oldTail != nullptr && _InterlockedDecrement(&oldTail->refCount) == 0)
                        ReleaseStack(oldTail);
                }
                InventoryStack* currentNext = stack->next;
                if (newStack != currentNext) {
                    _InterlockedIncrement(&newStack->refCount);
                    stack->next = newStack;
                    if (currentNext != nullptr && _InterlockedDecrement(&currentNext->refCount) == 0)
                        ReleaseStack(currentNext);
                }
                if (_InterlockedDecrement(&newStack->refCount) == 0)
                    ReleaseStack(newStack);
            }
        }
    }
    loadBuffer->pForm = nullptr;
}
}   // namespace f4m_1401a66e0

// @f4 0x1401a6990
namespace f4m_1401a6990 {
// src: PC_PDB_2019 0x1401a6990

class BGSLoadFormBuffer;
class TESBoundObject;
class TBO_InstanceData;
class TESObjectREFR;
class BSExtraData;
class HandleManager;

struct Record_140080790;

template <unsigned B, unsigned S> class BSUntypedPointerHandle {
public:
    unsigned int bits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    H handle;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aType) const;
    char pad00[8];
};

class ExtraDataList {
public:
    volatile long refCount;
    char pad04[4];
    BaseExtraList base;
    char pad10[0x10];
    BSReadWriteLock lock;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void SetInstanceData(TBO_InstanceData* aData, const TESBoundObject* aObject);
    void InitLoadGame(BGSLoadFormBuffer* aBuffer);
};

class MemoryManager {
public:
    void Deallocate(void* aData, bool aForce);
protected:
public:
};

struct Record_140080790;
void ClearEmbeddedList(Record_140080790* aList);

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern unsigned int DAT_1438cce04;
    void FUN_141b0f450(char* buffer, unsigned int* fence);
    void FUN_141b0f2e0(void* manager, void* object, bool freeIt);
}

struct BSHandleRefObject {
    void** vtbl;
    volatile long refCount;
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->vtbl[1])(rc);
}

struct Stack {
    char pad00[0x10];
    Stack* next;
    ExtraDataList* extra;
    char pad20[8];
};

class TESObjectREFR {
public:
    char pad00[0x100];
    ExtraDataList* extra;
};

struct StackData {
    char pad00[0x18];
    TESBoundObject* boundObject;
    TBO_InstanceData* instanceData;
};

class BGSInventoryItem {
public:
    void* pObject;
    Stack* spStackData;
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1401a6990
void BGSInventoryItem::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Stack* stack = spStackData;
    if (!stack) return;

    for (;;) {
        BSPointerHandle<TESObjectREFR> handle = stack->extra->GetOriginalReferenceHandle();

        if (handle.handle.bits != DAT_1438cce04) {
            NiPointer<TESObjectREFR> sp;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, sp);
            ExtraDataList* extra = stack->extra;
            struct LockRef { BSReadWriteLock* p; } lr = { &extra->lock };
            lr.p->LockForRead();
            BSExtraData* data = extra->base.GetExtraData(0xba);
            if (lr.p) lr.p->UnlockRead();
            if (data) {
                StackData* sd = (StackData*)data;
                sp.m_pObject->extra->SetInstanceData(sd->instanceData, sd->boundObject);
            }
            ExtraDataList* oldExtra = stack->extra;
            ExtraDataList* newExtra = sp.m_pObject->extra;
            if (newExtra != oldExtra) {
                if (newExtra) _InterlockedIncrement(&newExtra->refCount);
                stack->extra = newExtra;
                if (oldExtra) {
                    if (_InterlockedDecrement(&oldExtra->refCount) == 0) {
                        ClearEmbeddedList((Record_140080790*)oldExtra);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, oldExtra, false);
                    }
                }
            }
            releaseRefr(sp.m_pObject);
        } else {
            stack->extra->InitLoadGame(apLoadGameBuffer);
        }
        stack = stack->next;
        if (!stack) break;
    }
}
}   // namespace f4m_1401a6990

// @f4 0x1401a6b00
namespace f4m_1401a6b00 {
void FUN_1401a7ca0();

void FUN_1401a6b00(void)
{
    FUN_1401a7ca0();
    return;
}
}   // namespace f4m_1401a6b00

// @f4 0x1401a6b10
namespace f4m_1401a6b10 {
struct SlotForm
{
    char pad00[0x1a];
    uint8_t formType;
    char pad1b[0x2cf - 0x1b];
    int8_t race;
};

struct SlotNode
{
    char pad00[0x10];
    SlotNode* next;
    char pad18[0x24 - 0x18];
    uint8_t flags;
};

struct SlotObjVtbl
{
    void* pad[7];
    bool (*HasSlot)(void* obj, int slot);
};

struct SlotObj
{
    SlotObjVtbl* vt;
};

struct SlotOwner
{
    SlotForm* form;
    SlotNode* nodes;
};

void* SelectSubObject(void* form);
extern int DAT_1436e5538[];

static inline SlotNode* GetNodeAt(SlotNode* node, unsigned int index)
{
    while (node)
    {
        if (index-- == 0)
            return node;
        node = node->next;
    }
    return 0;
}

static inline bool IsBipedSlot(int slot)
{
    bool valid = false;
    if (slot >= 0x20 && (slot <= 0x27 || (unsigned int)(slot - 0x29) <= 2))
        valid = true;
    return valid;
}

bool FUN_1401a6b10(SlotOwner* owner, int slot)
{
    bool result = false;
    SlotNode* node = GetNodeAt(owner->nodes, 0);
    if (node && (node->flags & 7))
    {
        if (slot == -1)
        {
            result = true;
        }
        else
        {
            SlotForm* form = owner->form;
            switch (form->formType)
            {
            case 0x22:
                result = true;
                break;
            case 0x2b:
                result = IsBipedSlot(slot);
                if (result)
                {
                    if (slot == 0x20)
                    {
                        if (form->race != 7)
                        {
                            result = true;
                            break;
                        }
                    }
                    else if (DAT_1436e5538[form->race] == slot)
                    {
                        result = true;
                        break;
                    }
                    result = false;
                }
                break;
            case 0x2c:
                result = slot == 0x28;
                break;
            default:
                {
                    SlotObj* obj = (SlotObj*)SelectSubObject(form);
                    result = obj && obj->vt->HasSlot(obj, slot);
                }
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1401a6b10

// @f4 0x1401a6c20
namespace f4m_1401a6c20 {
struct InventoryFlaggedStack {
  uint8_t unknown00[0x10];
  InventoryFlaggedStack *next;
  uint8_t unknown18[0xC];
  uint8_t flags;
};
// src: reasoned active-flag predicate for an indexed inventory stack.
bool HasIndexedStackActivity(const void *owner, uint32_t index) {
  InventoryFlaggedStack *node = *reinterpret_cast<InventoryFlaggedStack *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  for (; node; node = node->next) {
    if (!index--)
      break;
  }
  return node && (node->flags & 7) != 0;
}
}   // namespace f4m_1401a6c20

// @f4 0x1401a6c60
namespace f4m_1401a6c60 {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        void* pExtra;                 // +0x18
        int32_t iCount;               // +0x20
        uint16_t usFlags;             // +0x24
    };

    unsigned int GetEquippedCount() const;

    template <class F>
    int ForEachStack(F& arFunctor) const
    {
        int eResult = 1;
        for (Stack* pStack = pStackData; eResult == 1 && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    void* pObject;
    Stack* pStackData;
};

inline unsigned int CountBits(unsigned int auiBits)
{
    unsigned int uiCount = 0;
    while (auiBits)
    {
        auiBits &= auiBits - 1;
        ++uiCount;
    }
    return uiCount;
}

struct CountEquippedFunctor
{
    CountEquippedFunctor(unsigned int& aruiCount) : ruiCount(aruiCount) {}
    int operator()(const BGSInventoryItem::Stack& arStack)
    {
        unsigned int uiEquipped = 0;
        for (unsigned int uiBits = arStack.usFlags & 7; uiBits; uiBits &= uiBits - 1)
            ++uiEquipped;
        ruiCount += uiEquipped;
        return 1;
    }
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1401a6c60
unsigned int BGSInventoryItem::GetEquippedCount() const
{
    unsigned int uiCount = 0;
    CountEquippedFunctor functor(uiCount);
    ForEachStack(functor);
    return uiCount;
}
}   // namespace f4m_1401a6c60

// @f4 0x1401a6ca0
namespace f4m_1401a6ca0 {
uint64_t FUN_1401a9550(uint64_t, uint64_t);

uint32_t FUN_1401a6ca0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = arg1;
    FUN_1401a9550(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    return value4;
}
}   // namespace f4m_1401a6ca0

// @f4 0x1401a6cd0
namespace f4m_1401a6cd0 {
struct Form;
struct InventoryStack;
struct StackFilter;

struct InventoryItem
{
    const Form* form;
    InventoryStack* stacks;
};

struct EquippedStackSearch
{
    InventoryStack* match;
    uint16_t index;
    const Form* form;
    const StackFilter* filter;
};

void FUN_1401a96e0(const InventoryItem* item, EquippedStackSearch* search);

int32_t FUN_1401a6cd0(const InventoryItem* item)
{
    EquippedStackSearch search = { 0, 0, item->form, 0 };
    FUN_1401a96e0(item, &search);
    return search.match ? search.index : -1;
}
}   // namespace f4m_1401a6cd0

// @f4 0x1401a6d20
namespace f4m_1401a6d20 {
struct BSReadWriteLock_1401a6d20
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1401a6d20
{
    explicit BSAutoWriteLock_1401a6d20(BSReadWriteLock_1401a6d20* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1401a6d20() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1401a6d20* lock;
};
struct Inner_1401a6d20
{
    bool FUN_140080710(uint8_t id) throw();
};

struct Data_1401a6d20
{
    char pad00[8];
    Inner_1401a6d20 inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock_1401a6d20 lock;   // 0x20
};

struct Node_1401a6d20
{
    char pad00[0x10];
    Node_1401a6d20* next;             // 0x10
    Data_1401a6d20* data;             // 0x18
};

struct List_1401a6d20
{
    char pad00[8];
    Node_1401a6d20* head;             // 0x08

    uint8_t FUN_1401a6d20(uint32_t id);
};

uint8_t List_1401a6d20::FUN_1401a6d20(uint32_t id)
{
    uint8_t result = 0;
    int more;
    Node_1401a6d20* node = head;
    do
    {
        if (!node)
            break;
        Data_1401a6d20* d = node->data;
        more = 1;
        bool found;
        {
            BSAutoWriteLock_1401a6d20 guard(&d->lock);
            found = d->inner.FUN_140080710(id);
        }
        if (found)
        {
            result = more;
            more = 0;
        }
        node = node->next;
    } while (more == 1);
    return result;
}
}   // namespace f4m_1401a6d20

// @f4 0x1401a6e50
namespace f4m_1401a6e50 {
inline const uint8_t *FindIndexedStackNode(const void *owner, uint32_t index) {
  const uint8_t *node = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  while (node && index--)
    node = *reinterpret_cast<const uint8_t *const *>(node + 0x10);
  return node;
}

// src: reasoned lookup of the value stored in an indexed stack-list node.
void *GetIndexedStackNodeValue(const void *owner, uint32_t index) {
  const uint8_t *node = FindIndexedStackNode(owner, index);
  return node ? *reinterpret_cast<void *const *>(node + 0x18) : 0;
}
}   // namespace f4m_1401a6e50

// @f4 0x1401a6e90
namespace f4m_1401a6e90 {
class TESBoundObject;
class TESObjectREFR;

extern uint32_t DAT_1438cce04;

// src: PC_PDB_2019 (template from callee symbols)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handleBits(DAT_1438cce04) {}

    // src: reasoned name
    bool IsNull() const { return handleBits == DAT_1438cce04; }

    uint32_t handleBits; // src: reasoned name
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle; // src: reasoned name
};

// src: PC_PDB_2019 (class name from callee symbols)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* object) : ptr(object)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    T* get() const { return ptr; }

    T* ptr; // src: reasoned name
};

// src: PC_PDB_2019 (class name from callee symbols)
class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR>& refHandle, TESBoundObject* object);
};

extern TaskQueueInterface* DAT_145ac64f0;

// src: PC_PDB_2019 (class name from symbols)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (class name from symbols)
    class Stack
    {
    public:
        void* vtable;                     // 00
        long refCount;                    // 08 // src: reasoned name
        BSTSmartPointer<Stack> nextStack; // 10 // src: modding community
    };

    // src: PC_PDB_2019 (class name from symbols)
    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack& stack) = 0; // src: reasoned name
        virtual bool UseDefault() = 0;              // src: reasoned name
    };

    // src: PC_PDB_2019 (class name from symbols)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack) = 0; // src: reasoned name

        bool shouldSplitStacks;            // 08 // src: modding community
        bool transferEquippedToSplitStack; // 09 // src: modding community
    };

    // src: PC_PDB_2019 (class name from symbols)
    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack& stack);
        virtual bool UseDefault();
    };

    // src: reasoned name
    enum StackFlag
    {
        kStackFlag_EquipStateLocked = 3 // src: reasoned name
    };

    // src: PC_PDB_2019 (class name from symbols)
    class SetFlagFunctor : public StackDataWriteFunctor
    {
    public:
        SetFlagFunctor(StackFlag flag, bool value) : flag(flag), value(value) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack);

        StackFlag flag; // 10 // src: reasoned name
        bool value;     // 14 // src: reasoned name
    };

    void SetEquipStateLocked(bool locked);
    void MergeStacks();

    // src: PC_PDB_2019 0x1401a84b0
    bool FindAndWriteStackData(StackDataCompareFunctor& compareFunctor, StackDataWriteFunctor& writeFunctor, bool skipMerge, BSPointerHandle<TESObjectREFR> refHandle)
    {
        Stack* stack;
        for (stack = stackData.get(); stack; stack = stack->nextStack.get())
        {
            if (compareFunctor.CompareData(*stack))
            {
                break;
            }
        }
        if (!stack && compareFunctor.UseDefault())
        {
            stack = stackData.get();
        }
        if (!stack)
        {
            return false;
        }
        WriteStackData(BSTSmartPointer<Stack>(stack), writeFunctor);
        if (!skipMerge)
        {
            MergeStacks();
            if (!refHandle.handle.IsNull())
            {
                DAT_145ac64f0->QueueInventoryItemStackUpdated(refHandle, object);
            }
        }
        return true;
    }

protected:
    void WriteStackData(BSTSmartPointer<Stack> stack, StackDataWriteFunctor& writeFunctor);

public:
    TESBoundObject* object;          // 00 // src: modding community
    BSTSmartPointer<Stack> stackData; // 08 // src: modding community
};

// src: PC_PDB_2019 0x1401a6e90
void BGSInventoryItem::SetEquipStateLocked(bool locked)
{
    FindEquippedStackFunctor findEquipped;
    SetFlagFunctor setFlag(kStackFlag_EquipStateLocked, locked);
    FindAndWriteStackData(findEquipped, setFlag, false, BSPointerHandle<TESObjectREFR>());
}
}   // namespace f4m_1401a6e90
