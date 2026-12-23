// src/f4staging/f4blk_140410000_2_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stddef.h>

// @f4 0x140412d00
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140412d00 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (Shared/TESForms/World/TESObjectREFR.cpp)
class BGSSoundDescriptorForm
{
public:
    float GetMaxAudibleDistance() const;    // 0x1404bf060
};

class BSAudioManager
{
public:
    float GetListenerDistanceSq(const NiPoint3& position) const;    // 0x141accf70
};

namespace RefrAudioUtils
{
    // src: PDB 1.10.155 - the looping sound started on one reference
    class RefrLoopingSoundEntry
    {
    public:
        long uiRefCount;                        // 0x00 (intrusive reference count)
        const BGSSoundDescriptorForm* pSound;   // 0x08
        float MaxDistSq;                        // 0x10
        bool Active;                            // 0x14

        RefrLoopingSoundEntry(const BGSSoundDescriptorForm* apSound, float afMaxDistSq, bool abActive)
            : uiRefCount(0), pSound(apSound), MaxDistSq(afMaxDistSq), Active(abActive)
        {
        }

        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    };
}

// The map's value type: the smart pointer that keeps an entry alive while the map holds it.
struct RefrLoopingSoundEntryPtr
{
    RefrAudioUtils::RefrLoopingSoundEntry* pPtr;    // 0x00
};

// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>,BSTSmartPointer<RefrLoopingSoundEntry> >
// The key is the reference's handle, the value the entry's smart pointer, the chain link sits at 0x10.
struct RefrLoopingSoundTableEntry
{
    unsigned int iBits;             // 0x00 (BSPointerHandle<TESObjectREFR> key)
    unsigned int uiGap04;           // 0x04
    RefrLoopingSoundEntryPtr Value; // 0x08
    RefrLoopingSoundTableEntry* pNext;  // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout; the empty policy bases leave the gaps)
struct RefrLoopingSoundTable
{
    unsigned int uiGap00;                       // 0x00
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    RefrLoopingSoundTableEntry* pTerminator;    // 0x10
    unsigned __int64 uiGap18;                   // 0x18
    RefrLoopingSoundTableEntry* pTable;         // 0x20
};

struct NoOpPreviousValueFunctor
{
};

extern const float DAT_142c5a81c;                    // 1.1f
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;  // the null reference handle
extern BSSpinLock DAT_1459d7490;                     // RefrAudioUtils::RefrLoopLock
extern unsigned char DAT_1438cc980[];                // MemoryManager::Instance()'s buffer
extern unsigned int DAT_1438cce00;                   // MemoryManager::Instance()'s init fence
extern RefrLoopingSoundTable DAT_1436ea3f0;          // RefrAudioUtils::RefrLoopingSoundMap

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

// @f4-second-body 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && !(apObject->BSHandleRefObject::GetRefCount() & 0x3FF))
        return DAT_1438cce04;
    return CreateHandle(apObject);
}

void FUN_141b107a0(unsigned int& uiResult, unsigned int uiValue, unsigned int uiStart); // BSCRC32::GenerateCRC
const BGSSoundDescriptorForm* FUN_140416a70(const TESObjectREFR& arRef);               // GetSoundForBaseObj
bool FUN_1404bf080(const BGSSoundDescriptorForm* pSound);                             // BGSSoundDescriptorForm::GetIsLoop
BSAudioManager* FUN_141ac9a70();                                                      // BSAudioManager::QInstance
void FUN_140416b50(TESObjectREFR& arRef, unsigned short usMode);                      // StartLoopingSoundOnRefr
bool FUN_140422bd0(RefrLoopingSoundTable* pTable, RefrLoopingSoundTableEntry* pEntries, unsigned int uiHash,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& refKey,
                   const RefrLoopingSoundEntryPtr& spValue, NoOpPreviousValueFunctor& prevValue);  // SetAt
void FUN_14042dc60(RefrLoopingSoundTable* pTable);                                    // Rehash
void FUN_141b0f450(unsigned char* pBuffer, unsigned int* puiInitFence);               // MemoryManager::UpdateInitState
void FUN_141b0f2e0(unsigned char* pBuffer, void* pMemory, bool bAligned);             // MemoryManager::Deallocate

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
}

typedef RefrAudioUtils::RefrLoopingSoundEntry LoopEntry;
static_assert(sizeof(LoopEntry)==24, "loop size");
static_assert(offsetof(LoopEntry,uiRefCount)==0, "reference count");
static_assert(offsetof(LoopEntry,pSound)==8, "descriptor");
static_assert(offsetof(LoopEntry,MaxDistSq)==16, "distance");
static_assert(offsetof(LoopEntry,Active)==20, "active flag");
static_assert(sizeof(RefrLoopingSoundTableEntry)==24, "slot stride");
static_assert(offsetof(RefrLoopingSoundTableEntry,pNext)==16, "link");
static_assert(offsetof(RefrLoopingSoundTable,pTable)==32, "slots");
static_assert(offsetof(RefrLoopingSoundTable,uiSize)==4, "capacity");
static inline unsigned int HashLoopHandle(unsigned int bits)
{
    unsigned int hash;
    FUN_141b107a0(hash,bits,0);
    return hash;
}
// src: PC_PDB_2019 0x140412d00
// Starts the looping sound the reference's base object asks for and records it in the looping sound map.
void RefrAudioUtils::InitRefrLoopingSound(TESObjectREFR& arRef)
{
    DAT_1459d7490.Lock();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refHndl =
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(&arRef);

    // Q14: Keep the lookup key in its handle type and refresh it after retaining the entry.
    BSUntypedPointerHandle<21, 5> lookupKey = refHndl;
    const unsigned int aiCRC = HashLoopHandle(lookupKey.iBits);

    RefrLoopingSoundTableEntry* pExisting = nullptr;  // Q14: entry found by the walk, kept for the bytes (the PDB lists no such local)
    RefrLoopingSoundTableEntry* pTable = DAT_1436ea3f0.pTable;
    if (pTable != nullptr)
    {
        RefrLoopingSoundTableEntry* pEntry = &pTable[aiCRC & (DAT_1436ea3f0.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->iBits == lookupKey.iBits)
                {
                    pExisting = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                {
                    break;
                }
            } while (pEntry != DAT_1436ea3f0.pTerminator);
        }
    }

    if (pExisting == nullptr)
    {
        const BGSSoundDescriptorForm* pSound = FUN_140416a70(arRef);
        if (pSound != nullptr)
        {
            float fMaxAudibleDistance = pSound->GetMaxAudibleDistance() * DAT_142c5a81c;
            float fMaxDistSq = fMaxAudibleDistance * fMaxAudibleDistance;
            bool bActive = fMaxDistSq >= FUN_141ac9a70()->GetListenerDistanceSq(arRef.data.Location);

            if (FUN_1404bf080(pSound))
            {
                if (bActive)
                    FUN_140416b50(arRef, 0);

                RefrAudioUtils::RefrLoopingSoundEntry* pEntry = 
                    new RefrAudioUtils::RefrLoopingSoundEntry(pSound, fMaxDistSq, bActive);

                RefrLoopingSoundEntryPtr newEntry;
                newEntry.pPtr = pEntry;
                if (pEntry != nullptr)
                {
                    _InterlockedIncrement(&pEntry->uiRefCount);
                    lookupKey = refHndl;
                }

                const unsigned int insertHash = HashLoopHandle(lookupKey.iBits);
                NoOpPreviousValueFunctor prevValue;
                while (!FUN_140422bd0(&DAT_1436ea3f0, DAT_1436ea3f0.pTable, insertHash, refHndl, newEntry, prevValue))
                {
                    FUN_14042dc60(&DAT_1436ea3f0);
                }

                if (pEntry != nullptr && _InterlockedDecrement(&pEntry->uiRefCount) == 0)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
                }
            }
            else if (bActive)
            {
                FUN_140416b50(arRef, 0);
            }
        }
    }

    DAT_1459d7490.Unlock();
}
static_assert(offsetof(RefrLoopingSoundTableEntry, iBits) == 0, "RefrLoopingSoundTableEntry iBits");
static_assert(offsetof(RefrLoopingSoundTableEntry, Value) == 8, "RefrLoopingSoundTableEntry Value");
static_assert(offsetof(RefrLoopingSoundTable, pTerminator) == 16, "RefrLoopingSoundTable pTerminator");
static_assert(sizeof(RefrLoopingSoundEntryPtr) == 8, "RefrLoopingSoundEntryPtr size");

}   // namespace f4m_140412d00
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
