// src/f4staging/f4blk_141ad0000_4_f4_mnipoint3copy-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141ad4950
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_141ad4950 {
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSISoundCategory;
class NiAVObject;

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x141ba5830; src: PDB 1.10.155 (class, Add with its parameter)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& apObject);
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0, 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool IsInaudible() const { return (uiStateFlags >> 13) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    // src: PC_PDB_2019 0x141aef6f0
    void SetEmitterPosition(const NiPoint3& arPosition);

    unsigned char unknown000[0x90];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (struct NiTransform: the members at their offsets and the size, 0x40)
struct NiTransform
{
    unsigned char unknown000[0x30];
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};

// src: PDB 1.10.155 (class NiAVObject: the base, the world transform member at its offset, GetWorldTranslate and the size, 0x120;
// untouched ranges are gaps named by their offset)
class NiAVObject : public NiRefObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    unsigned char unknown010[0x60];
    NiTransform m_kWorld;  // 70
    unsigned char unknown0b0[0x70];
};

// a .data global with no name in the shared map: the milliseconds per second (uiMillisecondsPerSecondC, src: PDB 1.10.155)
extern const unsigned int DAT_143841ab0;

// src: PDB 1.10.155 (class BSAudioManager: the members SoundMap and LocationOverrideMap at their offsets and the size, 0x238;
// the other members are gaps named by their offset)
class BSAudioManager
{
public:
    // src: PC_PDB_2019 0x141acb3e0
    void FadeTo(unsigned int auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds, unsigned int auiFollowUpAction);

    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0xf0];
    BSTHashMap<const NiAVObject*, NiPoint3, BSTDefaultScatterTable> LocationOverrideMap;  // 148
    unsigned char unknown178[0xc0];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSAudioManager::UpdateMovingSounds.
// src: PDB 1.10.155 (the lambda type lambda_037b8cc2a7e1f195f0308f289d35efbc: its capture __this)
class lambda_037b8cc2a7e1f195f0308f289d35efbc
{
public:
    BSContainer::ForEachResult operator()(unsigned int auiKey, const NiPointer<NiAVObject>& arspMapObj, bool& arbRemove) const;

    BSAudioManager* __this;
};

// src: PDB 1.10.155
BSContainer::ForEachResult lambda_037b8cc2a7e1f195f0308f289d35efbc::operator()(unsigned int auiKey, const NiPointer<NiAVObject>& arspMapObj, bool& arbRemove) const
{
    BSGameSound* pSound = 0;
    if (__this->SoundMap.GetAt(auiKey, pSound) && pSound)
    {
        if (arspMapObj.getPtr())
        {
            if (pSound->IsPlaying() || pSound->IsInaudible())
            {
                NiPoint3 loc;
                if (__this->LocationOverrideMap.GetAt(arspMapObj.getPtr(), loc))
                    pSound->SetEmitterPosition(loc);
                else
                    pSound->SetEmitterPosition(arspMapObj->GetWorldTranslate());
            }
        }
        else
        {
            __this->FadeTo(pSound->uiSoundID, 4000, DAT_143841ab0, 24);
            arbRemove = true;
        }
    }
    else
        arbRemove = true;

    if (arbRemove && arspMapObj.getPtr())
        NiObjectGarbage::Add(arspMapObj.getPtr());

    return BSContainer::Continue;
}
}   // namespace f4m_141ad4950
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
