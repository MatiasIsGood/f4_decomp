// src/f4staging/f4blk_141260000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141260080
namespace f4m_141260080 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14125fb80(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141260080(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14125fb80(range, items, low, high);
        if (split != 0) {
            FUN_141260080(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260080

// @f4 0x141260110
namespace f4m_141260110 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14125fcc0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141260110(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14125fcc0(range, items, low, high);
        if (split != 0) {
            FUN_141260110(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260110

// @f4 0x1412601a0
namespace f4m_1412601a0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14125fe00(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1412601a0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14125fe00(range, items, low, high);
        if (split != 0) {
            FUN_1412601a0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1412601a0

// @f4 0x141260230
namespace f4m_141260230 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14125ff40(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141260230(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14125ff40(range, items, low, high);
        if (split != 0) {
            FUN_141260230(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141260230

// @f4 0x1412602c0
namespace f4m_1412602c0 {
// BSTArray<ConsoleHotkey,BSTArrayHeapAllocator>::Find  // src: PC_PDB_2019 0x1412602c0

// A heap string: the character buffer and its two lengths.  src: PDB 1.10.155
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One bindable console key.  src: PDB 1.10.155
struct ConsoleHotkey {
    BSString Hotkey;   // 0x00
    BSString Command;  // 0x10
    int32_t eDevice;   // 0x20
    uint32_t uiKey;    // 0x24
    uint32_t uiFlags;  // 0x28
    bool bDefault;     // 0x2c
};

// The typed dynamic array over the shared allocator and size bookkeeping.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

extern "C" const char DAT_142c4bb83[];

unsigned int FUN_1412602c0(const BSTArray<ConsoleHotkey>& arArray, const char* const& arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray.size;
    int index = -1;
    uint32_t i = aiStartIndex;

    if (i >= iSize)
        goto done;
    const ConsoleHotkey* pBuffer;
scan:
    if (index != -1)
        goto done;
    pBuffer = static_cast<const ConsoleHotkey*>(arArray.data);
    const char* pValue = arValue;
    if (_stricmp(pBuffer[i].Hotkey.pString ? pBuffer[i].Hotkey.pString : "", pValue) == 0)
        index = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return index;
}
}   // namespace f4m_1412602c0

// @f4 0x141260350
namespace f4m_141260350 {
struct Item_141260350
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint32_t unk20;              
    uint32_t unk24;              
    uint32_t unk28;              
    uint32_t unk2c;              
};

struct Object_141260350
{
    Item_141260350* items;       
    uint64_t unk08;              
    uint32_t size;               
};

struct Key_141260350
{
    uint32_t value;              
};

struct First_141260350
{
    uint32_t value;              
};

struct Deep_141260350
{
    uint64_t unk00;              
    uint32_t value;              
};

struct Mid_141260350
{
    Deep_141260350* deep;        
};

struct Outer_141260350
{
    First_141260350* first;      
    Mid_141260350* mid;          
};

uint32_t FUN_141260350(Object_141260350* array, const Key_141260350* key, uint32_t start, const Outer_141260350* outer)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t size = array->size;
    uint32_t index = start;

    while (index < size && found == 0xFFFFFFFF)
    {
        const Item_141260350* item = &array->items[index];
        if (item->unk24 == key->value &&
            item->unk28 == outer->first->value &&
            item->unk20 == outer->mid->deep->value)
        {
            found = index;
        }
        ++index;
    }

    return found;
}
}   // namespace f4m_141260350

// @f4 0x1412603d0
namespace f4m_1412603d0 {
struct BSFixedString {
    const char* data;
    const char* c_str() const { return data ? data : ""; }
};

struct ConsoleMacro {
    BSFixedString name;
    uint8_t pad08[0x20];
    bool bPrefixed;
    uint8_t pad29[7];
};

struct MacroCompare {
    const bool& bIncludePrefixed;
    bool operator()(const ConsoleMacro& m, const char* v) const
    {
        return (bIncludePrefixed || !m.bPrefixed) ? _stricmp(m.bPrefixed ? m.name.c_str() + 1 : m.name.c_str(), v) == 0 : false;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1412603d0
unsigned int FUN_1412603d0(const BSTArray<ConsoleMacro>& arArray, const char* const& arValue, unsigned int aiStartIndex, const MacroCompare& arFunctor)
{
    unsigned int uiIndex = (unsigned int)-1;
    const unsigned int uiSize = arArray.GetSize();
    for (unsigned int i = aiStartIndex; i < uiSize && uiIndex == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_1412603d0

// @f4 0x1412604a0
namespace f4m_1412604a0 {
// src: PC_PDB_2019 0x1412604a0

namespace {

struct ConsoleMacro {
    char const* name;
    unsigned char pad[0x28];
};

struct FindFunctor {
    bool operator()(ConsoleMacro const& macro, char const* const& value) const {
        char const* const v = value;
        char const* n = macro.name;
        return !_stricmp(n ? n : "", v);
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
};

} // namespace

unsigned int FUN_1412604a0(BSTArray<ConsoleMacro, BSTArrayHeapAllocator> const& arArray,
                           char const* const& arValue,
                           unsigned int aiStartIndex,
                           FindFunctor const& arFunctor)
{
    unsigned int count = arArray.size;
    unsigned int result = -1;
    unsigned int i = aiStartIndex;
    if (i < count)
    {
        do
        {
            if (result != -1)
                break;
            ConsoleMacro const& m = ((ConsoleMacro const*)arArray.data)[i];
            if (arFunctor(m, arValue))
                result = i;
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_1412604a0

// @f4 0x141260530
namespace f4m_141260530 {
class TESObjectREFR;

template <uint32_t Bits, uint32_t Index>
struct BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Base>
struct BSPointerHandle : public Base {
    bool operator>(const BSPointerHandle& o) const { return this->handle > o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<RefHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x141260530
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

template <>
uint32_t FindFirstGreaterEqualSorted<RefHandle, ArrayQuickSortFunctor<RefHandle>, BSTArrayHeapAllocator, RefHandle>(const BSTArray<RefHandle, BSTArrayHeapAllocator>& arArray, const RefHandle& arValue, const ArrayQuickSortFunctor<RefHandle>& arFunctor)
{
    int32_t found = -1;
    int32_t low = 0;
    if (arArray.size) {
        int32_t high = arArray.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            const RefHandle& item = static_cast<const RefHandle*>(arArray.data)[mid];
            int32_t order = arFunctor(arValue, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_141260530

// @f4 0x1412605b0
namespace f4m_1412605b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412605b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


struct TESObjectREFR;
template <int IndexBits, int GenerationBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};
template <class T, class Handle>
struct BSPointerHandle : Handle {
    bool operator>(const BSPointerHandle& other) const { return handle > other.handle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_1412605b0

// @f4 0x141260650
namespace f4m_141260650 {
// src: PC_PDB_2019 0x141260650
// BSTArray<TESForm*, BSTArrayHeapAllocator>::ForEach<lambda> (Game/Interface/Menus/Console.cpp): appends
// "<name> (<form id>)" for every form of the array to a console string, comma separated.


int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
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
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;

    char pad08[0x14 - 0x08];
    unsigned int iFormID;   // 14
};

class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT& operator+=(const T* apString);
};

// The lambda's captures: the "first entry" flag and the string being built, both by reference.
struct ConsoleFormListAppender
{
    bool& bFirst;                                                  // 00
    BSStringT<char, -1, DynamicMemoryManagementPol>& sResult;      // 08

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
        {
            unsigned int iFormID = apForm->iFormID;
            char buffer[260];
            FormatTextBuffer(buffer, sizeof(buffer), "%s%s (%08X)", bFirst ? "" : ", ",
                apForm->GetFormEditorID(), iFormID);
            sResult += buffer;
            bFirst = false;
        }
        return BSContainer::kContinue;
    }

private:
    ConsoleFormListAppender& operator=(const ConsoleFormListAppender&);
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    // ForEach<lambda> for the console's form list
    BSContainer::ForEachResult FUN_141260650(const ConsoleFormListAppender& aFunctor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it)
        {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<TESForm*, BSTArrayHeapAllocator>::FUN_141260650(
    const ConsoleFormListAppender& aFunctor) const;
}   // namespace f4m_141260650

// @f4 0x141260730
namespace f4m_141260730 {
struct GridEntry_141260730
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_141260730** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_141260970(GridEntry_141260730* entry, void* target);

int FUN_141260730(Grid* grid, void** target, GridEntry_141260730* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_141260730* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_141260970(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_141260730

// @f4 0x1412607e0
namespace f4m_1412607e0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_141260730(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_141260970(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_1412607e0(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_141260970(pInterior, arFunc);
    } else {
        iResult = FUN_141260730(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_141260970(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_1412607e0

// @f4 0x141260870
namespace f4m_141260870 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_059ee31355b11eccdb860613ab8860e8;
typedef lambda_059ee31355b11eccdb860613ab8860e8 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_141260730(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_141260970(const lambda_059ee31355b11eccdb860613ab8860e8& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x141260870
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_141260730(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_141260970(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_141260970(arFunc);
done:
    return result;
}
}   // namespace f4m_141260870

// @f4 0x141260900
namespace f4m_141260900 {
extern "C" {
extern BSSpinLock DAT_1458d06f0;
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_141260650(void* sub, void* arg);
}

struct _141260900_AutoLock {
    BSSpinLock* lock;
    _141260900_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_141260900_AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct _LockedUpdater_141260900 {
    uint8_t pad00[0x18];
    uint8_t sub[8];

    void UpdateLocked_141260900(void* arg);
};

// Acquires global spin-lock and updates member subobject via FUN_141260650.
// src: reasoned name
void _LockedUpdater_141260900::UpdateLocked_141260900(void* arg) {
    _141260900_AutoLock guard(&DAT_1458d06f0);
    FUN_141260650(sub, arg);
}
}   // namespace f4m_141260900

// @f4 0x141260970
namespace f4m_141260970 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
int FUN_14125f560(void* context, void* item) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_141260970
{
    explicit BSAutoLock_141260970(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141260970() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Visitor_141260970
{
    char pad0[0x70];
    void** items;               // 0x70
    char pad78[8];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int FUN_141260970(void* context);
};

int Visitor_141260970::FUN_141260970(void* context)
{
    BSAutoLock_141260970 guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1) break;
        void* item = items[i];
        result = FUN_14125f560(context, item);
    }
    return result;
}
}   // namespace f4m_141260970

// @f4 0x141260a10
namespace f4m_141260a10 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14125fb80(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141260080(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141260a10(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14125fb80(list, key, 0, last);
            if (found != 0) {
                FUN_141260080(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141260080(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260a10

// @f4 0x141260a90
namespace f4m_141260a90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14125fcc0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141260110(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141260a90(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14125fcc0(list, key, 0, last);
            if (found != 0) {
                FUN_141260110(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141260110(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260a90

// @f4 0x141260b10
namespace f4m_141260b10 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14125fe00(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1412601a0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141260b10(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14125fe00(list, key, 0, last);
            if (found != 0) {
                FUN_1412601a0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1412601a0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260b10

// @f4 0x141260b90
namespace f4m_141260b90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14125ff40(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141260230(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141260b90(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14125ff40(list, key, 0, last);
            if (found != 0) {
                FUN_141260230(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141260230(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141260b90

// @f4 0x141260d60
namespace f4m_141260d60 {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260d60
unsigned int FUN_141260d60(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_141260d60

// @f4 0x141260df0
namespace f4m_141260df0 {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
unsigned int FUN_141260df0(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_141260df0

// @f4 0x141260e80
namespace f4m_141260e80 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_141260530(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_141262620(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_141260e80(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_141260530(entries, entry, compare);
    if (index != -1)
        FUN_141262620(entries, index, entry);
    return index;
}
}   // namespace f4m_141260e80

// @f4 0x141260ec0
namespace f4m_141260ec0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    bool operator>(const BSPointerHandle& other) const { return this->value > other.value; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_141262620(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141260ec0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_141262620(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator>&, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >&);
}   // namespace f4m_141260ec0
