// src/f4staging/f4blk_141350000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x141358130
namespace f4m_141358130 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;
    static const BSFixedString& QEmptyString();

    const char* pString;
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    void reset()
    {
        T* p = pObject;
        if (p)
        {
            pObject = 0;
            p->DecRef();
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0
    };

    class Location;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;

        void SetFlags(uint32_t auiFlags)
        {
            long iOld;
            do
            {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld | (long)auiFlags, iOld) != iOld);
        }

        // Marks the stream open for reading before opening it.
        ErrorCode Open()
        {
            SetFlags(0xe);
            return DoOpen();
        }

        void DecRef()
        {
            uint32_t uiOld = iFlags;
            uint32_t uiNew;
            uint32_t uiSeen;
            do
            {
                uiSeen = uiOld;
                uiNew = uiSeen - 0x1000;
                uiOld = (uint32_t)_InterlockedCompareExchange(&iFlags, (long)uiNew, (long)uiSeen);
            } while (uiOld != uiSeen);
            if ((uiNew & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;  // +0x08
        volatile long iFlags;  // +0x0c, reference count in the upper 20 bits
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClose();
        virtual uint64_t DoGetKey() const;
        virtual ErrorCode DoGetInfo(void* aInfo);
        virtual ErrorCode DoClone(void* aspOut) const;
        virtual ErrorCode DoRead(void* apBuffer, uint64_t aBytes, uint64_t& aRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t aBytes, uint64_t& aWritten) const;
        virtual ErrorCode DoSeek(uint64_t aOffset, int aFrom, uint64_t& aNewPos) const;
        virtual ErrorCode DoSetEndOfStream();
        virtual bool DoPrefersSequentialAccess() const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, volatile uint32_t* apCompletionTag, uint32_t& aCompletionTagWaitValue, void* aEventGroup) const;
        virtual ErrorCode DoWaitTags(volatile uint32_t* apCompletionTag, uint32_t aCompletionTagWaitValue, void* aEventGroup) const;
        virtual ErrorCode DoPrefetchAt(uint64_t aOffset, uint64_t aBytes, uint32_t aPriority) const;
        virtual ErrorCode DoStartPacketAlignedBufferedRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority);
        virtual bool DoGetName(BSFixedString& aDst) const;
    };

    ErrorCode GetOrCreateStream(const char* apName, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream, bool abWritable, Location* apOptionalStart);
}

namespace BSScript
{
    class IStore
    {
    public:
        virtual ~IStore();
        virtual uint64_t GetSize() const;
        virtual uint64_t GetPosition() const;
        virtual void Seek(uint64_t aPos);
        virtual bool Read(uint64_t aBytes, void* apBuffer);
        virtual bool HasOpenFile() const;
        virtual bool Open(const char* asName) = 0;

        void* unk08;
        void* unk10;
        void* unk18;
    };
}

// Files the thread's allocations under another memory context for the life of the scope.
struct ScopedMemoryContext
{
    uint32_t uiSaved;

    explicit ScopedMemoryContext(uint32_t auiContext)
    {
        uiSaved = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiSaved; }
};

// GameScript::`anonymous namespace'::ConvertObjNameToPath
void FUN_141358650(const char* asObjName, BSFixedString& arsObjPath);

namespace GameScript
{
    class Store : public BSScript::IStore
    {
    public:
        virtual bool Open(const char* asName);

        uint64_t ulCurPos;                                                            // +0x20
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // +0x28
        BSFixedString sResourceName;                                                  // +0x30
        bool bOpen;                                                                   // +0x38
        bool bGood;                                                                   // +0x39
    };

    // src: PC_PDB_2019 0x141358130
    bool Store::Open(const char* asName)
    {
        if (!bOpen)
        {
            ScopedMemoryContext context(0x12);

            BSFixedString sobjectName;
            FUN_141358650(asName, sobjectName);

            char sfilename[260];
            FormatTextBuffer(sfilename, sizeof(sfilename), "%s%s%s", "Scripts/", sobjectName.QString(), ".pex");
            if (BSResource::GetOrCreateStream(sfilename, spStream, false, 0) == BSResource::RC_OK)
            {
                if (spStream->Open() == BSResource::RC_OK)
                {
                    if (!spStream->DoGetName(sResourceName))
                        sResourceName = BSFixedString::QEmptyString();
                    bOpen = true;
                    bGood = true;
                    ulCurPos = 0;
                }
            }

            if (!bOpen)
            {
                bGood = false;
                spStream.reset();
            }
        }
        return bGood;
    }
}
}   // namespace f4m_141358130

// @f4 0x1413582e0
namespace f4m_1413582e0 {
namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its assignment and constructor are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);
    BSFixedString& operator=(const BSFixedString& a_other);

    BSStringPool::Entry* pData;     // 0x00
};

namespace BSResource
{
    // Flags and reference count of a stream share one 32-bit word.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual unsigned int DoOpen() = 0;
        virtual void DoClose() = 0;

        void Close()
        {
            long oldFlags;
            do
            {
                oldFlags = flags;
            } while (_InterlockedCompareExchange(&flags, oldFlags & ~14L, oldFlags) != oldFlags);
            DoClose();
        }

        unsigned long DecRef()
        {
            long observed = flags;
            long previous;
            long next;
            do
            {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        unsigned int totalSize;     // 0x08
        volatile long flags;        // 0x0C
    };

    class Stream : public StreamBase
    {
    };
}

template <class T, template <class> class Policy>
class BSTSmartPointer;
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* operator->() const
    {
        return pPtr;
    }

    void reset()
    {
        BSResource::Stream* previous = pPtr;
        if (previous)
        {
            pPtr = 0;
            if (!previous->DecRef())
                delete previous;
        }
    }

    BSResource::Stream* pPtr;       // 0x00
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;        // 0x08
};

// What BSScript stores read from and write to.
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    void* upStreamBuffer;           // 0x10
    bool UseStreamBuffer;           // 0x18
};

namespace BSScript
{
    class IStore : public BSStorage
    {
    };
}

namespace GameScript
{
    class Store : public BSScript::IStore
    {
    public:
        virtual void Close();

        unsigned __int64 ulCurPos;                                                                  // 0x20
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;             // 0x28
        BSFixedString sResourceName;                                                                // 0x30
        bool bOpen;                                                                                 // 0x38
        bool bGood;                                                                                 // 0x39
    };
}

// The thread's current memory context.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread's memory context for a scope and restores the old one at the end of it.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = a_context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

extern unsigned int DAT_1458d4178;      // guard of the static
extern BSFixedString DAT_1458d4170;     // the static
extern void FUN_142b57d10();            // destructor of the static

namespace
{
    // The empty interned string. This accessor is inlined at its call.
    inline const BSFixedString& QEmptyString()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_1458d4178 = flags;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }
}

// src: PC_PDB_2019 0x1413582e0
void GameScript::Store::Close()
{
    if (bOpen)
    {
        ScopedMemoryContext memoryContext(0x12);
        spStream->Close();
        spStream.reset();
        sResourceName = QEmptyString();
        bOpen = false;
    }
}
}   // namespace f4m_1413582e0
