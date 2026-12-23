// src/f4staging/f4blk_1405d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405dcf60
namespace f4m_1405dcf60 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class TESObjectREFR;

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t aiAliasID) const;
private:
    BSPointerHandle<TESObjectREFR> DoGetAliasedRef(uint32_t aiAliasID) const;
public:
    char pad0[0xd0];
    mutable BSReadWriteLock kAliasLock;
};

// src: PC_PDB_2019 0x1405dcf60
BSPointerHandle<TESObjectREFR> TESQuest::GetAliasedRef(uint32_t aiAliasID) const
{
    BSAutoReadLock kLock(&kAliasLock);
    return DoGetAliasedRef(aiAliasID);
}
}   // namespace f4m_1405dcf60
