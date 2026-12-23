// src/f4staging/f4blk_141ca0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

// @f4 0x141caf050
namespace f4m_141caf050 {
extern void* DAT_145fff158;
void FUN_141cb8ff0(void*, void*);

void FUN_141caf050(void* apArg1)
{
    FUN_141cb8ff0(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caf050

// @f4 0x141caf070
namespace f4m_141caf070 {
extern unsigned __int64 DAT_145fff158;
void FUN_141cb98b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void FUN_141caf070(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	FUN_141cb98b0(DAT_145fff158, auiArg0, auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4);
}
}   // namespace f4m_141caf070

// @f4 0x141caf0d0
namespace f4m_141caf0d0 {
extern void* DAT_145fff158;
void FUN_141cb9b80(void*, void*, int, int);

void FUN_141caf0d0(void* apArg1, int apArg2, int apArg3)
{
    FUN_141cb9b80(DAT_145fff158, apArg1, apArg2, apArg3);
}
}   // namespace f4m_141caf0d0

// @f4 0x141caf0f0
namespace f4m_141caf0f0 {
struct Object;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x28];
	unsigned int u40;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};



void FUN_141caf0f0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = apThis->u40;
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = v0;
}
}   // namespace f4m_141caf0f0

// @f4 0x141caf110
namespace f4m_141caf110 {
struct Entry_141caf110 {
    char unk00[0x10];
    unsigned short first;   // 10
    unsigned short second;  // 12
    char unk14[4];
};

struct Object_141caf110 {
    char unk00[8];
    Entry_141caf110* entries;  // 08
    char unk10[0x3c];
    unsigned int indexA;       // 4c
    unsigned int indexB;       // 50
};

// src: reasoned; reads the first value of entry indexA and the second value of entry indexB. Name unknown.
void FUN_141caf110(Object_141caf110* object, unsigned int* first, unsigned int* second)
{
    *first = object->entries[object->indexA].first;
    *second = object->entries[object->indexB].second;
}
}   // namespace f4m_141caf110

// @f4 0x141caf140
namespace f4m_141caf140 {
struct Owner_FUN_141caf140;

void FUN_141caf2c0(void* a, Owner_FUN_141caf140* self, void* arg);
void FUN_141caf820(void* a, Owner_FUN_141caf140* self, void* arg);

struct Owner_FUN_141caf140
{
    char pad0[0x18];
    void* first;    // 0x18
    void* second;   // 0x20

    void FUN_141caf140(void* arg);
};

void Owner_FUN_141caf140::FUN_141caf140(void* arg)
{
    if (first)
        FUN_141caf2c0(first, this, arg);
    else if (second)
        FUN_141caf820(second, this, arg);
}
}   // namespace f4m_141caf140

// @f4 0x141caf180
namespace f4m_141caf180 {
// One 0x18-byte entry of the animation table.  src: reasoned name
struct Entry {
    char pad00[0x10];
    uint16_t field10;   // +0x10
    uint16_t field12;   // +0x12
    char pad14[4];
};

// The animation state.  src: reasoned name
struct State {
    char pad00[8];
    Entry* entries;     // +0x08
    char pad10[8];
    void* field18;      // +0x18
    void* field20;      // +0x20
    char pad28[0x1c];
    uint32_t field44;   // +0x44
    uint32_t field48;   // +0x48
    uint32_t field4c;   // +0x4c
    uint32_t field50;   // +0x50
};

extern "C" bool FUN_141caf3f0(void* owner, State* self);
extern "C" bool FUN_141cafb10(void* owner, State* self);

// Reports the current frame's two 16-bit values and the frame advance result.
// src: reasoned name
bool FUN_141caf180(State* self, uint32_t* frame, uint32_t* value)
{
    Entry* entries = self->entries;
    bool advanced = false;

    uint32_t index = self->field4c;
    uint16_t current = entries[index].field10;
    self->field44 = 0;
    self->field48 = current;

    uint32_t nextIndex = self->field50;
    *value = entries[nextIndex].field12;

    if (self->field18 != NULL)
        advanced = FUN_141caf3f0(self->field18, self);
    else if (self->field20 != NULL)
        advanced = FUN_141cafb10(self->field20, self);

    *frame = self->field48;

    return advanced;
}
}   // namespace f4m_141caf180

// @f4 0x141caf2a0
namespace f4m_141caf2a0 {
// Does nothing (an empty override or callback).
void FUN_141caf2a0()
{
}
}   // namespace f4m_141caf2a0

// @f4 0x141caf2b0
namespace f4m_141caf2b0 {
// Always false (a trivial override).
bool FUN_141caf2b0()
{
    return false;
}
}   // namespace f4m_141caf2b0

// @f4 0x141caf2c0
namespace f4m_141caf2c0 {
namespace BSTextureStreamer {

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void Reserved01() = 0;
    virtual void SetOutputSize(unsigned size) = 0;
    virtual void SetInputSize(unsigned size) = 0;
    virtual void Reserved04() = 0;
    virtual bool HasInput() = 0;
    virtual void SetInput(const char* data) = 0;
    virtual void Reserved07() = 0;
    virtual void Uninitialize() = 0;
    virtual bool Reset() = 0;
    virtual size_t GetOutputPosition() = 0;
    virtual void SetOutput(char* data) = 0;
    virtual bool Read() = 0;

    bool needsShadowBuffer;
};

struct MipChunk {
    uint64_t fileOffset;
    unsigned packedSize;
    unsigned unpackedSize;
    unsigned short firstMip;
    unsigned short lastMip;
};

struct Stream {
    StreamDetailI* detail;
    const MipChunk* chunks;
    const unsigned* outputSizes;
    char unknownStreamState[0x2c];
    unsigned currentChunk;
    unsigned currentMip;
    unsigned firstRequestedChunk;
    unsigned lastRequestedChunk;
};

bool DecompressThroughShadowBuffer(Stream& stream, char*& destination);

class PreloadState {
public:
    bool ReadMipsToTexture(Stream& stream, char* destination);

private:
    const char* input;
    const char* currentInput;
};

// src: PC_PDB_2019 0x141caf2c0
bool PreloadState::ReadMipsToTexture(Stream& stream, char* destination)
{
    char* output = destination;
    stream.currentChunk = 0;
    currentInput = input;
    bool success = true;
    if (stream.currentChunk < stream.firstRequestedChunk) {
        do {
            output += stream.outputSizes[stream.currentChunk++];
        } while (stream.currentChunk < stream.firstRequestedChunk);
        destination = output;
    }

    const unsigned lastChunk = stream.lastRequestedChunk;
    while (stream.currentChunk <= lastChunk && success) {
        stream.detail->SetInputSize(stream.chunks[stream.currentChunk].packedSize);
        stream.detail->SetInput(currentInput);
        if (!stream.detail->needsShadowBuffer) {
            stream.detail->SetOutput(output);
            success = stream.detail->Read();
            output += stream.outputSizes[stream.currentChunk];
            destination = output;
        } else {
            success = DecompressThroughShadowBuffer(stream, destination);
            output = destination;
        }

        currentInput += stream.chunks[stream.currentChunk].packedSize;
        ++stream.currentChunk;
        stream.detail->Reset();
        stream.detail->SetOutputSize(0);
    }
    return success;
}

}
}   // namespace f4m_141caf2c0

// @f4 0x141caf3f0
namespace f4m_141caf3f0 {
struct Entry_141caf3f0
{
    uint64_t unk00;
    uint32_t size;  // 0x08
    uint32_t unk0C;
    uint64_t unk10;
};

struct Sink_141caf3f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Begin(uint32_t size); // slot 3
    virtual void unk04();
    virtual void unk05();
    virtual void Write(void* data);    // slot 6

    bool direct; // 0x08
};

struct Context_141caf3f0
{
    Sink_141caf3f0*  sink;    // 0x00
    Entry_141caf3f0* entries; // 0x08
    uint8_t          unk10[0x34];
    uint32_t         index;   // 0x44
    uint32_t         unk48;
    uint32_t         count;   // 0x4C
};

struct Buffer_141caf3f0
{
    bool FUN_141caf3f0(Context_141caf3f0* context);

    void*    start;   // 0x00
    void*    current; // 0x08
    uint64_t unk10;
    void*    copy;    // 0x18
};

// Rewinds the buffer and writes it to the context's sink, through a copy when the sink is not direct.
bool Buffer_141caf3f0::FUN_141caf3f0(Context_141caf3f0* context)
{
    context->index = 0;
    current = start;
    while (context->index < context->count)
    {
        ++context->index;
    }
    context->sink->Begin(context->entries[context->index].size);
    context->sink->Write(current);
    if (!context->sink->direct)
    {
        uint32_t size = context->entries[context->index].size;
        memcpy_s(copy, size, current, size);
        context->sink->Write(copy);
    }
    return true;
}
}   // namespace f4m_141caf3f0

// @f4 0x141caf490
namespace f4m_141caf490 {
namespace BSTextureStreamer {

struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void vfn1();
    virtual void ResetInput(uint32_t);
    virtual void SetAvailIn(uint32_t);
    virtual void SetAvailOut(uint32_t);
    virtual bool HasAvailIn() const;
    virtual void SetNextIn(void*);
    virtual void vfn7();
    virtual void vfn8();
    virtual void ResetStream();
    virtual size_t GetTotalOut() const;
    virtual void SetNextOut(void*);
    virtual bool Decompress();

    bool isSoftware;
};

struct PreloadState;
struct ReadState;
class BSEventFlag;

struct Stream {
    StreamDetailI* pStreamDetail;
    const ChunkDesc* pChunkA;
    const uint32_t* puiUncompressedSizesA;
    PreloadState* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    uint32_t uiShadowBufferSize;
    uint32_t uiShadowAvail;
    uint32_t uiChunkCount;
    uint32_t uiCurrentChunk;
    uint32_t uiCurrentMip;
    uint32_t uiFirstAvailChunk;
    uint32_t uiLastAvailChunk;
};

struct PreloadState {
    void* pInputBuffer;
    char* pInputPos;
    char* pShadowPos;
    void* pShadowBuffer;

    bool ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize);
};

// src: PC_PDB_2019 0x141caf490
bool PreloadState::ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize) {
    bool bOk = true;
    while (auiDestSize != 0 && bOk) {
        if (arStream.uiShadowAvail == 0) {
            pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
            if (!arStream.pStreamDetail->isSoftware) {
                if (!arStream.pStreamDetail->HasAvailIn()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    uint32_t sz = arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    memcpy_s(pShadowBuffer, sz, pInputPos, sz);
                    arStream.pStreamDetail->SetNextIn(pShadowBuffer);
                    arStream.pStreamDetail->SetAvailIn(sz);
                }
                arStream.uiShadowAvail = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
                arStream.pStreamDetail->SetNextOut(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Decompress();
                arStream.pStreamDetail->SetAvailIn(0);
            } else {
                if (!arStream.pStreamDetail->HasAvailIn()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->ResetStream();
                    arStream.pStreamDetail->ResetInput(0);
                    arStream.pStreamDetail->SetAvailIn(arStream.pChunkA[arStream.uiCurrentChunk].uiSize);
                    arStream.pStreamDetail->SetNextIn(pInputPos);
                }
                size_t prevOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetNextOut(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Decompress();
                if (bOk) {
                    arStream.uiShadowAvail = static_cast<uint32_t>(arStream.pStreamDetail->GetTotalOut() - prevOut);
                }
            }
        }
        if (arStream.uiShadowAvail != 0) {
            size_t toCopy = arStream.uiShadowAvail;
            if (auiDestSize < toCopy) {
                toCopy = auiDestSize;
            }
            if (apDest) {
                memcpy_s(apDest, toCopy, pShadowPos, toCopy);
                apDest = static_cast<char*>(apDest) + toCopy;
            }
            pShadowPos += toCopy;
            auiDestSize -= toCopy;
            arStream.uiShadowAvail -= static_cast<uint32_t>(toCopy);
        }
    }
    ++arStream.uiCurrentMip;
    if (!bOk || arStream.uiCurrentMip > arStream.pChunkA[arStream.uiLastAvailChunk].usMipLast) {
        arStream.pStreamDetail->ResetStream();
        arStream.pStreamDetail->ResetInput(0);
    }
    return bOk;
}

}  // namespace BSTextureStreamer
}   // namespace f4m_141caf490

// @f4 0x141caf6c0
namespace f4m_141caf6c0 {
class BSEventFlag;

namespace BSTextureStreamer
{
    struct PreloadState;
    struct ReadState;

    // One compressed chunk of a streamed texture.  src: modding community (the BA2 texture chunk record)
    struct ChunkDesc
    {
        unsigned __int64 uiOffset;       // 0x00
        unsigned int uiPackedSize;       // 0x08
        unsigned int uiUnpackedSize;     // 0x0c
        unsigned short usMipFirst;       // 0x10
        unsigned short usMipLast;        // 0x12
        unsigned int uiPad14;            // 0x14
    };

    // The decompressor behind a stream (zlibStreamDetail in the game).  src: PC_PDB_2019 (StreamDetailI, vtable
    // 0x142e2ef88); the slot names are reasoned from the zlib stream fields they set, except Uninitialize
    class StreamDetailI
    {
    public:
        virtual ~StreamDetailI();                                   // 0x00
        virtual void Initialize();                                  // 0x08
        virtual void SetTotalOut(int aiTotalOut);                   // 0x10
        virtual void SetAvailableIn(unsigned int auiAvailableIn);   // 0x18
        virtual void SetAvailableOut(unsigned int auiAvailableOut); // 0x20
        virtual bool InputAvailable();                              // 0x28
        virtual void SetInputBuffer(void* apBuffer);                // 0x30
        virtual void Virtual38();                                   // 0x38
        virtual void Uninitialize();                                // 0x40
        virtual void Reset();                                       // 0x48
        virtual unsigned __int64 GetTotalOut();                     // 0x50
        virtual void SetOutputBuffer(void* apBuffer);               // 0x58
        virtual bool Inflate();                                     // 0x60
    };

    // src: PC_PDB_2019 (Stream, 0x58 bytes)
    struct Stream
    {
        StreamDetailI* pStreamDetail;               // 0x00
        const ChunkDesc* pChunkA;                   // 0x08
        const unsigned int* puiUncompressedSizesA;  // 0x10
        PreloadState* pPreload;                     // 0x18
        ReadState* pRead;                           // 0x20
        BSEventFlag* pEventFlag;                    // 0x28
        void* pShadowBuffer;                        // 0x30
        unsigned int uiShadowBufferSize;            // 0x38
        unsigned int uiShadowAvail;                 // 0x3c
        unsigned int uiChunkCount;                  // 0x40
        unsigned int uiCurrentChunk;                // 0x44
        unsigned int uiCurrentMip;                  // 0x48
        unsigned int uiFirstAvailChunk;             // 0x4c
        unsigned int uiLastAvailChunk;              // 0x50
    };

    // src: PC_PDB_2019 (PreloadState, 0x20 bytes)
    struct PreloadState
    {
        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);

        void* pInputBuffer;   // 0x00
        char* pInputPos;      // 0x08
        char* pShadowPos;     // 0x10
        void* pShadowBuffer;  // 0x18
    };
}

// src: PC_PDB_2019 0x141caf6c0
// Moves the shadow position on by aSkipCount bytes of decompressed data, inflating more chunks as needed; on a failed
// inflate the decompressor is reset.
bool BSTextureStreamer::PreloadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount)
{
    bool bStreamOk = true;
    if (aSkipCount)
    {
        while (aSkipCount && bStreamOk)
        {
            if (arStream.uiShadowAvail == 0)
            {
                pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
                if (!arStream.pStreamDetail->InputAvailable())
                {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiPackedSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->Reset();
                    arStream.pStreamDetail->SetTotalOut(0);
                    arStream.pStreamDetail->SetAvailableIn(arStream.pChunkA[arStream.uiCurrentChunk].uiPackedSize);
                    arStream.pStreamDetail->SetInputBuffer(pInputPos);
                }
                const unsigned __int64 uiStartOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
                const bool bInflated = arStream.pStreamDetail->Inflate();
                if (bInflated)
                    arStream.uiShadowAvail = static_cast<unsigned int>(arStream.pStreamDetail->GetTotalOut() - uiStartOut);
                bStreamOk = bInflated;
            }

            if (arStream.uiShadowAvail)
            {
                const unsigned __int64 uiSkip = aSkipCount < arStream.uiShadowAvail ? aSkipCount : arStream.uiShadowAvail;
                pShadowPos += uiSkip;
                aSkipCount -= uiSkip;
                arStream.uiShadowAvail -= static_cast<unsigned int>(uiSkip);
            }
        }
        if (!bStreamOk)
        {
            arStream.pStreamDetail->Reset();
            arStream.pStreamDetail->SetTotalOut(0);
        }
    }
    return bStreamOk;
}
}   // namespace f4m_141caf6c0

// @f4 0x141caf820
namespace f4m_141caf820 {
struct Reader;
struct ReaderMethods {
  void *beforeSelect[2];
  void (*select)(Reader *, unsigned);
  void (*setLength)(Reader *, unsigned);
  void *beforeSource[2];
  void (*setSource)(Reader *, void *);
  void *beforeReset[2];
  void (*reset)(Reader *);
  void *beforeOffset;
  void (*setOffset)(Reader *, unsigned __int64);
  bool (*process)(Reader *);
};
struct Reader {
  ReaderMethods *methods;
  bool chunked;
};
struct AsyncIO;
struct AsyncMethods {
  void *beforeStart[12];
  void (*start)(AsyncIO *, void *, unsigned __int64, unsigned __int64, unsigned,
                unsigned *, unsigned *, void *);
  void (*complete)(AsyncIO *, unsigned *, unsigned, void *);
};
struct AsyncIO {
  AsyncMethods *methods;
  unsigned state, flags;
};
struct Range {
  unsigned __int64 offset;
  unsigned packed, unpacked;
  void *context;
};
struct Request {
  Reader *reader;
  Range *ranges;
  unsigned *sizes;
  char rangeState[0x10];
  void *context;
  char taskState[0x14];
  unsigned current, count, first, last;
  bool FUN_141cb01c0(unsigned __int64 *);
  void advance(unsigned &pending) {
    ++current;
    pending = ranges[current].packed;
    reader->methods->reset(reader);
    reader->methods->select(reader, 0);
  }
};
struct StreamTransfer {
  void *buffers[2];
  AsyncIO *stream;
  unsigned __int64 outputOffset, fileOffset;
  unsigned tickets[2], amounts[2];
  unsigned chunkSize, unread, pending, transferState, readBuffer, writeBuffer,
      requested;
  unsigned remaining, rangesLeft, nextRange, priority;
  void FUN_141cb0030(Request *);
  void start(Request &req, unsigned amount) {
    if (!(stream->flags & 1))
      stream->methods->start(stream, buffers[0], amount, fileOffset, priority,
                             tickets, amounts, req.context);
  }
  void complete(Request &req) {
    FUN_141cb0030(&req);
    stream->methods->complete(stream, &tickets[writeBuffer],
                              amounts[writeBuffer], req.context);
    amounts[writeBuffer] = 0;
    tickets[writeBuffer] = 0;
  }
  bool FUN_141caf820(Request &, unsigned __int64);
};
bool StreamTransfer::FUN_141caf820(Request &req, unsigned __int64 offset) {
  for (req.current = 0; req.current < req.first; ++req.current)
    offset += req.sizes[req.current];
  unsigned last = req.last;
  unsigned &firstTicket = tickets[0];
  unsigned &firstAmount = amounts[0];
  firstTicket = tickets[1] = 0;
  firstAmount = 0;
  amounts[1] = 0;
  readBuffer = writeBuffer = 0;
  outputOffset = offset;
  pending = unread = req.ranges[req.current].packed;
  fileOffset = req.ranges[req.current].offset;
  nextRange = req.current;
  rangesLeft = remaining = last - req.current + 1;
  bool success;
  if (!req.reader->chunked) {
    start(req, pending);
    unread -= pending;
    fileOffset += pending;
    do {
      complete(req);
      req.reader->methods->setLength(req.reader, pending);
      req.reader->methods->setSource(req.reader, buffers[writeBuffer]);
      req.reader->methods->setOffset(req.reader, outputOffset);
      success = req.reader->methods->process(req.reader);
      pending = 0;
      outputOffset += req.ranges[req.current].unpacked;
      writeBuffer ^= 1;
      if (--remaining)
        req.advance(pending);
    } while (remaining && success);
  } else {
    requested = pending < chunkSize ? pending : chunkSize;
    start(req, requested);
    unread -= requested;
    fileOffset += requested;
    do {
      complete(req);
      unsigned amount = chunkSize;
      if (pending < amount)
        amount = pending;
      if (amount) {
        pending -= amount;
        req.reader->methods->setLength(req.reader, amount);
        req.reader->methods->setSource(req.reader, buffers[writeBuffer]);
        success = req.FUN_141cb01c0(&outputOffset);
        writeBuffer ^= 1;
        if (!pending && --remaining)
          req.advance(pending);
      } else
        success = false;
    } while (remaining && success);
  }
  return success;
}
}   // namespace f4m_141caf820

// @f4 0x141cafb10
namespace f4m_141cafb10 {
// src: PC_PDB_2019 0x141cafb10

class BSEventFlag;

// The read stream the texture streamer reads from.
class BSResourceStream {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void FUN_03(void* apArg);
    virtual void FUN_04();
    virtual void FUN_05();
    virtual void FUN_06();
    virtual void FUN_07();
    virtual void FUN_08();
    virtual void FUN_09();
    virtual void FUN_0a();
    virtual void FUN_0b();
    virtual void DoBeginRead(void* apDest, unsigned int auiSize, unsigned __int64 auiOffset,
                             unsigned int auiPriority, volatile unsigned int* apuiTags,
                             unsigned int* apuiTagVals, BSEventFlag* apEventFlag);

    int unk08;
    unsigned int unk0c;
};

// The stream's private detail object.
class BSStreamDetail {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void FUN_03(void* apArg);
};

struct BSTextureStreamer {
    struct ChunkDesc;
    struct Stream;
    struct ReadState;
};

struct BSTextureStreamer::ChunkDesc {
    unsigned __int64 uiOffset;
    unsigned int uiUncompressedSize;
    unsigned int uiCompressedSize;
    unsigned int uiChunkIndex;
    unsigned int uiFlags;
};

struct BSTextureStreamer::Stream {
    BSStreamDetail* pStreamDetail;
    const ChunkDesc* pChunkA;
    const unsigned int* puiUncompressedSizesA;
    void* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    unsigned int uiShadowBufferSize;
    unsigned int uiShadowAvail;
    unsigned int uiChunkCount;
    unsigned int uiCurrentChunk;
    unsigned int uiCurrentMip;
    unsigned int uiFirstAvailChunk;
    unsigned int uiLastAvailChunk;
};

struct BSTextureStreamer::ReadState {
    void* pBuffers[2];
    BSResourceStream* spStream;
    char* pCurrentOut;
    unsigned __int64 uiPos;
    volatile unsigned int uiTags[2];
    unsigned int uiTagVals[2];
    unsigned int uiBufferSize;
    unsigned int uiRemainFetch;
    unsigned int uiRemainIn;
    unsigned int uiUncompSize;
    unsigned int uiWhichFetch;
    unsigned int uiWhichWait;
    unsigned int uiToFetch;
    unsigned int uiChunkRemain;
    unsigned int uiChunkToFetch;
    unsigned int uiFetchingChunk;
    unsigned int uiPriority;

    bool BeginMipIteration(BSTextureStreamer::Stream& arStream);
};

bool BSTextureStreamer::ReadState::BeginMipIteration(BSTextureStreamer::Stream& arStream)
{
    while (arStream.uiCurrentChunk < arStream.uiFirstAvailChunk)
        arStream.uiCurrentChunk++;

    pCurrentOut = static_cast<char*>(arStream.pShadowBuffer);
    uiTags[0] = uiTags[1] = 0;
    uiTagVals[0] = uiTagVals[1] = 0;

    unsigned __int64 uiOffset = arStream.pChunkA[arStream.uiCurrentChunk].uiOffset;
    uiPos = uiOffset;

    unsigned int uiChunkSize = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
    uiWhichFetch = 0;
    uiWhichWait = 0;
    uiRemainFetch = uiChunkSize;
    uiRemainIn = uiChunkSize;
    uiToFetch = uiChunkSize < uiBufferSize ? uiChunkSize : uiBufferSize;

    unsigned int uiChunksAvail = arStream.uiLastAvailChunk - arStream.uiCurrentChunk + 1;
    uiChunkRemain = uiChunksAvail;
    uiChunkToFetch = uiChunksAvail;
    uiFetchingChunk = arStream.uiCurrentChunk;

    BSResourceStream* pStream = spStream;
    if ((pStream->unk0c & 1) == 0)
        pStream->DoBeginRead(pBuffers[0], uiToFetch, uiOffset, uiPriority, uiTags, uiTagVals, arStream.pEventFlag);

    static_cast<BSStreamDetail*>(arStream.pStreamDetail)->FUN_03(0);

    uiRemainFetch -= uiToFetch;
    uiPos += uiToFetch;
    return true;
}
}   // namespace f4m_141cafb10

// @f4 0x141cafc10
namespace f4m_141cafc10 {
// src: reasoned
struct BSEventFlag;
struct BSResourceStream
{
    virtual void reserved00() = 0;
    virtual void reserved08() = 0;
    virtual void reserved10() = 0;
    virtual void reserved18() = 0;
    virtual void reserved20() = 0;
    virtual void reserved28() = 0;
    virtual void reserved30() = 0;
    virtual void reserved38() = 0;
    virtual void reserved40() = 0;
    virtual void reserved48() = 0;
    virtual void reserved50() = 0;
    virtual void reserved58() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPad;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResourceStream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        void StartNextFetch(Stream& arStream);
        bool ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize);
    };
};

bool BSTextureStreamer::ReadState::ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize) // src: PC_PDB_2019 0x141cafc10
{
    bool succeeded = true;
    char* pDest = (char*)apDest;

    for (unsigned __int64 remain = auiDestSize; remain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                StartNextFetch(arStream);

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int bufferSize = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < bufferSize)
                    bufferSize = remainIn;
                uiRemainIn = remainIn - bufferSize;
                arStream.pStreamDetail->SetAvailableIn(bufferSize);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 n = remain < avail ? remain : avail;
            if (pDest)
            {
                memcpy_s(pDest, n, pCurrentOut, n);
                pDest += n;
            }
            pCurrentOut += n;
            remain -= n;
            arStream.uiShadowAvail -= (unsigned int)n;
        }
    }

    ++arStream.uiCurrentMip;
    return succeeded;
}
}   // namespace f4m_141cafc10

// @f4 0x141cafde0
namespace f4m_141cafde0 {
// src: reasoned
struct BSEventFlag;
struct BSResourceStream
{
    virtual void reserved00() = 0;
    virtual void reserved08() = 0;
    virtual void reserved10() = 0;
    virtual void reserved18() = 0;
    virtual void reserved20() = 0;
    virtual void reserved28() = 0;
    virtual void reserved30() = 0;
    virtual void reserved38() = 0;
    virtual void reserved40() = 0;
    virtual void reserved48() = 0;
    virtual void reserved50() = 0;
    virtual void reserved58() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPad;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResourceStream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);
    };
};

bool BSTextureStreamer::ReadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount) // src: PC_PDB_2019 0x141cafde0
{
    bool succeeded = true;

    for (unsigned __int64 remain = aSkipCount; remain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                if (uiRemainFetch == 0)
                {
                    ++uiFetchingChunk;
                    uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
                    uiPos = arStream.pChunkA[uiFetchingChunk].uiDataFileOffset;

                }

                if (uiRemainFetch)
                {
                    uiToFetch = uiRemainFetch < uiBufferSize ? uiRemainFetch : uiBufferSize;
                    uiWhichFetch ^= 1u;
                    uiTagVals[uiWhichFetch] = 0;
                    uiTags[uiWhichFetch] = 0;
                    BSResourceStream* pStream = spStream;
                    if ((pStream->uiFlags & 1) == 0)
                        pStream->DoStartTaggedPrioritizedRead(pBuffers[uiWhichFetch], uiToFetch, uiPos, uiPriority, (unsigned int*)&uiTags[uiWhichFetch], &uiTagVals[uiWhichFetch], arStream.pEventFlag);

                    uiRemainFetch -= uiToFetch;
                    uiPos += uiToFetch;
                }

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int bufferSize = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < bufferSize)
                    bufferSize = remainIn;
                uiRemainIn = remainIn - bufferSize;
                arStream.pStreamDetail->SetAvailableIn(bufferSize);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 n = remain < avail ? remain : avail;
            pCurrentOut += n;
            remain -= n;
            arStream.uiShadowAvail -= (unsigned int)n;
        }
    }

    return succeeded;
}
}   // namespace f4m_141cafde0
