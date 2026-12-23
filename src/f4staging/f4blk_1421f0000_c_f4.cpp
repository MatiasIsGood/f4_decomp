// src/f4staging/f4blk_1421f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421fc2f0
namespace f4m_1421fc2f0 {

namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    void NotifyAll();

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void NotifyLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421fc2f0
void Scaleform::GFx::LoadUpdateSync::NotifyLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    LoadFinished = true;
    WC.NotifyAll();
}
}   // namespace f4m_1421fc2f0
