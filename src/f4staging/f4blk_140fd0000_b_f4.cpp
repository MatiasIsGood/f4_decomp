// src/f4staging/f4blk_140fd0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140fdb250
namespace f4m_140fdb250 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// Projectile: only the fields read here (a cell pointer at 0xb8, a count at 0x120, flags at 0x260; names assumed)
class Projectile
{
public:
    char cData[0xb8];
    void* pParentCell;          // 0xb8
    char cData2[0x60];
    unsigned int uiCount120;    // 0x120
    char cData3[0x13c];
    unsigned __int64 uiFlags;   // 0x260

    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object it keeps alive)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

// The lambda that marks projectiles to drop: gone, without a cell, or finished.
class lambda_5c3f1ea466157aee1d324f1da157560e
{
public:
    BSContainer::ForEachResult operator()(const ProjectileHandle& arspProjectile, bool& rbRemove) const
    {
        Projectile* pProjectile = arspProjectile.get();
        if (!pProjectile || !pProjectile->pParentCell)
            rbRemove = true;
        else if (pProjectile->IsFlagSet(25) && (pProjectile->uiCount120 == 0 || pProjectile->IsFlagSet(22)))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140fdb250
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ProjectileHandle>::ConditionalRemove<lambda_5c3f1ea466157aee1d324f1da157560e>(
    const lambda_5c3f1ea466157aee1d324f1da157560e& aFunctor, bool abRemoveFast);
}   // namespace f4m_140fdb250

// @f4 0x140fdb340
namespace f4m_140fdb340 {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.

class TESObjectREFR;

template <class A, class B> class BSPointerHandleManagerInterface;
class Projectile;
class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<T>, reduced)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult FUN_140fd9d10(const CellReferenceRemoveFunctor* apFunctor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef, bool& abShouldDelete) const
    {
        return FUN_140fd9d10(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_140fdb340

// @f4 0x140fdb440
namespace f4m_140fdb440 {
// src: PC_PDB_2019 0x140fdb440
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,
// BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Game/Ai/Combat/Projectile.cpp): drops the handles of projectiles
// that are gone or finished; a finished projectile that still exists is taken out of its cell, its 3D is released and
// it is queued for deferred deletion. Its lambda's type name cannot be written in source, so it is a FUN_ member here.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// src: PC_PDB_2019 (TESForm, TESObjectREFR, Projectile: only the fields read here)
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char unk000[0x14];
    uint32_t formID;                // 014
    char unk018[0xb8 - 0x18];
    TESObjectCELL* parentCell;      // 0b8
};

bool FUN_1403f4da0(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue

class Projectile : public TESObjectREFR {
public:
    char unk0c0[0x120 - 0xc0];
    uint32_t uiImpacts;             // 120 (reasoned name)
    char unk124[0x260 - 0x124];
    uint64_t uiFlags;               // 260

    bool GetFlag22() const { return ((uiFlags >> 22) & 1) != 0; }
    bool GetFlag25() const { return ((uiFlags >> 25) & 1) != 0; }
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t auiFormID);
};
extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class TaskQueueInterface {
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};
extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<Interface>, reduced)
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of Projectile.cpp handed to ConditionalRemove.
struct ProjectileCleanupFunctor140fdb440 {
    BSContainer::ForEachResult operator()(ProjectileHandle& arHandle, bool& abShouldDelete) const
    {
        Projectile* pProjectile = arHandle.pObject;
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->parentCell ||
                   (pProjectile->GetFlag25() && (!pProjectile->uiImpacts || pProjectile->GetFlag22()))) {
            if (DAT_1458cf080->IsFormIDCreated(pProjectile->formID) && !FUN_1403f4da0(pProjectile)) {
                if (pProjectile->parentCell)
                    pProjectile->parentCell->RemoveReference(pProjectile);
                DAT_145ac64f0->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // ConditionalRemove<lambda>
    void FUN_140fdb440(ProjectileCleanupFunctor140fdb440& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<ProjectileHandle, BSTArrayHeapAllocator>::FUN_140fdb440(ProjectileCleanupFunctor140fdb440& aFunctor,
                                                                                bool abRemoveFast);
}   // namespace f4m_140fdb440

// @f4 0x140fdb900
namespace f4m_140fdb900 {
struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiMatrix3 localRotation;
};

class Projectile;
struct ProjectileVTable {
    void* precedingMethods[0x8c];
    NiAVObject* (*Get3D)(const Projectile*);
};
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21,5> > ProjectileHandle;
extern ProjectileHandle DAT_1438cce04;
extern ProjectileHandle FUN_140d21bd0(Projectile* apPtr);

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > GetHandle(T* ptr) {
        if (ptr && !(ptr->refCount & 0x3ff))
            return DAT_1438cce04;
        return FUN_140d21bd0(ptr);
    }
};

class Projectile {
public:
    const ProjectileVTable* methods;
    unsigned char referenceState[0x20];
    long refCount;
    class WobbleControl {
        NiMatrix3 OriginalRotation;
        ProjectileHandle hProjectile;
        float fElapsedTime;
    public:
        WobbleControl(Projectile* projectile) : fElapsedTime(0.0f) {
            hProjectile = BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(projectile);
            NiAVObject* object = projectile->methods->Get3D(projectile);
            if (object)
                OriginalRotation = object->localRotation;
        }
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140fdb900
void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::ConstructItems<Projectile*>(
    unsigned aiStartIndex, unsigned aiCount, Projectile* aP0)
{
    Projectile::WobbleControl* next = static_cast<Projectile::WobbleControl*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Projectile::WobbleControl(aP0);
}
}   // namespace f4m_140fdb900
