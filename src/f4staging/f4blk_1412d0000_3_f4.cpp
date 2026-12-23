// src/f4staging/f4blk_1412d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"

// @f4 0x1412d36d0
namespace f4m_1412d36d0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

namespace BSScript {
class Object;
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
namespace Internal {
class AnimationEventCallback;
}
}

// src: PC_PDB_2019 (BSTScatterTableEntry<BSScript::Object*, BSTSmartPointer<AnimationEventCallback>, BSTScatterTableDefaultKVStorage>:
// key, value, then the next slot of its chain)
struct CallbackEntry {
    BSScript::Object* pKey;                                                         // 0x00
    BSTSmartPointer<GameScript::Internal::AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> spValue;  // 0x08
    CallbackEntry* pNext;                                                           // 0x10
};

// the entry's scatter-table destruction (in the map as the entry's scalar deleting destructor; called with flags 0)
void* FUN_1412d0f40(CallbackEntry* apEntry, unsigned int auiFlags);

namespace GameScript {
namespace Internal {

// src: PC_PDB_2019 (GameScript::Internal::CallbackList, 88 bytes)
class CallbackList {
public:
    void RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);

    unsigned int uiRefCount;        // 0x00 BSIntrusiveRefCounted
    unsigned int uiSenderFormID;    // 0x04
    BSFixedString sEventName;       // 0x08
    char kLatentCallbacks[0x18];    // 0x10 BSTArray<BSTSmartPointer<LatentAnimationCallback>> (not used here)
    // 0x28 kEventCallbacks: BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback>, BSTDefaultScatterTable>;
    // its scatter table starts at 0x30
    unsigned __int64 uiPad28;
    unsigned int uiPad30;
    unsigned int uiCapacity;        // 0x34
    unsigned int uiFree;            // 0x38
    unsigned int uiPad3c;
    CallbackEntry* pSentinel;       // 0x40
    unsigned __int64 uiPad48;
    CallbackEntry* pEntries;        // 0x50
};

// src: PC_PDB_2019 0x1412d36d0
// The map's remove-by-key inlined: one exit, the loop stops once the entry is removed.
void CallbackList::RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    MemoryContextScope Context(0x12);
    BSScript::Object* pKey = apTargetObj.pPtr;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pKey), 0);
    bool bRemoved = false;
    if (pEntries) {
        CallbackEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry->pNext) {
            CallbackEntry* pPrev = 0;
            do {
                if (pEntry->pKey == pKey) {
                    bRemoved = true;
                    CallbackEntry* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        FUN_1412d0f40(pEntry, 0);
                    } else {
                        FUN_1412d0f40(pEntry, 0);
                        memcpy_s(pEntry, sizeof(CallbackEntry), pNext, sizeof(CallbackEntry));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
}
}
}
}   // namespace f4m_1412d36d0
