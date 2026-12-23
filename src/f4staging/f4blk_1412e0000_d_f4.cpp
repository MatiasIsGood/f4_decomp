// src/f4staging/f4blk_1412e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1412ed410
namespace f4m_1412ed410 {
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

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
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

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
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
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };

        // src: PC_PDB_2019 (HitFilterSet: its filters at 0x08)
        class HitFilterSet
        {
        public:
            void ForceReleaseObject(unsigned __int64 aObject);

            char cData00[0x8];
            BSTArray<HitFilter> Filters;   // 0x08
        };

        // Drops every hit filter registered for the object.
        // src: PC_PDB_2019 0x1412ed410
        void HitFilterSet::ForceReleaseObject(unsigned __int64 aObject)
        {
            Filters.ConditionalRemove([aObject](const HitFilter& arFilter, bool& rbRemove) -> BSContainer::ForEachResult
            {
                rbRemove = arFilter.uiObject == aObject;
                return BSContainer::Continue;
            }, false);
        }
    }
}
}   // namespace f4m_1412ed410

// @f4 0x1412edb50
namespace f4m_1412edb50 {
// src: PC_PDB_2019 0x1412edb50

class TESForm {
public:
    virtual ~TESForm();

    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1B;
    uint32_t pad1C;
};

struct MagicEffectApplyFilter {
    uint64_t hCasterFilter;
    uint32_t uiEffectFormID;
    bool bMatchFilter;
    uint8_t pad0D;
    uint16_t pad0E;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apPtr) : pCurrent(apPtr) {}
        ~iterator() {}

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T* operator->() const {
            return pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        T* pCurrent;
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    iterator erase(iterator aIter) {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<T*>(data));
        uint32_t uiTail = size - uiIndex - 1;
        uint32_t uiMoveCount = uiTail < 1 ? uiTail : 1;
        MoveItems(data, uiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + uiIndex);
    }
};

enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

class MagicEffectApplyFilterSet {
public:
    void FUN_1412edb50(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

    uint64_t unk00;
    BSTArray<MagicEffectApplyFilter> kFilters;
};

void MagicEffectApplyFilterSet::FUN_1412edb50(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter) {
    MagicEffectApplyFilter kTarget;
    kTarget.hCasterFilter = ahCasterFilter;
    kTarget.uiEffectFormID = apEffectFilter ? apEffectFilter->iFormID : 0;
    kTarget.bMatchFilter = abMatchFilter;

    BSTArray<MagicEffectApplyFilter>::iterator kIter = kFilters.begin();
    ForEachResult eResult = kContinue;

    while (kIter != kFilters.end() && eResult == kContinue) {
        bool bMatch = kIter->hCasterFilter == kTarget.hCasterFilter &&
                      kIter->uiEffectFormID == kTarget.uiEffectFormID &&
                      kIter->bMatchFilter == kTarget.bMatchFilter;
        eResult = bMatch ? kAbort : kContinue;
        if (bMatch) {
            kIter = kFilters.erase(kIter);
        } else {
            ++kIter;
        }
    }
}
}   // namespace f4m_1412edb50

// @f4 0x1412edf00
namespace f4m_1412edf00 {
// A saved-game stream.  src: PC_PDB_2019 0x1412edf00 (parameter type BSStorage)
class BSStorage {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    // Reads auiSize bytes into apBuffer; 0 on success.
    virtual int32_t Read(uint32_t auiSize, void* apBuffer) const;
};

namespace GameScript {
// src: f4decomp_symbols.json
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& auiFormID);
}

namespace BSScript {

class IVMSaveLoadInterface;

// Reads and writes object handles.  src: PC_PDB_2019 0x1412edf00 (parameter type)
struct IHandleReaderWriter {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};

// Makes object handles.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();

    uint32_t refCount;
};

} // namespace BSScript

// A counted reference to the virtual machine.
class Unknown1412edf00VMPtr {
public:
    Unknown1412edf00VMPtr(const Unknown1412edf00VMPtr& other) : pObject(nullptr)
    {
        if (other.pObject) {
            pObject = other.pObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pObject->refCount));
        }
    }
    ~Unknown1412edf00VMPtr()
    {
        BSScript::IVirtualMachine* object = pObject;
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    BSScript::IVirtualMachine* operator->() const { return pObject; }

    BSScript::IVirtualMachine* pObject;
};

// The game's script machine holder; only its machine at 0xb0 is used here.
struct Unknown1412edf00GameVM {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    Unknown1412edf00VMPtr vm;
};

// The game's script machine holder.
extern Unknown1412edf00GameVM* DAT_1458d3308;

// One magic effect filter: the object it watches, the effect form and whether the effect must match.
struct Unknown1412edf00Filter {
    uint64_t handle;
    uint32_t formID;
    bool match;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412edf00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<Unknown1412edf00Filter> on the heap allocator.
struct Unknown1412edf00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const Unknown1412edf00Filter& item)
    {
        Unknown1412edf00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1412edf00Filter));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1412edf00Filter*>(data) + index) Unknown1412edf00Filter(item);
        }
    }
};

// The magic effect filters of a script event registration.  src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet)
class Unknown1412edf00FilterSet {
public:
    bool FUN_1412edf00(const BSScript::IVMSaveLoadInterface& __formal, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& newFilter);

    uint64_t unk00;
    Unknown1412edf00Array filters;
};

// Reads the filters from a saved game: the count, then for each its handle, effect form and match flag.
// src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet::Load)
bool Unknown1412edf00FilterSet::FUN_1412edf00(const BSScript::IVMSaveLoadInterface&, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool&)
{
    uint32_t count;
    uint32_t total = 0;
    int32_t error = aStorage.Read(4, &count);
    if (error == 0) {
        total = count;
    }
    bool result = error == 0;
    filters.Clear();
    for (uint32_t i = 0; result && i < total; ++i) {
        Unknown1412edf00Filter filter;
        filter.formID = 0;
        filter.match = true;
        filter.handle = Unknown1412edf00VMPtr(DAT_1458d3308->vm)->GetObjectHandlePolicy()->EmptyHandle();
        bool read = aHandleReaderWriter.ReadHandle(aStorage, filter.handle) && GameScript::ReadFormIDFromSave(aStorage, filter.formID);
        uint8_t match = 0;
        uint8_t matchByte;
        if (read && aStorage.Read(1, &matchByte) == 0) {
            match = matchByte;
            result = true;
        } else {
            result = false;
        }
        filter.match = match != 0;
        if (result) {
            filters.Add(filter);
        }
    }
    return result;
}
}   // namespace f4m_1412edf00
