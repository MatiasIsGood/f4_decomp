// src/f4staging/f4blk_141af0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <new>

// @f4 0x141af6b90
namespace f4m_141af6b90 {
// src: PC_PDB_2019 0x141af6b90 (the function name, its parameter and its local)

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types in this file)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    class StreamBase;
    class AsyncStream;
}

namespace BSExternalAudioIO
{
    // src: PDB 1.10.155
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        unsigned int uiBufferSize;
        unsigned int uiSourceSize;
        unsigned int uiStreamOffset;
        void* pBuffer;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155
    class AsyncStream
    {
    public:
        struct PacketAlignedBuffer
        {
            PacketAlignedBuffer(void* apPacketBuffer, unsigned int auiBufferSize);
            PacketAlignedBuffer();

            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void* pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void* pDataStart;
        };
    };
}

// src: PDB 1.10.155
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    BSAudioDataSrcBase();

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    void SetAsSample() { uiFlags &= ~0x02000000; uiFlags |= 0x01000000; }
    void SetAsStream();
    void SetHasInteriorLoopData();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;

    unsigned int uiFlags;
};

template <class T0, int I1>
class BSTSmallArray;

// src: PDB 1.10.155
template <class T0>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    BSAudioDataSrc();

    virtual ~BSAudioDataSrc();

    static BSTSmallArray<BSResource::ID, 3> PlatformExtensionsA;

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

// src: PDB 1.10.155
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// The wave-format structures are byte-packed: the PDB gives tWAVEFORMATEX a size of 0x12 and XMA2WAVEFORMATEX
// its NumStreams at 0x12, which natural alignment cannot give.
#pragma pack(push, 1)

// src: PDB 1.10.155
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

// src: PDB 1.10.155
struct WAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    union
    {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;
    _GUID SubFormat;
};

// src: PDB 1.10.155
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

#pragma pack(pop)

namespace RiffFile
{
    // src: PDB 1.10.155
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155
    struct RiffMetaData
    {
        RiffMetaData(const RiffMetaData&);
        RiffMetaData(XAudio2CompatibleFormat& arFormatData);
        RiffMetaData& operator=(const RiffMetaData&);

        bool QValid() const { return (uiFlags & 1) != 0; }
        void SetValid(bool abValid);
        void SetBaseRiffRead();
        bool QBaseRiffRead() const;
        void SetFormatRead();
        bool QFormatRead() const;
        void SetFoundPCMLoop();
        bool QFoundPCMLoop() const;
        bool QIsXMA2() const;
        bool QIsxWMA() const;
        void SetNeedsEndian(bool abNeedsEndian);
        bool QNeedsEndian() const;
        bool QAudioDataNeedsEndian() const;

        XAudio2CompatibleFormat& rFormatData;
        BSTArray<unsigned int, BSTArrayHeapAllocator> CuePointsA;
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };

    void ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed);
}

// src: PDB 1.10.155
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    enum AsyncOpenState
    {
        AOS_NONE = 0,
        AOS_READING_HEAD = 1,
        AOS_READING_TAIL = 2,
        AOS_FINISHED = 3,
        AOS_COUNT = 4
    };

    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer();

        unsigned int uiSize;
        unsigned char* pbBuffer;
    };

    BSXAudio2DataSrc(const BSXAudio2DataSrc&);
    BSXAudio2DataSrc();
    BSXAudio2DataSrc& operator=(const BSXAudio2DataSrc&);

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    static const unsigned int uiStreamBufferCountC;
    static const unsigned int uiStreamBufferSizeC;
    static const unsigned int uiStreamSizeC;

    bool InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload);

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

// src: PC_PDB_2019 0x141af6b90
bool BSXAudio2DataSrc::InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload)
{
    bool bResult = false; // Q14: the result returned at the single exit, kept for the bytes (the PDB lists no such local); the early-return form measured 275 B against 312 B
    pExtPayload = apPayload;

    if (apPayload && apPayload->pBuffer)
    {
        unsigned int uibytesParsed = 0;
        RiffFile::ScanRiff(apPayload->pBuffer, apPayload->uiBufferSize, 0, RiffData, uibytesParsed);
        bResult = RiffData.QValid();
        if (bResult)
        {
            unsigned char* pBuffer = static_cast<unsigned char*>(apPayload->pBuffer); // the payload buffer viewed as bytes, read again after the array allocation and the copy (written at each use it is 310 B against 312 B)

            if (0x161 == XA2Format.WavFmt.Format.wFormatTag) // WAVE_FORMAT_WMAUDIO2 (xWMA)
            {
                bResult = RiffData.uiDPDSPackets && XA2Format.WavFmt.Format.nBlockAlign &&
                    RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign == RiffData.uiDPDSPackets;
                if (bResult)
                {
                    pDPDSArray = new unsigned int[RiffData.uiDPDSPackets];
                    memcpy_s(pDPDSArray, RiffData.uiDPDSPackets * sizeof(unsigned int),
                        pBuffer + RiffData.uiDPDSIndex, RiffData.uiDPDSPackets * sizeof(unsigned int));
                }
            }

            if (bResult)
            {
                LeadBuff.uiSize = RiffData.uiDataSize;
                LeadBuff.pbBuffer = pBuffer + RiffData.uiDataIndex;
                SetAsSample();
            }
        }
    }

    return bResult;
}
}   // namespace f4m_141af6b90

// @f4 0x141af6cd0
namespace f4m_141af6cd0 {
// Reports a start/end range for the object depending on its type (+0x20): type 1 uses its explicit range when flag
// bit 3 (+0x90) is set, otherwise 0 to FUN_141af6d40; type 0x166 uses offset/length at +0x48. Real name unknown.

struct Ranged141af6cd0
{
    void GetRange(uint32_t& start, uint32_t& end);
    uint32_t FUN_141af6d40();

    bool HasExplicitRange() const { return (flags >> 3) & 1; }

    char unk00[0x20];
    uint16_t type;            // 20
    char unk22[0x48 - 0x22];
    uint32_t offset;          // 48
    uint32_t length;          // 4c
    char unk50[0x88 - 0x50];
    uint32_t rangeStart;      // 88
    uint32_t rangeEnd;        // 8c
    uint32_t flags;           // 90
};

void Ranged141af6cd0::GetRange(uint32_t& start, uint32_t& end)
{
    switch (type) {
    case 1:
        if (HasExplicitRange()) {
            start = rangeStart;
            end = rangeEnd;
        } else {
            start = 0;
            end = FUN_141af6d40();
        }
        break;
    case 0x166:
        start = offset;
        end = length + offset;
        break;
    }
}
}   // namespace f4m_141af6cd0

// @f4 0x141af6d40
namespace f4m_141af6d40 {
struct AudioXmaFormat
{
    unsigned short formatTag;
    unsigned short channels;
    unsigned int samplesPerSecond;
    unsigned int averageBytesPerSecond;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
    unsigned short extensionSize;
    unsigned short numStreams;
    unsigned int channelMask;
    unsigned int samplesEncoded;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetTotalSamples() const;

private:
    unsigned char audioSourceState[0x20];
    AudioXmaFormat format;
    unsigned char streamState[0x40];
    unsigned int audioBytes;
    unsigned int xmaBlockSize;
    unsigned int packetCount;
    unsigned char packetStreamState[0x38];
    const unsigned int* decodedPacketCumulativeBytes;
};

// src: PC_PDB_2019 0x141af6d40
unsigned int BSXAudio2DataSrc::GetTotalSamples() const
{
    unsigned int samples = 0;
    switch (format.formatTag) {
    case 0x166: // XMA2
        samples = format.samplesEncoded;
        break;
    case 0x161: // WMAudio2
        samples = decodedPacketCumulativeBytes[packetCount - 1] * 8 / (format.channels * format.bitsPerSample);
        break;
    case 0x1: // PCM
        samples = audioBytes / format.blockAlign;
        break;
    }
    return samples;
}
}   // namespace f4m_141af6d40

// @f4 0x141af6da0
namespace f4m_141af6da0 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x40 for types 1, 0x161 and 0x166, else 0.
struct FUN_141af6da0_Value
{
    uint32_t FUN_141af6da0() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0x1e];
    uint32_t value; // 0x40
};

uint32_t FUN_141af6da0_Value::FUN_141af6da0() const
{
    switch (type)
    {
    case 1:
        return 0;
    case 0x161:
        return 0;
    case 0x166:
        return value;
    }
    return 0;
}
}   // namespace f4m_141af6da0

// @f4 0x141af6dd0
namespace f4m_141af6dd0 {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t type;
    uint16_t unknown022;
    uint8_t unknown024[0x8];
    uint16_t unknown02c;
    uint16_t unknown02e;
    uint8_t unknown030[0x54];
    uint32_t count;
    uint8_t unknown088[0x38];
    uint32_t* values;
};

uint32_t FUN_141af6dd0(Object* object, uint32_t value)
{
    uint32_t result = 0;
    switch (object->type)
    {
    case 1:
        result = object->unknown02c * value;
        break;
    case 0x161:
        {
            uint32_t scaled = (object->unknown02e * object->unknown022 >> 3) * value;
            uint32_t count = object->count - 1;
            uint32_t index = 0;
            if (count != 0)
            {
                uint32_t* current = object->values;
                do
                {
                    if (*current > scaled)
                        break;
                    ++index;
                    ++current;
                } while (index < count);
            }
            return index * object->unknown02c;
        }
    }
    return result;
}
}   // namespace f4m_141af6dd0

// @f4 0x141af6e40
namespace f4m_141af6e40 {
struct XAudio2CompatibleFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned int nSamplesPerSec;
    unsigned int nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetSampleIndexForDataOffset(unsigned int auiDataOffset) const;

private:
    unsigned char pad00[0x20];
    XAudio2CompatibleFormat XA2Format;
    unsigned char pad34[0xc0 - 0x20 - 0x14];
    unsigned int* pDPDSArray;
};

// src: PC_PDB_2019 0x141af6e40
unsigned int BSXAudio2DataSrc::GetSampleIndexForDataOffset(unsigned int auiDataOffset) const
{
    unsigned int result = 0;

    switch (XA2Format.wFormatTag)
    {
    case 1:
        result = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        break;

    case 0x161:
    {
        int bytesPerBlock = (XA2Format.nChannels * XA2Format.wBitsPerSample) >> 3;
        unsigned int block = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        if (block != 0)
            result = pDPDSArray[block - 1];
        result = result / bytesPerBlock;
        break;
    }
    }

    return result;
}
}   // namespace f4m_141af6e40

// @f4 0x141af6eb0
namespace f4m_141af6eb0 {
struct Format_141af6eb0 {
    char unk00[0x24];
    unsigned int rate;  // 24
};

// src: reasoned; converts a sample count to milliseconds at the format rate. Name unknown.
unsigned int FUN_141af6eb0(void* format, unsigned int samples)
{
    return (unsigned int)(1000.0f / (float)static_cast<Format_141af6eb0*>(format)->rate * (float)samples);
}
}   // namespace f4m_141af6eb0

// @f4 0x141af6ef0
namespace f4m_141af6ef0 {
extern float DAT_143842d44;

// Stand-in for the owning object: the value used as scale is at offset 0x24.
struct ScaleOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;

    int64_t FUN_141af6ef0(uint32_t a2);
};

int64_t ScaleOwner::FUN_141af6ef0(uint32_t a2) {
    return (int64_t)(unk24 * DAT_143842d44 * a2);
}
}   // namespace f4m_141af6ef0

// @f4 0x141af6f20
namespace f4m_141af6f20 {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t unknown020;
};

void FUN_141af6f20(Object* object, uint32_t* value, bool roundUp)
{
    uint32_t alignment = 0;
    switch (object->unknown020)
    {
    case 1:
    case 0x161:
        alignment = 0;
        break;
    case 0x166:
        alignment = 0x80;
        break;
    default:
        return;
    }

    if (alignment != 0)
    {
        uint32_t aligned = *value - (*value & (alignment - 1));
        if (roundUp)
        {
            aligned += alignment;
        }
        *value = aligned;
    }
}
}   // namespace f4m_141af6f20

// @f4 0x141af6f60
namespace f4m_141af6f60 {
extern "C" unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

struct Marker
{
    int saved;
    Marker(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

namespace BSResource
{
    struct AsyncStream
    {
        struct PacketAlignedBuffer
        {
            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void *pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void *pDataStart;
        };

        virtual ~AsyncStream();
        virtual int DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey();
        virtual int DoGetInfo(void*);
        virtual void DoClone(void*);
        virtual int DoStartRead(void*, unsigned __int64, unsigned __int64);
        virtual int DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* aBuffer, unsigned __int64 aSize, unsigned __int64 aOffset);
        virtual int DoStartWrite(const void*, unsigned __int64, unsigned __int64);
        virtual int DoTruncate(unsigned __int64);
        virtual int DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int);
        virtual int DoWait(unsigned __int64* aBytesRead, bool abFlag);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
        unsigned int uiMinPacketSize;
    };
}

namespace RiffFile
{
    struct WaveFmt
    {
        unsigned short wFormatTag;
        unsigned short nChannels;
        unsigned int nSamplesPerSec;
        unsigned int nAvgBytesPerSec;
        unsigned short nBlockAlign;
        unsigned short wBitsPerSample;
        unsigned short cbSize;
    };

    union XAudio2CompatibleFormat
    {
        WaveFmt Format;
        unsigned char pad[56];
    };

    struct RiffMetaData
    {
        void* rFormatData;
        void* cuePoints[3];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
    };
}

class BSXAudio2DataSrc
{
public:
    struct StreamPacket
    {
        unsigned int uiRefCount;
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        BSResource::AsyncStream::PacketAlignedBuffer AlignedReadBuffer;
    };

    bool StartReadFromStream(StreamPacket& arPacket);

    void* vtable;
    unsigned int uiFlags;
    unsigned int padC;
    BSResource::AsyncStream* spAsyncStream;
    void* pExtPayload;
    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
};

// src: PC_PDB_2019 0x141af6f60
bool BSXAudio2DataSrc::StartReadFromStream(StreamPacket& arPacket)
{
    Marker marker(0x30);

    unsigned int v6 = this->RiffData.uiDataIndex + arPacket.uiDataOffset;
    unsigned __int64 v8 = arPacket.AlignedReadBuffer.uiBufferSize - 2 * this->spAsyncStream->uiMinPacketSize;
    v8 -= v8 % this->XA2Format.Format.nBlockAlign;
    unsigned __int64 v7 = this->RiffData.uiDataSize - arPacket.uiDataOffset;
    if (v8 < v7)
    {
        v7 = v8;
    }
    arPacket.uiPlaybackBufferUtilization = (unsigned int)v7;

    unsigned __int64 bytesRead;
    Marker waitMarker(0x30);
    int err = this->spAsyncStream->DoWait(&bytesRead, false);
    DAT_146a8c9c0 = waitMarker.saved;

    if (err == 0)
    {
        BSResource::AsyncStream* pPtr = this->spAsyncStream;
        if ((pPtr->uiFlags & 1) == 0 && pPtr->DoStartPacketAlignedBufferedRead(&arPacket.AlignedReadBuffer, v7, v6) == 0)
        {
            DAT_146a8c9c0 = marker.saved;
            return true;
        }
    }

    DAT_146a8c9c0 = marker.saved;
    return false;
}
}   // namespace f4m_141af6f60
