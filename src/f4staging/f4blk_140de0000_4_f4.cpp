// src/f4staging/f4blk_140de0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140de4c80
namespace f4m_140de4c80 {
extern __declspec(thread) void* DAT_146a8c8d8;   // thread-local pathing scrap-maps context

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R> class BSTSmartPointer
{
public:
    T* pObject;
};

template <class K, class V> struct BSTTuple
{
    K first;
    V second;
};

template <class T, class A> class BSTArray
{
public:
    ~BSTArray();
    void Clear(bool deallocate);

    A allocator;                // 0x00
    BSTArrayBase base;          // 0x18
};

class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

void FUN_141b10fc0(BSTArrayBase* base);

typedef BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> SolutionArray;

template <>
inline BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(&base);
}

struct PathingStreamScrapMaps
{
    BSTArray<BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> requests;   // 0x00
    SolutionArray solutions;                                                                                                                     // 0x20
    BSTArray<BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> idleResults;   // 0x40
};

struct PathingStreamLoadGameScrapMaps : PathingStreamScrapMaps
{
    ~PathingStreamLoadGameScrapMaps();
};

// src: PC_PDB_2019 0x140de4c80
PathingStreamLoadGameScrapMaps::~PathingStreamLoadGameScrapMaps()
{
    DAT_146a8c8d8 = 0;
}
}   // namespace f4m_140de4c80

// @f4 0x140de4ce0
namespace f4m_140de4ce0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern __declspec(thread) void* DAT_146a8c8d8;   // thread-local pathing scrap-maps context

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R> class BSTSmartPointer
{
public:
    T* pObject;
};

template <class K, class V> struct BSTTuple
{
    K first;
    V second;
};

template <class T, class A> class BSTArray
{
public:
    ~BSTArray();
    void Clear(bool deallocate);

    A allocator;                // 0x00
    BSTArrayBase base;          // 0x18
};

class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

void FUN_141b10fc0(BSTArrayBase* base);

typedef BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> SolutionArray;

template <>
inline BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(&base);
}

struct PathingStreamScrapMaps
{
    BSTArray<BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> requests;   // 0x00
    SolutionArray solutions;                                                                                                                     // 0x20
    BSTArray<BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >, BSScrapArrayAllocator> idleResults;   // 0x40
};

struct PathingStreamLoadGameScrapMaps_140de4ce0 : PathingStreamScrapMaps
{
    ~PathingStreamLoadGameScrapMaps_140de4ce0();
};

// src: PC_PDB_2019 0x140de4ce0
PathingStreamLoadGameScrapMaps_140de4ce0::~PathingStreamLoadGameScrapMaps_140de4ce0()
{
    DAT_146a8c8d8 = 0;
}
}   // namespace f4m_140de4ce0

// @f4 0x140de4d40
namespace f4m_140de4d40 {
struct PathingStreamScrapMaps;

// The scrap maps active on this thread.
extern __declspec(thread) PathingStreamScrapMaps* DAT_146a8c8d8;

namespace FUN_141b10fc0
{
    // Element count part of a BSTArray (its base-class destructor lives here).
    struct ArrayCount
    {
        ~ArrayCount();
        uint32_t uiSize;
    };
}

namespace FUN_140de33c0
{
    // BSTArray<BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest>>, BSScrapArrayAllocator>
    struct RequestArray
    {
        ~RequestArray();
        void* pAllocator;
        void* pBuffer;
        uint32_t uiCapacity;
        uint32_t uiSize;
    };
}

namespace FUN_140de3450
{
    // BSTArray<BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult>>, BSScrapArrayAllocator>
    struct PlayIdleResultArray
    {
        ~PlayIdleResultArray();
        void* pAllocator;
        void* pBuffer;
        uint32_t uiCapacity;
        uint32_t uiSize;
    };
}

// BSScrapArrayAllocator: the scrap heap, the block and its capacity.
struct ScrapAllocator
{
    void* pAllocator;     // +0x00
    void* pBuffer;        // +0x08
    uint32_t uiCapacity;  // +0x10
};

// BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution>>, BSScrapArrayAllocator>
struct SolutionArray
{
    ~SolutionArray() { FUN_140de95d0(true); }
    void FUN_140de95d0(bool abFreeMemory);

    ScrapAllocator kAllocator;           // +0x00
    FUN_141b10fc0::ArrayCount base;      // +0x18
};

struct PathingRequestMap
{
    FUN_140de33c0::RequestArray kArray;  // +0x00
    void* pFactory;                      // +0x18
};

struct PathingSolutionMap
{
    SolutionArray kArray;                // +0x00
};

struct PlayIdleResultMap
{
    FUN_140de3450::PlayIdleResultArray kArray;  // +0x00
    void* pFactory;                             // +0x18
};

// src: PC_PDB_2019 0x140de4d40
struct PathingStreamScrapMaps
{
    PathingRequestMap PathingRequestMap;    // +0x00
    PathingSolutionMap PathingSolutionMap;  // +0x20
    PlayIdleResultMap PlayIdleResultMap;    // +0x40

    ~PathingStreamScrapMaps();
};

PathingStreamScrapMaps::~PathingStreamScrapMaps()
{
    DAT_146a8c8d8 = 0;
}
}   // namespace f4m_140de4d40
