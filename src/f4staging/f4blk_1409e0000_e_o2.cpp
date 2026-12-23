// src/f4staging/f4blk_1409e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1409ee070
namespace f4m_1409ee070 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1409ee070(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409ee070

// @f4 0x1409ee0b0
namespace f4m_1409ee0b0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1409ee0b0(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1409ee0b0

// @f4 0x1409ee2d0
namespace f4m_1409ee2d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1409ee2d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409ee2d0

// @f4 0x1409ee320
namespace f4m_1409ee320 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1409eb780(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409eb780(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409ee320(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409ee320(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee320

// @f4 0x1409ee3a0
namespace f4m_1409ee3a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1409ec120(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409ec120(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409ee3a0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409ee3a0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee3a0

// @f4 0x1409ee420
namespace f4m_1409ee420 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1409eccf0(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409eccf0(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409ee420(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409ee420(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee420

// @f4 0x1409ee4b0
namespace f4m_1409ee4b0 {
__int64 FUN_14003ca20(int);

int FUN_1409ee4b0(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1012;
    __int64 v1022;
    __int64 v1021;
    
    unsigned int v1023;
    
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (unsigned int)((int)1);
    v1012 = (__int64)FUN_14003ca20((int)((int)(v1005)));
    
        if (v1012 != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(v1012) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (v1012 == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1026)));
                    if ((unsigned char)*(unsigned char*)((char*)(v1006) + 4) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1409ee4b0

// @f4 0x1409ee570
namespace f4m_1409ee570 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1409ee570(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_1409ee570

// @f4 0x1409ee5d0
namespace f4m_1409ee5d0 {
// src: reasoned name. A counted object (count at +8).
class PushedCountedObject {
public:
    virtual ~PushedCountedObject();

    long refCount;  // 08
};

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer5D0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

PushedCountedObject** FUN_1409f6830(PushContainer5D0* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t FUN_1409ee5d0(PushContainer5D0* container, PushedCountedObject* object)
{
    PushedCountedObject** slot = FUN_1409f6830(container);
    if (slot) {
        *slot = object;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    return container->count - 1;
}
}   // namespace f4m_1409ee5d0

// @f4 0x1409ee610
namespace f4m_1409ee610 {
// src: reasoned name. A counted object (count at +8).
class PushedCountedObject {
public:
    virtual ~PushedCountedObject();

    long refCount;  // 08
};

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer610 {
    char unk00[0x38];
    uint32_t count;  // 38
};

PushedCountedObject** FUN_1409f68c0(PushContainer610* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t FUN_1409ee610(PushContainer610* container, PushedCountedObject* object)
{
    PushedCountedObject** slot = FUN_1409f68c0(container);
    if (slot) {
        *slot = object;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    return container->count - 1;
}
}   // namespace f4m_1409ee610

// @f4 0x1409ee650
namespace f4m_1409ee650 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1409ee650(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1409ee650

// @f4 0x1409ee6b0
namespace f4m_1409ee6b0 {
// src: PC_PDB_2019 0x1409ee6b0

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSMod::Attachment::Mod const*, unsigned char> ModIndexPair;
typedef BSTArray<ModIndexPair, BSTArrayHeapAllocator> ModIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ModIndexPair, BSTArrayHeapAllocator>(
    ModIndexArray& arArray, ModIndexPair const& arValue);
}   // namespace f4m_1409ee6b0

// @f4 0x1409ee770
namespace f4m_1409ee770 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1409ee770: hash a 64-bit value with the supplied seed.
uint32_t FUN_1409ee770(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1409ee770

// @f4 0x1409ee790
namespace f4m_1409ee790 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1409ee790(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1409ee790

// @f4 0x1409ee7b0
namespace f4m_1409ee7b0 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1409f30f0(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_1409ee7b0(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_1409f30f0(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1409ee7b0

// @f4 0x1409ee9a0
namespace f4m_1409ee9a0 {
class Unknown1409ee9a0Mod;

// A pair of a mod and its index.  src: PC_PDB_2019 0x1409ee9a0 (BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>)
struct Unknown1409ee9a0Tuple {
    Unknown1409ee9a0Tuple(const Unknown1409ee9a0Tuple& other) : first(other.first), second(other.second) {}
    Unknown1409ee9a0Tuple& operator=(const Unknown1409ee9a0Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    const Unknown1409ee9a0Mod* first;
    uint8_t second;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1409ee9a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1409ee9a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSScrapArray of the tuples.
class Unknown1409ee9a0ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool FUN_1409f7280(uint32_t auiSize);

    Unknown1409ee9a0Tuple& operator[](uint32_t index) { return static_cast<Unknown1409ee9a0Tuple*>(data)[index]; }
};

// A position in the array.
class Unknown1409ee9a0Iterator {
public:
    explicit Unknown1409ee9a0Iterator(Unknown1409ee9a0Tuple* item) : item(item) {}
    Unknown1409ee9a0Tuple& operator*() const { return *item; }
    Unknown1409ee9a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409ee9a0Iterator& other) const { return item != other.item; }

    Unknown1409ee9a0Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown1409ee9a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409ee9a0Iterator begin() const
    {
        Unknown1409ee9a0Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1409ee9a0Tuple*>(data);
        }
        return Unknown1409ee9a0Iterator(first);
    }
    Unknown1409ee9a0Iterator end() const
    {
        Unknown1409ee9a0Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1409ee9a0Tuple*>(data) + size;
        }
        return Unknown1409ee9a0Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1409ee9a0(Unknown1409ee9a0ScrapArray& arDestArray) const;
};

bool Unknown1409ee9a0Array::FUN_1409ee9a0(Unknown1409ee9a0ScrapArray& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.FUN_1409f7280(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1409ee9a0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1409ee9a0Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1409ee9a0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1409ee9a0Tuple));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown1409ee9a0Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1409ee9a0

// @f4 0x1409eeb40
namespace f4m_1409eeb40 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock1409eeb40 {
    void* items[32];
    PointerBlock1409eeb40* next;
};

struct SegmentIterator1409eeb40 {
    void** current;
    PointerBlock1409eeb40* block;

    SegmentIterator1409eeb40(void** position, PointerBlock1409eeb40* owner) : current(position), block(owner) {}
    SegmentIterator1409eeb40(const SegmentIterator1409eeb40& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray1409eeb40 {
    void* unk00;
    PointerBlock1409eeb40* readBlock;
    void* unk10;
    PointerBlock1409eeb40* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock1409eeb40* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1409eeb40 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1409eeb40(Normalize(writeCursor), 0)
                                         : SegmentIterator1409eeb40(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1409eeb40(SegmentedPointerArray1409eeb40* array, void* const* value)
{
    int index = 0;
    SegmentIterator1409eeb40 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock1409eeb40* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1409eeb40

// @f4 0x1409eec20
namespace f4m_1409eec20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1409eec20(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec20

// @f4 0x1409eec70
namespace f4m_1409eec70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_1409eec70(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec70

// @f4 0x1409eed00
namespace f4m_1409eed00 {
// 16-byte element: a pointer and a byte tag.  src: reasoned layout (both compared)
struct TaggedPointer1409eed00 {
    void* pointer;
    uint8_t tag;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1409eed00 {
    TaggedPointer1409eed00 items[32];
    Block1409eed00* next;
};

struct SegmentIterator1409eed00 {
    TaggedPointer1409eed00* current;
    Block1409eed00* block;

    SegmentIterator1409eed00(TaggedPointer1409eed00* position, Block1409eed00* owner) : current(position), block(owner) {}
    SegmentIterator1409eed00(const SegmentIterator1409eed00& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1409eed00 {
    void* unk00;
    Block1409eed00* readBlock;
    void* unk10;
    Block1409eed00* lastBlock;
    void* unk20;
    TaggedPointer1409eed00* writeCursor;
    TaggedPointer1409eed00* readCursor;

    inline TaggedPointer1409eed00* Normalize(TaggedPointer1409eed00* position) const
    {
        Block1409eed00* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (TaggedPointer1409eed00*)block->next;
        }
        return position;
    }

    inline SegmentIterator1409eed00 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1409eed00(Normalize(writeCursor), 0)
                                         : SegmentIterator1409eed00(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPairArray_IndexOf_1409eed00(SegmentedArray1409eed00* array, const TaggedPointer1409eed00* value)
{
    int index = 0;
    SegmentIterator1409eed00 it = array->Begin();
    TaggedPointer1409eed00* end = array->Normalize(array->writeCursor);
    TaggedPointer1409eed00* current = it.current;
    Block1409eed00* block = it.block;
    while (current != end) {
        if (current->pointer == value->pointer && current->tag == value->tag)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (TaggedPointer1409eed00*)block;
        }
    }
    return -1;
}
}   // namespace f4m_1409eed00

// @f4 0x1409eede0
namespace f4m_1409eede0 {
struct Object;

struct ObjectEntry
{
    Object* object;
    uint8_t kind;

    bool operator==(const ObjectEntry& other) const
    {
        return object == other.object && kind == other.kind;
    }
};

struct ObjectEntryArray
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t FUN_1409eede0(const ObjectEntry& key, uint32_t startIndex) const;
};

uint32_t ObjectEntryArray::FUN_1409eede0(const ObjectEntry& key, uint32_t startIndex) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = startIndex; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1409eede0

// @f4 0x1409eee50
namespace f4m_1409eee50 {
struct KeyedFlag {
    uint64_t key;
    uint8_t kind;
};

struct KeyedFlagArray {
    KeyedFlag* data;
    uint64_t unk08;
    uint32_t size;

    int32_t FUN_1409eee50(const KeyedFlag& item) const;
};

// Index of the entry equal to item (key and kind), or -1.
int32_t KeyedFlagArray::FUN_1409eee50(const KeyedFlag& item) const {
    int32_t found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (data[i].key == item.key && data[i].kind == item.kind) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1409eee50

// @f4 0x1409eeeb0
namespace f4m_1409eeeb0 {
// FUN_1409eeeb0: destroys every item an array points to with FUN_1409f30f0 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_1409f30f0(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1409eeeb0(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_1409f30f0(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1409eeeb0

// @f4 0x1409eef40
namespace f4m_1409eef40 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_1409eda90 {
public:
    uint32_t FUN_1409eda90(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_1409eef40(WalkedElementArray* array, ElementWalker_1409eda90* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_1409eda90(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409eef40

// @f4 0x1409eefb0
namespace f4m_1409eefb0 {
class TESFile;
class TBO_InstanceData;
class EquippedItemData;
class BGSKeyword;
class KeywordSet;

// src: PC_PDB_2019 (BSTArray).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: modding community (equip slot layout and flags).
class BGSEquipSlot : public TESForm
{
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> parentSlots;
    uint32_t slotFlags;
};

// src: PC_PDB_2019 (EquippedItem); reasoned names for the item fields.
class EquippedItem
{
public:
    TESForm* form;
    const TBO_InstanceData* instanceData;
    const BGSEquipSlot* equipSlot;
    EquippedItemData* equippedData;
    uint32_t stackID;
};

// src: PC_PDB_2019 (BGSKeywordForm and its methods).
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* form);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* instanceData) const;

    // src: reasoned name for the form's keyword list.
    struct KeywordList
    {
        BGSKeyword** entries;
        uint32_t count;
    } keywords;
};

// src: reasoned names for the state captured during keyword iteration.
struct EquippedItemVisitor
{
    void* context;
};

struct EquippedKeywordVisitor
{
    void* context;
    const BGSKeywordForm::KeywordList* const& keywords;
};

struct KeywordSetVisitor
{
    const EquippedKeywordVisitor& visitor;
};

extern const KeywordSet DAT_143759af8;
void FUN_1409f00d0(const KeywordSet* set, const KeywordSetVisitor& visitor);

// src: PC_PDB_2019 (ForEachResult).
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 0x1409eefb0
BSContainer::ForEachResult FUN_1409eefb0(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>& items, const EquippedItemVisitor& functor)
{
    const EquippedItem* current = nullptr;
    if (items.size)
        current = static_cast<const EquippedItem*>(items.data);
    const EquippedItem* end;
    if (!items.size)
        end = nullptr;
    else
        end = static_cast<const EquippedItem*>(items.data) + items.size;
    for (; current != end; ++current)
    {
        if (current->equipSlot && (static_cast<uint8_t>(current->equipSlot->slotFlags >> 2) & 1))
        {
            const BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(current->form);
            const BGSKeywordForm* instanceKeywords =
                keywordForm ? keywordForm->GetInstanceKeywordData(current->instanceData) : nullptr;
            const BGSKeywordForm::KeywordList* keywords =
                instanceKeywords ? &instanceKeywords->keywords : nullptr;
            if (keywords)
            {
                const EquippedKeywordVisitor keywordVisitor = {functor.context, keywords};
                const KeywordSetVisitor visitor = {keywordVisitor};
                FUN_1409f00d0(&DAT_143759af8, visitor);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eefb0
