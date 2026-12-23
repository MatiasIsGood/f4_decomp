// src/f4staging/f4blk_1412b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1412b4380
namespace f4m_1412b4380 {
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >
// src: PC_PDB_2019 0x1412b4380
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
    bool operator==(const BSUntypedPointerHandle& o) const { return uiHandle == o.uiHandle; }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

template <class T> class Array_1412b4380 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda_1412b4380
{
    bool* pbFound;
    TESQuest** ppQuest;
    const BSPointerHandle<TESObjectREFR>* phTarget;
    BSContainer::ForEachResult operator()(const unsigned int& auiAliasID) const
    {
        *pbFound = (*ppQuest)->GetAliasedRef(auiAliasID) == *phTarget;
        return (BSContainer::ForEachResult)(*pbFound == false);
    }
};

template BSContainer::ForEachResult Array_1412b4380<unsigned int>::ForEach<Lambda_1412b4380>(const Lambda_1412b4380&) const;
}   // namespace f4m_1412b4380

// @f4 0x1412b4430
namespace f4m_1412b4430 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1412b3e20(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1412b3f90(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1412b4430(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1412b3e20(list, key, 0, last);
            if (found != 0) {
                FUN_1412b3f90(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1412b3f90(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1412b4430

// @f4 0x1412b44f0
namespace f4m_1412b44f0 {
void FUN_141b42740(char*);
void FUN_141b42770(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412b44f0(char* p0, void* p1, void* p2)
{
    FUN_141b42740(p0);
    FUN_141b42770((p0 + 0x8), p2);
    return p0;
}
}   // namespace f4m_1412b44f0

// @f4 0x1412b4520
namespace f4m_1412b4520 {
void FUN_141b42770(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412b4520(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    FUN_141b42770((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p1 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v4;
    uint32_t v5 = *reinterpret_cast<uint32_t*>((p1 + 0x1C));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v5;
    return p0;
}
}   // namespace f4m_1412b4520

// @f4 0x1412b4570
namespace f4m_1412b4570 {
uint64_t FUN_141b42770(uint64_t, uint64_t);

uint64_t FUN_1412b4570(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    FUN_141b42770((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<float*>(arg1 + 0x1c) = arg6;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = static_cast<uint32_t>(arg5);
    return arg1;
}
}   // namespace f4m_1412b4570

// @f4 0x1412b4700
namespace f4m_1412b4700 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1412b4700();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1412b4700()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_1412b4700

// @f4 0x1412b47f0
namespace f4m_1412b47f0 {
void FUN_141b10d10(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412b47f0(char* p0, uint32_t p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    FUN_141b10d10((p0 + 0x10), v1, p1, p2, p3, 0x20);
}
}   // namespace f4m_1412b47f0

// @f4 0x1412b4820
namespace f4m_1412b4820 {
struct Member_1412b4820
{
    char pad[0x18];
};

void FUN_141b427e0(Member_1412b4820* m) throw();

struct Element_1412b4820
{
    uint64_t pad00;
    Member_1412b4820 member;
};

class ElementArray_1412b4820
{
public:
    Element_1412b4820* data;
    uint64_t capacity;
    BSTArrayBase base;

    void FUN_1412b4820(uint32_t index, uint32_t count);
};

void ElementArray_1412b4820::FUN_1412b4820(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_1412b4820* e = data;
        if (e)
        {
            uint32_t size = base.size;
            for (uint32_t i = 0; i < size; ++i)
                FUN_141b427e0(&e[i].member);
            base.size = 0;
        }
        return;
    }
    Element_1412b4820* e = data + index;
    for (uint32_t i = 0; i < count; ++i)
        FUN_141b427e0(&e[i].member);
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Element_1412b4820));
    base.size -= count;
}
}   // namespace f4m_1412b4820

// @f4 0x1412b48f0
namespace f4m_1412b48f0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b48f0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubtitleInfo>);
}   // namespace f4m_1412b48f0

// @f4 0x1412b4960
namespace f4m_1412b4960 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (struct name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b4960
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubtitleInfo>);
}   // namespace f4m_1412b4960

// @f4 0x1412b49d0
namespace f4m_1412b49d0 {
class BSFixedStringCS;
extern void FUN_141b427e0(BSFixedStringCS*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};

struct SubtitleInfo {
    unsigned char speakerData[8];
    BSFixedStringCS subtitle;
    unsigned char subtitleData[16];
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

template<>
// src: PC_PDB_2019 0x1412b49d0
void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    SubtitleInfo* first = static_cast<SubtitleInfo*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~SubtitleInfo();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(SubtitleInfo));
    size -= aiHowMany;
}
}   // namespace f4m_1412b49d0

// @f4 0x1412b4a80
namespace f4m_1412b4a80 {
struct Handle {
    uint64_t value;
};

struct Pair {
    Handle first;       // 00
    Handle second;      // 08
};

struct Optional {
    Handle first;       // 00
    Handle second;      // 08
    bool hasValue;      // 10
};

void FUN_141b42850(Handle* dest, const Handle* src) throw();
void FUN_141b42770(Handle* dest, const Handle* src) throw();

static inline bool Equal(Optional* self, const Pair* other)
{
    return self->hasValue && self->first.value == other->first.value && self->second.value == other->second.value;
}

bool FUN_1412b4a80(Optional* self, const Pair* other)
{
    bool changed = !Equal(self, other);
    if (changed) {
        if (self->hasValue) {
            FUN_141b42850(&self->first, &other->first);
            FUN_141b42850(&self->second, &other->second);
        } else {
            FUN_141b42770(&self->first, &other->first);
            FUN_141b42770(&self->second, &other->second);
            self->hasValue = true;
        }
    }
    return changed;
}
}   // namespace f4m_1412b4a80

// @f4 0x1412b4bb0
namespace f4m_1412b4bb0 {
// Copies or compares one element.  src: traced callee
extern "C" void FUN_141b11260(void* pFirst, void* pSecond, void* pBuffer,
                              int iSize);

// The 0x20-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x20];
};

// The object holding the element array.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
};

// Runs the element operation for the two indices.  src: reasoned name
//
// The unsigned indices make cl zero-extend and use the game's 64-bit
// `shl r10,5` / `shl rcx,5` instead of `shl r8d,5` plus `movsxd`.
void FUN_1412b4bb0(Self* self, uint32_t uFirst, uint32_t uSecond)
{
    Element* pArray = (Element*)self->m_pField00;
    Element kBuffer;

    FUN_141b11260(&pArray[uFirst], &pArray[uSecond], &kBuffer, 0x20);
}
}   // namespace f4m_1412b4bb0

// @f4 0x1412b4bf0
namespace f4m_1412b4bf0 {
// BSTArrayInternal::SwapItems<SubtitleInfo,32>::Swap  // src: PDB 1.10.155
// Swaps two elements by copying one through the caller's scratch buffer.
extern "C" void FUN_141b11260(void* apItem1, void* apItem2, void* tempBuffer, unsigned int byteCount);

void FUN_1412b4bf0(void* apItem1, void* apItem2)
{
    char tempBuffer[32];
    FUN_141b11260(apItem1, apItem2, tempBuffer, 32);
}
}   // namespace f4m_1412b4bf0

// @f4 0x1412b4c50
namespace f4m_1412b4c50 {
class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual void RegisterFunctions() = 0;
private:
    void* handler;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void ProcessInput() = 0;
private:
    void* inputControl;
};

class Movie;
class DisplayObject;

class __declspec(novtable) MenuBase_FUN_140b324e0 : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    MenuBase_FUN_140b324e0() throw();

    unsigned char inheritedState[0x20];
    Movie* movie;                       // 0x40
    unsigned char movieState[0x10];
    uint32_t menuFlags;                 // 0x58
    unsigned char pad5c[8];
    uint8_t field64;                    // 0x64
    unsigned char pad65[3];
    uint32_t field68;                   // 0x68
    unsigned char pad6c[4];
    BSTArrayHeapAllocator displaysStorage;
    BSTArrayBase displaysEntries;
    DisplayObject* root;
    unsigned char rootState[0x50];
};

extern void* DAT_1458de410;
void FUN_142110ad0(void* manager, MenuBase_FUN_140b324e0*, Movie**, const char*, const char*, int, float);
extern const char DAT_142c4bb83[];

class TitleSequenceMenu : public MenuBase_FUN_140b324e0 {
public:
    TitleSequenceMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();
};

TitleSequenceMenu::TitleSequenceMenu()
{
    FUN_142110ad0(DAT_1458de410, this, &movie, "Titles", DAT_142c4bb83, 1, 0.0f);
    field64 = 10;
}
}   // namespace f4m_1412b4c50

// @f4 0x1412b4f00
namespace f4m_1412b4f00 {
char* FUN_14204c6f0();
void FUN_14204f6a0(char*, uint32_t, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412b4f00(char* arg0)
{
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x42;
    char* result2 = FUN_14204c6f0();
    FUN_14204f6a0(result2, 0, arg0);
    DAT_146a8c9c0 = value1;
}
}   // namespace f4m_1412b4f00
