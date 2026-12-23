// src/f4staging/f4blk_1406d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406d7ae0
namespace f4m_1406d7ae0 {
// ForEachResult, the iterator members and IteratorAt are reasoned names (ConditionalRemove, GetSmartPointer, Remove,
// RemoveAt, RemoveFast, begin, end and the class names are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count base of objects that handles point to; the low 10 bits of refCount are the count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }

    uint32_t uiRefCount;
};

class TESForm
{
public:
    // Virtual slots 0x00-0xBF are not used here (placeholders).
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C(); virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47();
    virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B(); virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual void Unk58(); virtual void Unk59(); virtual void Unk5A(); virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64(); virtual void Unk65(); virtual void Unk66(); virtual void Unk67();
    virtual void Unk68(); virtual void Unk69(); virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E(); virtual void Unk6F();
    virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73(); virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77();
    virtual void Unk78(); virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D(); virtual void Unk7E(); virtual void Unk7F();
    virtual void Unk80(); virtual void Unk81(); virtual void Unk82(); virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C(); virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F();
    virtual void Unk90(); virtual void Unk91(); virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96(); virtual void Unk97();
    virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B(); virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F();
    virtual void UnkA0(); virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5(); virtual void UnkA6(); virtual void UnkA7();
    virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA(); virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4(); virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7();
    virtual void UnkB8(); virtual void UnkB9(); virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE(); virtual void UnkBF();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Slot 0xC0 of the TESForm vtable.
    virtual bool IsDead(bool abNotEssential) const;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = arHandle.kHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arSmartPointer->uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // BSTArrayIterator in the symbols; it has a copy constructor (the game's out-of-line copies take it by reference).
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs)
        {
            if (this != &aRhs)
                pEntry = aRhs.pEntry;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex)
    {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + auiIndex);
    }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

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

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// The object the flee procedure's lambda reads; only the flag at +0x62 is used here. Its name and the field names
// are guesses; the earlier fields are not known.
struct FleeData
{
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
    uint16_t unk60;
    bool bRemoveDead;
};

// Stands in for the caller's lambda (it captures one object by reference): it marks every handle whose reference
// is gone, disabled, deleted or (when the flag is set) dead for removal, and never stops the walk.
struct RemoveInvalidRefs
{
    const FleeData& rData;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& arHandle, bool& abRemove) const
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
        TESObjectREFR* pRef = spRef;
        abRemove = !pRef || pRef->IsDisabled() || (rData.bRemoveDead && pRef->IsDead(false)) || pRef->IsDeleted();
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1406d7ae0
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*curr, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>::ConditionalRemove<RemoveInvalidRefs>(const RemoveInvalidRefs& aFunctor, bool abRemoveFast);
}   // namespace f4m_1406d7ae0
