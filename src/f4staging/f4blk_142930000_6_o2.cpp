// src/f4staging/f4blk_142930000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142936120
namespace f4m_142936120 {
// src: PC_PDB_2019 0x142936120
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialReserve(unsigned int aiReserveSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool FUN_142936120(unsigned int reserveSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSScrapArrayAllocator)), functor, reserveSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::FUN_142936120(unsigned int);
}   // namespace f4m_142936120

// @f4 0x142936160
namespace f4m_142936160 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_142936160
{
	FunctorScope_142936160(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope_142936160() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x142936160
// bool BSTArray<char,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The BSTArrayBase subobject of an array built
// on it is reached with lea rdi, [rcx + 0x18], so the allocator occupies 24 bytes.
class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope_142936160<A> scope(this);
		return FUN_141b10d50(base, scope.functor, requested, sizeof(T));
	}

	bool FUN_142936160(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<char, BSScrapArrayAllocator>::FUN_142936160(unsigned int, unsigned int);
}   // namespace f4m_142936160

// @f4 0x1429361d0
namespace f4m_1429361d0 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_1429361d0
{
	FunctorScope_1429361d0(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope_1429361d0() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x1429361d0
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope_1429361d0<A> scope(this);
		return FUN_141b10d50(base, scope.functor, requested, sizeof(T));
	}

	bool FUN_1429361d0(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::FUN_1429361d0(unsigned int, unsigned int);
}   // namespace f4m_1429361d0

// @f4 0x1429362c0
namespace f4m_1429362c0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool FUN_1429362c0(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::FUN_1429362c0(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        clear();
    }
    else if (newSize == size)
    {
        result = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            result = FUN_141b10ff0(this, newSize, sizeof(uint16_t));
        else
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_1429362c0

// @f4 0x142936350
namespace f4m_142936350 {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { FUN_141b11250(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { FUN_141b10fc0(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One difference morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriDiffMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    BSTArray2<unsigned short> kVertices;
    uint64_t uiData28;
    uint64_t uiData30;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936350
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) { pItem->~T(); ++pItem; }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        else bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult) ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult) size = aiNewSize;
    return bResult;
}

template bool BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_142936350

// @f4 0x142936480
namespace f4m_142936480 {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { FUN_141b11250(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { FUN_141b10fc0(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One stat morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriStatMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    uint64_t uiData10;
    BSTArray2<unsigned short> kVertices;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936480
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
              }
            }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        } else {
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (!bResult) {
            goto tail_p2;
        }
        ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    size = aiNewSize;
    tail_p2:
    return bResult;
}

template bool BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_142936480

// @f4 0x1429365b0
namespace f4m_1429365b0 {
extern "C" bool FUN_141b112d0(void* self, uint32_t count, uint32_t elementSize);
extern "C" bool FUN_141b11360(void* self, uint32_t count, uint32_t oldCount,
                              uint32_t unused4, uint32_t unused5, uint32_t elementSize);

#pragma pack(push, 4)
// One stored element: a pointer and a 32-bit value.
// src: reasoned name
struct Element {
    uint64_t pointer;  // +0x00
    uint32_t value;    // +0x08
};
#pragma pack(pop)

// A growable array of elements, with the buffer at +0x08.
// src: reasoned name
struct ElementArray {
    void* unknown0;     // +0x00
    Element* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unknown14; // +0x14
    uint32_t count;     // +0x18
};

// Clears the elements in [first, first + difference).
// src: reasoned name
static inline void ZeroElements(Element* item, uint32_t difference)
{
    if (difference == 0)
        return;
    uint64_t remaining = difference;
    do {
        if (item != NULL) {
            item->pointer = 0;
            item->value = 0;
        }
        ++item;
    } while (--remaining);
}

// Resizes the array to the requested element count, clearing the new elements.
// src: reasoned name
bool SetElementCount(ElementArray* self, uint32_t count)
{
    bool result = true;
    if (count == 0) {
        if (self->data)
            self->count = 0;
    } else if (count == self->count) {
        result = true;
    } else if (count > self->capacity) {
        if (self->capacity == 0)
            result = FUN_141b112d0(self, count, sizeof(Element));
        else
            result = FUN_141b11360(self, count, self->count, 0, 0, sizeof(Element));
        if (!result)
            goto finish;
        ZeroElements(&self->data[self->count], count - self->count);
    } else if (count >= self->count) {
        ZeroElements(&self->data[self->count], count - self->count);
    }
    self->count = count;
finish:
    return result;
}
}   // namespace f4m_1429365b0

// @f4 0x1429366b0
namespace f4m_1429366b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
bool __fastcall FUN_141b10ff0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall FUN_141b11070(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_14024cd50 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_14024cd50() : a(0), b(0), c(0) {}
};

struct Arr_14024cd50 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_14024cd50* p = reinterpret_cast<Elem_14024cd50*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_14024cd50();
            ++p;
        }
    }

    bool SetSize_1429366b0(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1429366b0
bool Arr_14024cd50::SetSize_1429366b0(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_14024cd50*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b10ff0(this, auiNewSize, sizeof(Elem_14024cd50));
            } else {
                bResult = FUN_141b11070(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_14024cd50));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1429366b0

// @f4 0x1429367a0
namespace f4m_1429367a0 {
// Does nothing (an empty override or callback).
void FUN_1429367a0()
{
}
}   // namespace f4m_1429367a0

// @f4 0x1429367b0
namespace f4m_1429367b0 {
typedef uint64_t code_t(...);




void FUN_1429367b0(void)
{
  return;
}
}   // namespace f4m_1429367b0

// @f4 0x1429367e4
namespace f4m_1429367e4 {
class StubPair {
public:
    StubPair* FUN_1429367e4(void* apFirst, void* apSecond);
    void* pFirst;
    void* pSecond;
};

StubPair* StubPair::FUN_1429367e4(void* apFirst, void* apSecond)
{
    pFirst = apFirst;
    pSecond = apSecond;
    return this;
}
}   // namespace f4m_1429367e4

// @f4 0x1429367f0
namespace f4m_1429367f0 {
struct Tag {};

struct Resource
{
    virtual void Release(int flags);
    virtual void Reserved1();
    virtual Resource* GetOwned();
};

struct Holder
{
    uint8_t pad0[0x8];
    Resource* inner;
};

void FUN_1429367f0(Holder* apHolder, Tag)
{
    Resource* owned = apHolder->inner->GetOwned();
    if (owned != nullptr)
    {
        owned->Release(1);
    }
}
}   // namespace f4m_1429367f0

// @f4 0x142936864
namespace f4m_142936864 {
class Object_142936864 {
public:
    virtual ~Object_142936864();
};
class Owner_142936864 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual Object_142936864* Detach();  // slot 2
};
struct Node_142936864 {
    void* next;               // 00
    Owner_142936864* owner;   // 08
};
void FUN_140003110(void* memory);

// Destroys the node: its owner gives up its object (slot 2), which is deleted; frees the node when flags bit 0 is set.
Node_142936864* FUN_142936864(Node_142936864* node, uint32_t flags)
{
    Object_142936864* object = node->owner->Detach();
    if (object) {
        delete object;
    }
    if (flags & 1) {
        FUN_140003110(node);
    }
    return node;
}
}   // namespace f4m_142936864

// @f4 0x1429368ac
namespace f4m_1429368ac {
struct Node_1429368ac {
    Node_1429368ac* next;  // 00
    void* value;           // 08
};
extern Node_1429368ac* DAT_1467347a8;
void* FUN_1400030d0(size_t size);

// Pushes value onto the list at 0x1467347a8 (the head becomes null when the allocation fails).
void FUN_1429368ac(void* value)
{
    Node_1429368ac* node = static_cast<Node_1429368ac*>(FUN_1400030d0(0x10));
    if (node) {
        node->next = DAT_1467347a8;
        node->value = value;
    }
    DAT_1467347a8 = node;
}
}   // namespace f4m_1429368ac

// @f4 0x142936b1c
#pragma push_macro("_EXIT_LOCK1")
namespace f4m_142936b1c {
// src: PC_PDB_2019 0x142936b1c
// _onexit (CRT/atonexit.c): registers an exit function. An EXE whose table is not set up (-1) hands it to the CRT
// DLL; otherwise it goes into this module's own encoded onexit table under the exit lock.

typedef int (__cdecl* _onexit_t)(void);
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __stdcall DecodePointer(void* Ptr);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* Ptr);

extern "C" void __cdecl _lock(int locknum);
extern "C" void __cdecl _unlock(int locknum);
extern "C" _onexit_t __cdecl __dllonexit(_onexit_t func, _PVFV** pbegin, _PVFV** pend);

extern "C" _onexit_t (__cdecl* __imp__onexit)(_onexit_t func);   // the CRT DLL's _onexit

extern "C" _PVFV* DAT_146736310;   // __onexitbegin (encoded)
extern "C" _PVFV* DAT_146736308;   // __onexitend (encoded)

#define _EXIT_LOCK1 8

extern "C" _onexit_t __cdecl _onexit(_onexit_t func)
{
    _PVFV* onexitbegin;
    _PVFV* onexitend;
    _onexit_t retval;

    onexitbegin = (_PVFV*)DecodePointer(DAT_146736310);

    if (onexitbegin == (_PVFV*)-1)
    {
        /* EXE */
        return __imp__onexit(func);
    }

    _lock(_EXIT_LOCK1);

    __try
    {
        onexitbegin = (_PVFV*)DecodePointer(DAT_146736310);
        onexitend = (_PVFV*)DecodePointer(DAT_146736308);

        retval = __dllonexit((_onexit_t)EncodePointer(func), &onexitbegin, &onexitend);

        DAT_146736310 = (_PVFV*)EncodePointer(onexitbegin);
        DAT_146736308 = (_PVFV*)EncodePointer(onexitend);
    }
    __finally
    {
        _unlock(_EXIT_LOCK1);
    }

    return retval;
}
}   // namespace f4m_142936b1c
#pragma pop_macro("_EXIT_LOCK1")

// @f4 0x142936e84
namespace f4m_142936e84 {
extern "C" void __clean_type_info_names_internal(void* apRoot);
extern char DAT_1467347b8;

void FUN_142936e84()
{
    __clean_type_info_names_internal(&DAT_1467347b8);
}
}   // namespace f4m_142936e84

// @f4 0x142936f90
namespace f4m_142936f90 {
struct Tag {};
extern unsigned char DAT_142937e78[];
extern unsigned char DAT_142c17f18[];
extern unsigned char DAT_1467347d0[];
extern unsigned char DAT_1467347d4[];
extern unsigned char DAT_1467347d8[];
extern unsigned char DAT_1467347e0[];
extern unsigned char DAT_1467347ec[];
extern unsigned char DAT_146734d6c[];
extern unsigned char DAT_146734d70[];
void FUN_142936bcc(__int64);
void FUN_142937c7c(int);

void FUN_142936f90(Tag)
{
    __int64 v1001;
    unsigned int v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1025;
    unsigned int v1034;
    v1001 = (__int64)((__int64)DAT_142937e78);
    FUN_142936bcc((__int64)(v1001));
    v1015 = (unsigned int)((int)(*(int*)DAT_146734d70));
    v1016 = (unsigned int)((int)(*(int*)DAT_146734d6c));
    *(int*)DAT_1467347ec = (int)(v1015);
    v1017 = (__int64)((__int64)DAT_1467347ec);
    v1018 = (__int64)((__int64)DAT_1467347e0);
    v1019 = (__int64)((__int64)DAT_1467347d8);
    v1020 = (__int64)((__int64)DAT_1467347d0);
    v1025 = (int)((int (*)(__int64, __int64, __int64, int, __int64))((__int64)(*(__int64*)DAT_142c17f18)))((__int64)(v1020), (__int64)(v1019), (__int64)(v1018), (int)((int)(v1016)), (__int64)(v1017));
    *(int*)DAT_1467347d4 = (int)(v1025);
    if ((int)(v1025) < (int)0) {
        v1034 = (unsigned int)((int)8);
        FUN_142937c7c((int)((int)(v1034)));
    }
    return;
}
}   // namespace f4m_142936f90
