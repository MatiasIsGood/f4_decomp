// src/f4staging/f4blk_1401b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include <new>

// @f4 0x1401b79d0
namespace f4m_1401b79d0 {
extern const char DAT_142c4bb83[];
extern const char DAT_142c5cf58[];
extern const char DAT_142c5cfe8[];
extern const char* DAT_1436d9528;
extern bool DAT_1436d95f8;
extern "C" __declspec(thread) int DAT_146a8c9c0;

struct BSFixedStringCS {
    const char* QString() const;
    unsigned QLength() const;
};
extern BSFixedStringCS DAT_1458d4ad8;
int BSsprintf(char*, size_t, const char*, ...);

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    AutoScrapBuffer(size_t size, size_t alignment);
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}
    explicit ScrapStringBuffer(size_t size) : Buffer(size, 8), Offset(0) {}
    ScrapStringBuffer(size_t size, const char* text) : Buffer(size, 8), Offset(0)
    {
        strcpy_s(Buffer.pPtr, size, text);
    }

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;
ScrapStringBuffer FUN_1401b4270();

// src: PDB 1.10.155
namespace BSResource {
enum ErrorCode { Success };
enum SeekMode { SM_SET };
struct Info;
struct Stream;
struct StreamPtr { Stream* pPtr; };

struct Stream {
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
    virtual ErrorCode DoGetInfo(Info*);
    virtual void DoClone(StreamPtr*);
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t*);
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t*);
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t*);
    virtual ErrorCode DoSeek(int64_t, SeekMode, uint64_t*);

    unsigned uiTotalSize;
    unsigned uiFlags;
};
}

namespace {
// src: PDB 1.10.155
struct StringFileInfo {
    struct Entry {
        unsigned uiID;
        unsigned uiOffset;
    };
    struct StringRecord {
        unsigned size;
        char text[1];
    };

    Entry* pEntryArray;
    unsigned uiNumEntries;
    unsigned char* pStringBlock;
    unsigned uiStringBlockSize;
    unsigned uiStringBlockOffset;
    BSResource::StreamPtr spStream;
    BSSpinLock StreamLock;

    ScrapStringBuffer ResolveID(unsigned auiID);
};

struct StreamGuard {
    BSSpinLock* lock;
    explicit StreamGuard(BSSpinLock& target) : lock(&target) { lock->Lock(); }
    ~StreamGuard() { if (lock) lock->Unlock(); }
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~AllocationTagScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x1401b79d0
ScrapStringBuffer StringFileInfo::ResolveID(unsigned auiID)
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (!auiID) {
        result = ScrapStringBuffer(1, DAT_142c4bb83);
    } else {
        unsigned end = uiNumEntries;
        int index = -1;
        if (end != 0) {
            const Entry* entries = pEntryArray;
            unsigned begin = 0;
            do {
                unsigned middle = (begin + end) / 2;
                unsigned id = entries[middle].uiID;
                if (auiID < id)
                    end = middle;
                else if (auiID > id)
                    begin = middle + 1;
                else
                    index = middle;
            } while (begin < end && index == -1);
        }

        if (index >= 0) {
            if (pStringBlock) {
                const StringRecord* record = reinterpret_cast<const StringRecord*>(pStringBlock + pEntryArray[index].uiOffset);
                const unsigned length = record->size;
                const char* text = length > 1 ? record->text : DAT_1436d9528;
                const bool reconstructTags = DAT_1436d95f8;
                unsigned size = length > 1 ? length : 1;
                if (reconstructTags)
                    size += 13;
                if (size > 1) {
                    if (reconstructTags) {
                        result = ScrapStringBuffer(size);
                        BSsprintf(result.Buffer.pPtr, size, DAT_142c5cfe8, DAT_142c5cf58, auiID, '>', text);
                    } else {
                        result = ScrapStringBuffer(size, text);
                    }
                } else {
                    result = ScrapStringBuffer(1, DAT_142c4bb83);
                }
            } else {
                unsigned uistrSize = 0;
                uint64_t ui64read = 0;
                StreamGuard guard(StreamLock);
                bool success;
                BSResource::Stream* const seekStream = spStream.pPtr;
                const unsigned offset = uiStringBlockOffset + pEntryArray[index].uiOffset;
                if (seekStream->DoSeek(offset, BSResource::SM_SET, &ui64read) == BSResource::Success) {
                    BSResource::Stream* stream = spStream.pPtr;
                    success = !(stream->uiFlags & 1) &&
                              stream->DoRead(&uistrSize, sizeof(uistrSize), &ui64read) == BSResource::Success &&
                              ui64read == sizeof(uistrSize);
                } else {
                    success = false;
                }
                uistrSize = uistrSize > 1 ? uistrSize : 1;
                if (DAT_1436d95f8)
                    uistrSize += 13;
                if (uistrSize > 1) {
                    result = ScrapStringBuffer(uistrSize);
                    char* text = result.Buffer.pPtr;
                    if (DAT_1436d95f8) {
                        BSsprintf(text, uistrSize, DAT_142c5cfe8, DAT_142c5cf58, auiID, '>', DAT_142c4bb83);
                        text += 13;
                        uistrSize -= 13;
                    }
                    uint64_t size = uistrSize;
                    if (success) {
                        BSResource::Stream* stream = spStream.pPtr;
                        success = !(stream->uiFlags & 1) &&
                                  stream->DoRead(text, size, &ui64read) == BSResource::Success &&
                                  ui64read == size;
                    }
                } else {
                    result = ScrapStringBuffer(1, DAT_142c4bb83);
                }
                if (!success)
                    result = FUN_1401b4270();
            }
        } else {
            unsigned size = DAT_1458d4ad8.QLength() + 1;
            result = ScrapStringBuffer(size, DAT_1458d4ad8.QString());
        }
    }
    return result;
}
}
}   // namespace f4m_1401b79d0

// @f4 0x1401b7e70
namespace f4m_1401b7e70 {
class BSStringPool
{
public:
    struct Entry;
};

// src: PC_PDB_2019 (class BSFixedStringCS, 8 bytes: pData); the members this function calls, at their map addresses
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);                       // 0x141b42740
    BSFixedStringCS& operator=(const BSFixedStringCS& arString); // 0x141b42850
    BSFixedStringCS& operator<<(const char* apString);           // 0x141b427f0
    static const BSFixedStringCS& QEmptyString();                // 0x1400b3a20

    BSStringPool::Entry* pData;
};

namespace BSResource
{
// src: PC_PDB_2019 (BSResource ErrorCode / SeekMode); only the values this function tests
enum ErrorCode
{
    kNone = 0
};

enum SeekMode
{
    kSeekBegin = 0
};

// src: PC_PDB_2019 (BSResource::Stream: DoRead and DoSeek with the parameter types of the map's overrides, e.g.
// LooseFileStream::DoRead 0x141b86360, DoSeek 0x141b865e0); the slots before them are placeholders
class Stream
{
public:
    virtual ~Stream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const;   // slot 6
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const;         // slot 9

    // src: reasoned names (the public inline forms of the two virtuals: a seek, and a whole read refused on a stream
    // whose flag bit 0 is set)
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const { return DoSeek(aiOffset, aeMode, arResult); }

    bool Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const
    {
        return !(uiFlags & 1) && DoRead(apBuffer, auiBytes, arRead) == kNone && arRead == auiBytes;
    }

    unsigned int uiTotalSize;   // 0x8
    unsigned int uiFlags;       // 0xc
};
}

namespace
{
// src: reasoned layout (the string file's sorted ID table, its loaded string block or its stream, and the stream's lock)
struct StringEntry
{
    unsigned int uiID;
    unsigned int uiOffset;
};

struct StringRecord
{
    unsigned int uiLength;
    char acText[1];
};

class StringFileInfo
{
public:
    void ResolveID(unsigned int auiID, BSFixedStringCS& arString);

    StringEntry* pEntries;            // 0x0
    unsigned int uiCount;             // 0x8
    unsigned int uiPad0C;             // 0xc
    const unsigned char* pStrings;    // 0x10
    unsigned int uiPad18;             // 0x18
    unsigned int uiBaseOffset;        // 0x1c
    BSResource::Stream* pStream;      // 0x20
    BSSpinLock kLock;                 // 0x28
};
}

namespace
{
// src: PC_PDB_2019 (TagifyString, a file-static of this unit)
bool TagifyString(BSFixedStringCS& arString, unsigned int auiID);
}

// src: reasoned name (the engine's memory context of the current thread, as in the verified matches)
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

// The function-local static empty string of ID 0 (its guard and its atexit destructor) at the game's addresses (no map
// names), the missing-string text and the tagify switch (no map names).
extern BSFixedStringCS DAT_1458d0680;
extern unsigned int DAT_1458d0688;
extern const char DAT_142c4bb83[];
void FUN_142b543f0();
extern BSFixedStringCS DAT_1458d4ad8;
extern const char* DAT_1436d9528;
extern bool DAT_1436d95f8;

// src: PC_PDB_2019 0x1401b7e70
void StringFileInfo::ResolveID(unsigned int auiID, BSFixedStringCS& arString)
{
    MemoryContextScope kContext(0x61);

    if (auiID == 0)
    {
        if (!(DAT_1458d0688 & 1))
        {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(FUN_142b543f0);
        }
        arString = DAT_1458d0680;
    }
    else
    {
        const unsigned int uiEntries = uiCount;
        int iFound = -1;
        if (uiEntries != 0)
        {
            const StringEntry* pEntry = pEntries;
            unsigned int uiHigh = uiEntries;   // Q14: declared before uiLow (operand order of the midpoint sum)
            unsigned int uiLow = 0;
            do
            {
                const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                const unsigned int uiMidID = pEntry[uiMid].uiID;
                if (auiID < uiMidID)
                    uiHigh = uiMid;
                else if (auiID > uiMidID)
                    uiLow = uiMid + 1;
                else
                    iFound = static_cast<int>(uiMid);
            } while (uiLow < uiHigh && iFound == -1);
        }

        if (iFound < 0)
        {
            arString = DAT_1458d4ad8;
        }
        else if (pStrings)
        {
            const StringRecord* pRecord = reinterpret_cast<const StringRecord*>(pStrings + pEntries[iFound].uiOffset);
            const unsigned int uiLength = pRecord->uiLength;
            const char* pText = (uiLength > 1) ? pRecord->acText : DAT_1436d9528;
            if (uiLength > 1)
                arString << pText;
            else
                arString = BSFixedStringCS::QEmptyString();
        }
        else
        {
            unsigned int uistrsize = 0;
            unsigned __int64 ui64read = 0;
            BSAutoLock<BSSpinLock> kAutoLock(kLock);
            BSResource::Stream* pFileStream = pStream;   // Q14: the stream read into a local before the seek's arguments
            bool bOK = pFileStream->Seek(uiBaseOffset + pEntries[iFound].uiOffset, BSResource::kSeekBegin, ui64read) == BSResource::kNone
                && pStream->Read(&uistrsize, 4, ui64read);
            if (uistrsize > 1)
            {
                MemoryManager::AutoScrapBuffer buf(uistrsize, 8);
                char* pBuffer = static_cast<char*>(buf.pPtr);
                const unsigned __int64 uiLength = uistrsize;   // Q14: the length widened into a local before the read
                bOK = bOK && pStream->Read(pBuffer, uiLength, ui64read);
                arString << pBuffer;
            }
            else
            {
                arString = BSFixedStringCS::QEmptyString();
            }
            if (!bOK)
                arString = DAT_1458d4ad8;
        }
    }

    if (DAT_1436d95f8)
        TagifyString(arString, auiID);
}
}   // namespace f4m_1401b7e70
