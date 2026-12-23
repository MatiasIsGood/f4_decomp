// src/f4staging/f4blk_1412b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"

// @f4 0x1412b5040
namespace f4m_1412b5040 {
char* FUN_14204c6f0();
void FUN_14204f6a0(char*, uint32_t, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412b5040(char* arg0)
{
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x42;
    char* result2 = FUN_14204c6f0();
    FUN_14204f6a0(result2, 0, arg0);
    DAT_146a8c9c0 = value1;
}
}   // namespace f4m_1412b5040

// @f4 0x1412b50a0
namespace f4m_1412b50a0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412b5160(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TitleSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "TitleSequenceMenu"
Registration* FUN_1412b50a0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "TitleSequenceMenu", FUN_1412b5160, argument);
    return registration;
}
}   // namespace f4m_1412b50a0

// @f4 0x1412b5110
namespace f4m_1412b5110 {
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

// TitleSequenceMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct TitleSequenceMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of TitleSequenceMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d8c698[];
extern const void* const DAT_142d8c748[];
// GameMenuBase destructor
void FUN_140b325a0(TitleSequenceMenu* menu);

// src: RTTI: scalar deleting destructor of TitleSequenceMenu (vtable slot 0)
TitleSequenceMenu* TitleSequenceMenu_ScalarDeletingDestructor(TitleSequenceMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d8c698;
    menu->inputEventUserVtable = DAT_142d8c748;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_1412b5110

// @f4 0x1412b5260
namespace f4m_1412b5260 {
struct UI;
struct MovieView;
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    uint64_t payload;
    void* managedValue;
};

struct TutorialMenu
{
    const void* vtable;
    uint32_t referenceCount;
    const void* inputVtable;
    bool inputEnabled;
    MovieValue menuObject;
    MovieView* movie;
    const char* customRendererName;
    void* shaderEffectTarget;
    uint32_t menuFlags;
    uint32_t inputContext;
    uint32_t advanceCount;
    uint8_t depthPriority;
};

extern const void* DAT_142d8c7b8[];
extern const void* DAT_142d8c868[];
extern UI* DAT_1458de410;

void FUN_140b324e0(TutorialMenu* menu);
bool FUN_142110ad0(UI* ui, TutorialMenu* menu, MovieView** movie, const char* movieName,
                  const char* rootName, uint32_t scaleMode, float backgroundAlpha);

TutorialMenu* FUN_1412b5260(TutorialMenu* menu)
{
    FUN_140b324e0(menu);
    menu->vtable = DAT_142d8c7b8;
    menu->inputVtable = DAT_142d8c868;
    menu->menuFlags |= 0x400439;
    if (FUN_142110ad0(DAT_1458de410, menu, &menu->movie, "TutorialMenu", "Menu_mc", 1, 0.0f))
    {
        menu->depthPriority = 15;
    }
    return menu;
}
}   // namespace f4m_1412b5260

// @f4 0x1412b5640
namespace f4m_1412b5640 {
// Does nothing (an empty override or callback).
void FUN_1412b5640()
{
}
}   // namespace f4m_1412b5640

// @f4 0x1412b5650
namespace f4m_1412b5650 {
// src: PC_PDB_2019 0x1412b5650 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
enum DEFAULT_OBJECT
{
};

// TutorialMenu::TutorialsShownA (src: PDB 1.10.155), the menu's static list of the tutorials already shown, not named
// in the shared map
extern BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> DAT_145adc4f8;

// src: PDB 1.10.155 (SaveGame, a static member)
class TutorialMenu
{
public:
    static void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the number of tutorials already shown, then each of them. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void TutorialMenu::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned int uipage = 0;
    unsigned int uiNumTutorialsShown = DAT_145adc4f8.GetSize();
    apSaveGameBuffer->SaveData(&uiNumTutorialsShown, sizeof(uiNumTutorialsShown), 0);
    for (unsigned int i = 0; i < uiNumTutorialsShown; ++i)
    {
        uipage = DAT_145adc4f8[i];
        apSaveGameBuffer->SaveData(&uipage, sizeof(uipage), 0);
    }
}
}   // namespace f4m_1412b5650

// @f4 0x1412b5860
namespace f4m_1412b5860 {
extern "C" {
    void FUN_141b111f0(BSTArrayHeapAllocator* self);
}

extern "C" {
    extern BSTArrayHeapAllocator DAT_145adc4f8;
    extern uint32_t DAT_145adc508;
}

void FUN_1412b5860()
{
    if (DAT_145adc4f8.data != nullptr)
    {
        FUN_141b111f0(&DAT_145adc4f8);
        DAT_145adc508 = 0;
    }
}
}   // namespace f4m_1412b5860

// @f4 0x1412b58a0
namespace f4m_1412b58a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b58a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b58a0

// @f4 0x1412b5920
namespace f4m_1412b5920 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b5920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b5920

// @f4 0x1412b59b0
namespace f4m_1412b59b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b59b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412b59b0

// @f4 0x1412b5a00
namespace f4m_1412b5a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b5a00(ManagedObject* const& object)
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
}   // namespace f4m_1412b5a00

// @f4 0x1412b5a80
namespace f4m_1412b5a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412b5a80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b5a80

// @f4 0x1412b5aa0
namespace f4m_1412b5aa0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412b5aa0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b5aa0

// @f4 0x1412b5b00
namespace f4m_1412b5b00 {
enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_COUNT = 0x7FFFFFFF
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

// src: PC_PDB_2019 0x1412b5b00
template <>
unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(const BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>& arArray, const DEFAULT_OBJECT& arKey, const ArrayQuickSortFunctor<DEFAULT_OBJECT>& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size)
    {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh)
        {
            if (iFound != -1)
                return iFound;
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arKey, arArray[iMid]);
            if (iResult < 0)
                iHigh = iMid - 1;
            else if (iResult > 0)
                iLow = iMid + 1;
            else
                iFound = iMid;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_1412b5b00

// @f4 0x1412b5b80
namespace f4m_1412b5b80 {
// The game's default-object identifiers (an enum; its enumerators are not needed here).  src: PC_PDB_2019 (name)
enum DEFAULT_OBJECT {
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when b > a, else 0
// (both tests use operator>, so an integer key is compared twice).
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (b > a) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x1412b5b80
template <>
unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(
    const BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>& arArray, const DEFAULT_OBJECT& arValue,
    const ArrayQuickSortFunctor<DEFAULT_OBJECT>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = (unsigned int)-1;
    int iLow = 0;
    unsigned int uiResult = 0;
    if (arArray.GetSize() != 0) {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiFound == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiFound = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiFound != (unsigned int)-1) {
            uiResult = uiFound;
        } else {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_1412b5b80

// @f4 0x1412b5c20
namespace f4m_1412b5c20 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_1412b5b00(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1412b5f20(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_1412b5c20(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_1412b5b00(entries, entry, compare);
    if (index != -1)
        FUN_1412b5f20(entries, index, entry);
    return index;
}
}   // namespace f4m_1412b5c20

// @f4 0x1412b5c60
namespace f4m_1412b5c60 {
struct SortedIntArray_X {
    int* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

void FUN_1412b5f20(SortedIntArray_X* self, int index, const int* key);

int FUN_1412b5c60(SortedIntArray_X* self, const int* key)
{
    int found = -1;
    int lo = 0;
    if (self->size == 0) {
        found = lo;
    } else {
        int hi = self->size - 1;
        if (hi >= 0) {
            do {
                if (found != -1)
                    break;
                uint32_t mid = lo + ((hi - lo) >> 1);
                int* data = self->data;
                int k = *key;
                int v = data[mid];
                if (k <= v) {
                    if (v > k)
                        hi = mid - 1;
                    else
                        found = mid;
                } else {
                    lo = mid + 1;
                }
            } while (lo <= hi);
        }
        if (found == -1)
            found = lo;
    }
    if (found != -1)
        FUN_1412b5f20(self, found, key);
    return found;
}
}   // namespace f4m_1412b5c60

// @f4 0x1412b5d00
namespace f4m_1412b5d00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412b5d00: construct the array allocator and base, then return it.
void* FUN_1412b5d00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b5d00

// @f4 0x1412b5d20
namespace f4m_1412b5d20 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412b5e90(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TutorialMenu creator with the UI, creating the UI on first use.  src: STRING "TutorialMenu"
Registration* FUN_1412b5d20(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "TutorialMenu", FUN_1412b5e90, argument);
    return registration;
}
}   // namespace f4m_1412b5d20

// @f4 0x1412b5d80
namespace f4m_1412b5d80 {
struct DEFAULT_OBJECT;  // DEFAULT_OBJECT
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>
struct DEFAULT_OBJECTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412b5d80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DEFAULT_OBJECTArray::FUN_1412b5d80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412b5d80

// @f4 0x1412b5e10
namespace f4m_1412b5e10 {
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

// TutorialMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct TutorialMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of TutorialMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d8c7b8[];
extern const void* const DAT_142d8c868[];
// GameMenuBase destructor
void FUN_140b325a0(TutorialMenu* menu);

// src: RTTI: scalar deleting destructor of TutorialMenu (vtable slot 0)
TutorialMenu* TutorialMenu_ScalarDeletingDestructor(TutorialMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d8c7b8;
    menu->inputEventUserVtable = DAT_142d8c868;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_1412b5e10

// @f4 0x1412b5e60
namespace f4m_1412b5e60 {
struct DEFAULT_OBJECT;  // DEFAULT_OBJECT

// BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>
struct DEFAULT_OBJECTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DEFAULT_OBJECTArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b5e60

// @f4 0x1412b5e90
namespace f4m_1412b5e90 {
// Allocates a 0xE0-byte object from the heap at DAT_146577eb0 and initializes it from a_source, with the TLS
// allocation context set to 66 for the duration (saved and restored by an AllocContext helper).

extern __declspec(thread) int32_t DAT_146a8c9c0;

class IMemoryHeap
{
public:
	virtual void Unk00() throw();
	virtual void Unk01() throw();
	virtual void Unk02() throw();
	virtual void Unk03() throw();
	virtual void Unk04() throw();
	virtual void Unk05() throw();
	virtual void Unk06() throw();
	virtual void Unk07() throw();
	virtual void Unk08() throw();
	virtual void Unk09() throw();
	virtual void* Allocate(uint64_t a_size, uint32_t a_alignment) throw();  // 50
};

extern IMemoryHeap* DAT_146577eb0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

struct Object1412b5260
{
	Object1412b5260* FUN_1412b5260(void* a_source) throw();
};

Object1412b5260* FUN_1412b5e90(void* a_source)
{
	AllocContext context(66);
	void* mem = DAT_146577eb0->Allocate(0xE0, 0);
	Object1412b5260* result = mem ? static_cast<Object1412b5260*>(mem)->FUN_1412b5260(a_source) : 0;
	context.Restore();
	return result;
}
}   // namespace f4m_1412b5e90

// @f4 0x1412b5f10
namespace f4m_1412b5f10 {
// Does nothing (an empty override or callback).
void FUN_1412b5f10()
{
}
}   // namespace f4m_1412b5f10

// @f4 0x1412b5f20
namespace f4m_1412b5f20 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt_1412b5f20 {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool FUN_1412b5f20(BSTArrayInt_1412b5f20* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = FUN_141b10e10(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_1412b5f20

// @f4 0x1412b5f90
namespace f4m_1412b5f90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1412b5f90(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1412b5f90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_1412b5f90

// @f4 0x1412b5fd0
namespace f4m_1412b5fd0 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);

uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* ptr, uint8_t val);

class UI3DSceneManager;
extern UI3DSceneManager* DAT_145aa4730;

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct Sub100 {
    uint8_t data[0x20];
    Sub100() {
        InitializeFieldsFromArgumentAt18And0And8And10(data, 0);
    }
};

struct SingletonBase {
    SingletonBase() {
        DAT_145aa4730 = reinterpret_cast<UI3DSceneManager*>(this);
    }
    uint64_t pad00;
    uint64_t pad08;
};

class UI3DSceneManager : public SingletonBase {
public:
    UI3DSceneManager();
    uint64_t unk10;
    uint64_t unk18;
    SpinLockInit lock20;
    uint64_t pad28;
    uint64_t arr30[8];
    ArrWrap arr70;
    uint64_t pad88;
    ArrWrap arr90;
    ArrWrap arrA8;
    uint8_t padC0[0x40];
    Sub100 sub100;

protected:
    void InitLightingSchemes();
};

UI3DSceneManager::UI3DSceneManager()
    : SingletonBase()
    , unk10(0)
    , unk18(0)
    , lock20()
    , arr70()
    , arr90()
    , arrA8()
    , sub100()
{
    std::memset(arr30, 0, sizeof(arr30));
    InitLightingSchemes();
}
}   // namespace f4m_1412b5fd0
