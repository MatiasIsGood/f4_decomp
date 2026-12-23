// src/f4staging/f4blk_140740000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140743100
namespace f4m_140743100 {
struct BSNavmeshEdgePortal
{
    BSNavmeshEdgePortal& operator=(const BSNavmeshEdgePortal& arOther)
    {
        uiOtherMeshID = arOther.uiOtherMeshID;
        usTriangle = arOther.usTriangle;
        ucEdgeIndex = arOther.ucEdgeIndex;
        return *this;
    }

    uint32_t uiOtherMeshID;
    uint16_t usTriangle;
    uint8_t ucEdgeIndex;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;
    BSNavmeshEdgePortal kPortal;
};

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

// src: PC_PDB_2019 0x140743100
template <>
template <>
bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshEdgeExtraInfo)))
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
}   // namespace f4m_140743100

// @f4 0x140743280
namespace f4m_140743280 {
struct BSNavmeshTriangle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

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

// src: PC_PDB_2019 0x140743280
template <>
template <>
bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangle)))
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
}   // namespace f4m_140743280

// @f4 0x140743400
namespace f4m_140743400 {
class NavmeshPortalDoorRef
{
public:
    virtual ~NavmeshPortalDoorRef();

    uint32_t uiRefCount;
};

struct NavmeshPortalDoorRefPtr
{
    NavmeshPortalDoorRefPtr& operator=(const NavmeshPortalDoorRefPtr& arOther)
    {
        NavmeshPortalDoorRef* pNew = arOther.pObject;
        NavmeshPortalDoorRef* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    NavmeshPortalDoorRef* pObject;
};

struct BSNavmeshTriangleDoorPortal
{
    NavmeshPortalDoorRefPtr spDoor;
    uint16_t usTriangle;
};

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

// src: PC_PDB_2019 0x140743400
template <>
template <>
bool BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangleDoorPortal)))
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
}   // namespace f4m_140743400

// @f4 0x1407435a0
namespace f4m_1407435a0 {
struct BSNavmeshVertex
{
    NiPoint3 location;
};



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

// src: PC_PDB_2019 0x1407435a0
template <>
template <>
bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex, BSTArrayHeapAllocator>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshVertex)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1407435a0

// @f4 0x140743700
namespace f4m_140743700 {
struct BSNavmeshWaypoint
{
    BSNavmeshWaypoint& operator=(const BSNavmeshWaypoint& arOther)
    {
        fX = arOther.fX;
        fY = arOther.fY;
        fZ = arOther.fZ;
        usTriangle = arOther.usTriangle;
        uiFlags = arOther.uiFlags;
        return *this;
    }

    float fX;
    float fY;
    float fZ;
    uint16_t usTriangle;
    uint32_t uiFlags;
};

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

// src: PC_PDB_2019 0x140743700
template <>
template <>
bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint, BSTArrayHeapAllocator>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshWaypoint)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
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
}   // namespace f4m_140743700

// @f4 0x1407438a0
namespace f4m_1407438a0 {
class BSNavmesh {
public:
    struct DisabledLink
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };
};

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

// src: PC_PDB_2019 0x1407438a0
template <>
template <>
bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>(BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmesh::DisabledLink)))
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
}   // namespace f4m_1407438a0

// @f4 0x140743a00
namespace f4m_140743a00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140743a00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140743a00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown140743a00Object {
public:
    virtual ~Unknown140743a00Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown140743a00Object.
class Unknown140743a00Ptr {
public:
    Unknown140743a00Ptr(const Unknown140743a00Ptr& other) : object(other.object)
    {
        Unknown140743a00Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown140743a00Ptr& operator=(const Unknown140743a00Ptr& other)
    {
        Unknown140743a00Object* old = object;
        Unknown140743a00Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown140743a00Object* object;
};

// A position in the array.
class Unknown140743a00Iterator {
public:
    explicit Unknown140743a00Iterator(Unknown140743a00Ptr* item) : item(item) {}
    Unknown140743a00Ptr& operator*() const { return *item; }
    Unknown140743a00Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140743a00Iterator& other) const { return item != other.item; }

    Unknown140743a00Ptr* item;
};

class Unknown140743a00Array;

void FUN_140749090(Unknown140743a00Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown140743a00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140743a00Iterator begin()
    {
        Unknown140743a00Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140743a00Ptr*>(data);
        }
        return Unknown140743a00Iterator(first);
    }
    Unknown140743a00Iterator end()
    {
        Unknown140743a00Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140743a00Ptr*>(data) + size;
        }
        return Unknown140743a00Iterator(last);
    }

    Unknown140743a00Ptr& operator[](uint32_t index) { return static_cast<Unknown140743a00Ptr*>(data)[index]; }

    void Add(const Unknown140743a00Ptr& item)
    {
        Unknown140743a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140743a00Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140743a00Ptr*>(data) + index) Unknown140743a00Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool FUN_140743a00(Unknown140743a00Array& other);
};

bool Unknown140743a00Array::FUN_140743a00(Unknown140743a00Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_140749090(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown140743a00Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!FUN_141b10f40(&other, functor, other.capacity, size, sizeof(Unknown140743a00Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown140743a00Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown140743a00Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown140743a00Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140743a00

// @f4 0x140743be0
namespace f4m_140743be0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140743be0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140743be0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140743be0Iterator {
public:
    explicit Unknown140743be0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140743be0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140743be0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140743be0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140743be0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140743be0Item* T;

    Unknown140743be0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140743be0Iterator<const T>(first);
    }
    Unknown140743be0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140743be0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140743be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140743be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_1407491c0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140743be0(const Unknown140743be0Array* source, Unknown140743be0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_1407491c0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140743be0

// @f4 0x140743d70
namespace f4m_140743d70 {
struct ShortIndexArray
{
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FUN_140743d70(const uint16_t& value, uint32_t first) const;
};

uint32_t ShortIndexArray::FUN_140743d70(const uint16_t& value, uint32_t first) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}
}   // namespace f4m_140743d70

// @f4 0x140743dc0
namespace f4m_140743dc0 {
struct SearchKey
{
    uint32_t value;
};

struct SearchObject
{
    uint16_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_140743dc0(SearchObject* object, SearchKey* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint64_t index = startIndex;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[index] == target->value)
            result = startIndex;
        ++startIndex;
        ++index;
    }
    return result;
}
}   // namespace f4m_140743dc0

// @f4 0x140743e10
namespace f4m_140743e10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt0Stride2(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140743e10

// @f4 0x140743e60
namespace f4m_140743e60 {
struct UInt16Array_140743e60
{
    uint16_t* data;     
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;      
};

uint32_t FUN_140743e60(const UInt16Array_140743e60* array, const uint32_t* value)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->data[index] == *value)
            found = index;
    }
    return found;
}
}   // namespace f4m_140743e60

// @f4 0x140743eb0
namespace f4m_140743eb0 {
// src: PC_PDB_2019 0x140743eb0
class BSScrapArrayAllocator
{
public:
    void* pAllocator;     // +0x00
    void* data;           // +0x08
    uint32_t capacity;    // +0x10
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        unsigned int uiIndex = BSTArrayBase::AddUninitialized(kAllocator, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pSlot = (T*)this->data + uiIndex;
            if (pSlot)
                new (pSlot) T(arItem);
        }
        return uiIndex;
    }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // +0x00
    unsigned short Triangles[3];  // +0x06
    char pad0c[4];
    unsigned int uiFlags;         // +0x10
    char pad14[4];
    bool IsFound() const { return (uiFlags >> 11) & 1; }
    void SetFound() { uiFlags |= 0x800; }
};

class NavMesh
{
public:
    template <class A> void FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apTriangles);
    char pad00[0x50];
    BSNavmeshTriangle* pTriangles;    // +0x50
    char pad58[8];
    unsigned int uiTriangleCount;     // +0x60
};

template <class A> void NavMesh::FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apTriangles)
{
    if (ausStartTriangle > uiTriangleCount)
        return;
    if (pTriangles[ausStartTriangle].IsFound())
        return;
    if (apTriangles)
        apTriangles->Add(ausStartTriangle);
    pTriangles[ausStartTriangle].SetFound();
    for (int i = 0; i < 3; ++i)
    {
        unsigned short usNeighbor = pTriangles[ausStartTriangle].Triangles[i];
        if (usNeighbor != 0xFFFF && !(pTriangles[ausStartTriangle].uiFlags & (1 << i)))
            FloodFillTrianglesRecursive_Priv(usNeighbor, apTriangles);
    }
}

template void NavMesh::FloodFillTrianglesRecursive_Priv<BSScrapArrayAllocator>(unsigned short, BSTArray<unsigned short, BSScrapArrayAllocator>*);
}   // namespace f4m_140743eb0
