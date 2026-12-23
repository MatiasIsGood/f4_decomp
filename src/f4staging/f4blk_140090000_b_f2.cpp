// src/f4staging/f4blk_140090000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x14009b080
namespace f4m_14009b080 {
// src: PC_PDB_2019 0x14009b080
// A scale of one means the extra data is not needed; the constant lives in the game's data segment.
extern "C" float DAT_142c48d60;
extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c52908[];

struct BSIntrusiveRefCounted {
    void* refCount;
};

struct BSExtraData {
    void* volatile vftable;
    BSExtraData* volatile next;
    volatile unsigned short field10;
    volatile unsigned char type;
};

struct Deletable {
    virtual ~Deletable();
};

struct ExtraProjectedDecalData : BSExtraData {
    volatile float width;
    volatile float height;
};

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct BaseExtraList {
    void* FUN_140080530(unsigned char type);
    unsigned char pad[0x18];
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(unsigned char type);
    void FUN_140042fa0(void* extra);
    void SetProjectedDecalHeightScale(float afScale); // src: PC_PDB_2019 0x14009b080
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Keeps the lock pointer for the write-unlock after the extra has been removed.
struct LockHolder {
    explicit LockHolder(BSReadWriteLock* lock) : ptr(lock) {}
    void Lock() { ptr->LockForWrite(); }
    void Unlock() { if (ptr) ptr->UnlockWrite(); }
    BSReadWriteLock* ptr;
};

void FUN_141b0f450(void* allocator, unsigned int* state);

void ExtraDataList::SetProjectedDecalHeightScale(float afScale)
{
    BSExtraData* existing = GetByType(0xbe);
    if (existing) {
        ExtraProjectedDecalData* decal = static_cast<ExtraProjectedDecalData*>(existing);
        float defaultScale = DAT_142c48d60;
        decal->height = afScale;
        if (defaultScale != *(float*)&decal->width || defaultScale != afScale)
            return;
        LockHolder holder(&ExtraRWLock);
        holder.Lock();
        void* removed = ExtraData.FUN_140080530(existing->type);
        if (removed)
            delete static_cast<Deletable*>(removed);
        holder.Unlock();
    } else {
        if (afScale == DAT_142c48d60)
            return;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(0x20, 0, false);
        ExtraProjectedDecalData* decal = memory
            ? (static_cast<ExtraProjectedDecalData*>(memory)->next = nullptr,
               static_cast<ExtraProjectedDecalData*>(memory)->field10 = 0,
               static_cast<ExtraProjectedDecalData*>(memory)->type = 0xbe,
               static_cast<ExtraProjectedDecalData*>(memory)->vftable = &DAT_142c52908,
               static_cast<ExtraProjectedDecalData*>(memory)->height = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory)->width = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory))
            : nullptr;
        decal->height = afScale;
        FUN_140042fa0(decal);
    }
}
}   // namespace f4m_14009b080
