// src/f4staging/f4blk_141dd0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141dd1ea0
namespace f4m_141dd1ea0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    unsigned int capacity;
};

void FUN_141b11790(BSTAlignedHeapArrayAllocatorBase* allocator);

// The aligned allocator and BSTArrayBase with their out-of-line destructors.
struct BSTAlignedHeapArrayAllocatorOwner : BSTAlignedHeapArrayAllocatorBase
{
    ~BSTAlignedHeapArrayAllocatorOwner() { FUN_141b11790(this); }
};

struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

template <class T>
class BSTAlignedArray
{
public:
    ~BSTAlignedArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTAlignedHeapArrayAllocatorOwner allocator;
    BSTArrayBaseOwner base;
};

class bhkCharProxyController;
class bhkCharProxyControllerIndexTable;
void FUN_141d77fe0(bhkCharProxyControllerIndexTable* table);

// The scatter table behind BSTHashMap<bhkCharProxyController*, unsigned int>; destructor out of line.
class bhkCharProxyControllerIndexTable
{
public:
    ~bhkCharProxyControllerIndexTable() { FUN_141d77fe0(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class bhkCharProxyControllerIndexMap
{
public:
    unsigned __int64 uiPolicy;
    bhkCharProxyControllerIndexTable table;
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener() {}

    void* pWorld;
};

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        char deferredState[0x60];
    };

    virtual ~bhkCharProxyManager();

    BSTArray<bhkCharProxyController*> ProxyControllersA;
    bhkCharProxyControllerIndexMap mProxyControllerIndex;
    BSTAlignedArray<ThreadLocalCharRBDeferredCmds> DeferredCommandsA;
};

// src: PC_PDB_2019 0x141dd1ea0
bhkCharProxyManager::~bhkCharProxyManager()
{
}
}   // namespace f4m_141dd1ea0
