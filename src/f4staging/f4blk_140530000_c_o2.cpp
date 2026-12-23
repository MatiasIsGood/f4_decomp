// src/f4staging/f4blk_140530000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14053c030
namespace f4m_14053c030 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053c030(Arg* b, Arg* c, Arg* d);
};

void FUN_140546e70(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053c030(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546e70(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053c030

// @f4 0x14053c1d0
namespace f4m_14053c1d0 {
void FUN_14053d720(void* apThis);

void* FUN_14053c1d0(void* apThis)
{
	FUN_14053d720(apThis);
	return apThis;
}
}   // namespace f4m_14053c1d0

// @f4 0x14053c230
namespace f4m_14053c230 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_14053c230(Arg* b, Arg* c, Arg* d);
};

void FUN_140546fe0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_14053c230(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_140546fe0(this, d, &scratch);
    return this;
}
}   // namespace f4m_14053c230

// @f4 0x14053c340
namespace f4m_14053c340 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_14053b360 {
    void** vtable;
    volatile long refCount;
};

struct BSFixedString_14053b360 {
    RefCounted_14053b360* data;
};

struct Target_14053b360 {
    RefCounted_14053b360* ptr;
    BSFixedString_14053b360 str;
    uint64_t unk10;
};

extern "C" Target_14053b360* FUN_14053c340(Target_14053b360* self, const Target_14053b360* other)
{
    self->ptr = other->ptr;
    RefCounted_14053b360* p = other->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    FUN_141b41d70(&self->str, &other->str);
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_14053c340

// @f4 0x14053c390
namespace f4m_14053c390 {
struct VariableVisitor;
struct VariableValue;

struct ScriptObject
{
    virtual ~ScriptObject();
    volatile long references;
};

struct FixedString
{
    const char* text;
};

struct SetPapyrusVarFunctor
{
    ScriptObject* object;
    FixedString name;
    const VariableValue* value;
};

void FUN_1405470c0(VariableVisitor* visitor, const SetPapyrusVarFunctor* functor, uint32_t* storageTag);
void FUN_141b41e60(FixedString* name);

VariableVisitor* FUN_14053c390(VariableVisitor* visitor, const void*, const void*,
                    SetPapyrusVarFunctor* functor)
{
    uint32_t storageTag;
    FUN_1405470c0(visitor, functor, &storageTag);
    FUN_141b41e60(&functor->name);
    ScriptObject* object = functor->object;
    if (object && !_InterlockedDecrement(&object->references))
        delete object;
    return visitor;
}
}   // namespace f4m_14053c390

// @f4 0x14053c520
namespace f4m_14053c520 {
// The standard stream interfaces this unit calls into the C++ runtime DLL.
// src: CRT (istream), basic_istream<char>::get(char&)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
public:
    enum iostate {
        goodbit = 0x0,
        eofbit  = 0x1,
        failbit = 0x2,
        badbit  = 0x4
    };
};

template<class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual void Unknown00();  // 0x00
    virtual void Lock();       // 0x08
    virtual void Unlock();     // 0x10

    __declspec(dllimport) int sbumpc();
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) basic_streambuf<_Elem, _Traits>* rdbuf() const;
    __declspec(dllimport) void setstate(int state, bool rethrow = false);
};

template<class _Elem, class _Traits>
class basic_istream : public basic_ios<_Elem, _Traits> {
public:
    __declspec(dllimport) bool _Ipfx(bool noskip);

    basic_istream& get(_Elem& ch);
};

// The stream's basic_ios subobject; istream holds it as a virtual base, so its
// offset comes from the stream's vbtable.  src: CRT (istream)
inline basic_ios<char, char_traits<char> >* Ios(basic_istream<char, char_traits<char> >* stream)
{
    char* vbtable = *reinterpret_cast<char**>(stream);
    return reinterpret_cast<basic_ios<char, char_traits<char> >*>(
        reinterpret_cast<char*>(stream) + *reinterpret_cast<int*>(vbtable + 4));
}

// Reads one character, leaving the stream's state word describing the result.
// src: CRT (istream)
template<class _Elem, class _Traits>
basic_istream<_Elem, _Traits>& basic_istream<_Elem, _Traits>::get(_Elem& ch)
{
    int state = goodbit;

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Lock();

    if (_Ipfx(false))
    {
        int meta = Ios(this)->rdbuf()->sbumpc();
        if (meta == -1)
            state |= eofbit | failbit;
        else
            ch = static_cast<_Elem>(meta);
    }

    Ios(this)->setstate(state);

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Unlock();

    return *this;
}

// The one instantiation the game uses.  src: CRT (istream)
template basic_istream<char, char_traits<char> >&
    basic_istream<char, char_traits<char> >::get(char& ch);

}
}   // namespace f4m_14053c520

// @f4 0x14053c630
namespace f4m_14053c630 {
// src: PC_PDB_2019 0x14053c630
class Actor;
class TESObjectREFR;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T1, class T2>
struct BSTTuple {
public:
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    BSTTuple<float, BSPointerHandle<TESObjectREFR> >* pBuffer;
    uint32_t uiBufferSize;
};

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;

    unsigned int FUN_14053c630(float aP0, BSPointerHandle<Actor> aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> allocatorFunctor(&allocator);
        uint32_t capacity = allocator.uiBufferSize;
        unsigned int uiIndex = base.AddUninitialized(allocatorFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            BSPointerHandle<TESObjectREFR> kHandle(aP1);
            T* pElement = &allocator.pBuffer[uiIndex];
            if (pElement != nullptr) {
                pElement->first = aP0;
                pElement->second = kHandle;
            }
        }
        return uiIndex;
    }
};

template class BSTArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> >, BSScrapArrayAllocator>;
}   // namespace f4m_14053c630

// @f4 0x14053c7b0
namespace f4m_14053c7b0 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    uint32_t* data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14053c7b0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_14053c7b0(ScrapArray_14053c7b0* array, const uint32_t* value)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < array->base.size && found == 0xffffffff; ++i)
    {
        if (array->data[i] == *value)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
    {
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        result = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
        if (result != 0xffffffff)
        {
            uint32_t* slot = array->data + result;
            if (slot)
                *slot = *value;
        }
    }
    return result;
}
}   // namespace f4m_14053c7b0

// @f4 0x14053c860
namespace f4m_14053c860 {
class TESForm {
public:
    struct FormSortFunc {};
};

extern int FUN_14054bbd0(const void* self, const TESForm* ap1, const TESForm* ap2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESForm* ItemPtr;
typedef TESForm::FormSortFunc ItemOrder;

template <>
// src: PC_PDB_2019 0x14053c860
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_14054bbd0(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_14054bbd0(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14053c860

// @f4 0x14053ca60
namespace f4m_14053ca60 {
struct SortItem_14053ca60;

typedef int (*ItemCompare_14053ca60)(SortItem_14053ca60* const* a, SortItem_14053ca60* const* b);

struct SortArray_14053ca60
{
    void* allocator;            // 0x00
    SortItem_14053ca60** data;  // 0x08
};

static inline void SwapItems_14053ca60(SortItem_14053ca60** a, SortItem_14053ca60** b)
{
    SortItem_14053ca60* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t FUN_14053ca60(SortArray_14053ca60* self, ItemCompare_14053ca60 compare, uint32_t low, uint32_t high)
{
    SortItem_14053ca60** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_14053ca60** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_14053ca60** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_14053ca60(&self->data[j], &self->data[i]);
    }
    SwapItems_14053ca60(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace f4m_14053ca60

// @f4 0x14053cb30
namespace f4m_14053cb30 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14053c860(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_14053cb30(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14053c860(range, items, low, high);
        if (split != 0) {
            FUN_14053cb30(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14053cb30

// @f4 0x14053cbc0
namespace f4m_14053cbc0 {
struct SortContext;

// Array sorted in place by index range.
struct SortArray
{
    uint8_t pad00[0x18];
    uint32_t size;  // 0x18
};

uint32_t FUN_14053c950(SortArray* array, SortContext* context, uint32_t low, uint32_t high);

// Quick sort of the items from low to high inclusive.
void FUN_14053cbc0(SortArray* array, SortContext* context, uint32_t low, uint32_t high)
{
    if (low < high)
    {
        uint32_t pivot = FUN_14053c950(array, context, low, high);
        if (pivot)
            FUN_14053cbc0(array, context, low, pivot - 1);
        if (pivot < array->size - 1)
            FUN_14053cbc0(array, context, pivot + 1, high);
    }
}
}   // namespace f4m_14053cbc0

// @f4 0x14053cc50
namespace f4m_14053cc50 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14053ca60(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14053cc50(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14053ca60(sorter, data, low, high);
            if (pivot != 0)
                FUN_14053cc50(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14053cc50

// @f4 0x14053cdc0
namespace f4m_14053cdc0 {
inline void* operator new(size_t, void* memory) { return memory; }
inline void operator delete(void*, void*) {}

namespace BSScript {

enum Type {
    kType_None,
    kType_Object
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(kType_None) { data = 0; }
};

}  // namespace BSScript

struct VariableArray {
    uint64_t field_00;
    BSScript::Variable* variables;
};

void FUN_1426f0fb0(BSScript::Variable* variable, void* context);

// Constructs variables in place and sets each from context.
void FUN_14053cdc0(VariableArray* array, uint32_t first, uint32_t count, void* context)
{
    BSScript::Variable* slot = &array->variables[first];
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (slot) {
                new (slot) BSScript::Variable();
                FUN_1426f0fb0(slot, context);
            }
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14053cdc0

// @f4 0x14053ce30
namespace f4m_14053ce30 {
struct Elem_14053ce30
{
    Elem_14053ce30(float a_, int b_) : a(a_), b(b_) {}
    float a;
    int b;
};

struct Array_14053ce30
{
    void* pad00;
    Elem_14053ce30* data;       // 0x08

    void FUN_14053ce30(uint32_t index, int count, float value, const int* src);
};

void Array_14053ce30::FUN_14053ce30(uint32_t index, int count, float value, const int* src)
{
    Elem_14053ce30* p = data + index;
    for (uint32_t i = 0; i < (uint32_t)count; ++i, ++p)
        new (p) Elem_14053ce30(value, *src);
}
}   // namespace f4m_14053ce30

// @f4 0x14053cef0
namespace f4m_14053cef0 {
namespace BSScript {
class Variable
{
public:
    Variable& operator=(const Variable& arSource)
    {
        Assign(arSource);
        return *this;
    }

private:
    void Assign(const Variable& arSource);

    void* pType;
    void* pValue;
};
}



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14053cef0
template <>
template <>
bool BSTArray<BSScript::Variable, BSScrapArrayAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14053cef0
