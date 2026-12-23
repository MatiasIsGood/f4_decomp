// src/f4staging/f4blk_141ac0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141ac9450
namespace f4m_141ac9450 {
// BSAudio/BSAudioManager.cpp
// src: PC_PDB_2019 0x141ac9450

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);

    void* unk08;                          // 0x08: BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 vBeamEnd;                    // 0x30
    NiPoint3 BackupPosition;              // 0x3c
    void* unk48;                          // 0x48: BSResource::ID File
    void* unk50;
    void* unk58;                          // 0x58: SoundMessageList QueuedMessages
    void* unk60;
    void* spSource;                       // 0x68
    const void* pCategory;                // 0x70
    const void* pOutputModel;             // 0x78
    const void* pEffectChain;             // 0x80
    unsigned __int64 uiLastPositionSetTime;   // 0x88
    unsigned int uiSoundID;               // 0x90
    unsigned int uiSoundTypeFlags;        // 0x94
    unsigned int uiStateFlags;            // 0x98
    unsigned int uiSourceID;              // 0x9c
    unsigned int uiAlternateID;           // 0xa0
    float fCurrentVolume;                 // 0xa4
    float fDistanceToListener;            // 0xa8
    float fInitialFrequencyMult;          // 0xac
    float fCurrentFreqModifier;           // 0xb0
    unsigned short usStaticAttenuation;   // 0xb4
    unsigned short usSystemAttenuation;   // 0xb6
    unsigned short usDistanceAttenuation; // 0xb8
    unsigned short usFaderAttenuation;    // 0xba
    unsigned char ucFreqBase;             // 0xbc
    unsigned char ucFreqVariance;         // 0xbd
    unsigned char ucPriority;             // 0xbe
    unsigned char ucMaxDistCoeff;         // 0xbf
    unsigned char ucReverbIndex;          // 0xc0
};

template <unsigned int T>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<8>
{
public:
    unsigned int m_uiCapacity;            // 0x00: high bit marks inline storage
    union                                 // 0x08
    {
        void* m_pvHeapData;
        unsigned char m_aucBuffer[8];
    };
};

template <class T, class T1>
class BSTArray;

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    // Q14: pointer-wrapper iterator matches the original register allocation (it in rbx, sound ID in esi, manager in rdi).
    struct iterator
    {
        T* p;
        iterator(T* apPtr) : p(apPtr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& arOther) const { return p != arOther.p; }
    };

    T* QBuffer()
    {
        return (m_uiCapacity & 0x80000000) ? (T*)m_aucBuffer : (T*)m_pvHeapData;
    }

    bool empty() const { return size == 0; }

    iterator begin() { return iterator(empty() ? nullptr : QBuffer()); }
    iterator end() { return iterator(empty() ? nullptr : QBuffer() + size); }
};

// Closure of the GetSyncFamily search lambda passed to SyncFamilies.ForEach (0x141ad7260).
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSTSmallArray<unsigned int, 2>** ppFamily;   // 0x00
    unsigned int uiSoundID;                      // 0x08

    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const;
};

template <class T, class T1>
class BSTArray : public T1, public BSTArrayBase
{
public:
    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc);
};

class BSAudioManager;

extern BSAudioManager* DAT_145b0d208;   // BSAudioManager* _tManagerInstanceS

class BSAudioManager
{
public:
    static BSAudioManager* GetInstance() { return DAT_145b0d208; }

    struct ActiveSoundEntry
    {
        unsigned int uiSoundID;           // 0x00
        BSGameSound* pSound;              // 0x08
        ActiveSoundEntry* pNext;          // 0x10
    };

    struct ActiveSoundMap
    {
        unsigned int m_uiSize;            // 0x30
        unsigned int m_uiBucketCount;     // 0x34
        ActiveSoundEntry* unk38;
        ActiveSoundEntry* m_pEndEntry;    // 0x40: sentinel terminating each chain
        void* unk48;
        ActiveSoundEntry* m_pBuckets;     // 0x50

        ActiveSoundEntry* Find(unsigned int uiCRC, unsigned int auiSoundID) const
        {
            ActiveSoundEntry* pResult = nullptr;

            if (m_pBuckets)
            {
                ActiveSoundEntry* pEntry = &m_pBuckets[uiCRC & (m_uiBucketCount - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->uiSoundID == auiSoundID)
                        {
                            pResult = pEntry;
                            break;
                        }

                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != m_pEndEntry);
                }
            }

            return pResult;
        }
    };

    class SyncedPlaybackManager
    {
    public:
        bool HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory);

    private:
        typedef BSTSmallArray<unsigned int, 2> SyncFamily;

        SyncFamily* GetSyncFamily(unsigned int auiSoundID)
        {
            SyncFamily* pFamily = nullptr;
            lambda_5c0da07845efcd8ae3b243489e475e74 kFind = { &pFamily, auiSoundID };
            SyncFamilies.ForEach(kFind);
            return pFamily;
        }

        BSGameSound* GetSoundForID(unsigned int auiSoundID)
        {
            BSAudioManager* pManager = BSAudioManager::GetInstance();
            BSGameSound* pSound = nullptr;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, auiSoundID, 0);

            BSAudioManager::ActiveSoundEntry* pEntry = pManager->m_SoundTable.Find(uiCRC, auiSoundID);
            if (pEntry)
                pSound = pEntry->pSound;

            return pSound;
        }

        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;   // 0x00
    };

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    ActiveSoundMap m_SoundTable;          // 0x30
};

bool BSAudioManager::SyncedPlaybackManager::HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory)
{
    // Q14: __restrict lets pFamily share home slot 0 ([rsp+0x60]) with uiCRC across the dereference *it.
    SyncFamily* __restrict pFamily = GetSyncFamily(arSound.uiSoundID);
    if (pFamily)
    {
        SyncFamily::iterator it = pFamily->begin();
        SyncFamily::iterator itEnd = pFamily->end();
        // Q14: explicit empty/non-empty returns keep the two separate return-true epilogues (+0x135 and +0x159).
        if (it != itEnd)
        {
            do
            {
                BSGameSound* pSound = GetSoundForID(*it);
                if (abPausing)
                    pSound->Pause(abFromCategory);
                else
                    pSound->UnPause(abFromCategory);
                ++it;
            } while (it != itEnd);
            return true;
        }
        return true;
    }

    return false;
}
}   // namespace f4m_141ac9450

// @f4 0x141ac95d0
namespace f4m_141ac95d0 {
template <class T, unsigned int N>
class BSTSmallArray {
public:
    uint32_t uiCapacity;
    union {
        T* pHeap;
        T kLocal[N];
    };
    uint32_t uiSize;

    T* QData() { return (uiCapacity & 0x80000000) ? kLocal : pHeap; }
    T& operator[](unsigned int i) { return QData()[i]; }
};

typedef BSTSmallArray<unsigned int, 2> SyncFamily;

class BSGameSound;

struct FindFamilyFunctor {
    SyncFamily** ppFamily;
    unsigned int uiSoundID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool FUN_141ad7260(FindFamilyFunctor& arFunctor);
};

class BSGameSound {
public:
    void FUN_141aef520(BSGameSound* apBoss);
    void* vtbl00;
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    unsigned int uiSoundID;
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        bool HandleStop(BSGameSound& arSound);
    private:
        bool PromoteNextBoss(SyncFamily& arFamily, BSGameSound& arSound);
        BSGameSound* GetSoundForID(unsigned int auiID);
        SyncFamily* FindFamily(unsigned int auiID) {
            SyncFamily* pFamily = 0;
            FindFamilyFunctor kFunctor = { &pFamily, auiID };
            SyncFamilies.FUN_141ad7260(kFunctor);
            return pFamily;
        }
        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;
    };
};

// src: PC_PDB_2019 0x141ac95d0
bool BSAudioManager::SyncedPlaybackManager::HandleStop(BSGameSound& arSound) {
    unsigned int uiID = arSound.uiSoundID;
    SyncFamily* pFamily = FindFamily(uiID);
    bool bResult = false;
    if (pFamily) {
        int iIndex = -1;
        for (unsigned int i = 0; i < pFamily->uiSize && iIndex == -1; ++i) {
            if ((*pFamily)[i] == uiID)
                iIndex = i;
        }
        bool bFailed = false;
        if (iIndex == 0)
            bFailed = !PromoteNextBoss(*pFamily, arSound);
        if (!bFailed) {
            arSound.FUN_141aef520(GetSoundForID((*pFamily)[0]));
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141ac95d0

// @f4 0x141ac9a70
namespace f4m_141ac9a70 {
extern void* DAT_145b0d208;

void* FUN_141ac9a70()
{
    return DAT_145b0d208;
}
}   // namespace f4m_141ac9a70

// @f4 0x141ac9a80
namespace f4m_141ac9a80 {
extern void* DAT_145b0d210;

void* FUN_141ac9a80()
{
    return DAT_145b0d210;
}
}   // namespace f4m_141ac9a80

// @f4 0x141ac9a90
namespace f4m_141ac9a90 {
extern void* DAT_145b0d208;
extern void* DAT_145b0d210;

bool FUN_141ac9a90()
{
    if (DAT_145b0d208 != 0) {
        if (DAT_145b0d210 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141ac9a90
