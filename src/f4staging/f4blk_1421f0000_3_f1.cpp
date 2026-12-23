// src/f4staging/f4blk_1421f0000_3_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421f3dc0
namespace f4m_1421f3dc0 {
struct RefCounted;

struct BindSync
{
    uint8_t pad0[0x10];
    uint8_t Mutex;
    uint8_t pad11[0x27];
    uint8_t Condition;
    uint8_t pad39[0x7];
    bool Finished;
};

struct BindTaskData
{
    uint8_t pad0[0xe0];
    uint32_t BindState;
    uint8_t pade4[0x4];
    RefCounted* pBindSync;
};

struct Table
{
    uint8_t pad0[0x8];
    uint64_t SizeMask;
};

struct TempBindData
{
    Table* pTable;
};

struct Heap
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void* Free(void*);
};

struct MovieBindProcess
{
    uint8_t pad0[0x30];
    void* pImagePacker;
    BindTaskData* volatile pBindData;
    uint8_t pad38[0x18];
    TempBindData* __restrict pTempBindData;

    void FUN_1421f3dc0();
    MovieBindProcess& operator=(const MovieBindProcess& rhs_) { pImagePacker = rhs_.pImagePacker; pTempBindData = rhs_.pTempBindData; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad38, rhs_.pad38, sizeof(pad38)); return *this; }
};

extern Heap* DAT_146577eb0;
extern char DAT_142eca480[];

void* FUN_14203f5b0(void*);
void* FUN_14203fc30(void*);
void* FUN_142040300(void*);
void FUN_14210ebf0(RefCounted*);
extern "C" void FUN_14210ec90(void*);
void* FUN_14210ecb0(void*);
void FUN_14212b0f0(MovieBindProcess*);
void* FUN_1421fddf0(void*, uint32_t);

void MovieBindProcess::FUN_1421f3dc0()
{
    RefCounted* pBindSync = reinterpret_cast<RefCounted*>(pBindData);
    auto t1 = (void**)this;
    (t1)[0] = (void*)&DAT_142eca480;
    if (pBindSync != 0)
    {
        pBindSync = (RefCounted*)(reinterpret_cast<BindTaskData*>(pBindSync)->pBindSync);
        if (pBindSync != 0)
            FUN_14210ebf0(pBindSync);
    }

    union { BindTaskData* bindData; unsigned char pad_1[24]; }; bindData = pBindData;
    if (bindData != 0)
    {
        if (((&bindData->BindState)[0] & 0xf) == 1)
            FUN_1421fddf0(pBindData, 3);

        BindTaskData* oldBindData = pBindData;
        if (oldBindData != 0)
            FUN_14210ec90(oldBindData);
        pBindData = 0;
    }

    TempBindData* tempBindData = pTempBindData;
    if (tempBindData != 0)
    {
        Table* pTable = (&tempBindData->pTable)[0];
        if (pTable != 0)
        {
            const uint64_t sizeMask = pTable->SizeMask;
            for (uint64_t index = 0; index <= sizeMask; ++index)
            {
                int64_t& next = *reinterpret_cast<int64_t*>(
                    index * 0x18 + reinterpret_cast<uintptr_t>(tempBindData->pTable) + 0x10);
                if (next != -2)
                    next = -2;
            }

            DAT_146577eb0->Free(tempBindData->pTable);
            tempBindData->pTable = 0;
        }
        DAT_146577eb0->Free(tempBindData);
    }

    void* imagePacker = pImagePacker;
    if (imagePacker != 0)
        FUN_14210ecb0(imagePacker);
    pImagePacker = 0;

    if (pBindSync != 0)
    {
        BindSync* sync = reinterpret_cast<BindSync*>(pBindSync);
        FUN_14203f5b0(&sync->Mutex);
        sync->Finished = true;
        FUN_14203fc30(&sync->Condition);
        FUN_142040300(&sync->Mutex);
        FUN_14210ec90(pBindSync);
    }

    BindTaskData* remainingBindData = pBindData;
    if (remainingBindData != 0)
        FUN_14210ec90(remainingBindData);

    void* remainingImagePacker = pImagePacker;
    if (remainingImagePacker != 0)
        FUN_14210ecb0(remainingImagePacker);

    FUN_14212b0f0(this);
}
}   // namespace f4m_1421f3dc0
