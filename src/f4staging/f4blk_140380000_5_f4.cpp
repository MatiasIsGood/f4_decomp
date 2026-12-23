// src/f4staging/f4blk_140380000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140385570
namespace f4m_140385570 {
// src: PC_PDB_2019 0x140385570

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSLocationRefType;
class TESFile;

class TESForm {
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
};

class BSExtraData {
public:
    char unk00[0x18];
    char unk18[0x08];
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void* unk00;
    void* unk08;
};

struct ExtraDataList {
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

struct LocRefFunctor {
    TESForm** ppForm;
    bool* pStop;
    unsigned int* pTargetID;
};

extern "C" void FUN_140384980(void* unk18, LocRefFunctor* functor);

class TESObjectREFR {
public:
    char unk00[0x100];
    ExtraDataList* extraList;

    BGSLocationRefType* GetBaseLocationRefType() const;
    void ForEachLocRefType(LocRefFunctor* functor);
};

void TESObjectREFR::ForEachLocRefType(LocRefFunctor* functor) {
    BGSLocationRefType* type = GetBaseLocationRefType();
    if (type) {
        unsigned int id = static_cast<unsigned int>(reinterpret_cast<unsigned long long>(type));
        TESFile* file = (*functor->ppForm)->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        *functor->pStop = (id != *functor->pTargetID);
        if (!*functor->pStop) {
            return;
        }
    }

    ExtraDataList* extra = extraList;
    BSExtraData* data;
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
        data = extra->list.GetExtraData(0x8b);
    }
    if (data) {
        FUN_140384980(data->unk18, functor);
    }
}
}   // namespace f4m_140385570
