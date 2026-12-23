// src/f4staging/f4blk_140380000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140383260
namespace f4m_140383260 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Removes items, keeping the order (the body of the kept copy BSTArray<unsigned int>::Remove 0x14024a470).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The index of the first item equal to the given one, or -1 (the shape of the kept copy 0x14018d660).
    int GetItemIndex(const T& aItem, uint32_t auiStartIndex = 0) const
    {
        int iIndex = -1;
        for (uint32_t i = auiStartIndex; i < size && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    uint32_t GetFormID() const { return iFormID; }
};

class TESObjectREFR : public TESForm
{
};

// A reference the location keeps while it is unloaded (16 bytes; only the form ID is used here, names inferred).
struct UnloadedRefData
{
    uint64_t uiData;
    uint32_t uiRefID;
    uint32_t uiExtra;
};

// Only the members used here (names inferred).
class BGSLocation : public TESForm
{
public:
    uint8_t pad_0020[0x98];
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewRefIDA;               // 0xb8
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> UnloadedRefA;     // 0xd0
    uint8_t pad_00e8[0x20];
    volatile uint32_t uiLoadedCount;                                   // 0x108; LoadLocation and UnloadLocation
                                                                       // step it and read it back from memory
};

class BGSDynamicPersistenceManager
{
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abForce);
};
extern BGSDynamicPersistenceManager* DAT_1458d0888;   // BGSDynamicPersistenceManager::pInstanceS (the PDB's name; not bound in the shared map)

// The inner functor that marks the reference's unloaded entries (a lambda in the source; name inferred).
struct RemoveRefFunctor
{
    BSContainer::ForEachResult operator()(const UnloadedRefData& arData, bool& abShouldDelete) const
    {
        if (arData.uiRefID == rRef.iFormID)
            abShouldDelete = true;
        return BSContainer::kContinue;
    }

    TESObjectREFR& rRef;
};

// The visitor BGSLocation::RemoveNewRefFromInvalidLocations hands to each location: every location but the reference's
// own forgets it.  src: PC_PDB_2019 (<lambda_15106a3c1d8b865cc749c66cef9b00d1>; capture names inferred)
struct lambda_15106a3c1d8b865cc749c66cef9b00d1
{
    BSContainer::ForEachResult operator()(BGSLocation* apLoc) const;

    BGSLocation*& rpValidLocation;
    TESObjectREFR& rRef;
};

// src: PC_PDB_2019 0x140383260
BSContainer::ForEachResult lambda_15106a3c1d8b865cc749c66cef9b00d1::operator()(BGSLocation* apLoc) const
{
    if (apLoc != rpValidLocation)
    {
        RemoveRefFunctor functor = { rRef };
        apLoc->UnloadedRefA.ConditionalRemove(functor, false);

        int iIndex = apLoc->NewRefIDA.GetItemIndex(rRef.GetFormID());
        if (iIndex != -1)
        {
            apLoc->NewRefIDA.Remove(iIndex, 1);
            if (apLoc->uiLoadedCount)
                DAT_1458d0888->DemoteReference(&rRef, apLoc, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140383260

// @f4 0x1403839f0
namespace f4m_1403839f0 {
struct Elem_1403839f0 { uint64_t pad0; uint32_t id; uint32_t pad1; };
struct Inner_1403839f0 { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx_1403839f0 {
    Inner_1403839f0* inner;
    int operator()(const Elem_1403839f0& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array_1403839f0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_1403839f0* Data() const { return static_cast<Elem_1403839f0*>(data); }

    struct Iter {
        Elem_1403839f0* ptr;
        Iter(Elem_1403839f0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1403839f0& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose secondary identifier matches the context.
// src: PC_PDB_2019 0x1403839f0
void Array_1403839f0::ForEachRemovable(Ctx_1403839f0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_1403839f0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_1403839f0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1403839f0

// @f4 0x140383b40
namespace f4m_140383b40 {
struct Obj_140383b40 { uint8_t pad00[0x14]; uint32_t id; };
struct Elem_140383b40 { uint64_t pad00; uint32_t id; uint32_t pad0c; };
struct Ctx_140383b40 {
    Obj_140383b40* obj;
    bool* outFound;
    int operator()(const Elem_140383b40& e, bool& remove) const {
        int r = 1;
        if (e.id == obj->id) {
            *outFound = true;
            remove = true;
            r = 0;
        }
        return r;
    }
};

struct Array_140383b40 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140383b40* Data() const { return static_cast<Elem_140383b40*>(data); }

    struct Iter {
        Elem_140383b40* ptr;
        Iter(Elem_140383b40* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140383b40& ctx, bool fastRemove);
};

// Iterates 16-byte array entries, flags a match on the target form ID, and removes it.
// src: PC_PDB_2019 0x140383b40
void Array_140383b40::ForEachRemovable(Ctx_140383b40& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_140383b40));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140383b40));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140383b40

// @f4 0x140383cc0
namespace f4m_140383cc0 {
struct Elem_140383cc0 { uint64_t pad0; uint32_t id; uint32_t pad1; };
struct Inner_140383cc0 { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx_140383cc0 {
    Inner_140383cc0* inner;
    int operator()(const Elem_140383cc0& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array_140383cc0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140383cc0* Data() const { return static_cast<Elem_140383cc0*>(data); }

    struct Iter {
        Elem_140383cc0* ptr;
        Iter(Elem_140383cc0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140383cc0& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose secondary identifier matches the context.
// src: PC_PDB_2019 0x140383cc0
void Array_140383cc0::ForEachRemovable(Ctx_140383cc0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_140383cc0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140383cc0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140383cc0
