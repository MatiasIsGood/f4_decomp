// src/f4staging/f4blk_142030000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14203c640
namespace f4m_14203c640 {
namespace Scaleform {

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
    virtual void Slot1();
    virtual bool CanAcquire();      // 0x10
    virtual void Acquire();         // 0x18
    virtual void CancelAcquire();   // 0x20
};

// src: PC_PDB_2019 0x14203c640
bool AcquireInterface_TryAcquireAll(AcquireInterface** pacquireList, unsigned int waitCount)
{
    unsigned int i = 0;
    for (; i < waitCount; i++)
    {
        if (!pacquireList[i]->CanAcquire())
            break;
    }
    if (i == waitCount)
    {
        for (i = 0; i < waitCount; i++)
            pacquireList[i]->Acquire();
        return true;
    }
    while (i > 0)
    {
        i--;
        pacquireList[i]->CancelAcquire();
    }
    return false;
}

}
}   // namespace f4m_14203c640

// @f4 0x14203c6f0
namespace f4m_14203c6f0 {
// src: PC_PDB_2019 0x14203c6f0
// Attempts to acquire the first ready Waitable in pwaitList and returns its index, or -1 if none.

namespace Scaleform
{
    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual void OnReserved();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
    };

    class Waitable
    {
    public:
        virtual ~Waitable();
        virtual void OnReserved();
        virtual AcquireInterface* GetAcquireInterface();
    };

    int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned int waitCount)
    {
        for (unsigned int i = 0; i < waitCount; ++i)
        {
            AcquireInterface* pi = pwaitList[i]->GetAcquireInterface();
            if (pi->CanAcquire())
            {
                pi->TryAcquire();
                return static_cast<int>(i);
            }
        }
        return -1;
    }
}
}   // namespace f4m_14203c6f0
