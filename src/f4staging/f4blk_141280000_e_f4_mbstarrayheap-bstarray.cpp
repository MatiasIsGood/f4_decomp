// src/f4staging/f4blk_141280000_e_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include "BSFixedString.h"

// @f4 0x14128e190
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14128e190 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e190 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

class BSShaderData;
class NiTexture;

// src: PDB 1.10.155 (class BSStringPool: the nested Entry)
class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, QString); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;
}

namespace BSTextureDB
{
    struct DBTraits;
}

// The texture entry database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the
// game reads where the code releases a handle.
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
    struct FileID
    {
        FileID(const char* apName);

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    // src: PDB 1.10.155 (base, member, the constructor and its parameter); a private stand-in until include/ has it
    struct ID : public FileID
    {
        ID(const char* apName);

        unsigned int uiDir;  // 08
    };

    // src: PDB 1.10.155 (members, QName); a private stand-in until include/ has it
    class NameContext
    {
    public:
        const char* QName() const { return pName; }

        char cBuff[260];       // 000
        const char* pName;     // 108
    };

    // src: PDB 1.10.155 (member, the destructor)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x100)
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

    private:
        uint8_t unknown000[0x100];
    };

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (member, ReleaseEntryAction); a private stand-in until include/ has it
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (member, Push); a private stand-in until include/ has it
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (members, Push and its parameters)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];  // 000
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (base, ReleaseQueue, Release and QueueRelease with their parameters)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 63); }

        uint8_t unknown010[0x225f0];
        EntryBucketQueue<typename Traits::EntryType, 64> ReleaseQueue;  // 22600
        uint8_t unknown022c08[0x78];
    };

    // src: PDB 1.10.155 (bases, the handle type name is ours); a private stand-in until include/ has it
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };

    // src: PDB 1.10.155 (members, the constructors, the destructor, GetPtr, Release and their parameters)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                DAT_1458d0800->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };
}

template <class T>
class NiPointer;

namespace BSTextureDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef NiPointer<NiTexture> DataType;
        struct ArgsType;
    };

    // src: PDB 1.10.155 (base, the constructor and its parameter, the destructor); a private stand-in until include/ has it
    class NameContext : public BSResource::NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();
    };

    // src: PC_PDB_2019 0x141c961e0 (Request and its parameters); a private stand-in until include/ has it
    BSResource::ErrorCode Request(const BSResource::ID& arID,
                                  BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                                            BSResource::EntryDBTraits<DBTraits,
                                                                                                    BSResource::EntryDB<DBTraits> >::CArgs>,
                                                          BSResource::EntryDB<DBTraits> >& arHandle,
                                  bool abDefer, unsigned int auiPriority, unsigned int auiFlags, bool abClear, bool abHighlight,
                                  bool abForce);
}

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    const T* operator->() const { return this->pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (struct template BSTTuple: the members First and Second, from its instance BSTTuple<BSFixedString,bool>)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;    // 00
    TSecond Second;  // 08
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin, end, operator[], Add and AddUninitialized
// with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(amValue));
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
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

// src: PDB 1.10.155 (base, the virtual destructor, member; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();

    void QueueMe();

protected:
    uint8_t unknown040[0x8];
    NiPointer<QueuedFile> spParent;  // 48
    uint8_t unknown050[0x10];
};

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry with its constructors and its members, Add with its parameters, the
// members); the handle type name is ours
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename TEntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName) : Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xFFFFFFFF) {}
        HandleEntry(HandleEntry&& arEntry) : Handle(std::move(arEntry.Handle)), Name(std::move(arEntry.Name)), NextBusy(arEntry.NextBusy) { arEntry.NextBusy = 0xFFFFFFFF; }

        HandleType Handle;      // 00
        BSFixedString Name;     // 08
        unsigned int NextBusy;  // 10
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
    {
        if (amHandle.GetPtr())
        {
            const unsigned int uiIndex = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));
            if (abBusy)
            {
                ++uiBusyCount;
                HandlesA[uiIndex].NextBusy = BusyList;
                BusyList = uiIndex;
            }
        }
    }

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask;

    // src: PDB 1.10.155 (base, members)
    class NewInventoryMenuItemMaterialSwapTextureLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
    {
    public:
        virtual void DoRequestHandles();

    private:
        BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator> TexturesToLoadA;             // b8
        NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;                 // d0
    };

    // src: PC_PDB_2019 0x14128e190
    void NewInventoryMenuItemMaterialSwapTextureLoadTask::DoRequestHandles()
    {
        for (BSTArrayIterator<BSTTuple<BSFixedString, bool> > iter = TexturesToLoadA.begin(), iterEnd = TexturesToLoadA.end(); iter != iterEnd;
             ++iter)
        {
            HandleType textureHandle;
            BSTextureDB::NameContext ctx(iter->First.QString());
            BSResource::ID id(ctx.QName());
            const BSResource::ErrorCode eError = BSTextureDB::Request(id, textureHandle, false, 0, 0, false, iter->Second, false);
            if (eError == BSResource::EC_BUSY || eError == BSResource::EC_NONE)
                Add(std::move(textureHandle), eError == BSResource::EC_BUSY, BSFixedString());
        }
    }
}
}   // namespace f4m_14128e190
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14128e4d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14128e4d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e4d0 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

class BSShaderData;

// src: PDB 1.10.155 (class BSStringPool: the nested Entry)
class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, QString); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;
}

namespace BSMaterialDB
{
    struct DBTraits;
}

// The material entry database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the
// game reads where the code releases a handle.
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
    struct FileID
    {
        FileID(const char* apName);

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    // src: PDB 1.10.155 (base, member, the constructor and its parameter); a private stand-in until include/ has it
    struct ID : public FileID
    {
        ID(const char* apName);

        unsigned int uiDir;  // 08
    };

    // src: PDB 1.10.155 (members, QName); a private stand-in until include/ has it
    class NameContext
    {
    public:
        const char* QName() const { return pName; }

        char cBuff[260];       // 000
        const char* pName;     // 108
    };

    // src: PDB 1.10.155 (member, the destructor)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x100)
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

    private:
        uint8_t unknown000[0x100];
    };

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (member, ReleaseEntryAction); a private stand-in until include/ has it
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (member, Push); a private stand-in until include/ has it
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (members, Push and its parameters)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];  // 000
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (base, ReleaseQueue, Release and QueueRelease with their parameters)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 31); }

        uint8_t unknown010[0x1005f0];
        EntryBucketQueue<typename Traits::EntryType, 32> ReleaseQueue;  // 100600
        uint8_t unknown100908[0x78];
    };

    // src: PDB 1.10.155 (bases, the handle type name is ours); a private stand-in until include/ has it
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };

    // src: PDB 1.10.155 (members, the constructors, the destructor, GetPtr, Release and their parameters)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                DAT_1458cf070->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };
}

namespace BSMaterialDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef BSShaderData* DataType;
        struct ArgsType;
    };

    // src: PDB 1.10.155 (base, the constructor and its parameter, the destructor); a private stand-in until include/ has it
    class NameContext : public BSResource::NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();
    };

    // src: PC_PDB_2019 0x141c9cdb0 (Request and its parameters); a private stand-in until include/ has it
    BSResource::ErrorCode Request(const BSResource::ID& arID,
                                  BSResource::RHandleType<BSResource::Entry<BSShaderData*,
                                                                            BSResource::EntryDBTraits<DBTraits,
                                                                                                    BSResource::EntryDB<DBTraits> >::CArgs>,
                                                          BSResource::EntryDB<DBTraits> >& arHandle,
                                  bool abBusy, unsigned int auiPriority);
}

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    const T* operator->() const { return this->pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin, end, operator[], Add and AddUninitialized
// with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(amValue));
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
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

// src: PDB 1.10.155 (base, the virtual destructor, member; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();

    void QueueMe();

protected:
    uint8_t unknown040[0x8];
    NiPointer<QueuedFile> spParent;  // 48
    uint8_t unknown050[0x10];
};

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry with its constructors and its members, Add with its parameters, the
// members); the handle type name is ours
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename TEntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName) : Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xFFFFFFFF) {}
        HandleEntry(HandleEntry&& arEntry) : Handle(std::move(arEntry.Handle)), Name(std::move(arEntry.Name)), NextBusy(arEntry.NextBusy) { arEntry.NextBusy = 0xFFFFFFFF; }

        HandleType Handle;      // 00
        BSFixedString Name;     // 08
        unsigned int NextBusy;  // 10
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
    {
        if (amHandle.GetPtr())
        {
            const unsigned int uiIndex = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));
            if (abBusy)
            {
                ++uiBusyCount;
                HandlesA[uiIndex].NextBusy = BusyList;
                BusyList = uiIndex;
            }
        }
    }

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    // src: PDB 1.10.155 (base, member)
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>
    {
    public:
        virtual void DoRequestHandles();

    private:
        BSTArray<BSFixedString, BSTArrayHeapAllocator> MaterialsToLoadA;  // b8
    };

    // src: PC_PDB_2019 0x14128e4d0
    void NewInventoryMenuItemMaterialSwapMaterialLoadTask::DoRequestHandles()
    {
        for (BSTArrayIterator<BSFixedString> iter = MaterialsToLoadA.begin(), iterEnd = MaterialsToLoadA.end(); iter != iterEnd; ++iter)
        {
            HandleType materialHandle;
            BSMaterialDB::NameContext ctx(iter->QString());
            BSResource::ID id(ctx.QName());
            const BSResource::ErrorCode eError = BSMaterialDB::Request(id, materialHandle, true, 1);
            if (eError == BSResource::EC_BUSY || eError == BSResource::EC_NONE)
                Add(std::move(materialHandle), eError == BSResource::EC_BUSY, BSFixedString());
        }
    }
}
}   // namespace f4m_14128e4d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14128e7d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14128e7d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e7d0 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

// src: PDB 1.10.155 (member, Get, the value member)
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

class NiObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiRTTI;
class NiTexture;
class BSShaderData;
class BSShaderProperty;

// src: PDB 1.10.155 (virtual slots 2 to 39)
class NiObject : public NiRefObject
{
public:
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode() const;
    virtual BSFadeNode* IsFadeNode() const;
    virtual BSMultiBoundNode* IsMultiBoundNode() const;
    virtual BSGeometry* IsGeometry() const;
    virtual NiTriStrips* IsTriStrips() const;
    virtual BSTriShape* IsTriShape() const;
    virtual BSDynamicTriShape* IsDynamicTriShape() const;
    virtual BSSegmentedTriShape* IsSegmentedTriShape() const;
    virtual BSSubIndexTriShape* IsSubIndexTriShape() const;
    virtual NiGeometry* IsNiGeometry() const;
    virtual NiTriBasedGeom* IsNiTriBasedGeom() const;
    virtual NiTriShape* IsNiTriShape() const;
    virtual NiParticles* IsParticlesGeom() const;
    virtual NiParticleSystem* IsParticleSystem() const;
    virtual BSLines* IsLinesGeom() const;
    virtual NiLight* IsLight() const;
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject() const;
    virtual bhkBlendCollisionObject* IsbhkBlendCollisionObject() const;
    virtual bhkRigidBody* IsbhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsbhkLimitedHingeConstraint() const;
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject() const;
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager() const;
};

// src: PDB 1.10.155 (enumerators)
class BSShaderProperty
{
public:
    enum TextureTypeEnum
    {
        TEXTYPE_DIFFUSE = 0,
        TEXTYPE_BASE = 0,
        TEXTYPE_NORMAL = 1,
        TEXTYPE_GLOSS = 1,
        TEXTYPE_GLOW = 2,
        TEXTYPE_HAIR_LAYER = 2,
        TEXTYPE_HEIGHT = 3,
        TEXTYPE_LOOKUP = 3,
        TEXTYPE_ENV = 4,
        TEXTYPE_WRINKLES = 5,
        TEXTYPE_MULTILAYER = 6,
        TEXTYPE_SMOOTHSPEC = 7,
        TEXTYPE_DISPLACEMENT = 8,
        TEXTYPE_NOISE = 9,
        TEXTYPE_COUNT = 10
    };
};

template <class T>
class NiPointer;

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (member, QCtrl)
    struct EntryBase
    {
        unsigned int QCtrl() const { return Ctrl.Get(); }

        uint8_t unknown000[0xC];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[8];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    // src: PDB 1.10.155 (member, operator!, operator->)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };

    // src: PDB 1.10.155 (function name and parameter): whether the handle's entry holds its data
    template <class EntryType, class Database>
    bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & RS_MASK;
            bAvailable = uiState == RS_AVAILABLE || uiState == RS_RELEASING;
        }
        return bAvailable;
    }
}

namespace BSTextureDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (virtual slots 40 to 44)
class BSTextureSet : public NiObject
{
public:
    virtual const BSFixedString& GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aeTextureType) const = 0;
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType) const = 0;
    virtual void GetTexture(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                                            BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                                                                    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                                        BSResource::EntryDB<BSTextureDB::DBTraits> >&,
                            BSShaderProperty::TextureTypeEnum aeTextureType, NiPointer<NiTexture>& arTexture, bool abLoad) const;
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aeTextureType, NiPointer<NiTexture>& arTexture, bool abLoad) const = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType, const char* apName) = 0;
};

// src: PDB 1.10.155 (base, member; the size, 0x60)
class BSShaderTextureSet : public BSTextureSet
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType) const;

    BSFixedString pTextureNames[10];  // 10
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the member at 0x1d0; the size, 0x1e0)
class BSShaderData : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x1cc];
    NiPointer<BSShaderTextureSet> spTextureSet;  // 1d0
    uint8_t unknown1d8[8];
};

namespace BSMaterialDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef BSShaderData* DataType;
        struct ArgsType;
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef NiPointer<NiTexture> DataType;
        struct ArgsType;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (the handle type name is ours)
    template <class Traits>
    class EntryDB
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };
}

// src: PDB 1.10.155 (class template, member, the copy constructor, the destructor, the comparison, the dereference
// and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template, base, the copy constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin and end)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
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

// src: PDB 1.10.155 (base, the virtual destructor, member; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();

    void QueueMe();

protected:
    uint8_t unknown040[0x8];
    NiPointer<QueuedFile> spParent;  // 48
    uint8_t unknown050[0x10];
};

namespace BSResource
{
    // src: PDB 1.10.155 (the nested notification class)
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
}

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry and its members, the members); a private stand-in until include/ has it
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct HandleEntry
    {
        typename TEntryDB::HandleType Handle;  // 00
        BSFixedString Name;                    // 08
        unsigned int NextBusy;                 // 10
    };

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    class NewInventoryMenuItemMaterialSwapTextureLoadTask;

    // src: PDB 1.10.155 (base, member)
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>
    {
    public:
        virtual void DoOnCollectionFinished();

    private:
        BSTArray<BSFixedString, BSTArrayHeapAllocator> MaterialsToLoadA;  // b8
    };

    // src: PDB 1.10.155 (base, AddTexture and its parameters)
    class NewInventoryMenuItemMaterialSwapTextureLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
    {
    public:
        void AddTexture(const char* apName, bool abIsBase);
    };

    void NewInventoryMenuItemMaterialSwapMaterialLoadTask::DoOnCollectionFinished()
    {
        NewInventoryMenuItemMaterialSwapTextureLoadTask* pParent =
            static_cast<NewInventoryMenuItemMaterialSwapTextureLoadTask*>(spParent.getPtr());
        for (BSTArrayIterator<HandleEntry> iter = HandlesA.begin(), iterEnd = HandlesA.end(); iter != iterEnd; ++iter)
        {
            NiPointer<BSShaderTextureSet> spTextureSet =
                BSResource::QAvailable(iter->Handle) && iter->Handle->QData() ? iter->Handle->QData()->spTextureSet
                                                                              : NiPointer<BSShaderTextureSet>();
            if (spTextureSet)
            {
                for (unsigned int uiTextureType = 0; uiTextureType < BSShaderProperty::TEXTYPE_COUNT; ++uiTextureType)
                {
                    bool abIsBase = false;
                    if (uiTextureType == BSShaderProperty::TEXTYPE_DIFFUSE || uiTextureType == BSShaderProperty::TEXTYPE_HEIGHT)
                        abIsBase = true;
                    const char* apTextureName = spTextureSet->GetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(uiTextureType));
                    if (apTextureName && apTextureName[0])
                        pParent->AddTexture(apTextureName, abIsBase);
                }
            }
        }
        pParent->QueueMe();
    }
}
}   // namespace f4m_14128e7d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
