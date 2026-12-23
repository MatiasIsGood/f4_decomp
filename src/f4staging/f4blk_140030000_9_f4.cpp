// src/f4staging/f4blk_140030000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140039320
namespace f4m_140039320 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct ArrayStorage;
void DestroyArrayStorage(ArrayStorage* apStorage);

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

class AnimationDataSetupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataSetupEvent> Source;
};

class AnimationDataCleanupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataCleanupEvent> Source;
};

extern AnimationDataSetupEventSource* DAT_1458cec78;
extern AnimationDataCleanupEventSource* DAT_1458cec80;
extern void* DAT_1458cede0;

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    ~BSTSingletonSDMOpStaticBuffer() { DAT_1458cede0 = 0; }
};

template <class T, class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
};

struct BSTScatterTableBaseStub;
void FUN_1400391f0(BSTScatterTableBaseStub* apTable);

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { FUN_1400391f0((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper, BSTSingletonSDMOpStaticBuffer<DynamicIdleDataSingletonHelper> >,
                                       public BSTEventSink<AnimationDataSetupEvent>,
                                       public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~DynamicIdleDataSingletonHelper();

    struct FileInfo
    {
        char pad00[0x10];
    };

    struct FileInfoArray
    {
        ~FileInfoArray() { DestroyArrayStorage((ArrayStorage*)this); }

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        char pad00[0x18];
    };

    BSTHashMap<unsigned int, FileInfoArray*> DirectoryToFileLookup;  // 18
    unsigned int DataLock[2];                                       // 48
};

// src: PC_PDB_2019 0x140039320
DynamicIdleDataSingletonHelper::~DynamicIdleDataSingletonHelper()
{
    if (DAT_1458cec78)
    {
        DAT_1458cec78->Source.UnregisterSink(this);
    }
    if (DAT_1458cec80)
    {
        DAT_1458cec80->Source.UnregisterSink(this);
    }
    DirectoryToFileLookup.ClearAndDelete();
}
}   // namespace f4m_140039320
