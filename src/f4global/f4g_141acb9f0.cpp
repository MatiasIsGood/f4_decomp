#include "f4_common.h"
#include <intrin.h>

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
inline void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p = 0) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pNew = other.pPtr;
        if (pPtr != pNew) {
            T* pOld = pPtr;
            pPtr = pNew;
            if (pNew) _InterlockedIncrement(&pNew->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

namespace {
class CategoryChangeCrossfade
{
public:
    long uiRefCount;
};
}
// `anonymous namespace'::CategoryChangeCrossfade::GetCurrentAttenuation (no bindable symbol)
unsigned short FUN_141ae4270(CategoryChangeCrossfade* pCrossfade);

struct NiPoint3 { float fX, fY, fZ; };
struct BSISoundCategory;
struct BSISoundOutputModel;
struct BSIAudioEffectChain;
class BSAudioDataSrcBase;
struct BSGameSoundMonitors { uint64_t uiUnknown0, uiUnknown1, uiUnknown2, uiUnknown3, uiUnknown4; };
struct BSGameSoundID { uint64_t uiUnknown0, uiUnknown1; };

class BSGameSound
{
public:
    virtual ~BSGameSound();
    BSGameSoundMonitors MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSGameSoundID File;
    BSGameSoundID QueuedMessages;
    BSAudioDataSrcBase* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    unsigned int uiSoundID;
};

struct CrossfadeEntry
{
    unsigned int Key;
    BSTSmartPointer<CategoryChangeCrossfade> Value;
    CrossfadeEntry* pNext;
};

// Stands in for BSTHashMap<unsigned int, BSTSmartPointer<CategoryChangeCrossfade>> (no shared header).
struct CrossfadeMap
{
    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    CrossfadeEntry* pTerminator;
    uint64_t uiUnknown18;
    CrossfadeEntry* pTable;

    bool GetAt(unsigned int uiKey, unsigned int uiHash, BSTSmartPointer<CategoryChangeCrossfade>& arValue) const
    {
        const CrossfadeEntry* pFound = 0;
        if (pTable) {
            const CrossfadeEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == uiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }
};
extern CrossfadeMap DAT_143841b28;

class BSAudioManager
{
public:
    bool CategoryAttenOverride(const BSGameSound& arSound, unsigned short& arusAttenuation);
};

// src: PC_PDB_2019 0x141acb9f0
bool BSAudioManager::CategoryAttenOverride(const BSGameSound& arSound, unsigned short& arusAttenuation)
{
    unsigned int uiSoundID = arSound.uiSoundID;
    BSTSmartPointer<CategoryChangeCrossfade> spCrossfade;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, uiSoundID, 0);
    if (DAT_143841b28.GetAt(uiSoundID, uiHash, spCrossfade)) {
        arusAttenuation = FUN_141ae4270(spCrossfade.pPtr);
        return true;
    }
    return false;
}
