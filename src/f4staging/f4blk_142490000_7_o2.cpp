// src/f4staging/f4blk_142490000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1424970f0
namespace f4m_1424970f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;

};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& handle, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(handle), Location(point) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1424970f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSFastNavmeshEdgeHandle aP0, NiPoint3 aP1)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1);
}
}   // namespace f4m_1424970f0

// @f4 0x142497260
namespace f4m_142497260 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142497260Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142497260Functor {
    const void* const* vtable;
    Unknown142497260Allocator* allocator;
};

class Unknown142497260Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown142497260Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_14248c1f0(Unknown142497260Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown142497260Iterator {
public:
    explicit Unknown142497260Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown142497260Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown142497260Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown142497260Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown142497260Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown142497260Iterator<void*>(first);
    }
    Unknown142497260Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown142497260Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown142497260Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown142497260Array& other) const;

    Unknown142497260Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown142497260Array::CopyTo(Unknown142497260Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_14248c1f0(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown142497260Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_142497260

// @f4 0x1424973e0
namespace f4m_1424973e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424973e0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1424973e0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown1424973e0Object {
public:
    virtual ~Unknown1424973e0Object();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown1424973e0Object.
struct Unknown1424973e0Ptr {
    Unknown1424973e0Ptr(const Unknown1424973e0Ptr& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    Unknown1424973e0Ptr& operator=(const Unknown1424973e0Ptr& other)
    {
        Unknown1424973e0Object* held = other.object;
        Unknown1424973e0Object* old = object;
        if (held != old) {
            if (held) {
                held->IncRef();
            }
            object = held;
            if (old) {
                old->DecRef();
            }
        }
        return *this;
    }

    Unknown1424973e0Object* object;
};

// A BSScrapArray of references.
struct Unknown1424973e0Array {
    Unknown1424973e0Ptr* Data() const { return static_cast<Unknown1424973e0Ptr*>(allocator.data); }
    Unknown1424973e0Ptr* begin() const
    {
        Unknown1424973e0Ptr* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    Unknown1424973e0Ptr* end() const
    {
        Unknown1424973e0Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool FUN_1424973e0(Unknown1424973e0Array* dest) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_14249c050(Unknown1424973e0Array* array, uint32_t count);

// Copies the references into dest: over its items when it has enough of them (then cutting it to length),
// otherwise growing it first and appending the rest. Fails when dest cannot grow.
bool Unknown1424973e0Array::FUN_1424973e0(Unknown1424973e0Array* dest) const
{
    uint32_t count = base.size;
    if (dest->base.size >= count) {
        uint32_t i = 0;
        for (auto& item : *this) {
            dest->Data()[i++] = item;
        }
        FUN_14249c050(dest, base.size);
        return true;
    }
    if (dest->allocator.capacity < count) {
        Unknown1424973e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &dest->allocator;
        if (!FUN_141b10f40(&dest->base, functor, dest->allocator.capacity, count, sizeof(Unknown1424973e0Ptr))) {
            return false;
        }
        functor.vtable = DAT_142c496c8;
    }
    uint32_t i = 0;
    uint32_t used = dest->base.size;
    for (auto& item : *this) {
        if (i < used) {
            dest->Data()[i++] = item;
        } else {
            Unknown1424973e0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &dest->allocator;
            uint32_t index = dest->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->allocator.capacity, sizeof(Unknown1424973e0Ptr));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                Unknown1424973e0Ptr* slot = dest->Data() + index;
                if (slot) {
                    new (slot) Unknown1424973e0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424973e0

// @f4 0x1424975d0
namespace f4m_1424975d0 {
struct Arg1;
struct Object;

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x20];
	Member20_Arg1 k20;
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void FUN_142497260();
void FUN_1424973e0(void*, void*);

void FUN_1424975d0(Object* apThis, Arg1* apArg1)
{
	FUN_142497260();
	FUN_1424973e0(&apThis->k20, &apArg1->k20);
}
}   // namespace f4m_1424975d0
