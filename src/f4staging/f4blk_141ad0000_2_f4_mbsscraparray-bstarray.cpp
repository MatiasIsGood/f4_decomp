// src/f4staging/f4blk_141ad0000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x141ad2990
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ad2990 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSResource
{
    struct FileID
    {
        unsigned int uiUnknown00;  // meaning unknown
        unsigned int uiUnknown04;  // meaning unknown
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

class BSAudioMonitor
{
public:
    class Request;
};

template<class T, unsigned int N> class BSTSmallArray;

template<>
class BSTSmallArray<BSAudioMonitor::Request, 3>
    : public BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >
{
};

class BSSoundMessage;
class SoundMessageList
{
    BSSoundMessage* uiUnknown00;  // meaning unknown
    BSSoundMessage* uiUnknown08;  // meaning unknown
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager>
class BSTSmartPointer
{
    T* pPtr;
};

class BSAudioDataSrcBase;
class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void Copy(BSGameSound* apSource, bool abCopyState);

    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    SoundMessageList QueuedMessages;
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    unsigned __int64 uiLastPositionSetTime;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    unsigned int uiSourceID;
};

class BSAudio
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

template <class T>
struct BSTListNode
{
    BSTListNode* uiUnknown00;  // meaning unknown
    BSTListNode* uiUnknown08;  // meaning unknown
    T uiUnknown10;            // meaning unknown
};

template <class T>
struct BSTListIterator
{
    explicit BSTListIterator(BSTListNode<T>* apNode) : uiUnknown00(apNode) {}
    BSTListIterator(const BSTListIterator& arOther) : uiUnknown00(arOther.uiUnknown00) {}
    BSTListIterator& operator=(const BSTListIterator& arOther)
    {
        if (this != &arOther)
            uiUnknown00 = arOther.uiUnknown00;
        return *this;
    }
    bool operator!=(BSTListIterator arOther) const { return uiUnknown00 != arOther.uiUnknown00; }
    T& operator*() const { return uiUnknown00->uiUnknown10; }
    BSTListIterator& operator++() { uiUnknown00 = uiUnknown00->uiUnknown00; return *this; }
    BSTListNode<T>* uiUnknown00;  // meaning unknown
};

class BSTListHeapAllocator
{
};

template <class T, class A>
class BSTList : public A
{
public:
    typedef BSTListIterator<T> iterator;
    bool AddFront(const T& arItem);

    iterator begin() const { return iterator(uiUnknown00 ? uiUnknown00->uiUnknown00 : 0); }
    iterator end() const { return iterator(uiUnknown00); }
    BSTListNode<T>* uiUnknown00;  // meaning unknown
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef H hash_policy_type;
    typedef A allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> >,8> > {};
template <class K, class V, class T> struct BSTHashMapTraits {};
template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<K,V,Table<K,V> >, public Table<K,V> {};

template<class T> class NiPointer;
class NiAVObject;
class SoundMessageStack;
class BSSoundInfo;
class BSMultisound;

class BSAudioManager
{
protected:
    BSGameSound* GetFromCache(unsigned __int64 auiSoundHash, unsigned int auiSourceID,
                              unsigned int auiAlternate, unsigned int auiFlagsToApply);

    class SyncedPlaybackManager
    {
        BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> SyncFamilies;
    };

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*, BSTDefaultScatterTable> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> MovingRefrMap;
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*, BSTDefaultScatterTable> OutputOverrideMap;
    BSTHashMap<const BSISoundOutputModel*, float, BSTDefaultScatterTable> OPMFrequencyOverrideMap;
    BSTHashMap<unsigned int, BSMultisound*, BSTDefaultScatterTable> MultisoundMap;
    BSTHashMap<const NiAVObject*, NiPoint3, BSTDefaultScatterTable> LocationOverrideMap;
    SyncedPlaybackManager SyncManager;
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiCount)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSSystemFileStreamer
{
    bool QEnabled();
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern BSSpinLock DAT_145b0d380;
extern BSAudio* DAT_145b0d210;
extern volatile long DAT_145b0d218;
extern BSResource::ID DAT_145b0d248;

enum MEM_CONTEXT {};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool, const char*, int)
        : uiUnknown00(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = aeContext;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = uiUnknown00; }

    MEM_CONTEXT uiUnknown00;  // meaning unknown
};

// src: PC_PDB_2019 0x141ad2990
BSGameSound* BSAudioManager::GetFromCache(unsigned __int64 auiSoundHash, unsigned int auiSourceID,
                                          unsigned int auiAlternate, unsigned int auiFlagsToApply)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    BSGameSound* result = 0;
    BSGameSound* selectedSound = 0;
    BSAutoLock<BSSpinLock> lock(DAT_145b0d380);

    BSTListIterator<BSGameSound*> iter = CachedSoundList.begin();
    BSScrapArray<BSGameSound*> FromSameSourceA(8);
    BSScrapArray<BSGameSound*> Alternates(4);

    while (iter != CachedSoundList.end())
    {
        BSGameSound* pcachedSound = *iter;
        // Q14: a separate const copy keeps the element in its own register for AddFront.
        BSGameSound* const soundToPromote = pcachedSound;
        if (auiSoundHash == ((static_cast<unsigned __int64>(pcachedSound->File.uiDir) << 32) | pcachedSound->File.uiUnknown00))
        {
            BSTListNode<BSGameSound*>* node = iter.uiUnknown00;
            node->uiUnknown08->uiUnknown00 = node->uiUnknown00;
            node->uiUnknown00->uiUnknown08 = node->uiUnknown08;
            node->uiUnknown08 = 0;
            node->uiUnknown00 = 0;
            MemoryManager::Instance().Deallocate(node, false);
            CachedSoundList.AddFront(soundToPromote);
            selectedSound = pcachedSound;
            iter = CachedSoundList.end();
        }
        else
        {
            if (!BSSystemFileStreamer::QEnabled())
            {
                if (auiSourceID && pcachedSound->uiSourceID == auiSourceID)
                {
                    const unsigned int index = FromSameSourceA.AddUninitialized(
                        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&FromSameSourceA), FromSameSourceA.capacity, sizeof(BSGameSound*));
                    if (index != unsigned(-1))
                        new (static_cast<BSGameSound**>(FromSameSourceA.QBuffer()) + index) BSGameSound*(pcachedSound);
                }
                if (auiAlternate && pcachedSound->uiSourceID == auiAlternate)
                {
                    const unsigned int index = Alternates.AddUninitialized(
                        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&Alternates), Alternates.capacity, sizeof(BSGameSound*));
                    if (index != unsigned(-1))
                        new (static_cast<BSGameSound**>(Alternates.QBuffer()) + index) BSGameSound*(pcachedSound);
                }
            }
            ++iter;
        }
    }

    if (!selectedSound)
    {
        if (FromSameSourceA.size)
        {
            const unsigned int index = BSRandom::UnsignedInt(FromSameSourceA.size);
            selectedSound = static_cast<BSGameSound**>(FromSameSourceA.QBuffer())[index];
        }
        else if (Alternates.size)
        {
            const unsigned int index = BSRandom::UnsignedInt(Alternates.size);
            selectedSound = static_cast<BSGameSound**>(Alternates.QBuffer())[index];
        }
    }
    if (selectedSound)
    {
        result = DAT_145b0d210->GetGameSound(DAT_145b0d248);
        result->uiSoundTypeFlags = auiFlagsToApply;
        result->Copy(selectedSound, false);
        const unsigned int soundID = _InterlockedIncrement(&DAT_145b0d218);
        result->uiStateFlags &= ~0x10u;
        result->uiSoundTypeFlags = auiFlagsToApply;
        result->uiSoundID = soundID;
    }
    return result;
}
}   // namespace f4m_141ad2990
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad2fa0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ad2fa0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern BSReadWriteLock DAT_145b0d480;

// src: PC_PDB_2019 (namespace and function name)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (class and member name; reasoned layout)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    void* QBuffer()
    {
        return (uiCapacityAndFlags & 0x80000000u) ? static_cast<void*>(ucInlineBuf) : pHeap;
    }

    unsigned int uiCapacityAndFlags;
    union {
        void* pHeap;
        char ucInlineBuf[0x18];
    };
};

// src: PC_PDB_2019 (template name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            T* pItems = static_cast<T*>(data);
            unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (struct name; reasoned layout)
struct BSSoundHandle {
    explicit BSSoundHandle(unsigned int auiSoundID)
        : uiSoundID(auiSoundID)
        , bAssumeSuccess(false)
        , ucState(0)
    {}

    unsigned int uiSoundID;
    bool bAssumeSuccess;
    uint8_t ucState;
};

// Reasoned small-array member inside BSISoundDescriptor::Resolution.
class ResolutionSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~ResolutionSmallArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (class and nested struct names; reasoned layout)
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    struct Resolution {
        char pad00[0x30];
        ResolutionSmallArray kSmallArray;
    };

    virtual ~BSISoundDescriptor();
    virtual void VirtualFunction01();
    virtual bool Resolve(BSScrapArray<Resolution>& arResolutions, ExtraResolutionData* apExtra) const;
};

// src: PC_PDB_2019 (class and member names; reasoned size)
class BSMultisound {
public:
    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BSMultisound(const BSScrapArray<BSISoundDescriptor::Resolution>& arResolutions, float afUnk, unsigned int auiFlags);
    unsigned int QMasterID() const;

    char pad00[0x20];
};

// src: PC_PDB_2019 (scatter-table trait types)
struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class KVStorage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class KVStorage, class HashPolicy, class Allocator, unsigned int GrowSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, KVStorage> entry_type;
};

// src: PC_PDB_2019 (template and member names)
template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::mapped_type& arValue, F& arPrevFunctor);
};

// src: PC_PDB_2019 (template and member names; reasoned layout)
template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename Traits::entry_type Entry;
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;

    void SetAtLocked(Key aKey, const Value& arValue, BSReadWriteLock* apLock)
    {
        Key kKey = aKey;
        BSAutoWriteLock kLock(apLock);
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        unsigned int uiSavedHash = uiHash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, uiSavedHash, kKey, arValue, kNoOp)) {
            Rehash();
        }
    }

    char pad00[0x20];
    Entry* pEntries;

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    unsigned int,
    BSMultisound*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSMultisound*, BSTScatterTableDefaultKVStorage>>,
    8> MultisoundTableTraits;

// src: PC_PDB_2019 (class and member names; reasoned layout)
class BSAudioManager {
public:
    bool GetMultisoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor* apDescriptor, float afUnk,
                             unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);

    char pad00[0x120];
    BSTScatterTableBase<MultisoundTableTraits> MultisoundMap;
};

// src: PC_PDB_2019 0x141ad2fa0
bool BSAudioManager::GetMultisoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor* apDescriptor, float afUnk,
                                         unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra)
{
    bool bResult = false;
    BSScrapArray<BSISoundDescriptor::Resolution> kResolutions;
    if (apDescriptor->Resolve(kResolutions, apExtra)) {
        BSMultisound* pMultisound = new BSMultisound(kResolutions, afUnk, auiFlags);
        unsigned int uiMasterID = pMultisound->QMasterID();
        bResult = true;
        arHandle = BSSoundHandle(uiMasterID);

        MultisoundMap.SetAtLocked(uiMasterID, pMultisound, &DAT_145b0d480);
    }
    return bResult;
}
}   // namespace f4m_141ad2fa0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
