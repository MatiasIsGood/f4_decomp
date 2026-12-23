// src/f4staging/f4blk_140e00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140e0d000
namespace f4m_140e0d000 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140e0d000(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140e0d000

// @f4 0x140e0d0c0
namespace f4m_140e0d0c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_140e0d0c0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace f4m_140e0d0c0

// @f4 0x140e0d100
namespace f4m_140e0d100 {
void FUN_1402f7c20(void* apThis);

void* FUN_140e0d100(void* apThis)
{
	FUN_1402f7c20(apThis);
	return apThis;
}
}   // namespace f4m_140e0d100

// @f4 0x140e0d120
namespace f4m_140e0d120 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& FUN_140e0d120(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140e0d120

// @f4 0x140e0d210
namespace f4m_140e0d210 {
extern "C" void FUN_140e0c550(void* self, void* out);

struct Node_140e0d210 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Arg_140e0d210 {
    Node_140e0d210* node;
};

struct Obj_140e0d210 {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern "C" uint32_t FUN_140e0d210(Obj_140e0d210* self, Arg_140e0d210* arg)
{
    Node_140e0d210* node = arg->node;
    if (node != nullptr && node->type == 0x2b) {
        FUN_140e0c550(arg, self);
        return self->value;
    }
    return self->value;
}
}   // namespace f4m_140e0d210

// @f4 0x140e0d360
namespace f4m_140e0d360 {
extern "C" void FUN_140023870(void* self, void** out);
extern "C" float FUN_1410aea20(void* a, void* b);
extern "C" float FUN_1410b6b70(void* a, void* b);
extern "C" bool FUN_1410b04d0(void* a, void* b, void* c, float d, void* e, uint8_t f);
extern "C" void FUN_140e05a30(void* a, void* b, uint32_t c, uint32_t d);
extern "C" float DAT_143725f40;

struct Cls_140e0d360 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    float unk1c;
};

struct RefCounted_140e0d360 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" char FUN_140e0d360(Cls_140e0d360* self, void* arg)
{
    void* result = nullptr;
    FUN_140023870(arg, &result);
    void* rsi = self->unk00;
    void* rbx = result;
    if (rsi != nullptr) {
        if (rbx != nullptr) {
            if (rbx != self->unk08) {
                float d = FUN_1410aea20(rsi, rbx);
                float dist = FUN_1410b6b70(rsi, rbx);
                float limit = d + self->unk1c;
                limit = limit * limit;
                if (!(dist > limit)) {
                    void* r8 = self->unk10;
                    void* rcx = self->unk00;
                    bool ok = FUN_1410b04d0(rcx, rbx, r8, DAT_143725f40, nullptr, 1);
                    if (ok) {
                        FUN_140e05a30(self->unk00, rbx, self->unk18, 0);
                    }
                }
            }
        }
    }
    if (rbx != nullptr) {
        RefCounted_140e0d360* rc = reinterpret_cast<RefCounted_140e0d360*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140e0d360

// @f4 0x140e0d450
namespace f4m_140e0d450 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_140e0d450(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace f4m_140e0d450

// @f4 0x140e0d490
namespace f4m_140e0d490 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b10fd0(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b11250(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        FUN_141b10fc0(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace Bleedout { struct Event; }
template <class Event> class BSTEventSink;

// src: PC_PDB_2019 0x140e0d490
template uint32_t BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<Bleedout::Event>* const&);
}   // namespace f4m_140e0d490

// @f4 0x140e0d4f0
namespace f4m_140e0d4f0 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b10fd0(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b11250(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        FUN_141b10fc0(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace ContractedDisease { struct Event; }
template <class Event> class BSTEventSink;

// src: PC_PDB_2019 0x140e0d4f0
template uint32_t BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<ContractedDisease::Event>* const&);
}   // namespace f4m_140e0d4f0

// @f4 0x140e0d550
namespace f4m_140e0d550 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140e0d550(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140e0d550

// @f4 0x140e0d590
namespace f4m_140e0d590 {
namespace ContractedDisease { struct Event; }

template <class Event>
class BSTEventSink;

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t AddUninitialized();

    Allocator allocator;        // 0x00
    BSTArrayBase base;          // 0x10
};

// src: PC_PDB_2019 0x140e0d590
template <>
uint32_t BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::AddUninitialized()
{
    uint32_t capacity = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    return base.AddUninitialized(functor, capacity, sizeof(BSTEventSink<ContractedDisease::Event>*));
}
}   // namespace f4m_140e0d590

// @f4 0x140e0d5d0
namespace f4m_140e0d5d0 {
class Actor;

// A private stand-in, cut to what this function uses.
// src: PC_PDB_2019 0x140e0d5d0 (class names)
// src: PDB 1.10.155 (CheckDistanceProxy's members, its constructor and parameter names)
class CombatUtilities
{
public:
    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float distanceSquared, float offsetDistance)
            : fDistanceSquared(distanceSquared), fOffsetDistance(offsetDistance)
        {
        }

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410b6b70
    static float CalculateMeleeDistanceSquared(const Actor*, const Actor*);
    // src: PC_PDB_2019 0x1410aea20
    static float GetAttackerTargetExtents(const Actor*, const Actor*);
    // src: PC_PDB_2019 0x140e0d5d0
    static CheckDistanceProxy CheckMeleeRange(const Actor* attacker, const Actor* target);
};

// src: PC_PDB_2019 0x140e0d5d0 (function name)
// src: PDB 1.10.155 (parameter names)
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckMeleeRange(const Actor* attacker, const Actor* target)
{
    return CheckDistanceProxy(CalculateMeleeDistanceSquared(attacker, target),
                              GetAttackerTargetExtents(attacker, target));
}
}   // namespace f4m_140e0d5d0

// @f4 0x140e0d630
namespace f4m_140e0d630 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_140e0d630(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140e0d630

// @f4 0x140e0d660
namespace f4m_140e0d660 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void FUN_141b111f0(Object*, unsigned char);

void FUN_140e0d660(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m0 != 0)
    {
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1, apArg2);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_140e0d660

// @f4 0x140e0d6a0
namespace f4m_140e0d6a0 {
struct EventSinkArray
{
    void FUN_140e0d6a0(unsigned int aiStartIndex, unsigned int aiCount);
};

void EventSinkArray::FUN_140e0d6a0(unsigned int, unsigned int)
{
}
}   // namespace f4m_140e0d6a0

// @f4 0x140e0d6b0
namespace f4m_140e0d6b0 {
// The event a contracted disease reports.  src: PC_PDB_2019 (ContractedDisease::Event)
class ContractedDisease {
public:
    struct Event {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
private:
    // The elements are plain pointers: destructing them does nothing.
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Alloc>
void BSTArray<T, Alloc>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
}

template void BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
}   // namespace f4m_140e0d6b0

// @f4 0x140e0d6c0
namespace f4m_140e0d6c0 {
struct Object_140e0d6c0
{
    uint8_t unk00[0x70];
    uint8_t unk70[0x18];
    void* ptr88;                     
    uint8_t unk90[0x10];
};

struct Container_140e0d6c0
{
    uint8_t unk00[0x148];
    Object_140e0d6c0* entries;        
};

void* FUN_140e0d6c0(Container_140e0d6c0* container, int index)
{
    int64_t offset = (int64_t)index * 5 * 32;
    Object_140e0d6c0* entry = (Object_140e0d6c0*)((uint8_t*)container->entries + offset);
    void* ptr = entry->ptr88;
    if (ptr != 0)
        return (uint8_t*)ptr + 0xa0;
    return (uint8_t*)entry + 0x70;
}
}   // namespace f4m_140e0d6c0

// @f4 0x140e0d6f0
namespace f4m_140e0d6f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x210];
    void* m210; // +0x210
};


void* FUN_140e0d6f0(Object2* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        return apArg2->m78;
    }
    return apArg1->m210;
}
}   // namespace f4m_140e0d6f0

// @f4 0x140e0d730
namespace f4m_140e0d730 {
struct FlagSource_140e0d730
{
    uint8_t unk000[0x110];
    uint32_t flags;     
};

struct FlagOwner_140e0d730
{
    uint8_t unk000[0x2a8];
    uint32_t flags;     
};

bool FUN_140e0d730(FlagOwner_140e0d730* owner, FlagSource_140e0d730* source)
{
    uint32_t flags = source ? source->flags : owner->flags;
    return ((flags >> 4) & 1) ? true : false;
}
}   // namespace f4m_140e0d730

// @f4 0x140e0d750
namespace f4m_140e0d750 {
class TESObjectWEAP
{
public:
    struct InstanceData
    {
        char m_lead[0x110];
    unsigned int m_prefix : 1;
    unsigned int m_bit : 1;
    };
    bool GetNPCsUseAmmo(const InstanceData* apData) const;
    char m_lead[0x2a8];
    unsigned int m_prefix : 1;
    unsigned int m_bit : 1;
};
// src: PC_PDB_2019 0x140e0d750
bool TESObjectWEAP::GetNPCsUseAmmo(const InstanceData* apData) const
{
    if (apData)
        return apData->m_bit ? true : false;
    return m_bit ? true : false;
}
}   // namespace f4m_140e0d750

// @f4 0x140e0d770
namespace f4m_140e0d770 {
struct FlagHolder_140e0d770
{
    uint8_t unk000[0x110];
    uint32_t flags;     
};

struct Owner_140e0d770
{
    uint8_t unk000[0x2a8];
    uint32_t flags;     
};

bool FUN_140e0d770(Owner_140e0d770* owner, FlagHolder_140e0d770* holder)
{
    uint32_t flags = holder ? holder->flags : owner->flags;
    return ((flags >> 12) & 1) ? true : false;
}
}   // namespace f4m_140e0d770

// @f4 0x140e0d790
namespace f4m_140e0d790 {
extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
class NiTransform { public: float m_Rotate[12]; NiPoint3 m_Translate; float m_fScale; };
class NiAVObject {
public:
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
    NiTransform m_kWorld;   // 70 (translate at a0)
};
struct BSFlattenedBoneTree_BoneData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiTransform m_kWorld;   // 40 (translate at 70)
    uint64_t unk80;
    NiAVObject* pNode;      // 88
    uint64_t unk90;
    uint64_t unk98;
};
class BSFlattenedBoneTree : public NiAVObject {
public:
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    BSFlattenedBoneTree_BoneData* pBones;   // 148
};
class BSFlattenedBoneRef {
public:
    const NiPoint3& GetWorldTranslate() const;
    BSFlattenedBoneTree* spTree;
    int iIndex;
};

// src: PC_PDB_2019 0x140e0d790
const NiPoint3& BSFlattenedBoneRef::GetWorldTranslate() const {
    if (spTree) {
        if (iIndex >= 0) {
            BSFlattenedBoneTree_BoneData& bone = spTree->pBones[iIndex];
            return bone.pNode ? bone.pNode->m_kWorld.m_Translate : bone.m_kWorld.m_Translate;
        }
        return spTree->m_kWorld.m_Translate;
    }
    return DAT_145c08da0;
}
}   // namespace f4m_140e0d790

// @f4 0x140e0d7e0
namespace f4m_140e0d7e0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140e0d7e0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140e0d7e0

// @f4 0x140e0d810
namespace f4m_140e0d810 {
// src: PC_PDB_2019 0x140e0d810

struct Arr_140e0d810 {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void __fastcall FUN_140e0d810(Arr_140e0d810* arr, uint32_t dst, uint32_t src, uint32_t count) {
    arr->base.MoveItems(arr->data, dst, src, count, sizeof(void*));
}
}   // namespace f4m_140e0d810

// @f4 0x140e0d840
namespace f4m_140e0d840 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010ac40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010ac40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14010ac40;
class Unknown14010ac40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14010ac40 {
public:
    virtual ~UnknownSink14010ac40();
    virtual int ProcessEvent(const UnknownEvent14010ac40* event, Unknown14010ac40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14010ac40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14010ac40*> sinks;
    BSTArray<UnknownSink14010ac40*> pendingRegisters;
    BSTArray<UnknownSink14010ac40*> pendingUnregisters;
    int8_t notifying;

    void FUN_14010ac40(const UnknownEvent14010ac40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14010ac40::FUN_14010ac40(const UnknownEvent14010ac40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140e0d840

// @f4 0x140e0db40
namespace f4m_140e0db40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010ac40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010ac40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140e0db40;
class Unknown140e0db40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e0db40 {
public:
    virtual ~UnknownSink140e0db40();
    virtual int ProcessEvent(const UnknownEvent140e0db40* event, Unknown140e0db40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e0db40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e0db40*> sinks;
    BSTArray<UnknownSink140e0db40*> pendingRegisters;
    BSTArray<UnknownSink140e0db40*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e0db40(const UnknownEvent140e0db40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e0db40::FUN_140e0db40(const UnknownEvent140e0db40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140e0db40
