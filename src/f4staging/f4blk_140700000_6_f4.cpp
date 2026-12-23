// src/f4staging/f4blk_140700000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140706730
namespace f4m_140706730 {
class BGSLoadGameBuffer_140707660;
class IProcedureTreeExecState_140707660;

void FUN_141b41ca0(void* apString) throw();

void FUN_141b41e60(void* apString) throw();

void FUN_140d06d40(void* apBuffer, void* apString) throw();

void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_140707660
{
public:
    BSFixedString_140707660() { FUN_141b41ca0(this); }
    ~BSFixedString_140707660() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_140707660
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_140707660
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_140707660* Create() const throw();
};

struct FactoryEntry_140707660
{
    BSFixedString_140707660 key;
    IBSTCreator_140707660* value;
    FactoryEntry_140707660* next;
};

class BSTFactoryManager_140707660
{
public:
    const FactoryEntry_140707660* FindEntry(const BSFixedString_140707660& arKey) const
    {
        unsigned int uiHash;
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_140707660* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry_140707660* m_pSentinel;
    char m_Entries[0x1800];
    FactoryEntry_140707660* m_pTable;
};

BSTFactoryManager_140707660& FUN_1406bf130() throw();

struct ChildInfo_140707660
{
    unsigned int iIndex;
    uint8_t pad4[0x4];
    IProcedureTreeExecState_140707660* pExecState;

    void FUN_140706730(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData);
};

void ChildInfo_140707660::FUN_140706730(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData)
{
    BSFixedString_140707660 string;
    FUN_140d06d40(apLoadGameBuffer, &string);
    IProcedureTreeExecState_140707660* pState = 0;
    const FactoryEntry_140707660* pEntry = FUN_1406bf130().FindEntry(string);
    if (pEntry)
    {
        IBSTCreator_140707660* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    pExecState = pState;
    if (pState)
        pState->LoadGame(apLoadGameBuffer, apCustomData);
}
}   // namespace f4m_140706730
