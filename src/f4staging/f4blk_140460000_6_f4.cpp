// src/f4staging/f4blk_140460000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x1404666e0
namespace f4m_1404666e0 {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* GetBuffer() const { return pBuffer; }

    private:
        void* pBuffer;
    };
};

namespace BSStringPool
{
    struct Entry;
}

class BSFixedStringCS
{
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator<<(const char* value);

private:
    BSStringPool::Entry* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& value) const
    {
        T stored;
        BSStorageDefs::ErrorCode result = Read(sizeof(stored), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess)
            value = stored;
        return result;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const;

private:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 0x1404666e0
BSStorageDefs::ErrorCode BSStorage::ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const
{
    unsigned int length = 0;
    BSStorageDefs::ErrorCode result;
    if (abUseShortStrLen) {
        unsigned short shortLength = 0;
        result = ReadValue(shortLength);
        length = shortLength;
    } else {
        result = ReadValue(length);
    }

    if (result == BSStorageDefs::kSuccess) {
        if (length) {
            MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetBuffer());
            result = Read(length, reinterpret_cast<unsigned char*>(pbuffer));
            pbuffer[length] = '\0';
            arkValue << pbuffer;
        } else {
            arkValue = BSFixedStringCS::QEmptyString();
        }
    }
    return result;
}
}   // namespace f4m_1404666e0
