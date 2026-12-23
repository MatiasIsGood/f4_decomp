// src/f4staging/f4blk_141290000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412931d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412931d0 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412931d0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (the priorities)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x40)
class IOTask
{
public:
    virtual ~IOTask();

private:
    uint8_t unknown008[0x38];
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();

private:
    uint8_t unknown040[0x20];
};

// src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x18)
namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();

    private:
        uint8_t unknown008[0x10];
    };
};

template <class Traits>
class EntryDB;
}

namespace BSTextureDB
{
struct DBTraits;
}

namespace BSModelDB
{
struct DBTraits;
}

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88); a private stand-in until include/
// has it
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

private:
    uint8_t unknown078[0x10];
};

// src: PDB 1.10.155 (base, members, the nested handle entry, the constructor and its parameters); the constructor with
// the body of the game's own copy 0x141292a10; a private stand-in until include/ has it
template <class DB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct HandleEntry
    {
        uint64_t unknown000[0x3];
    };

    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abPausable),
          BusyList(0xFFFFFFFF)
    {
    }

private:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;
    unsigned int BusyList;
};

// src: PDB 1.10.155 (member, the default constructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

private:
    T* m_pObject;
};

template <class, class>
struct BSTTuple;
class BSFixedString;

namespace nsInventory3DManager
{
// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>
{
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask;

// src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
class NewInventoryMenuItemMaterialSwapTextureLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
{
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(NewInventoryMenuItemLoadTask* apParent);

private:
    BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator> TexturesToLoadA;
    NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;
};

// The material swap's texture load task, queued at the middle priority under the item's load task: no textures to
// load and no material task yet.
NewInventoryMenuItemMaterialSwapTextureLoadTask::NewInventoryMenuItemMaterialSwapTextureLoadTask(
    NewInventoryMenuItemLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>(IO_TASK_PRIORITY_MID, apParent, true)
{
}
}
}   // namespace f4m_1412931d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
