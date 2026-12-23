// src/f4staging/f4blk_140d00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x140d0fb10
namespace f4m_140d0fb10 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct FileID
    {
        // Both halves as one 64-bit value (name is a guess).
        unsigned __int64 QKey() const { return (unsigned __int64)uiExt << 32 | uiFile; }
        bool operator==(const FileID& aOther) const { return QKey() == aOther.QKey(); }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID(const char* apPath);
        // Both tests are evaluated (non-short-circuit), as the game code does.
        bool operator==(const ID& aOther) const { return FileID::operator==(aOther) & (uiDir == aOther.uiDir); }

        unsigned int uiDir;
    };

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    unsigned int QPathSeparator();

    class ICacheDriveOp : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ICacheDriveOp();
    };

    namespace CacheDrive
    {
        // Bases from the RTTI of CacheDrive::Op.
        class Op : public ICacheDriveOp
        {
        };

        class Task : public BSIntrusiveRefCounted
        {
        public:
            Task(const char* apName);
            virtual ~Task();
            void AddOp(const BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>& aspOp, unsigned int auiValue);

            // Fields as the constructor sets them; meanings unknown.
            uint64_t uiUnknown10;   // meaning unknown (the constructor builds an array allocator here)
            uint64_t uiUnknown18;   // meaning unknown
            uint64_t uiUnknown20;   // meaning unknown (array base)
            const char* pName;      // the constructor argument; name is a guess
            uint64_t uiUnknown30;   // meaning unknown
            uint16_t usUnknown38;   // meaning unknown
        };
    }

    class Stream : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stream();
        virtual void UnknownVirtual08() = 0;   // placeholders: slots 0x08-0x88 are not used here
        virtual void UnknownVirtual10() = 0;
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28() = 0;
        virtual void UnknownVirtual30() = 0;
        virtual void UnknownVirtual38();
        virtual void UnknownVirtual40() = 0;
        virtual void UnknownVirtual48() = 0;
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        virtual void UnknownVirtual60();
        virtual void UnknownVirtual68();
        virtual void UnknownVirtual70();
        virtual void UnknownVirtual78();
        virtual void UnknownVirtual80();
        virtual void UnknownVirtual88();
        // Makes a cache-drive op for the named file; the base version returns error 8.
        virtual ErrorCode UnknownVirtual90(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arspOp,
                                           const char* apPath);
    };

    struct ArchiveRegisteredEvent
    {
        const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        const char* pNameText;
    };

    struct NameFoundEvent;
}

struct TESDataHandlerPostBuildFileListEvent;

// Scatter table templates: names from the symbol map; layouts from this function's offsets.
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, &aKey, sizeof(Key), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;

    struct NoOpPreviousValueFunctor
    {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        const entry_type* pFound = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;

    bool Contains(const typename Traits::key_type& aKey) const
    {
        return kernel_type::GetAt(pTable, (*this)(aKey), aKey) != 0;
    }

    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = kernel_type::GetAt(pTable, (*this)(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename kernel_type::NoOpPreviousValueFunctor kPrevious;
        while (!kernel_type::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

namespace AppResourceCaching
{
    namespace Internal
    {
        // Hash policy of the Manager's maps: the file hash itself (body from this function).
        template <class Key>
        struct HPol;

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };

        template <>
        struct HPol<unsigned int>
        {
            unsigned int operator()(unsigned int aKey) const { return aKey; }
        };
    }
}

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table>, public Table
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
};

template <class Key, class Table>
struct BSTSetTraits
{
};

template <class Key, class Table>
class BSTSet : public BSTSetTraits<Key, Table>, public Table
{
public:
    bool Insert(const Key& aKey) { return this->SetAtImpl(aKey, aKey); }
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    AppResourceCaching::Internal::HPol<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> >
    DirTable;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage,
    AppResourceCaching::Internal::HPol<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> >
    FileTable;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> >, 8> >
    FileSetTable;

template <class T>
struct BSTSingletonSDM
{
};

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::ArchiveRegisteredEvent& arEvent,
                                                      BSTEventSource<BSResource::ArchiveRegisteredEvent>*);

            uint64_t uiUnknown18;   // meaning unknown
            BSTHashMap<unsigned int, unsigned int, DirTable> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int, FileTable> kFileMap;   // name is a guess
            BSTSet<BSResource::ID, FileSetTable> kFileSet;   // name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;   // name is a guess
        };
    }
}

// Upper-cases a path and turns slashes into the path separator (name UpcasePath is a guess; not bound in
// the symbol map); returns apDest. The data\ branch below has an inlined copy of the same loop.
char* FUN_140d11160(AppResourceCaching::Manager* apManager, char* apDest, const char* apSource);

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d0fb10
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::ArchiveRegisteredEvent& arEvent,
                                                   BSTEventSource<BSResource::ArchiveRegisteredEvent>*)
        {
            BSResource::ID id(BSResource::SkipPrefix(arEvent.pNameText, "data\\"));
            if (kFileSet.Contains(id))
                return BSEVENT_CONTINUE;
            unsigned int uiValue;
            if (kFileMap.GetAt(id, uiValue))
            {
                char path[MAX_PATH];   // real fixed path buffer (pdb local "path")
                if (_strnicmp(arEvent.pNameText, "data\\", 5) != 0)
                {
                    strcpy_s(path, MAX_PATH, "DATA");
                    path[4] = (char)BSResource::QPathSeparator();
                    FUN_140d11160(this, path + 5, arEvent.pNameText);
                }
                else
                {
                    const char* pSrc = arEvent.pNameText;
                    char* pDst = path;
                    bool bMore = true;
                    do
                    {
                        int c = *pSrc++;
                        if (c != 0 && (c == '/' || c == '\\'))
                            *pDst = (char)BSResource::QPathSeparator();
                        else if (c != 0 && c >= 'a' && c <= 'z')
                            *pDst = (char)toupper(c);
                        else
                        {
                            if (c == 0)
                                bMore = false;
                            *pDst = (char)c;
                        }
                        ++pDst;
                    } while (bMore);
                }
                BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount> spop;
                if (arEvent.spSource->UnknownVirtual90(spop, path) == BSResource::kNone)
                {
                    if (!spTask.pPtr)
                        spTask = new BSResource::CacheDrive::Task(0);
                    spTask->AddOp(static_cast<BSResource::CacheDrive::Op*>(spop.pPtr), uiValue);
                }
            }
            kFileSet.Insert(id);
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace f4m_140d0fb10
