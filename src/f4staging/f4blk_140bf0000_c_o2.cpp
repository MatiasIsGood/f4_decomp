// src/f4staging/f4blk_140bf0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bfc030
namespace f4m_140bfc030 {
struct TESObjectREFR;

struct BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel&);
    ~BaseLoadedInventoryModel();

    void* m_p0;
    void* m_p8;
    void* m_p10;
    void* m_p18;
    void* m_p20;
    unsigned int m_u28;
    unsigned int m_u2c;
    unsigned int m_u30;
    unsigned int m_u34;
    unsigned int m_u38;
    unsigned int m_u3c;
};

struct DisplayItemModel : BaseLoadedInventoryModel {
    float m_f40;
    unsigned int m_u44;
    unsigned short m_u48;
    unsigned short m_u4a;
    unsigned short m_u4c;
    void* m_p50;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return ((const T*)data)[index];
    }
};

struct FunctorPlaceholder {};

extern "C" bool FUN_140bf7e60(const FunctorPlaceholder* arFunctor, DisplayItemModel item, unsigned short arValue);

// src: PC_PDB_2019 0x140bfc110
unsigned int FUN_140bfc030(
    const BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>& arArray,
    const unsigned short& arValue,
    unsigned int aiStartIndex,
    const FunctorPlaceholder& arFunctor)
{
    unsigned int result = 0xFFFFFFFFu;
    const unsigned int count = arArray.size;
    for (unsigned int i = aiStartIndex; i < count && result == 0xFFFFFFFFu; ++i) {
        if (FUN_140bf7e60(&arFunctor, arArray[i].first, arValue)) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140bfc030

// @f4 0x140bfc110
namespace f4m_140bfc110 {
struct TESObjectREFR;

struct BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel&);
    ~BaseLoadedInventoryModel();

    void* m_p0;
    void* m_p8;
    void* m_p10;
    void* m_p18;
    void* m_p20;
    unsigned int m_u28;
    unsigned int m_u2c;
    unsigned int m_u30;
    unsigned int m_u34;
    unsigned int m_u38;
    unsigned int m_u3c;
};

struct DisplayItemModel : BaseLoadedInventoryModel {
    float m_f40;
    unsigned int m_u44;
    unsigned short m_u48;
    unsigned short m_u4a;
    unsigned short m_u4c;
    void* m_p50;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return ((const T*)data)[index];
    }
};

struct FunctorPlaceholder {};

extern "C" bool FUN_140bf9720(const FunctorPlaceholder* arFunctor, DisplayItemModel item, unsigned short arValue);

// src: PC_PDB_2019 0x140bfc110
unsigned int FUN_140bfc110(
    const BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>& arArray,
    const unsigned short& arValue,
    unsigned int aiStartIndex,
    const FunctorPlaceholder& arFunctor)
{
    unsigned int result = 0xFFFFFFFFu;
    const unsigned int count = arArray.size;
    for (unsigned int i = aiStartIndex; i < count && result == 0xFFFFFFFFu; ++i) {
        if (FUN_140bf9720(&arFunctor, arArray[i].first, arValue)) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140bfc110

// @f4 0x140bfc1f0
namespace f4m_140bfc1f0 {
// src: PC_PDB_2019 0x140bfc1f0
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    char unk30[0x30];
    volatile long uiRefCount;
};
}

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other)
    {
        T* p = other.m_pObject;
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
        m_pObject = p;
    }
    T* m_pObject;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(0), y(0), z(0) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

template <class A, class B> struct BSTTuple {
    A First;
    B Second;
};

typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadTaskEntry;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) const { return ((T*)this->data)[auiIndex]; }
};
typedef BSTArray<LoadTaskEntry, BSTArrayHeapAllocator> LoadTaskArray;

struct LoadTaskMatch { };

extern "C" bool FUN_140bf9830(const LoadTaskMatch* functor, const LoadTaskEntry* element, const LoadTaskEntry* value);

unsigned int FUN_140bfc1f0(const LoadTaskArray& arArray, const LoadTaskEntry& arValue,
    unsigned int aiStartIndex, const LoadTaskMatch& arFunctor)
{
    unsigned int result = 0xffffffff;
    unsigned int index = aiStartIndex;
    unsigned int size = arArray.size;
    if (index < size)
    {
        for (; index < size && result == 0xffffffff; ++index)
        {
            LoadTaskEntry a = arValue;
            const LoadTaskEntry* __restrict src = &arArray[index];
            LoadTaskEntry b = *src;
            if (FUN_140bf9830(&arFunctor, &b, &a))
                result = index;
        }
    }
    return result;
}
}   // namespace f4m_140bfc1f0

// @f4 0x140bfc300
namespace f4m_140bfc300 {
struct Object_140bfc300
{
    char pad000[0xd0];
    void* owner;                // 0xD0
    char pad0D8[0x14];
    uint32_t slot;              // 0xEC
};

struct Entry_140bfc300
{
    Object_140bfc300* object;   // 0x00
    char pad08[0x10];
};

struct EntryArray_140bfc300
{
    Entry_140bfc300* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

int FUN_140bfc300(EntryArray_140bfc300* array, const Entry_140bfc300* key, uint32_t start)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = start; i < count; ++i)
    {
        if (index != -1)
            break;
        const Entry_140bfc300& entry = array->data[i];
        if (entry.object->owner == key->object->owner && entry.object->slot == key->object->slot)
            index = i;
    }
    return index;
}
}   // namespace f4m_140bfc300

// @f4 0x140bfc370
namespace f4m_140bfc370 {
struct Element
{
    uint8_t unknown000[0x60];
};

class Visitor
{
public:
    uint32_t FUN_140bf7f90(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140bfc370(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140bfc370(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140bf7f90(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bfc370

// @f4 0x140bfc3e0
namespace f4m_140bfc3e0 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140bf9040(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140bfc3e0(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140bfc3e0(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140bf9040(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bfc3e0

// @f4 0x140bfc450
namespace f4m_140bfc450 {
struct LoadTask
{
    uint8_t pad00[0xD0];
    uint64_t keyPtr;
    uint8_t padD8[0x14];
    uint32_t keyId;
};

struct TupleItem
{
    LoadTask* task;
    float x;
    float y;
    float z;
    uint32_t pad14;
    bool operator==(const TupleItem& rhs) const { return task->keyPtr == rhs.task->keyPtr && task->keyId == rhs.task->keyId; }
};

struct TupleArray;
uint32_t FUN_140bff9f0(TupleArray* arr, const TupleItem& item);

struct Manager;

struct AddTaskFunctor
{
    Manager* mgr;
};

struct TupleArray
{
    TupleItem* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;

    TupleItem* begin() { return (size == 0) ? 0 : data; }
    TupleItem* end() { return (size == 0) ? 0 : (data + size); }

    uint32_t FUN_140bfc450(const AddTaskFunctor& functor);
};

struct Manager
{
    uint8_t pad00[0x2F0];
    TupleArray tasks;
};

uint32_t TupleArray::FUN_140bfc450(const AddTaskFunctor& functor)
{
    TupleItem* it = begin();
    TupleItem* endIt = end();
    for (; it != endIt; ++it)
    {
        TupleArray& tasks = functor.mgr->tasks;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < tasks.size && found == 0xFFFFFFFF; ++i)
        {
            if (tasks.data[i] == *it)
            {
                found = i;
            }
        }
        if (found == 0xFFFFFFFF)
        {
            FUN_140bff9f0(&tasks, *it);
        }
    }
    return 1;
}
}   // namespace f4m_140bfc450

// @f4 0x140bfc540
namespace f4m_140bfc540 {
enum ENUM_FORM_ID : int32_t {};

struct WorkshopExtra140bfc540 {
    uint8_t unknown00[0x40];
    uint32_t field_40;
    uint16_t field_44;
    uint16_t field_46;
};

struct WorkshopLambda140bfc540 {
    void* field_0;
    WorkshopExtra140bfc540** field_8;
    uint8_t* field_10;
    uint16_t* field_18;
};

struct FormArray140bfc540 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler140bfc540 {
    uint8_t unknown00[0x68];
    FormArray140bfc540 formArrays[1];
};

bool FUN_1401f6540(void* object);
void FUN_140bf9380(void* a1, void* item, uint16_t a3, uint32_t a4, uint32_t a5, uint8_t a6);

// src: PC_PDB_2019 0x140bfc540
void FUN_140bfc540(TESDataHandler140bfc540* handler, ENUM_FORM_ID aeType, WorkshopLambda140bfc540 const& arFunc)
{
    FormArray140bfc540& array = handler->formArrays[static_cast<int32_t>(aeType)];
    void** current = array.base.size == 0 ? nullptr : static_cast<void**>(array.allocator.data);
    void** end = array.base.size == 0 ? nullptr : static_cast<void**>(array.allocator.data) + array.base.size;
    for (; current != end; ++current) {
        void* form = *current;
        if (form && FUN_1401f6540(form)) {
            WorkshopExtra140bfc540* extra = *arFunc.field_8;
            uint8_t flag = *arFunc.field_10;
            uint32_t value = extra->field_40;
            uint16_t field44 = extra->field_44;
            uint16_t field46 = extra->field_46;
            FUN_140bf9380(arFunc.field_0, form, field44, field46, value, flag);
            ++*arFunc.field_18;
            break;
        }
    }
}
}   // namespace f4m_140bfc540

// @f4 0x140bfc5f0
namespace f4m_140bfc5f0 {
enum ENUM_FORM_ID : int;

class TESFile;

struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pKeywordIndices;
    unsigned int uiCount;
};

class TESFormWithKeywords : public TESForm
{
public:
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    BGSTypedKeywordValueArray<9> kKeywords;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct lambda_9ec0138a123946a8c9f928cd1dd9ad59
{
    TESForm*& rpForm;
    bool& rbFound;
    int& reResult;
    void* pCapture18;
    TESForm*& rpForm2;
    void* pCapture28;
    void* pCapture30;
    void* pCapture38;
    void* pCapture40;
};

extern "C" void FUN_140bfcd50(const BGSTypedKeywordValueArray<9>* apKeywords, const lambda_9ec0138a123946a8c9f928cd1dd9ad59* arFunc);

struct lambda_0cff143973844d3e1b05509b97adb27c
{
    TESFormWithKeywords*& rpOwner;
    bool& rbFound;
    void* pCapture10;
    void* pCapture18;
    void* pCapture20;
    void* pCapture28;
    void* pCapture30;

    int operator()(TESForm* apForm) const
    {
        TESForm* pForm2 = apForm;
        TESForm* pForm = apForm;
        int eResult = 1;
        lambda_9ec0138a123946a8c9f928cd1dd9ad59 kInner = { pForm, rbFound, eResult, pCapture10, pForm2, pCapture18, pCapture20, pCapture28, pCapture30 };
        FUN_140bfcd50(&rpOwner->kKeywords, &kInner);
        return eResult;
    }
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        if (*it && !arFunc(*it))
            break;
    }
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const lambda_0cff143973844d3e1b05509b97adb27c&);
}   // namespace f4m_140bfc5f0

// @f4 0x140bfc6f0
namespace f4m_140bfc6f0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa6a0(void* context, void* item);

void FUN_140bfc6f0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa6a0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfc6f0

// @f4 0x140bfc760
namespace f4m_140bfc760 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa030(void* context, void* item);

void FUN_140bfc760(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa030(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfc760

// @f4 0x140bfc7d0
namespace f4m_140bfc7d0 {
enum ENUM_FORM_ID : int;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pKeywordIndices;
    unsigned int uiCount;
};

class TESFormWithKeywords : public TESForm
{
public:
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    BGSTypedKeywordValueArray<9> kKeywords;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct lambda_3161e9153230e07aef0cc4c16c6d3c65
{
    TESForm*& rpForm;
    bool& rbFound;
    int& reResult;
    void* pCapture18;
    TESForm*& rpForm2;
    void* pCapture28;
    void* pCapture30;
    void* pCapture38;
    void* pCapture40;
};

extern "C" void FUN_140bfcc80(void* apKeywords, const lambda_3161e9153230e07aef0cc4c16c6d3c65& arFunc);

struct lambda_364e9d120db458f83811d7eccd6fed47
{
    TESFormWithKeywords*& rpOwner;
    bool& rbFound;
    void* pCapture10;
    void* pCapture18;
    void* pCapture20;
    void* pCapture28;
    void* pCapture30;

    int operator()(TESForm* apForm) const
    {
        TESForm* pForm2 = apForm;
        int eResult = 1;
        TESForm* pForm = apForm;
        lambda_3161e9153230e07aef0cc4c16c6d3c65 kInner = { pForm, rbFound, eResult, pCapture10, pForm2, pCapture18, pCapture20, pCapture28, pCapture30 };
        FUN_140bfcc80(&rpOwner->kKeywords, kInner);
        return eResult;
    }
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType_140bfc7d0(ENUM_FORM_ID aeType, const Functor& arFunc);

    char pad[0x60];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140bfc7d0
template <class Functor>
void TESDataHandler::ForEachFormOfType_140bfc7d0(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        if (*it && !arFunc(*it))
            break;
    }
}

template void TESDataHandler::ForEachFormOfType_140bfc7d0(ENUM_FORM_ID, const lambda_364e9d120db458f83811d7eccd6fed47&);
}   // namespace f4m_140bfc7d0

// @f4 0x140bfc8d0
namespace f4m_140bfc8d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa1d0(void* context, void* item);

void FUN_140bfc8d0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa1d0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfc8d0

// @f4 0x140bfc940
namespace f4m_140bfc940 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa780(void* context, void* item);

void FUN_140bfc940(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa780(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfc940

// @f4 0x140bfc9b0
namespace f4m_140bfc9b0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa500(void* context, void* item);

void FUN_140bfc9b0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa500(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfc9b0

// @f4 0x140bfca20
namespace f4m_140bfca20 {
struct TESForm
{
    uint8_t pad;
};

struct Item
{
    uint8_t pad0[0x40];
    uint32_t m40;
    uint16_t m44;
    uint16_t m46;
};

struct Lambda
{
    void* m0;
    Item** m8;
    uint8_t* m10;
    uint16_t* m18;
};

class FormArray
{
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : entries; }
    TESForm** end() const { return empty() ? 0 : entries + count; }

    TESForm** entries;
    void* pad08;
    uint32_t count;
    uint32_t pad14;
};

unsigned char FUN_1401f6540(void*);
void FUN_140bf9460(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

class TESDataHandler
{
public:
    void FUN_140bfca20(int aeType, Lambda& arFunc);

    uint8_t pad[0x68];
    FormArray pFormArrayA[3816];
};

void TESDataHandler::FUN_140bfca20(int aeType, Lambda& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
    {
        if (form != 0 && FUN_1401f6540(form) != 0)
        {
            Item* item = *arFunc.m8;
            FUN_140bf9460(arFunc.m0, form, item->m44, item->m46, item->m40, *arFunc.m10);
            ++*arFunc.m18;
            break;
        }
    }
}
}   // namespace f4m_140bfca20

// @f4 0x140bfcad0
namespace f4m_140bfcad0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bfa2b0(void* context, void* item);

void FUN_140bfcad0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bfa2b0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bfcad0

// @f4 0x140bfcb40
namespace f4m_140bfcb40 {
struct Subobject_140bfcb40
{
    virtual void unk00() {}
    virtual bool unk08(void* item, int flags) { return false; }
};

struct Middle_140bfcb40
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint64_t unk40;                          
    uint64_t unk48;                          
    uint64_t unk50;                          
    uint64_t unk58;                          
    uint64_t unk60;                          
    uint64_t unk68;                          
    Subobject_140bfcb40 sub;                 
};

struct Holder_140bfcb40
{
    Middle_140bfcb40* middle;                
};

struct Element_140bfcb40
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint32_t dword40;                        
    uint16_t word44;                         
    uint16_t word46;                         
};

struct Table_140bfcb40
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    Element_140bfcb40** entries;             
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint32_t dword40;                        
};

struct Wrapper_140bfcb40
{
    Table_140bfcb40* table;                  
};

struct Context_140bfcb40
{
    Holder_140bfcb40* holder;                
    uint8_t* flag;                           
    void* target;                            
    void** source;                           
    Wrapper_140bfcb40* wrapper;              
    uint32_t* otherIndex;                    
    uint8_t* byteArg;                        
    uint16_t* counter;                       
    uint16_t* wordArg;                       
    uint8_t* changed;                        
    uint32_t* continueFlag;                  
};

struct Container_140bfcb40
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void* unk38() = 0;
    uint64_t reserved;                       
    Element_140bfcb40** items;               
    uint32_t count;                          
};

void FUN_140bf9460(void* arg1, void* arg2, uint16_t arg3, uint16_t arg4, uint32_t arg5, uint8_t arg6);
void FUN_140bfabe0(void* context, void* item);

void FUN_140bfcb40(Container_140bfcb40* container, Context_140bfcb40* context)
{
    for (uint32_t index = 0; index < container->count; )
    {
        Element_140bfcb40* item = container->items[index];
        if (context->holder->middle->sub.unk08(item, 0))
        {
            if (*context->flag != 0)
            {
                uint32_t otherIndex = *context->otherIndex;
                Table_140bfcb40* table = context->wrapper->table;
                Element_140bfcb40* other = table->entries[otherIndex];
                uint8_t arg6 = *context->byteArg;
                uint16_t arg4 = other->word46;
                uint16_t arg3 = other->word44;
                void* arg2 = *context->source;
                FUN_140bf9460(context->target, arg2, arg3, arg4, other->dword40, arg6);
                ++*context->counter;
            }
            else
            {
                uint16_t oldCount = (*context->counter)++;
                Table_140bfcb40* table = context->wrapper->table;
                uint8_t arg6 = *context->byteArg;
                uint16_t arg3 = *context->wordArg;
                void* arg1 = context->target;
                void* arg2 = *context->source;
                FUN_140bf9460(arg1, arg2, arg3, oldCount, table->dword40, arg6);
            }
            *context->changed = 1;
            *context->continueFlag = 0;
        }
        if (*context->continueFlag != 1)
            index = container->count;
        ++index;
    }
    void* next = container->unk38();
    if (next != 0)
        FUN_140bfabe0(context, next);
}
}   // namespace f4m_140bfcb40

// @f4 0x140bfcc80
namespace f4m_140bfcc80 {
// src: PC_PDB_2019 0x140bfcc80

class BGSKeyword {
public:
    enum KeywordType {
        kKeywordTypeNone = 0
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};

class KeywordElement {
public:
    virtual void Unused();
    virtual bool Visit(BGSKeyword* keyword, unsigned int flags);
};

class CapturedTarget {
public:
    char m_pad[0x70];
    KeywordElement m_visitor;
};

class CapturedRoot {
public:
    CapturedTarget* m_target;
};

class ElementData {
public:
    char m_pad[0x40];
    unsigned int m_index;
    unsigned short m_type;
};

class ElementStore {
public:
    char m_pad[0x10];
    ElementData** m_items;
};

class ElementOwner {
public:
    ElementStore* m_store;
};

typedef unsigned short KeywordValue;

class KeywordArray {
public:
    KeywordValue* pArray;
    unsigned int uiSize;
};

class KeywordCallback {
public:
    CapturedRoot* m_root;
    bool* m_flag;
    int* m_zero;
    void* m_self;
    void** m_owner;
    ElementOwner* m_elements;
    unsigned int* m_position;
    unsigned short* m_counter;
    unsigned char* m_value;
};

extern void FUN_140bf9380(void* self, void* owner, unsigned short type, unsigned short sequence,
    unsigned int index, unsigned char value);

void FUN_140bfcc80(KeywordArray const* self, KeywordCallback const& aFunc) {
    for (unsigned int i = 0; i < self->uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9),
            self->pArray[i]);
        if (aFunc.m_root->m_target->m_visitor.Visit(keyword, 0)) {
            *aFunc.m_flag = true;
            *aFunc.m_zero = 0;
            unsigned short oldCounter = (*aFunc.m_counter)++;
            unsigned int position = *aFunc.m_position;
            ElementData* data = aFunc.m_elements->m_store->m_items[position];
            FUN_140bf9380(aFunc.m_self, *aFunc.m_owner, data->m_type, oldCounter, data->m_index,
                *aFunc.m_value);
            return;
        }
    }
}
}   // namespace f4m_140bfcc80

// @f4 0x140bfcd50
namespace f4m_140bfcd50 {
struct Matcher_140bfcd50
{
    virtual void v00();
    virtual bool Matches(void* key, int flags);     // 0x08
};

struct Owner_140bfcd50
{
    char pad00[0x70];
    Matcher_140bfcd50 matcher;                      // 0x70
};

struct Entry_140bfcd50
{
    char pad00[0x40];
    uint32_t valueA;                                // 0x40
    uint16_t valueB;                                // 0x44
};

struct Table_140bfcd50
{
    char pad00[0x10];
    Entry_140bfcd50** entries;                      // 0x10
};

struct Context_140bfcd50
{
    Owner_140bfcd50** owner;                        // 0x00
    bool* found;                                    // 0x08
    int* result;                                    // 0x10
    void* sink;                                     // 0x18
    void** argument;                                // 0x20
    Table_140bfcd50** table;                        // 0x28
    uint32_t* index;                                // 0x30
    uint16_t* counter;                              // 0x38
    uint8_t* extra;                                 // 0x40
};

struct Array_140bfcd50
{
    uint16_t* data;
    uint32_t size;
};

void* FUN_140569070(int kind, uint32_t id);
void FUN_140bf9460(void* sink, void* argument, uint32_t b, uint32_t c, uint32_t a, uint8_t extra);

void FUN_140bfcd50(Array_140bfcd50* array, Context_140bfcd50* ctx)
{
    for (uint32_t i = 0; i < array->size; ++i)
    {
        void* key = FUN_140569070(9, array->data[i]);
        if ((*ctx->owner)->matcher.Matches(key, 0))
        {
            *ctx->found = true;
            *ctx->result = 0;
            uint32_t order = *ctx->counter; *ctx->counter = (uint16_t)(order + 1);
            Entry_140bfcd50* entry = (*ctx->table)->entries[*ctx->index];
            FUN_140bf9460(ctx->sink, *ctx->argument, entry->valueB, order, entry->valueA, *ctx->extra);
            return;
        }
    }
}
}   // namespace f4m_140bfcd50

// @f4 0x140bfce20
namespace f4m_140bfce20 {
struct SubObject_140bfce20
{
    virtual void unk00(void* item, uint32_t flags);
    virtual bool unk08(void* item, uint32_t flags);
};

struct Wrapper_140bfce20
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    SubObject_140bfce20 subObject;  
};

struct Object_140bfce20
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint32_t field40;   
    uint16_t field44;   
    uint16_t field46;   
};

struct Container_140bfce20
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    Object_140bfce20** entries;      
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint32_t field40;               
};

struct Owner_140bfce20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
    uint64_t opaque08;              
    void** items;                   
    uint32_t count;                 
};

struct Context_140bfce20
{
    Wrapper_140bfce20** wrapperPtr;     
    uint8_t* flag;                      
    void* ptr10;                        
    void** ptr18;                       
    Container_140bfce20** containerPtr; 
    uint32_t* indexPtr;                 
    uint8_t* bytePtr;                   
    uint16_t* counterPtr;               
    uint16_t* ptr40;                    
    uint8_t* flag48Ptr;                 
    uint32_t* flag50Ptr;                
};

void FUN_140bf9380(void* a, void* b, uint16_t c, uint16_t d, uint32_t e, uint8_t f);
void FUN_140bfa9d0(void* a, void* b);

void FUN_140bfce20(Owner_140bfce20* owner, Context_140bfce20* ctx)
{
    for (uint32_t index = 0; index < owner->count; ++index)
    {
        void* item = owner->items[index];
        Wrapper_140bfce20* wrapper = *ctx->wrapperPtr;
        if (wrapper->subObject.unk08(item, 0))
        {
            if (*ctx->flag)
            {
                Object_140bfce20* entry = (*ctx->containerPtr)->entries[*ctx->indexPtr];
                FUN_140bf9380(ctx->ptr10, *ctx->ptr18, entry->field44, entry->field46, entry->field40, *ctx->bytePtr);
                ++*ctx->counterPtr;
            }
            else
            {
                uint16_t oldCount = *ctx->counterPtr;
                *ctx->counterPtr = oldCount + 1;
                FUN_140bf9380(ctx->ptr10, *ctx->ptr18, *ctx->ptr40, oldCount, (*ctx->containerPtr)->field40, *ctx->bytePtr);
            }
            *ctx->flag48Ptr = 1;
            *ctx->flag50Ptr = 0;
        }
        if (*ctx->flag50Ptr != 1)
            index = owner->count;
    }
    void* result = owner->unk38();
    if (result)
        FUN_140bfa9d0(ctx, result);
}
}   // namespace f4m_140bfce20

// @f4 0x140bfcf60
namespace f4m_140bfcf60 {
extern "C" int FUN_140bf8c50(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140bfcf60(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140bf8c50(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bfcf60

// @f4 0x140bfcfd0
namespace f4m_140bfcfd0 {
extern "C" int FUN_140bf8390(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140bfcfd0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140bf8390(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bfcfd0
