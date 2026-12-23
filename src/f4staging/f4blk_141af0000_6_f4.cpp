// src/f4staging/f4blk_141af0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141af63c0
namespace f4m_141af63c0 {
// src: PC_PDB_2019 0x141af63c0

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSContainer
{
enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};
}

// src: PC_PDB_2019 (template class BSTSmartPointer; the intrusive policy keeps the count in the object)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
// src: PC_PDB_2019 (structure BSResource::FileID, 8 bytes)
struct FileID
{
    uint32_t uiFile;   // 00
    uint32_t uiExt;    // 04
};

// src: PC_PDB_2019 (structure BSResource::ID, 12 bytes)
struct ID : public FileID
{
    uint32_t uiDir;    // 08
};

struct Info;

// src: PDB 1.10.155 (class BSResource::AsyncStream: virtual functions, uiTotalSize, uiFlags, uiMinPacketSize)
class AsyncStream
{
public:
    // src: PC_PDB_2019 (class BSResource::AsyncStream::PacketAlignedBuffer, 0x28 bytes); field names reasoned
    class PacketAlignedBuffer
    {
    public:
        PacketAlignedBuffer(void* apBuffer, uint32_t auiSize) : uiStart(0), uiBufferSize(auiSize), pBuffer(apBuffer), uiRead(0), pCurrent(apBuffer) {}

        uint64_t uiStart;        // 00
        uint32_t uiBufferSize;   // 08
        void* pBuffer;           // 10
        uint64_t uiRead;         // 18
        void* pCurrent;          // 20
    };

    virtual ~AsyncStream();
    virtual int DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
    virtual int DoGetInfo(Info* apInfo);
    virtual void DoClone(BSTSmartPointer<AsyncStream>& arspStream);
    virtual int DoStartRead(void* apBuffer, uint64_t auiOffset, uint64_t auiSize);
    virtual int DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* apBuffer, uint64_t auiSize, uint64_t auiOffset);

    uint32_t uiTotalSize;       // 08
    uint32_t uiFlags;           // 0C
    uint32_t uiMinPacketSize;   // 10
};
}

// The small-array storage: capacity at +0, then the heap pointer or the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;   // out of line
};

// src: PC_PDB_2019 (structure BSAudioInit, 0x50 bytes); only the field used here is named, the rest kept as bytes
struct BSAudioInit
{
    unsigned char AudioCallbacksToHWThread[0x40];   // 00 AudioCallbacks .. uiAudioHWThread
    uint32_t uiStreamingThreshold;                  // 40
    float fDefaultMasterVolume;                     // 44
    bool bRunDisabled;                              // 48
    bool bEnableAudioCache;                         // 49
    bool bEnableAsyncLoads;                         // 4A
};

// src: PC_PDB_2019 (class BSAudioManager, 0x238 bytes); the members before InitSettings kept as bytes
class BSAudioManager
{
public:
    unsigned char MessageListsToHWThread[0x1b0];   // 000 iMessageListIndex .. uiAudioHWThread
    BSAudioInit InitSettings;                      // 1B0
};

// src: PC_PDB_2019 BSAudioManager::QPlatformInstance (no map name)
BSAudioManager* FUN_141ac9a70();

template <class T>
class BSAudioDataSrc
{
public:
    // src: PDB 1.10.155 (finder fields)
    class AsyncStreamFinder
    {
    public:
        int ErrCode;                                         // 00
        const BSResource::ID* rName;                         // 08
        BSTSmartPointer<BSResource::AsyncStream>* rspStream;   // 10
        uint32_t uiFoundExt;                                 // 18
    };

    unsigned char Unknown00[0x10];                           // 00 (layout not in the PDB data at hand)
    BSTSmartPointer<BSResource::AsyncStream> spAsyncStream;  // 10
    unsigned char Unknown18[0x8];                            // 18
};

// the audio file extensions searched for a stream (no map name)
extern BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> > DAT_143842d08;
extern uint32_t DAT_145b0d6e4;   // WavExt.AudID.uiExt (no map name)
extern uint32_t DAT_145b0d704;   // MusExt.AudID.uiExt (no map name)

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    // enumerators not in the PDB data at hand; 1 is set once the first read has started
    enum AsyncOpenState
    {
    };

    bool DoStartAsyncOpen(const BSResource::ID& arFileID);

    unsigned char XA2Format[0x38];                           // 20 RiffFile::XAudio2CompatibleFormat
    unsigned char RiffData[0x40];                            // 58 RiffFile::RiffMetaData
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;   // 98
    uint32_t* pDPDSArray;                                    // C0
    unsigned char LeadBuff[0x10];                            // C8 BSXAudio2DataSrc::XAud2SoundBuffer
    AsyncOpenState eAsyncState;                              // D8
};

// src: PC_PDB_2019 0x141af63c0
bool BSXAudio2DataSrc::DoStartAsyncOpen(const BSResource::ID& arFileID)
{
    AsyncStreamFinder finder;
    MemoryContextScope kContext(0x30);
    bool bResult = false;

    finder.rName = &arFileID;
    finder.ErrCode = 1;
    finder.rspStream = &spAsyncStream;
    DAT_143842d08.ForEach(finder);

    if (finder.ErrCode == 0 && finder.rspStream->pPtr != 0)
    {
        BSResource::AsyncStream* pStream = spAsyncStream.pPtr;
        long iPrevious;
        do
        {
            iPrevious = static_cast<long>(pStream->uiFlags);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pStream->uiFlags), iPrevious | 8, iPrevious) != iPrevious);

        if (pStream->DoOpen() == 0)
        {
            uint32_t uiSize = spAsyncStream->uiTotalSize;
            if (uiSize > FUN_141ac9a70()->InitSettings.uiStreamingThreshold)
            {
                if (finder.uiFoundExt == DAT_145b0d704 || finder.uiFoundExt == DAT_145b0d6e4)
                {
                    const uint32_t uiCap = finder.uiFoundExt == DAT_145b0d704 ? uiSize / 2500 + 0x30080 : 0x30000;
                    if (uiCap < uiSize)
                        uiSize = uiCap;
                }
            }

            const uint32_t uiBufferSize = uiSize + 2 * spAsyncStream->uiMinPacketSize - uiSize % spAsyncStream->uiMinPacketSize;
            AsyncBuffer.uiBufferSize = uiBufferSize;
            const uint64_t uiAllocSize = uiBufferSize;   // Q14: a 64-bit copy of the size for Allocate's 64-bit parameter; passing the 32-bit value directly widens it late (other registers)
            AsyncBuffer.pBuffer = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);

            BSResource::AsyncStream* pReadStream = spAsyncStream.pPtr;
            int iError;
            if (pReadStream->uiFlags & 1)
                iError = 8;
            else
                iError = pReadStream->DoStartPacketAlignedBufferedRead(&AsyncBuffer, uiSize, 0);

            eAsyncState = static_cast<AsyncOpenState>(1);
            bResult = iError == 0;
        }
    }
    return bResult;
}
}   // namespace f4m_141af63c0

// @f4 0x141af6570
namespace f4m_141af6570 {
class BSXAudio2DataSrc;
extern void* FUN_1400030d0(size_t);
extern void* FUN_140027370(size_t);
extern void FUN_140027330(void*);
extern void FUN_140003110(void*);
extern unsigned FUN_141b032f0();
extern void FUN_141b10830(unsigned&, unsigned __int64, unsigned);

namespace BSResource {
class AsyncStream {
  public:
    struct PacketAlignedBuffer {
        unsigned __int64 resultOffset;
        unsigned bufferSize;
        void* packetBuffer;
        unsigned dataRequestSize, dataSize;
        void* dataStart;
        // A failed allocation skips construction and yields a null buffer.
        static void* operator new(size_t size) throw() { return FUN_1400030d0(size); }
        __forceinline explicit PacketAlignedBuffer(unsigned bytes) {
            void* buffer = FUN_140027370(bytes);
            resultOffset = 0;
            bufferSize = bytes;
            packetBuffer = buffer;
            dataStart = buffer;
            dataRequestSize = dataSize = 0;
        }
    };
    int startRead(PacketAlignedBuffer* buffer, unsigned __int64 size, unsigned __int64 offset) {
        return (flags & 1) ? 1 : methods->startRead(this, buffer, size, offset);
    }
    struct Methods {
        void* streamMethods[7];
        int (*startRead)(AsyncStream*, PacketAlignedBuffer*, unsigned __int64, unsigned __int64);
        void* writeMethods[3];
        int (*wait)(AsyncStream*, unsigned __int64&, bool);
    }* methods;
    unsigned totalSize, flags, minPacketSize;
};
}
typedef BSResource::AsyncStream::PacketAlignedBuffer PacketBuffer;
namespace RiffFile {
struct XAudio2CompatibleFormat {
    char format[56];
};
struct RiffMetaData {
    XAudio2CompatibleFormat* rFormatData;
    char CuePointsA[24];
    unsigned uiDataIndex, uiDataSize, uiDPDSIndex, uiDPDSPackets;
    unsigned uiPCMLoopBegin, uiPCMLoopEnd, uiFlags;
    bool valid() const { return (uiFlags & 1) != 0; }
    void invalidate() { uiFlags &= ~1u; }
};
}
// The results argument points to the embedded metadata.
extern void FUN_141b031a0(void*, unsigned, unsigned, RiffFile::RiffMetaData&, unsigned&);

struct AudioPacketMap {
    struct Entry {
        const BSXAudio2DataSrc* key;
        PacketBuffer* buffer;
        Entry* next;
    };
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline bool get(const BSXAudio2DataSrc* key, PacketBuffer*& out) const {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
        Entry* found = 0;
        if (entries) {
            Entry* e = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool present = found != 0;
        if (present)
            out = found->buffer;
        return present;
    }
    __forceinline void remove(const BSXAudio2DataSrc* key) {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
        if (!entries)
            return;
        Entry* e = entries + (static_cast<size_t>(hash) & (capacity - 1));
        if (!e->next)
            return;
        Entry* prev = 0;
        do {
            if (e->key == key) {
                Entry* next = e->next;
                if (next == sentinel) {
                    if (prev)
                        prev->next = sentinel;
                    e->next = 0;
                } else {
                    e->next = 0;
                    memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            prev = e;
            e = e->next;
        } while (e != sentinel);
    }
};
extern AudioPacketMap DAT_143842d88;
extern BSSpinLock DAT_145b0d6d8;
// The growth call receives the same map as insertion.
extern void FUN_141afa3a0(AudioPacketMap*);
struct PreviousValueHandler {};

static inline void initializeEntry(AudioPacketMap::Entry* entry, const BSXAudio2DataSrc* const& key,
                                   PacketBuffer* const& value, AudioPacketMap::Entry* next) {
    entry->key = key;
    entry->buffer = value;
    entry->next = next;
}

// The table and returned slot both point to packet entries.
extern AudioPacketMap::Entry* FUN_141af99e0(AudioPacketMap* self, AudioPacketMap::Entry* apTable);

// The map receiver precedes the entry table, hash and key. The value is passed by reference.
// @f4-second-body 0x141af8380
bool FUN_141af8380(AudioPacketMap* self, AudioPacketMap::Entry* apTable, unsigned auiHashValue,
                   const BSXAudio2DataSrc* const& aKey, PacketBuffer* const& aValue,
                   PreviousValueHandler& arPreviousValueHandler) {
    typedef AudioPacketMap::Entry Entry;
    bool inserted = false;
    if (apTable) {
        Entry* slot = apTable + (size_t(auiHashValue) & (self->capacity - 1));
        if (!slot->next) {
            initializeEntry(slot, aKey, aValue, self->sentinel);
            --self->freeCount;
            inserted = true;
        } else {
            Entry* current = slot;
            do {
                if (current->key == aKey) {
                    current->buffer = aValue;
                    inserted = true;
                    break;
                }
                current = current->next;
            } while (current != self->sentinel);
            if (!inserted) {
                Entry* spare = FUN_141af99e0(self, apTable);
                if (spare) {
                    unsigned hash;
                    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(slot->key), 0);
                    Entry* home = apTable + (size_t(hash) & (self->capacity - 1));
                    if (slot == home) {
                        // The resident owns this bucket. Chain the new entry behind it.
                        initializeEntry(spare, aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        // Move the displaced resident and relink its chain before reusing the bucket.
                        while (home->next != slot)
                            home = home->next;
                        memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                        home->next = spare;
                        initializeEntry(slot, aKey, aValue, self->sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

class BSXAudio2DataSrc {
    void* audioMethods;
    unsigned refCount, flags;
    BSResource::AsyncStream* spAsyncStream;
    void* pExtPayload;
    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    PacketBuffer AsyncBuffer;
    unsigned* pDPDSArray;
    char LeadBuff[16];
    enum AsyncOpenState { Closed, ReadHead, ReadTail, Ready } eAsyncState;

  public:
    bool DoTestAsyncOpenReady();
};
struct FuzHeader {
    unsigned type, version, lipSize;
};

// src: PC_PDB_2019 0x141af6570
bool BSXAudio2DataSrc::DoTestAsyncOpenReady() {
    unsigned __int64 uiread;
    if (spAsyncStream && !spAsyncStream->methods->wait(spAsyncStream, uiread, false)) {
        switch (eAsyncState) {
        case ReadHead: {
            if (AsyncBuffer.dataRequestSize < spAsyncStream->totalSize) {
                flags &= ~(1u << 24);
                flags |= 1u << 25;
            } else {
                flags &= ~(1u << 25);
                flags |= 1u << 24;
            }
            FuzHeader* header = static_cast<FuzHeader*>(AsyncBuffer.dataStart);
            if (header->type == 0x455a5546 || header->type == 0x46555a45) {
                unsigned skip = header->lipSize + sizeof(FuzHeader);
                AsyncBuffer.dataStart = static_cast<char*>(AsyncBuffer.dataStart) + skip;
                AsyncBuffer.dataRequestSize -= skip;
            }
            eAsyncState = Ready;
            unsigned uibytesParsed = 0;
            FUN_141b031a0(AsyncBuffer.dataStart, AsyncBuffer.dataRequestSize, 0, RiffData, uibytesParsed);
            unsigned tail = RiffData.valid() ? spAsyncStream->totalSize - uibytesParsed : 0;
            if (tail > FUN_141b032f0()) {
                unsigned packet = spAsyncStream->minPacketSize;
                unsigned size = (2 * packet - tail % packet) + tail;
                PacketBuffer* pbuf = new PacketBuffer(size);
                if (!spAsyncStream->startRead(pbuf, tail, uibytesParsed)) {
                    BSAutoLock<BSSpinLock> guard(DAT_145b0d6d8);
                    const BSXAudio2DataSrc* const key = this;
                    unsigned hash;
                    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
                    const unsigned hashValue = hash;
                    PreviousValueHandler handler;
                    while (
                        !FUN_141af8380(&DAT_143842d88, DAT_143842d88.entries, hashValue, key, pbuf, handler))
                        FUN_141afa3a0(&DAT_143842d88);
                    eAsyncState = ReadTail;
                } else {
                    FUN_140027330(pbuf->packetBuffer);
                    FUN_140003110(pbuf);
                    RiffData.invalidate();
                }
            }
            break;
        }
        case ReadTail: {
            BSAutoLock<BSSpinLock> guard(DAT_145b0d6d8);
            PacketBuffer* pbuf;
            if (DAT_143842d88.get(this, pbuf)) {
                unsigned uitailBytesParsed;
                FUN_141b031a0(pbuf->dataStart, pbuf->dataRequestSize,
                              spAsyncStream->totalSize - pbuf->dataRequestSize, RiffData, uitailBytesParsed);
                FUN_140027330(pbuf->packetBuffer);
                FUN_140003110(pbuf);
                DAT_143842d88.remove(this);
            } else {
                RiffData.invalidate();
            }
            eAsyncState = Ready;
            break;
        }
        }
    }
    return eAsyncState == Ready;
}
}   // namespace f4m_141af6570
