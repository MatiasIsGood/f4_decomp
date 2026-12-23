// BSTArray.h: the shared base types of the engine's dynamic array, BSTArray<T, Allocator> (standards Q5: use these,
// do not redefine them). Layouts are the ones 930 of the first 935 matches agreed on; class keys and the functor's
// virtual functions come from the executable's RTTI and vtables.
//
// Member functions declared here are bound to their addresses in the shared symbol map, so a call by name resolves
// exactly as a FUN_ placeholder does:
//   BSTArrayBase::MoveItems              0x141b10d10   src: modding community
//   BSTArrayBase::AddUninitialized       0x141b10d80   src: modding community
//   BSTArrayHeapAllocator::Deallocate    0x141b111f0   src: modding community
// The constructors and destructors (0x141b10d00, 0x141b10fc0, 0x141b10fd0, 0x141b11250), the functor's virtual
// destructor and its const members are the game's, but declaring them changes the code of every class built on these
// types, and the tree's units were matched without them. So they are opt-in (29 Nov 2026): a unit that needs the
// game's form writes #define BSTARRAY_SPECIAL_MEMBERS before including this header.
// The heap allocator's accessors QBuffer (both) and QAllocSize are inlined by the game's code (their kept copies are one
// load each); #define BSTARRAYHEAP_SPECIAL_MEMBERS before the first #include declares them inline (opt-in, 3 Dec 2026: the
// tree's units were matched with the calls). Do not define them yourself: a member defined inside the function's staging
// namespace is refused by the compiler (C2888).
#pragma once
#include "f4_common.h"

// The heap block of a BSTArray.  src: RTTI (class key)
class BSTArrayHeapAllocator {
public:
    void Deallocate();
    // 29 Nov 2026 (RedWatchWanderer's count, checked against PC_PDB_2019 and the map): declared out of line in the game
    bool Allocate(uint32_t count, uint32_t itemSize);                                                      // 0x141b10ff0
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);   // 0x141b11070
#if defined(BSTARRAYHEAP_SPECIAL_MEMBERS)
    // opt-in inline accessors (3 Dec 2026): the bodies of the game's kept copies, which its code inlines; declared out of
    // line below, a call to them is a call in the bytes and the function is off by the call's size
    void* QBuffer() { return data; }                                                                        // 0x140011fe0
    const void* QBuffer() const { return data; }                                                            // 0x1400248f0
    uint32_t QAllocSize() const { return capacity; }                                                        // 0x1400248d0
#else
    void* QBuffer();                                                                                        // 0x140011fe0
    const void* QBuffer() const;                                                                            // 0x1400248f0
    uint32_t QAllocSize() const;                                                                            // 0x1400248d0
#endif
#if defined(BSTARRAY_SPECIAL_MEMBERS)
    BSTArrayHeapAllocator();                                                                                // 0x141b10fd0
protected:
    ~BSTArrayHeapAllocator();                                                                               // 0x141b11250
public:
#endif

    void* data;
    uint32_t capacity;
};

// The element count of a BSTArray, and the code shared by every element type.
struct BSTArrayBase {
    // Lets BSTArrayBase grow or free the allocator's block.  src: RTTI (vtable)
    // The vtable has a fourth entry (a 79-byte function in both the base and the functor); it is not modelled yet:
    // a virtual destructor here adds a vtable store the game's code does not have.
    struct IAllocatorFunctor {
#if defined(BSTARRAY_SPECIAL_MEMBERS)
        // the game's functor: const members and a virtual destructor (the vtable's fourth entry, 0x1400113b0), so a
        // functor's destruction resets its vtable as the game's code does
        virtual bool Allocate(uint32_t count, uint32_t itemSize) const = 0;
        virtual bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const = 0;
        virtual void Deallocate() const = 0;
        virtual ~IAllocatorFunctor() {}
#else
        virtual bool Allocate(uint32_t count, uint32_t itemSize) = 0;
        virtual bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) = 0;
        virtual void Deallocate() = 0;
#endif
    };

    void MoveItems(void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);
    uint32_t AddUninitialized(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
    bool InitialReserve(const IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);             // 0x141b10d50
    bool InsertUninitialized(const IAllocatorFunctor& allocator, void* items, uint32_t index, uint32_t count, uint32_t itemSize);   // 0x141b10e10
    bool SetAllocSize(const IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);   // 0x141b10f40
#if defined(BSTARRAY_SPECIAL_MEMBERS)
    uint32_t AddUninitialized(const IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);   // the game's own spelling (const)
    BSTArrayBase();                                                                                         // 0x141b10d00
protected:
    ~BSTArrayBase();                                                                                        // 0x141b10fc0
public:
#endif

    uint32_t size;
};

// The functor for one allocator type.  src: RTTI
template <class Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
    BSTArrayAllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
#if defined(BSTARRAY_SPECIAL_MEMBERS)
    bool Allocate(uint32_t count, uint32_t itemSize) const;
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const;
    void Deallocate() const;
#else
    bool Allocate(uint32_t count, uint32_t itemSize);
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
    void Deallocate();
#endif

    Allocator* allocator;
};
