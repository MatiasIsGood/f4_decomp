// src/f4staging/f4blk_140760000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14076fd10
namespace f4m_14076fd10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140773980(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14076fd10(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140773980(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fd10

// @f4 0x14076fd80
namespace f4m_14076fd80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140773a50(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14076fd80(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140773a50(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fd80

// @f4 0x14076fdf0
namespace f4m_14076fdf0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140773b20(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14076fdf0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140773b20(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fdf0

// @f4 0x14076fe60
namespace f4m_14076fe60 {
namespace BSContainer
{
    // src: PC_PDB_2019 return type, with the continue value inferred from the traversal
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags & (1u << 5)) != 0; }
};

// src: modding community child-cell interface
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 type name, with the reference count inferred from the lifetime operations
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

// src: PC_PDB_2019 type name, with the bases inferred from the form flags and mesh conversion
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

// src: PC_PDB_2019 smart pointer and reference counting policy
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }

    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& other) : pointer(other.get())
    {
        if (other.get())
            RefCount::Acquire(other.get());
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer)
    {
        if (pointer)
            RefCount::Acquire(pointer);
    }

    ~BSTSmartPointer()
    {
        if (pointer)
            RefCount::Release(pointer);
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 arena and allocator type names
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Create(const T& value)
    {
        if (void* slot = Reserve())
            new (slot) T(value);
    }

private:
    // src: PC_PDB_2019 0x140775990
    void* Reserve() throw(); // Q14: The allocation call does not require temporary cleanup on unwind.
};

// src: PC_PDB_2019 functor type name
namespace
{
    template <class Arena>
    struct FetchNavmeshPtr
    {
        Arena& arena;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& mesh)
        {
            arena.Create(mesh);
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 wrapper type and reference member
class NavMeshArray
{
public:
    template <class Functor>
    struct NonDeletedWrapper
    {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<NavMesh>& mesh)
        {
            if (!mesh->IsDeleted())
                return rFunctor(mesh);
            return BSContainer::kContinue;
        }
    };
};

// src: PC_PDB_2019 iterator names, with element access inferred from traversal
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }

    friend bool operator!=(const BSTArrayConstIterator& left, const BSTArrayConstIterator& right)
    {
        return left.item != right.item;
    }

protected:
    const T* item;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }

    BSTArrayIterator& operator++()
    {
        ++this->item;
        return *this;
    }
};

// src: PC_PDB_2019 template name and base classes
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    T* FirstItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data);
    }

    T* PastLastItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;
typedef NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<NavmeshArena>> FetchNonDeletedNavmesh;

// src: PC_PDB_2019 0x14076fe60
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>::ForEach(
    FetchNonDeletedNavmesh& functor)
{
    Iterator&& current = Iterator(FirstItem());
    const Iterator last(PastLastItem());
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last)
    {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_14076fe60

// @f4 0x14076ff30
namespace f4m_14076ff30 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140773c70(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14076ff30(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140773c70(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076ff30

// @f4 0x14076ffa0
namespace f4m_14076ffa0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FUN_140773350(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool FUN_14076ffa0(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FUN_140773350(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && FUN_14076ffa0(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_14076ffa0
