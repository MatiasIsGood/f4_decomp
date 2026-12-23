// src/f4staging/f4blk_141cc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x141cce200
namespace f4m_141cce200 {
class NiCullingProcess;
class NiVisibleArray;
class NiCamera;
class NiAccumulator;
class NiNode;
class NiCollisionObject;
class BSPortalGraphEntry;
class BSCompoundFrustum;

// The engine's view frustum: six planes, then the orthographic flag.
class NiFrustum
{
public:
    float m_fLeft;    // 0x00
    float m_fRight;   // 0x04
    float m_fTop;     // 0x08
    float m_fBottom;  // 0x0C
    float m_fNear;    // 0x10
    float m_fFar;     // 0x14
    bool m_bOrtho;    // 0x18
};

// The planes a culling process tests bounds against.
class NiFrustumPlanes
{
public:
    float m_aafPlanes[6][4];           // 0x00
    unsigned int m_uiActivePlanes;     // 0x60
    unsigned int m_uiBasePlaneStates;  // 0x64
    unsigned char m_ucPad[8];          // 0x68

    NiFrustumPlanes& operator=(const NiFrustumPlanes& akOther);
};

class NiTransform
{
public:
    float m_aafRotate[3][4];  // 0x00
    NiPoint3 m_kTranslate;    // 0x30
    float m_fScale;           // 0x3C
};

class NiBound
{
public:
    NiPoint3 m_kCenter;  // 0x00
    float m_fRadius;     // 0x0C
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = apObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        return operator=(arOther.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

// The scene object the camera culls.
class NiAVObject
{
public:
    virtual void unk00();

    void Cull(NiCullingProcess& akCuller);

    unsigned __int64 unk08;                             // 0x08
    unsigned __int64 unk10;                             // 0x10
    unsigned __int64 unk18;                             // 0x18
    unsigned __int64 unk20;                             // 0x20
    NiNode* m_pkParent;                                 // 0x28
    NiTransform m_kLocal;                               // 0x30
    NiTransform m_kWorld;                               // 0x70
    NiBound m_kWorldBound;                              // 0xB0
    NiTransform m_kPreviousWorld;                       // 0xC0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    unsigned __int64 m_uFlags;                          // 0x108
    unsigned __int64 uiUserData;                        // 0x110
    float fFadeAmount;                                  // 0x118
    unsigned char eMultType;                            // 0x11C
    unsigned char cMeshLODFadingLevel;                  // 0x11D
    unsigned char ucCurrentMeshLODLevel;                // 0x11E
    unsigned char ucPreviousMeshLODLevel;               // 0x11F
};

class NiCamera : public NiAVObject
{
public:
    float m_aafWorldToCam[16];  // 0x120
    NiFrustum m_kViewFrustum;   // 0x160
};

// A refcounted accumulator that receives the visible set.
class NiAccumulator : public NiRefObject
{
public:
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();

    virtual void StartAccumulating(const NiCamera* apCamera);  // slot 0x28
};

// The culling state shared by every culling process.
class NiCullingProcess
{
public:
    virtual void Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet);

    void SetFrustum(const NiFrustum& akFrustum);

    bool useVirtualAppend;              // 0x08
    NiVisibleArray* visibleSet;         // 0x10
    NiCamera* camera;                   // 0x18
    NiFrustum frustum;                  // 0x20
    NiFrustumPlanes planes;             // 0x3C
    NiFrustumPlanes customCullPlanes;   // 0xAC
    bool cameraRelatedUpdates;          // 0x11C
    bool updateAccumulateFlag;          // 0x11D
    bool ignorePreprocess;              // 0x11E
    bool bCustomCullPlanes;             // 0x11F
};

// Room sharing and portal state the culling process adds to the base class.
struct BSTHashMapStorage
{
    unsigned char m_auData[0x30];
};

class BSCullingProcess : public NiCullingProcess
{
public:
    virtual void Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet);

    BSTHashMapStorage roomSharedMap;        // 0x120
    BSPortalGraphEntry* pPortalGraphEntry;  // 0x150
    int kCullMode;                          // 0x158
    int eTypeStackA[10];                    // 0x15C
    unsigned int iCTStackIndex;             // 0x184
    BSCompoundFrustum* pCompoundFrustum;    // 0x188
    NiPointer<NiAccumulator> spAccumulator; // 0x190
    bool bRecurseToGeometry;                // 0x198
};

// src: PC_PDB_2019 0x141cce200
void BSCullingProcess::Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet)
{
    if (!apCamera)
        return;
    if (!apScene)
        return;

    camera = const_cast<NiCamera*>(apCamera);
    SetFrustum(apCamera->m_kViewFrustum);

    if (bCustomCullPlanes)
        planes = customCullPlanes;

    NiVisibleArray* pkSavedVisibleSet = 0;
    if (apVisibleSet)
    {
        pkSavedVisibleSet = visibleSet;
        visibleSet = apVisibleSet;
    }

    NiPointer<NiAccumulator> spLocalAccumulator;
    if (!visibleSet)
    {
        if (spAccumulator)
        {
            spLocalAccumulator = spAccumulator;
            spLocalAccumulator->StartAccumulating(apCamera);
        }
    }

    apScene->Cull(*this);

    if (apVisibleSet)
        visibleSet = pkSavedVisibleSet;
}
}   // namespace f4m_141cce200

// @f4 0x141cce5c0
namespace f4m_141cce5c0 {
// BSCullingProcess::AddShared (0x141cce5c0): marks an object as shared between rooms; true if it was not marked yet.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class NiAVObject;

class BSCullingProcess
{
public:
    bool AddShared(NiAVObject* apObject);

    char cPad000[0x120];
    BSTHashMap<NiAVObject*, bool> kRoomSharedMap;   // 120 (table at 128)
};

// src: PC_PDB_2019 0x141cce5c0
bool BSCullingProcess::AddShared(NiAVObject* apObject)
{
    MemoryContextScope kContext(0x18);
    const bool bShared = kRoomSharedMap.QContainsKey(apObject);
    if (!bShared)
        kRoomSharedMap.SetAt(apObject, true);
    return !bShared;
}
}   // namespace f4m_141cce5c0
