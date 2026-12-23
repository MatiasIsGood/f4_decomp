// src/f4staging/f4blk_140cc0000_d_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140ccdfb0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140ccdfb0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ccdfb0
// src: PDB 1.10.155 (class and members)

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name, read through its placeholder.
extern const NiPoint3 DAT_145c08da0;

// src: PDB 1.10.155 (class BSActorPathingMessageQueue)
class BSActorPathingMessageQueue;

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member pPtr and the default constructor)
template <class T, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;  // 00
};

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: members and the default constructor)
    struct RangeInfo
    {
        RangeInfo()
            : LastTransLoc(DAT_145c08da0), LastRcvrLoc(DAT_145c08da0), spPathMessageQueue(), LastTransParent(0),
              LastRcvrParent(0), LastRange(FLT_MAX), fSignalLevel(0.0f), fNextCheckCountdown(0.0f), BestRange(FLT_MAX),
              BestSignalLevel(0.0f), BestInOuterRadius(false), IsSynced(false), bInOuterRadius(false),
              CurrentInteriorCanReceive(false)
        {
        }

        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    // src: PDB 1.10.155 (class template StaticObjectCache: members and the default constructor)
    template <class T, unsigned int Count>
    class StaticObjectCache
    {
    public:
        StaticObjectCache()
        {
            iOverflowCount = 0;
            memset(ObjectStatus, 0, sizeof(ObjectStatus));
        }

        static const unsigned int uiStatusBytesC;
        T ObjectCache[Count];                   // 00
        unsigned char ObjectStatus[Count / 8];  // 4000 for Count=256
        int iOverflowCount;                     // 4020 for Count=256
    };

    template <class T, unsigned int Count>
    const unsigned int StaticObjectCache<T, Count>::uiStatusBytesC = Count / 8;

    template class StaticObjectCache<RangeInfo, 256>;
}
}   // namespace f4m_140ccdfb0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
