// src/f4staging/f4blk_141c00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141c0c3c0
namespace f4m_141c0c3c0 {
class NiAVObject;
class NiCloningProcess;
class NiStream;
struct NiRTTI;

// src: PC_PDB_2019 and RTTI. Unidentified virtuals preserve the streaming slots.
class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: RTTI.
class NiControllerSequence : public NiObject {};
class NiAVObjectPalette : public NiObject {};

// src: PC_PDB_2019. The assignment retains the new object before releasing the old one.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject)
        {
            if (pkObject)
                pkObject->IncRefCount();
            m_pObject = pkObject;
            if (pkOld)
                pkOld->DecRefCount();
        }
        return *this;
    }
};

// src: RTTI and observed array access.
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 type names. Members describe the stored elements and bounds.
template <class T>
struct NiTSet
{
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T> {};

template <class T>
class NiTObjectSet : public NiTSet<T> {};

extern "C" unsigned int DAT_14384965c; // src: PC_PDB_2019 deadbeef.

// src: PC_PDB_2019 type name. The entry and table members follow their observed uses.
template <class Key, class Value>
class BSTHashMap
{
    friend class NiControllerManager;
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t unknown00;
    unsigned int unknown08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    uint64_t unknown20;
    Entry* entries;


};

class BSAnimNoteListener;
class NiObjectNET;

// src: PC_PDB_2019. The palette maps scene object names to their objects.
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
    friend class NiControllerManager;
    BSTHashMap<BSFixedString, NiAVObject*> m_kHash;
    NiAVObject* m_pkScene;

public:
    ~NiDefaultAVObjectPalette();
    virtual void ResetAndFillFromScenegraph();

    NiDefaultAVObjectPalette() {}
};

// src: PC_PDB_2019 and controller timing fields.
class NiTimeController : public NiObject
{
protected:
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
    NiPointer<NiTimeController> m_spNext;

public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: PC_PDB_2019 0x141c0c3c0
class NiControllerManager : public NiTimeController
{
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;

public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

// src: PC_PDB_2019 0x141c0c3c0
bool NiControllerManager::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;

    for (unsigned int i = 0; i < m_kSequenceArray.m_usSize; ++i)
    {
        NiControllerSequence* pkSequence = m_kSequenceArray.m_pBase[i].m_pObject;
        if (pkSequence)
            pkSequence->RegisterStreamables(kStream);
    }

    if (m_spObjectPalette.m_pObject)
        m_spObjectPalette.m_pObject->RegisterStreamables(kStream);
    else
    {
        void* memory = MemoryManager::Instance().Allocate(sizeof(NiDefaultAVObjectPalette), 0, false);
        NiDefaultAVObjectPalette* pkPalette;
        if (memory)
        {
            NiAVObject* pkScene = reinterpret_cast<NiAVObject*>(m_pkTarget);
            pkPalette = new (memory) NiDefaultAVObjectPalette;
            unsigned int roundedCapacity = 1;
            for (unsigned int remainingShifts = 31; roundedCapacity < 37; roundedCapacity *= 2)
            {
                if (remainingShifts-- == 0)
                    break;
            }

            auto& map = pkPalette->m_kHash;
            map.capacity = roundedCapacity;
            map.freeCount = roundedCapacity;
            typedef BSTHashMap<BSFixedString, NiAVObject*>::Entry PaletteEntry;
            map.sentinel = reinterpret_cast<PaletteEntry*>(&DAT_14384965c);
            map.freeOffset = roundedCapacity;

            PaletteEntry* entries = static_cast<PaletteEntry*>(
                MemoryManager::Instance().Allocate(roundedCapacity * sizeof(PaletteEntry), 0, false));
            map.entries = entries;
            if (entries)
            {
                unsigned int remaining = map.capacity;
                if (remaining)
                {
                    do
                    {
                        entries->next = nullptr;
                        ++entries;
                    } while (--remaining);
                }
            }

            pkPalette->m_pkScene = pkScene;
            pkPalette->NiDefaultAVObjectPalette::ResetAndFillFromScenegraph();
        }
        else
        {
            pkPalette = nullptr;
        }
        m_spObjectPalette = pkPalette;
    }

    return true;
}
}   // namespace f4m_141c0c3c0

// @f4 0x141c0c660
namespace f4m_141c0c660 {
// src: PC_PDB_2019 0x141c0c660

namespace BSCRC32
{
    // Hash of one key: the seed is mixed with auiData and written back to aruHash.
    void GenerateCRC(unsigned int& aruHash, unsigned __int64 auiData, unsigned int auiSeed);
}

// Interned name. Construction, assignment and release live in the engine, so the unit only
// declares them; every copy shares one interned entry, which is why a name is one pointer.
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);

    const char* m_pData;    // +0x00
};

// Root of the object hierarchy. The slots declared ahead of IsEqual reproduce the vtable
// layout of the base interfaces: IsEqual sits at byte offset 0xF8.
class NiObject
{
public:
    virtual ~NiObject();                            // slot 0
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual bool IsEqual(NiObject* pkObject);       // slot 31, +0xF8

    int m_iRefCount;    // +0x08
    int m_unused0C;     // +0x0C
};

class NiControllerSequence;

// A dynamic array of pointers: the block, the slot count and the used count, which is the
// short the loops below walk.
template <class T>
class NiTObjectArray
{
public:
    void* m_pUnused00;              // +0x00
    T* m_pBase;                     // +0x08
    unsigned short m_usMaxSize;     // +0x10
    unsigned short m_usSize;        // +0x12
    unsigned short m_usGrowBy;      // +0x14

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

// One slot of the scatter table: the key, the value, and the link of the probe chain. A
// free slot has a null link.
template <class T_Key, class T_Value>
struct BSTScatterTableEntry
{
    T_Key   m_kKey;     // +0x00
    T_Value m_pValue;   // +0x08
    BSTScatterTableEntry<T_Key, T_Value>* m_pNext;   // +0x10
};

// Storage of a hash map: a flat array of slots, chained per probe start.
template <class T_Key, class T_Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<T_Key, T_Value> Entry;

    // Walks the slot array, stopping on the first occupied slot.
    class const_iterator
    {
    public:
        const_iterator& operator++()
        {
            do
            {
                ++m_pCur;
            } while (m_pCur < m_pEnd && !m_pCur->m_pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arRhs) const { return m_pCur != arRhs.m_pCur; }

        const Entry* operator->() const { return m_pCur; }

        const Entry* m_pCur;    // +0x00
        const Entry* m_pEnd;    // +0x08
    };

    // First occupied slot of the array, or the end of it when every slot is free: an empty
    // slot is one whose chain link is null.
    const_iterator begin() const
    {
        const Entry* pCur = 0;
        const Entry* pEnd = 0;
        if (m_pEntries)
        {
            pEnd = m_pEntries + m_uiCapacity;
            pCur = m_pEntries;
            bool bStop = false;
            while (!bStop)
            {
                if (pCur < pEnd && !pCur->m_pNext)
                    ++pCur;
                else
                    bStop = true;
            }
        }
        const_iterator kIt = { pCur, pEnd };
        return kIt;
    }

    const_iterator end() const
    {
        const Entry* pEnd = m_pEntries ? m_pEntries + m_uiCapacity : 0;
        const_iterator kIt = { pEnd, pEnd };
        return kIt;
    }

    // The slot a hash starts at, walked along its chain until the key matches, the chain runs
    // out, or the table's end node is reached; null when the key is absent.
    Entry* Find(unsigned int auiHash, const char* apuiKey) const
    {
        Entry* pFound = 0;
        if (m_pEntries)
        {
            Entry* pEntry = &m_pEntries[auiHash & (m_uiCapacity - 1)];
            if (pEntry && pEntry->m_pNext)
            {
                do
                {
                    if (pEntry->m_kKey.m_pData == apuiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->m_pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != m_pSentinel);
            }
        }
        return pFound;
    }

    unsigned int m_uiUnused00;      // +0x00
    unsigned int m_uiUnused04;      // +0x04
    unsigned int m_uiUnused08;      // +0x08
    unsigned int m_uiCapacity;      // +0x0C
    unsigned int m_uiFreeCount;     // +0x10
    unsigned int m_uiUnused14;      // +0x14
    Entry*       m_pSentinel;       // +0x18
    unsigned __int64 m_ullUnused20; // +0x20
    Entry*       m_pEntries;        // +0x28
};

class NiTimeController : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);   // slot 31

    unsigned char m_aucUnused[0x38];            // +0x10 .. +0x48
};

class NiControllerSequence : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);   // slot 31
};

class NiControllerManager : public NiTimeController
{
public:
    typedef NiTObjectArray<NiControllerSequence*> SequenceArray;
    typedef BSTHashMap<BSFixedString, NiControllerSequence*> StringMap;
    typedef StringMap::Entry Entry;

    virtual bool IsEqual(NiObject* pkObject);   // slot 31

    SequenceArray m_kSequenceArray;             // +0x48
    unsigned char m_aucUnused60[0x10];          // +0x60
    StringMap     m_kStringMap;                 // +0x70
    unsigned char m_aucUnusedA0[0x28];          // +0xA0 .. +0xC8
};

bool NiControllerManager::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;

    NiControllerManager* pkManager = (NiControllerManager*)pkObject;

    if (m_kSequenceArray.GetSize() != pkManager->m_kSequenceArray.GetSize())
        return false;

    // Every sequence this manager names has to be named by the other manager too, and the two
    // sequences have to be equal. The name is copied out of the slot and looked up by its hash.
    StringMap::const_iterator it = m_kStringMap.begin();
    for (; it != m_kStringMap.end(); ++it)
    {
        BSFixedString sname;
        NiControllerSequence* pkSeq = 0;
        if (it.m_pCur)
        {
            sname = it.m_pCur->m_kKey;
            pkSeq = it.m_pCur->m_pValue;
        }

        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)sname.m_pData, 0);

        Entry* pFound = pkManager->m_kStringMap.Find(uiHash, sname.m_pData);
        bool bEqual = pFound != 0;
        if (bEqual)
            bEqual = pkSeq->IsEqual(pFound->m_pValue);
        if (!bEqual)
            return false;
    }

    // The stored sequences are compared slot by slot against the other manager's.
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
    {
        NiControllerSequence* pkSeq = m_kSequenceArray.GetAt(ui);
        NiControllerSequence* pkOther = pkManager->m_kSequenceArray.GetAt(ui);

        if (pkSeq && pkOther)
        {
            if (!pkSeq->IsEqual(pkOther))
                return false;
        }
        else if (pkSeq != pkOther)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_141c0c660

// @f4 0x141c0c8f0
namespace f4m_141c0c8f0 {
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

protected:
    NiObject();
    virtual ~NiObject();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
};

class NiAVObject : public NiObjectNET {
};

class NiControllerSequence;

class NiTimeController : public NiObject {
public:
    NiTimeController();
    virtual ~NiTimeController();
    virtual void SetTarget(NiObjectNET* pkTarget);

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

template <class T>
class NiTMallocInterface {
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
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}
};

template <class T, class TAlloc>
class NiTSet {
public:
    NiTSet(unsigned int uiInitialSize = 0)
    {
        if (uiInitialSize > 0)
            m_pBase = TAlloc::Allocate(uiInitialSize);
        else
            m_pBase = 0;
        m_uiAlloced = uiInitialSize;
        m_uiUsed = 0;
    }

    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveSet(unsigned int uiInitialSize = 0) : NiTSet<T, NiTMallocInterface<T> >(uiInitialSize) {}
};

template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> > {
public:
    NiTObjectSet(unsigned int uiInitialSize = 0) : NiTSet<T, NiTNewInterface<T> >(uiInitialSize) {}
};

// The end-of-chain markers of the two hash tables this function builds (one per table type)
extern uint32_t DAT_14384a2f8;
extern uint32_t DAT_14384965c;

template <class K, class V>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// Q14: stand-in for BSTHashMap with its two constructors; the end-of-chain marker is a template argument because
// the game has one marker per table type
template <class K, class V, uint32_t* SENTINEL>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    BSTHashMap() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(SENTINEL)), pEntries(0) {}
    // Q14: __forceinline is shaping: the game has this constructor inline in NiControllerManager's constructor
    __forceinline explicit BSTHashMap(uint32_t auiSize)
    {
        uint32_t uiNewSize = 1;
        uint32_t uiBits = 31;
        while (uiNewSize < auiSize && uiBits--)
            uiNewSize <<= 1;
        uiSize = uiNewSize;
        uiFree = uiNewSize;
        uiGood = uiNewSize;
        pSentinel = reinterpret_cast<const entry_type*>(SENTINEL);
        entry_type* pNew = static_cast<entry_type*>(MemoryManager::Instance().Allocate(sizeof(entry_type) * uiNewSize, 0, false));
        pEntries = pNew;
        if (pNew) {
            uint32_t uiCount = uiSize;
            while (uiCount--) {
                pNew->pNext = 0;
                ++pNew;
            }
        }
    }

    void* unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
    void* unk20;
    entry_type* pEntries;
};

class NiAVObjectPalette : public NiObject {
public:
    NiAVObjectPalette() {}
    virtual ~NiAVObjectPalette();
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette {
public:
    // Q14: __forceinline is shaping, as on the table's constructor
    __forceinline NiDefaultAVObjectPalette(NiAVObject* pkScene) : m_kHash(79), m_pkScene(pkScene) { ResetAndFillFromScenegraph(); }
    virtual ~NiDefaultAVObjectPalette();
    virtual void ResetAndFillFromScenegraph();

    BSTHashMap<BSFixedString, NiAVObject*, &DAT_14384965c> m_kHash;
    NiAVObject* m_pkScene;
};

class BSAnimNoteListener {
public:
    BSAnimNoteListener();
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

    void* unk00;
    void* unk08;
    void* unk10;
};

class NiControllerManager : public NiTimeController {
public:
    NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations);
    virtual ~NiControllerManager();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*, &DAT_14384a2f8> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// src: PC_PDB_2019 0x141c0c8f0
NiControllerManager::NiControllerManager(NiAVObject* pkTarget, bool bCumulativeAnimations)
    : m_kSequenceArray(0, 10), m_bCumulative(bCumulativeAnimations)
{
    NiTimeController::SetTarget(pkTarget);
    m_spObjectPalette = new NiDefaultAVObjectPalette(pkTarget);
    pListener = new BSAnimNoteListener;
}
}   // namespace f4m_141c0c8f0

// @f4 0x141c0cb20
namespace f4m_141c0cb20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount;
};

class NiControllerSequence : public NiRefObject
{
};

class NiAVObjectPalette : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    void Release()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            old->DecRefCount();
        }
    }

    T* ptr;
};

void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class BSAnimNoteListener
{
public:
    ~BSAnimNoteListener();

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, false);
    }
};

void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);
void FUN_141c102b0(void* table);
void FUN_141b3d920(void* data);


template <class T>
class NiTNewInterface
{
public:
    static void Deallocate(T* data);
};

template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray() { Interface::Deallocate(m_pBase); }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    virtual ~NiTObjectArray() {}

    inline void RemoveAll();
};

template <class T>
inline void NiTObjectArray<T>::RemoveAll()
{
    for (uint16_t i = 0; i < this->m_usSize; ++i)
        this->m_pBase[i].Release();
    this->m_usSize = 0;
    this->m_usESize = 0;
}

class NiTimeController
{
public:
    virtual ~NiTimeController();
    char pad[0x40];
};

struct StringTable
{
    ~StringTable() { FUN_141c102b0(this); }
    char data[0x28];
};

struct StringMap
{
    void* header;
    StringTable table;
};

template <class T>
struct NiTObjectSet
{
    ~NiTObjectSet() { NiTNewInterface<T>::Deallocate(m_pBase); }
    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
};

template <class T>
struct NiTPrimitiveSet
{
    ~NiTPrimitiveSet() { FUN_141b3d920(m_pBase); }
    T* m_pBase;
    uint32_t m_uiSize;
    uint32_t m_uiAllocated;
};

class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    StringMap m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// src: PC_PDB_2019 0x141c0cb20
NiControllerManager::~NiControllerManager()
{
    m_kSequenceArray.RemoveAll();
    BSAnimNoteListener* listener = pListener;
    m_kTempBlendSeqs.m_uiSize = 0;
    delete listener;
}
}   // namespace f4m_141c0cb20

// @f4 0x141c0cce0
namespace f4m_141c0cce0 {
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
    static void CreateSequenceFromFile(const char* pcFilename, unsigned int uiIndex, NiPointer<NiControllerSequence>& spSequence);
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
    NiControllerSequence* AddSequenceFromFile(const char* pcFilename, unsigned int uiIndex, const BSFixedString& kName);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// AddSequence is inlined into AddSequenceFromFile by the game, so its body is carried here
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

// src: PC_PDB_2019 0x141c0cce0
NiControllerSequence* NiControllerManager::AddSequenceFromFile(const char* pcFilename, unsigned int uiIndex, const BSFixedString& kName)
{
    NiPointer<NiControllerSequence> spSequence;
    NiControllerSequence::CreateSequenceFromFile(pcFilename, uiIndex, spSequence);
    if (!spSequence)
        return 0;
    if (!spSequence->m_kAccumRootName)
        spSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (AddSequence(spSequence, kName))
        return spSequence;
    return 0;
}
}   // namespace f4m_141c0cce0

// @f4 0x141c0cf00
namespace f4m_141c0cf00 {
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
class NiStream;

class NiControllerSequence : public NiObject {
public:
    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiControllerSequence>& spSequence);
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
    NiControllerSequence* AddSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, const BSFixedString& kName);
    bool AddSequence(NiControllerSequence* pkSequence, const BSFixedString& kName, bool bStoreTargets = true);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// AddSequence is inlined into AddSequenceFromFile by the game, so its body is carried here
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

// src: PC_PDB_2019 0x141c0cf00
NiControllerSequence* NiControllerManager::AddSequenceFromFile(const NiStream& kStream, unsigned int uiIndex, const BSFixedString& kName)
{
    NiPointer<NiControllerSequence> spSequence;
    NiControllerSequence::CreateSequenceFromFile(kStream, uiIndex, spSequence);
    if (!spSequence)
        return 0;
    if (!spSequence->m_kAccumRootName)
        spSequence->m_kAccumRootName = m_pkTarget->GetName();
    if (AddSequence(spSequence, kName))
        return spSequence;
    return 0;
}
}   // namespace f4m_141c0cf00
