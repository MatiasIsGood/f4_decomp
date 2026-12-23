// src/f4staging/f4blk_141c00000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141c0d120
namespace f4m_141c0d120 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& kPtr) const { return m_pObject == kPtr.m_pObject; }
    bool operator!=(const NiPointer& kPtr) const { return m_pObject != kPtr.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiAVObject;
class NiControllerManager;
template <class T>
class NiTObjectArray;

class NiControllerSequence : public NiObject {
public:
    static bool CreateAllSequencesFromFile(const char* pcFilename, NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences);
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
        m_usGrowBy = static_cast<unsigned short>(uiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = T(0);
        m_usSize = 0;
        m_usESize = 0;
    }
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool AddAllSequencesFromFile(const char* pcFilename);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for it or
// its guard yet
inline const BSFixedString& GetEmptyName()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// AddSequence is inlined into AddAllSequencesFromFile by the game, so its body is carried here
// @f4-second-body 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    if (kName != GetEmptyName())
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}


// src: PC_PDB_2019 0x141c0d120
bool NiControllerManager::AddAllSequencesFromFile(const char* pcFilename)
{
    NiTObjectArray<NiPointer<NiControllerSequence> > kSequences;
    if (!NiControllerSequence::CreateAllSequencesFromFile(pcFilename, kSequences))
        return false;
    bool bSuccess = true;
    m_kSequenceArray.SetSize(m_kSequenceArray.GetSize() + kSequences.GetSize());
    for (unsigned int ui = 0; ui < kSequences.GetSize(); ui++) {
        NiControllerSequence* pkSequence = kSequences.GetAt(ui);
        if (pkSequence) {
            if (!pkSequence->m_kAccumRootName)
                pkSequence->m_kAccumRootName = m_pkTarget->GetName();
            bSuccess = bSuccess && AddSequence(pkSequence, GetEmptyName());
        }
    }
    kSequences.RemoveAll();
    return bSuccess;
}
}   // namespace f4m_141c0d120

// @f4 0x141c0d3e0
namespace f4m_141c0d3e0 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator!() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& kPtr) const { return m_pObject == kPtr.m_pObject; }
    bool operator!=(const NiPointer& kPtr) const { return m_pObject != kPtr.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
};

class NiAVObject;
class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    bool StoreTargets(NiAVObject* pkRoot);

    const BSFixedString& GetName() const { return m_kName; }
    void SetName(const BSFixedString& kName) { m_kName = kName; }
    bool SetOwner(NiControllerManager* pkOwner)
    {
        if (pkOwner && m_pkOwner)
            return false;
        m_pkOwner = pkOwner;
        return true;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

template <class T>
class NiTNewInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int AddLastEmpty(const T& element);
    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the bodies of AddLastEmpty and SetAt (templates in a header) and so knew that they only read
// the element they are given: AddSequence keeps pkSequence in a register across the call and does not read the
// temporary NiPointer back. The two bodies are carried for that reason; each compiles to the same instructions as
// its original.
// @f4-second-body 0x141c109b0
template <class T, class TAlloc>
unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T& element)
{
    if (element == T(0))
        return 0xffffffff;
    if (m_usESize < m_usSize) {
        unsigned short usFound = m_usSize;
        for (short i = m_usSize - 1; i >= 0; --i) {
            if (m_pBase[i] == T(0))
                usFound = i;
            else if ((short)usFound != m_usSize)
                break;
        }
        int iIndex = (short)usFound;
        if (iIndex != m_usSize) {
            m_pBase[(short)usFound] = element;
            ++m_usESize;
            return iIndex;
        }
    }
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4-second-body 0x141c118e0
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static T kNull(0);
    if (uiIndex >= m_usSize) {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    } else {
        if (element != kNull) {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != kNull)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Carried for the same reason (the kernel only reads arValue, so taking pkSequence's address for it does not force
// reloads after every call). It equals the original 0x141c0fcc0 except that the hash and mask temporaries of the
// rehome step are in ecx/edx where the original has eax/ecx.
// @f4-second-body 0x141c0fcc0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (apEntries) {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            --uiFree;
            return true;
        }
        entry_type* pFound = pEntry;
        do {
            if (pFound->kKey == arKey) {
                arFunctor(pFound->kValue);
                pFound->kValue = arValue;
                return true;
            }
            pFound = pFound->pNext;
        } while (pFound != pSentinel);
        entry_type* pNew = GetNewEntry(apEntries);
        if (pNew) {
            entry_type* pHome = &apEntries[HashKey(pEntry->kKey) & (uiSize - 1)];
            if (pEntry == pHome) {
                ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
                pEntry->pNext = pNew;
            } else {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
                pHome->pNext = pNew;
                ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    // Q14: __forceinline is shaping: the game has SetAtImpl inline here (it also exists out of line at 0x141c11a00)
    __forceinline bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        uint32_t uiHash = HashKey(arKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pEntries, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    // Q14: __forceinline is shaping, as on SetAtImpl
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0d3e0
bool NiControllerManager::AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets)
{
    if (!pkSequence->SetOwner(this))
        return false;
    if (!pkSequence->m_kAccumRootName)
        pkSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (bStoreTargets) {
        if (!pkSequence->StoreTargets(reinterpret_cast<NiAVObject*>(m_pkTarget))) {
            pkSequence->SetOwner(0);
            return false;
        }
    }
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    if (kName != DAT_1458d4170)
        pkSequence->SetName(kName);
    m_kSequenceArray.AddLastEmpty(pkSequence);
    m_kStringMap.SetAt(pkSequence->GetName(), pkSequence);
    return true;
}
}   // namespace f4m_141c0d3e0

// @f4 0x141c0d690
namespace f4m_141c0d690 {
class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the copy constructor stores the pointer again after the count is raised. The game's own copy of
    // NiTArray::RemoveAt (0x141c114c0) has that second store when it builds its return value
    NiPointer(const NiPointer& kPtr) : m_pObject(kPtr.m_pObject)
    {
        T* pObject = kPtr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(T* pObject) const { return m_pObject == pObject; }
    bool operator!=(const NiPointer& kPtr) const { return m_pObject != kPtr.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiControllerManager;

class NiControllerSequence : public NiObject {
public:
    void ClearTargets();
    void SetOwner(NiControllerManager* pkOwner) { m_pkOwner = pkOwner; }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
};

template <class T>
class NiTNewInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T RemoveAt(unsigned int uiIndex);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// The game's compiler saw the body of RemoveAt (a template in a header) and did not inline it. Because the body
// hands its return slot back, the caller reads the returned NiPointer from the stack a second time when it
// releases it. The body is carried for that reason; it compiles to the same instructions as its original.
// @f4-second-body 0x141c114c0
template <class T, class TAlloc>
T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_usSize)
        return T(0);
    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (element != T(0))
        m_usESize--;
    if (uiIndex == static_cast<unsigned short>(m_usSize - 1))
        m_usSize--;
    return element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

template <class T>
class NiTPrimitiveSet {
public:
    unsigned int GetSize() const { return m_uiUsed; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAt(unsigned int uiIndex)
    {
        m_uiUsed--;
        T* pBase = m_pBase;
        pBase[uiIndex] = pBase[m_uiUsed];
    }

    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

class NiObjectNET;

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy; it reads the key object itself as a 64-bit value
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiCRC;
}

// Q14: stand-in for the table's iterator
template <class Entry>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() {}
    BSTScatterTableIterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
    ~BSTScatterTableIterator() {}
    BSTScatterTableIterator& operator=(const BSTScatterTableIterator& arOther)
    {
        pEntry = arOther.pEntry;
        pEnd = arOther.pEnd;
        return *this;
    }
    bool AtFree() const { return pEntry < pEnd && !pEntry->pNext; }
    void SkipFree()
    {
        while (AtFree())
            ++pEntry;
    }
    bool operator!=(const BSTScatterTableIterator& arOther) const { return pEntry != arOther.pEntry; }
    BSTScatterTableIterator& operator++()
    {
        do {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    // Q14: the entry is read through the address of the member; the game keeps the iterator's entry pointer in
    // its stack slot as well as in a register, which only happens when that member's address is taken
    template <class V>
    void GetValue(V& arValue) const
    {
        Entry* const* ppEntry = &pEntry;
        if (*ppEntry)
            arValue = (*ppEntry)->kValue;
    }

    Entry* pEntry;
    Entry* pEnd;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableIterator<entry_type> iterator;

    iterator begin()
    {
        iterator kBegin(0, 0);
        if (pEntries) {
            kBegin.pEntry = pEntries;
            kBegin.pEnd = pEntries + this->uiSize;
            kBegin.SkipFree();
        }
        return kBegin;
    }
    iterator end()
    {
        entry_type* pEnd = pEntries ? pEntries + this->uiSize : 0;
        return iterator(pEnd, pEnd);
    }
    // Q14: __forceinline is shaping: the game has the removal inline in this function
    __forceinline iterator erase(iterator& arIt)
    {
        entry_type* pEntry = arIt.pEntry;
        iterator kNext(pEntry, arIt.pEnd);
        if (pEntry) {
            entry_type* pRemove = pEntry->pNext;
            if (pRemove) {
                if (pRemove == this->pSentinel) {
                    entry_type* pPrev = &pEntries[HashKey(pEntry->kKey) & (this->uiSize - 1)];
                    if (pPrev != pEntry) {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = const_cast<entry_type*>(this->pSentinel);
                    }
                    pRemove = pEntry;
                    kNext.pEntry = pEntry + 1;
                } else {
                    pEntry->kKey = pRemove->kKey;
                    pEntry->kValue = pRemove->kValue;
                    pEntry->pNext = pRemove->pNext;
                    if (pRemove < pEntry)
                        kNext.pEntry = pEntry + 1;
                }
                pRemove->pNext = 0;
                pRemove->kKey.~key_type();
                ++this->uiFree;
            }
            kNext.SkipFree();
        }
        return kNext;
    }

    void* unk18;
    entry_type* pEntries;
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;
    typedef typename table_type::iterator iterator;

    iterator begin() { return kTable.begin(); }
    iterator end() { return kTable.end(); }
    // Q14: __forceinline is shaping, as on the table's erase
    __forceinline iterator erase(iterator& arIt) { return kTable.erase(arIt); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    void RemoveSequence(NiControllerSequence* pkSequence, NiPointer<NiControllerSequence>& aspControllerSequence);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0d690
void NiControllerManager::RemoveSequence(NiControllerSequence* pkSequence, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    BSTHashMap<BSFixedString, NiControllerSequence*>::iterator kIter;
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        NiPointer<NiControllerSequence> spSequence = m_kSequenceArray.GetAt(ui);
        if (spSequence == pkSequence) {
            m_kSequenceArray.RemoveAt(ui);
            NiControllerSequence* pkFound = 0;
            for (kIter = m_kStringMap.begin(); kIter != m_kStringMap.end() && pkFound != pkSequence; ++kIter) {
                kIter.GetValue(pkFound);
                if (pkFound == pkSequence)
                    m_kStringMap.erase(kIter);
            }
            for (unsigned int uj = 0; uj < m_kActiveSequences.GetSize(); uj++) {
                if (m_kActiveSequences.GetAt(uj) == pkSequence)
                    m_kActiveSequences.RemoveAt(uj);
            }
            spSequence->ClearTargets();
            spSequence->SetOwner(0);
            aspControllerSequence = spSequence;
            return;
        }
    }
    aspControllerSequence = 0;
}
}   // namespace f4m_141c0d690
