// src/f4staging/f4blk_1400c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400cb240
namespace f4m_1400cb240 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400cb240Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString::QString)
class BSFixedString {
public:
    const char* QString() const;

    const char* data;
};

// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown1400cb240Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown1400cb240String : public Unknown1400cb240Buffer {
public:
    explicit Unknown1400cb240String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { FUN_14003b0a0(apString, 0); }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool FUN_14003b0a0(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A static string of 260 characters.  src: PC_PDB_2019 BSStaticStringT<260>
class BSStaticStringT260 : public Unknown1400cb240String {
public:
    explicit BSStaticStringT260(const BSFixedString& aString) : Unknown1400cb240String(aString.QString()) {}
};

static_assert(sizeof(BSStaticStringT260) == 280, "BSStaticStringT<260>");

// A BSScrapArray<BSStaticStringT<260> >.
template <class T>
class Unknown1400cb240Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1400cb240 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<BSFixedString const &>)
    template <class A0>
    uint32_t FUN_1400cb240(A0 aP0)
    {
        Unknown1400cb240Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0);
        }
        return index;
    }
};

template uint32_t Unknown1400cb240Array<BSStaticStringT260>::FUN_1400cb240<const BSFixedString&>(const BSFixedString& aP0);
}   // namespace f4m_1400cb240

// @f4 0x1400cb300
namespace f4m_1400cb300 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400cb300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,BSFixedString>
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1400cb300Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>::Add<const BSFixedString&, const BSFixedString&>.
    // src: PC_PDB_2019 0x1400cb300
    uint32_t FUN_1400cb300(const BSFixedString& aP0, const BSFixedString& aP1);
};

uint32_t Unknown1400cb300Array::FUN_1400cb300(const BSFixedString& aP0, const BSFixedString& aP1)
{
    Unknown1400cb300Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, BSFixedString>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, BSFixedString>*>(data) + index) BSTTuple<BSFixedString, BSFixedString>(aP0, aP1);
    }
    return index;
}
}   // namespace f4m_1400cb300

// @f4 0x1400cb5b0
namespace f4m_1400cb5b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400cb5b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A string in a fixed 260-character buffer.  src: PC_PDB_2019 BSStaticStringT<260>
class Unknown1400cb5b0String {
public:
    Unknown1400cb5b0String(const char* string) : text(nullptr), length(0), capacity(0)
    {
        FUN_14003b0a0(string, 0);
    }

    bool FUN_14003b0a0(const char* string, uint64_t maxLength);

    char buffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

// A BSScrapArray of fixed strings.
class Unknown1400cb5b0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a string made from string and returns its index.
    // src: PC_PDB_2019 0x1400cb5b0 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<char const *>)
    uint32_t FUN_1400cb5b0(const char* string);
};

uint32_t Unknown1400cb5b0Array::FUN_1400cb5b0(const char* string)
{
    Unknown1400cb5b0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown1400cb5b0String));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1400cb5b0String*>(pBuffer) + index) Unknown1400cb5b0String(string);
    }
    return index;
}
}   // namespace f4m_1400cb5b0
