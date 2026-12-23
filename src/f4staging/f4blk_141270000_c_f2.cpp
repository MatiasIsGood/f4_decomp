// src/f4staging/f4blk_141270000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14127c7d0
namespace f4m_14127c7d0 {
// Private types (not in shared include/ yet, flagged Q5)

struct ManualCountdownTimer {  // src: PDB 1.10.155
    float TimeRemaining;
    float CountdownDuration;
    bool IsActive;
};

struct ThrottleMessageData {  // src: PDB 1.10.155
    BSFixedString MessageText;
    ManualCountdownTimer ThrottleTimer;
};

struct BSTObjectArenaPage {  // src: PDB 1.10.155
    char cBuffer[192];
    BSTObjectArenaPage* pNext;
};

struct BSTObjectArena_ThrottleMessageData {  // src: PDB 1.10.155
    BSTObjectArenaPage* pHead;
    BSTObjectArenaPage** ppTail;
    BSTObjectArenaPage* pCurr;
    BSTObjectArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct FlashLocationText {  // src: PDB 1.10.155
    void* __vftable;
    char _pad[0x108];  // base class fields up to ThrottleA offset
};

struct HUDLocationText : FlashLocationText {  // src: PDB 1.10.155
    BSTObjectArena_ThrottleMessageData ThrottleA;  // offset 0x110
};

// Callees

void FUN_141b41e60(BSFixedString* thisptr);  // BSFixedString::~BSFixedString, src: PDB 1.10.155
void FUN_140b349b0(FlashLocationText* thisptr);  // FlashLocationText::UpdateDisplayObject, src: PDB 1.10.155

extern float DAT_145b5b6d4;  // appTimer.fRealTimeDelta

// The target function

void HUDLocationText_UpdateDisplayObject(HUDLocationText* thisptr)  // src: PDB 1.10.155
{
    void** vftable = *(void***)thisptr;

    if (((bool(__fastcall*)(FlashLocationText*))vftable[7])(thisptr))
    {
        BSTObjectArena_ThrottleMessageData* pArena = &thisptr->ThrottleA;
        BSTObjectArenaPage* pHead = pArena->pHead;
        unsigned int size = pArena->Size;
        char* pCurrHeadPos = pArena->pCurrHeadPos;
        char* pNextLimit = (char*)&pHead->pNext;

        while (size != 0)
        {
            --size;
            float v7 = *(float*)(pCurrHeadPos + 8) - DAT_145b5b6d4;
            *(float*)(pCurrHeadPos + 8) = v7;
            if (v7 < 0.0f)
            {
                *(int*)(pCurrHeadPos + 8) = 0;
            }
            pCurrHeadPos += 24;
            if (pCurrHeadPos >= pNextLimit)
            {
                pHead = pHead->pNext;
                if (pHead != nullptr)
                {
                    pCurrHeadPos = (char*)pHead;
                    pNextLimit = (char*)&pHead->pNext;
                }
            }
        }

        while (thisptr->ThrottleA.Size != 0)
        {
            char* entry = thisptr->ThrottleA.pCurrHeadPos;
            if (entry[16] == 0)
                break;
            if (*(float*)(entry + 8) != 0.0f)
                break;
            FUN_141b41e60((BSFixedString*)pArena->pCurrHeadPos);
            pHead = pArena->pHead;
            pArena->pCurrHeadPos += 24;
            char** ppNext = (char**)&pHead->pNext;
            if (pArena->pCurrHeadPos >= (char*)&pHead->pNext)
            {
                char* v11 = *ppNext;
                if (pHead == pArena->pCurr)
                {
                    pArena->pCurrAddPos = nullptr;
                    pArena->pCurrHeadPos = nullptr;
                    pArena->ppTail = &pArena->pHead;
                    pArena->pCurr = nullptr;
                }
                else
                {
                    pArena->pCurrHeadPos = v11;
                }
                *ppNext = pArena->pAvail->cBuffer;
                pHead = pArena->pHead;
                pArena->pHead = (BSTObjectArenaPage*)v11;
                pArena->pAvail = pHead;
            }
            --pArena->Size;
        }
    }
    FUN_140b349b0(thisptr);
}
}   // namespace f4m_14127c7d0
