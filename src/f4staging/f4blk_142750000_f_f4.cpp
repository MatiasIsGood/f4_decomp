// src/f4staging/f4blk_142750000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <memory>

// @f4 0x14275f340
namespace f4m_14275f340 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript {
class Stack;

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T aMessage, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<T> message(aMessage);
        PostCachedErrorToLogger(message, aeSeverity);
    }

    // Placeholder slots: only their count matters here.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;  virtual void UnknownVirtual10() = 0;  virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0;  virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0;  virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0;  virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0;  virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0;  virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0;  virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0;  virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0;  virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0;  virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    virtual void UnknownVirtual140() = 0; virtual void UnknownVirtual148() = 0; virtual void UnknownVirtual150() = 0;
    virtual void UnknownVirtual158() = 0; virtual void UnknownVirtual160() = 0; virtual void UnknownVirtual168() = 0;
    virtual void UnknownVirtual170() = 0; virtual void UnknownVirtual178() = 0;
    // Looks the stack ID up in a VM table and returns whether it is there; real name unknown.
    virtual bool UnknownVirtual180(unsigned int auiStackID) = 0;
    virtual void UnknownVirtual188() = 0; virtual void UnknownVirtual190() = 0; virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0; virtual void UnknownVirtual1A8() = 0; virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0; virtual void UnknownVirtual1C0() = 0; virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0; virtual void UnknownVirtual1D8() = 0;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSScript {
namespace Internal {
namespace {
struct WriteStackTableFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const&);

    // Field names are guesses from their use.
    BSStorage* pStorage;
    IVirtualMachine* pVM;
    bool bSuccess;
};

// src: PC_PDB_2019 0x14275f340
BSContainer::ForEachResult WriteStackTableFunctor::operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const&)
{
    bSuccess = bSuccess && pStorage->Write(auiStackID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && pStorage->Write(pVM->UnknownVirtual180(auiStackID) != false) == BSStorageDefs::kSuccess;
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (!bSuccess) {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
        char serrorText[1024];  // real fixed-size text buffer (0x400 passed to BSsprintf)
        BSsprintf(serrorText, sizeof(serrorText), "Failed to write stack table entry for stack %u to save game", auiStackID);
        pVM->PostErrorToLogger(serrorText, ErrorLogger::kError);
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}
}
}
}   // namespace f4m_14275f340

// @f4 0x14275f520
namespace f4m_14275f520 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript {
class Stack;

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T aMessage, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<T> message(aMessage);
        PostCachedErrorToLogger(message, aeSeverity);
    }

    // Placeholder slots: only their count matters here.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;  virtual void UnknownVirtual10() = 0;  virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0;  virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0;  virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0;  virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0;  virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0;  virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0;  virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0;  virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0;  virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0;  virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    virtual void UnknownVirtual140() = 0; virtual void UnknownVirtual148() = 0; virtual void UnknownVirtual150() = 0;
    virtual void UnknownVirtual158() = 0; virtual void UnknownVirtual160() = 0; virtual void UnknownVirtual168() = 0;
    virtual void UnknownVirtual170() = 0; virtual void UnknownVirtual178() = 0;
    // Looks the stack ID up in a VM table and returns whether it is there; real name unknown.
    virtual bool UnknownVirtual180(unsigned int auiStackID) = 0;
    virtual void UnknownVirtual188() = 0; virtual void UnknownVirtual190() = 0; virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0; virtual void UnknownVirtual1A8() = 0; virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0; virtual void UnknownVirtual1C0() = 0; virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0; virtual void UnknownVirtual1D8() = 0;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};

class IVMSaveLoadInterface;
class IStackCallbackSaveInterface;

class Stack {
public:
    bool SaveStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad, const IVirtualMachine& arVM,
                   const IStackCallbackSaveInterface& arCallback) const;
    static bool SaveEmptyStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad,
                               const IStackCallbackSaveInterface& arCallback);

    // Field names are guesses from their use.
    char pad00[0x80];
    unsigned int uiStackID;  // 0x80
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {
namespace Internal {
namespace {
struct WriteStacksFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const& akStack);

    // Field names are guesses from their use.
    BSStorage* pStorage;
    const void* pUnknown08;
    const IVMSaveLoadInterface* pSaveLoad;
    IVirtualMachine* pVM;
    const IStackCallbackSaveInterface* pCallback;
    bool bSuccess;
};

// src: PC_PDB_2019 0x14275f520
BSContainer::ForEachResult WriteStacksFunctor::operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const& akStack)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (akStack.pPtr) {
        bSuccess = bSuccess && pStorage->Write(akStack.pPtr->uiStackID) == BSStorageDefs::kSuccess;
        bSuccess = bSuccess && akStack.pPtr->SaveStack(*pStorage, *pSaveLoad, *pVM, *pCallback);
        if (!bSuccess) {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            char serrorText[1024];
            BSsprintf(serrorText, sizeof(serrorText), "Failed to write stack %u to save game", auiStackID);
            pVM->PostErrorToLogger(serrorText, ErrorLogger::kError);
            eResult = BSContainer::Stop;
        }
    } else {
        bSuccess = bSuccess && pStorage->Write(0u) == BSStorageDefs::kSuccess;
        bSuccess = bSuccess && Stack::SaveEmptyStack(*pStorage, *pSaveLoad, *pCallback);
        if (!bSuccess) {
            pVM->PostErrorToLogger("Failed to write Null stack to save game", ErrorLogger::kError);
            eResult = BSContainer::Stop;
        } else {
            pVM->PostErrorToLogger("Null stack written to save game", ErrorLogger::kWarning);
        }
    }
    return eResult;
}
}
}
}
}   // namespace f4m_14275f520
