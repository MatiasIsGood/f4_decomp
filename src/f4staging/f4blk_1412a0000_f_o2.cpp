// src/f4staging/f4blk_1412a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1412af000
namespace f4m_1412af000 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1412af000
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1412af000(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1412af000<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1412af000

// @f4 0x1412af0a0
namespace f4m_1412af0a0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1412af0a0();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1412af0a0()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1412af0a0

// @f4 0x1412af100
namespace f4m_1412af100 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_1412aef60(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1412af890(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_1412af100(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_1412aef60(entries, entry, compare);
    if (index != -1)
        FUN_1412af890(entries, index, entry);
    return index;
}
}   // namespace f4m_1412af100

// @f4 0x1412af140
namespace f4m_1412af140 {
extern "C" void FUN_141b0f450(void* owner, void* lock);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" void* FUN_1412ae5b0(void* object, void* arg2);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// A reference-counted object.  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
};

// A pointer that owns a reference.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;

    RefPtr(RefObject* p = NULL) : m_pObject(p) {}

    RefPtr& operator=(const RefPtr& rhs)
    {
        if (this != &rhs)
        {
            RefObject* p = rhs.m_pObject;
            if (p != m_pObject)
            {
                if (m_pObject)
                    m_pObject->m_pVtable[0](m_pObject, 1);
                m_pObject = p;
            }
        }
        else
        {
            if (rhs.m_pObject)
                rhs.m_pObject->m_pVtable[0](rhs.m_pObject, 1);
        }
        return *this;
    }
};

// src: reasoned name — creates the object and stores it in the pointer.
void FUN_1412af140(RefPtr* self, void* arg2)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    RefObject* object = (RefObject*)FUN_141b0efd0(DAT_1438cc980, 0x210, 0, false);
    if (object)
        object = (RefObject*)FUN_1412ae5b0(object, arg2);
    else
        object = NULL;

    RefPtr temp(object);
    *self = temp;
}
}   // namespace f4m_1412af140

// @f4 0x1412af200
namespace f4m_1412af200 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412af200: construct the array allocator and base, then return it.
void* FUN_1412af200(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412af200

// @f4 0x1412af2c0
namespace f4m_1412af2c0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412af7f0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MessageBoxMenu creator with the UI, creating the UI on first use.  src: STRING "MessageBoxMenu"
Registration* FUN_1412af2c0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "MessageBoxMenu", FUN_1412af7f0, argument);
    return registration;
}
}   // namespace f4m_1412af2c0

// @f4 0x1412af320
namespace f4m_1412af320 {
extern const char DAT_142c4bb83[];
struct BSStringT_1412af320;
void FUN_140044040(BSStringT_1412af320* text, const char* source, unsigned int maxLen) throw();
struct BSStringT_1412af320 {
    BSStringT_1412af320() throw() {}
    BSStringT_1412af320(const BSStringT_1412af320* source) throw() : pString(0), sLen(0) { FUN_140044040(this, source->pString ? source->pString : DAT_142c4bb83, 0); }
    char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

class UIDataBase_FUN_1420502b0
{
public:
    UIDataBase_FUN_1420502b0() throw();
    virtual ~UIDataBase_FUN_1420502b0() throw();
    uint8_t pad[0x10];
};

struct ButtonList_1412af320 {
    void* data;
    uint64_t pad[2];
    void FUN_1412aed80(const ButtonList_1412af320* other) throw();
};

struct RefObject_1412af320 {
    uint32_t pad[2];
    volatile long refCount;     // 0x08
};

struct SmartRef_1412af320 {
    RefObject_1412af320* object;
};

class MessageBoxData : public UIDataBase_FUN_1420502b0
{
public:
    MessageBoxData(const BSStringT_1412af320* title, const BSStringT_1412af320* message, const ButtonList_1412af320* buttons,
        const SmartRef_1412af320& callback, int a, int b, uint8_t c, uint8_t d) throw();
    virtual ~MessageBoxData() throw();

    BSStringT_1412af320 title;      // 0x18
    BSStringT_1412af320 message;    // 0x28
    ButtonList_1412af320 buttons;   // 0x38
    int a;                          // 0x50
    SmartRef_1412af320 callback;    // 0x58
    int b;                          // 0x60
    uint8_t c;                      // 0x64
    uint8_t d;                      // 0x65
};

MessageBoxData::MessageBoxData(const BSStringT_1412af320* titleText, const BSStringT_1412af320* messageText,
    const ButtonList_1412af320* buttonList, const SmartRef_1412af320& cb, int aa, int bb, uint8_t cc, uint8_t dd) throw()
    : title(titleText), message(messageText)
{
    buttons.FUN_1412aed80(buttonList);
    a = aa;
    callback.object = cb.object;
    if (cb.object)
        _InterlockedIncrement(&cb.object->refCount);
    b = bb;
    c = cc;
    d = dd;
}
}   // namespace f4m_1412af320

// @f4 0x1412af400
namespace f4m_1412af400 {
void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

// A BSTArray whose elements need no destruction.
struct Array_1412af400 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_1412af400();
};

// Destructor: frees the storage.
void Array_1412af400::FUN_1412af400()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412af400

// @f4 0x1412af490
namespace f4m_1412af490 {
struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void FUN_1420f16d0(void* apThis);

void FUN_1412af490(Object* apThis)
{
	FUN_1420f16d0(&apThis->k160);
	FUN_1420f16d0(&apThis->kb0);
	FUN_1420f16d0(apThis);
}
}   // namespace f4m_1412af490

// @f4 0x1412af4c0
namespace f4m_1412af4c0 {
extern const unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void FUN_140b5a940(void* array);                                      // BSTArray<BSStringT>::~BSTArray  // src: PDB 1.10.155
extern void FUN_141b0f450(void* buffer, unsigned int* fence);                // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* buffer, void* ptr, bool zero);               // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_142050260(void* thisPtr);                                    // UIMessage::~UIMessage  // src: PDB 1.10.155

struct IMessageBoxCallback {
    virtual void Destroy(unsigned int flags);
    volatile long refCount;
};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct BSString {
    char* pString;
    uint16_t length;
    uint16_t maxLength;
};

struct MessageBoxData {
    const void* vtable;                                                      // 0x00
    char pad08[0x10];                                                        // 0x08
    BSString strHeaderText;                                                  // 0x18
    BSString strBodyText;                                                    // 0x28
    char kButtonText[0x18];                                                  // 0x38
    uint32_t warningContext;                                                 // 0x50
    BSTSmartPointer<IMessageBoxCallback> pCallback;                          // 0x58
};

// MessageBoxData::~MessageBoxData  // src: PDB 1.10.155
void FUN_1412af4c0(MessageBoxData* thisPtr)
{
    IMessageBoxCallback* callback = thisPtr->pCallback.pPtr;
    if (callback != nullptr && _InterlockedDecrement(&callback->refCount) == 0) {
        callback->Destroy(1);
    }

    FUN_140b5a940(&thisPtr->kButtonText);

    char* bodyString = thisPtr->strBodyText.pString;
    if (bodyString != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, bodyString, false);
        thisPtr->strBodyText.pString = nullptr;
    }

    char* headerString = thisPtr->strHeaderText.pString;
    if (headerString != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, headerString, false);
        thisPtr->strHeaderText.pString = nullptr;
    }

    thisPtr->vtable = DAT_142c9c110;
    FUN_142050260(thisPtr);
}
}   // namespace f4m_1412af4c0

// @f4 0x1412af590
namespace f4m_1412af590 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1412af590 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1412af590 {
    RefCounted1412af590* object;

    SmartPointer1412af590* FUN_1412af590(const SmartPointer1412af590& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1412af590* SmartPointer1412af590::FUN_1412af590(const SmartPointer1412af590& other)
{
    RefCounted1412af590* newObject = other.object;
    RefCounted1412af590* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1412af590

// @f4 0x1412af650
namespace f4m_1412af650 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int FUN_1412af650(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1412af650

// @f4 0x1412af674
namespace f4m_1412af674 {
namespace MessageBoxMenu {

struct FXMessageBoxMenuPrimaryBase_1412af674 {
    virtual ~FXMessageBoxMenuPrimaryBase_1412af674();
    char pad[0x48];
};

struct FXMessageBoxMenuSecondaryBase_1412af674 {
    virtual ~FXMessageBoxMenuSecondaryBase_1412af674();
};

class FXMessageBoxMenu : public FXMessageBoxMenuPrimaryBase_1412af674, public FXMessageBoxMenuSecondaryBase_1412af674 {
public:
    // src: RTTI 0x1412af674
    virtual ~FXMessageBoxMenu();
};

} // namespace MessageBoxMenu

template <class T>
void InstantiateVtable_1412af674() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412af674<MessageBoxMenu::FXMessageBoxMenu>();
}   // namespace f4m_1412af674

// @f4 0x1412af680
namespace f4m_1412af680 {
struct ThunkPrimaryBase_1412af680 {
    virtual ~ThunkPrimaryBase_1412af680();
    virtual void FUN_1412af770();
    char pad[0x8];
};

struct ThunkSecondaryBase_1412af680 {
    virtual void FUN_1412af770();
};

class MessageBoxMenu : public ThunkPrimaryBase_1412af680, public ThunkSecondaryBase_1412af680 {
public:
    // src: RTTI 0x1412af680
    virtual void FUN_1412af770();
};

template <class T>
void InstantiateVtable_1412af680() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412af680<MessageBoxMenu>();
}   // namespace f4m_1412af680

// @f4 0x1412af6a0
namespace f4m_1412af6a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void FUN_1420f16d0(void* apThis);

Object* FUN_1412af6a0(Object* apThis, unsigned int auiFlags)
{
	FUN_1420f16d0(&apThis->k160);
	FUN_1420f16d0(&apThis->kb0);
	FUN_1420f16d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412af6a0

// @f4 0x1412af710
namespace f4m_1412af710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412af4c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412af710(void* apArg1, int apArg2)
{
    FUN_1412af4c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412af710

// @f4 0x1412af770
namespace f4m_1412af770 {
extern "C" void FUN_1412addd0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1412af770(unsigned int flag);
};

void *ObjectStub::FUN_1412af770(unsigned int flag)
{
    FUN_1412addd0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1412af770

// @f4 0x1412af7c0
namespace f4m_1412af7c0 {
struct MessageBoxData;  // MessageBoxData

// BSTArray<MessageBoxData*, BSTArrayHeapAllocator>
struct MessageBoxDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MessageBoxDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412af7c0

// @f4 0x1412af890
namespace f4m_1412af890 {
struct PtrArray_1412af890 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1412af890(PtrArray_1412af890* array, uint32_t index, void** value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = FUN_141b10e10(&array->base, functor, array->data, array->capacity, index, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[index]) (void*)(*value);
    return inserted;
}
}   // namespace f4m_1412af890

// @f4 0x1412af900
namespace f4m_1412af900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1412af900(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1412af900(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1412af900

// @f4 0x1412afa20
namespace f4m_1412afa20 {
extern "C" void FUN_140b324e0(void* self);
extern "C" void FUN_142110ad0(void* a, void* b, void* c, const char* d, void* e, int f, float g);
extern "C" void* DAT_142d8beb8;
extern "C" void* DAT_142d8bf68;
extern "C" void* DAT_1458de410;
extern "C" char DAT_142c4bb83;

struct SafeZoneMenu_1412afa20 {
    void* vtable;
    uint8_t unk08[8];
    void* vtable10;
    uint8_t unk18[0x28];
    uint8_t unk40[0x24];
    uint8_t unk64;
};

extern "C" SafeZoneMenu_1412afa20* FUN_1412afa20(SafeZoneMenu_1412afa20* self)
{
    FUN_140b324e0(self);
    self->vtable = &DAT_142d8beb8;
    self->vtable10 = &DAT_142d8bf68;
    FUN_142110ad0(DAT_1458de410, self, &self->unk40, "SafeZone", &DAT_142c4bb83, 1, 0.0f);
    self->unk64 = 0x12;
    return self;
}
}   // namespace f4m_1412afa20

// @f4 0x1412afa90
namespace f4m_1412afa90 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412afb70(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SafeZoneMenu creator with the UI, creating the UI on first use.  src: STRING "SafeZoneMenu"
Registration* FUN_1412afa90(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "SafeZoneMenu", FUN_1412afb70, argument);
    return registration;
}
}   // namespace f4m_1412afa90

// @f4 0x1412afb0c
namespace f4m_1412afb0c {
struct SafeZoneMenuPrimaryBase_1412afb0c {
    virtual ~SafeZoneMenuPrimaryBase_1412afb0c();
    char pad[0x8];
};

struct SafeZoneMenuSecondaryBase_1412afb0c {
    virtual ~SafeZoneMenuSecondaryBase_1412afb0c();
};

class SafeZoneMenu : public SafeZoneMenuPrimaryBase_1412afb0c, public SafeZoneMenuSecondaryBase_1412afb0c {
public:
    // src: RTTI 0x1412afb0c
    virtual ~SafeZoneMenu();
};


template <class T>
void InstantiateVtable_1412afb0c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412afb0c<SafeZoneMenu>();
}   // namespace f4m_1412afb0c

// @f4 0x1412afb20
namespace f4m_1412afb20 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* DAT_146577eb0;

// SafeZoneMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct SafeZoneMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of SafeZoneMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d8beb8[];
extern const void* const DAT_142d8bf68[];
// GameMenuBase destructor
void FUN_140b325a0(SafeZoneMenu* menu);

// src: RTTI: scalar deleting destructor of SafeZoneMenu (vtable slot 0)
SafeZoneMenu* SafeZoneMenu_ScalarDeletingDestructor(SafeZoneMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d8beb8;
    menu->inputEventUserVtable = DAT_142d8bf68;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_1412afb20

// @f4 0x1412afc60
namespace f4m_1412afc60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412afc60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412afc60

// @f4 0x1412afcb0
namespace f4m_1412afcb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412afcb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412afcb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412afcb0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412afcb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412afcb0(void* context, Entry1412afcb0** item)
{
    EntryManager1412afcb0* manager = DAT_1458cd0a0;
    Entry1412afcb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412afcb0

// @f4 0x1412afee0
namespace f4m_1412afee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce04;
extern int DAT_145adc3b4;
extern unsigned char DAT_142d8c108[];
extern unsigned char DAT_142d8c1b8[];
void FUN_140b325a0(Object*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object2*);
void* FUN_141b11250(Object2*);
void* FUN_141b41e60(void*);

void FUN_1412afee0(Object* apArg1)
{
    apArg1->m0 = DAT_142d8c108;
    apArg1->m10 = DAT_142d8c1b8;
    DAT_145adc3b4 = DAT_1438cce04;
    Object2* sub = (Object2*)&apArg1->me0;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            int value2 = sub->m10;
            void* value3 = sub->m0;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_140b325a0(apArg1);
}
}   // namespace f4m_1412afee0

// @f4 0x1412aff90
namespace f4m_1412aff90 {
void FUN_14210f550();
void FUN_1412b0310(char*);
void FUN_141b287b0(char*, uint32_t, uint8_t);
extern char* DAT_1459da210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412aff90(char* arg0)
{
    FUN_14210f550();
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    FUN_1412b0310(arg0);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    if (value2 != value4) {
        char* value5 = DAT_1459da210;
        FUN_141b287b0(value5, 0x12, value4);
        uint8_t value7 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
        uint32_t value8 = value7 != 0 ? 0x12 : 0x22;
        *reinterpret_cast<uint32_t*>((arg0 + 0x68)) = value8;
    }
}
}   // namespace f4m_1412aff90

// @f4 0x1412afff0
namespace f4m_1412afff0 {
struct InputLayer;

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Message delivered to a menu.
struct UIMessage
{
    uint64_t unk00;
    FixedString menu;  // 0x08
    uint32_t type;     // 0x10
};

// The menu waiting/sitting screen.
struct SitWaitMenu
{
    uint8_t unk00[0x61];
    bool sitting;        // 0x61
    uint8_t unk62[0x6];
    uint32_t menuFlags;  // 0x68

    uint32_t FUN_1412afff0(UIMessage* message);
};

extern InputLayer* DAT_1459da210;

uint32_t FUN_14210ee50(SitWaitMenu* menu, UIMessage* message);
const FixedString* FUN_14204c270();
void FUN_1412b0310(SitWaitMenu* menu);
void FUN_141b287b0(InputLayer* layer, uint32_t context, bool enable);

// Handles a menu message: on update for this menu, refreshes the sitting state and the input context when it changed.
uint32_t SitWaitMenu::FUN_1412afff0(UIMessage* message)
{
    if (message->type != 0)
    {
        if (sitting)
            return FUN_14210ee50(this, message);
    }
    else if (message->menu.data == FUN_14204c270()->data)
    {
        bool wasSitting = sitting;
        FUN_1412b0310(this);
        if (wasSitting != sitting)
        {
            FUN_141b287b0(DAT_1459da210, 0x12, sitting);
            menuFlags = sitting ? 0x12 : 0x22;
        }
    }
    return 2;
}
}   // namespace f4m_1412afff0
