// src/f4staging/f4blk_1401d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1401d6480
namespace f4m_1401d6480 {
struct LipSynchAnim {
  unsigned frameCount, startingFrame, channelCount;
  float **phonemes;
  float **modifiers;
  float *sampleStorage;
  bool hasModifierFrames;
  void *animationState[3];
  ~LipSynchAnim();
  static void operator delete(void *storage);
};
struct FrameHeap;
extern FrameHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern float DAT_1436da078, DAT_1436da090, DAT_1436da0a8, DAT_1436da0c0;
extern void *FUN_1400030d0(size_t);
extern LipSynchAnim *FUN_1401d5260(void *, unsigned, unsigned, unsigned, bool);
extern void FUN_1401d5480(LipSynchAnim *);
extern void FUN_141b0f450(FrameHeap *, unsigned *);
extern void FUN_141b0f2e0(FrameHeap *, void *, unsigned);

inline LipSynchAnim::~LipSynchAnim() { FUN_1401d5480(this); }
inline void LipSynchAnim::operator delete(void *storage) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
}
// src: FNV LipSynchAnim frame reader and dialogue exaggeration settings.
LipSynchAnim *FUN_1401d6480(const unsigned char *buffer, unsigned length,
                            bool hasModifiers, bool hasChannelCount) {
  if (!buffer || !length)
    return 0;
  unsigned offset = 0;
  LipSynchAnim *frames = 0;
  unsigned count;
  if (offset + sizeof(count) > length) {
    return 0;
  }
  memcpy(&count, buffer + offset, sizeof(count));
  offset += sizeof(count);
  if (count == 0 || count > 1000000)
    return 0;
  unsigned startingFrame;
  if (offset + sizeof(startingFrame) > length) {
    return 0;
  }
  memcpy(&startingFrame, buffer + offset, sizeof(startingFrame));
  offset += sizeof(startingFrame);
  unsigned channels = 43;
  if (hasChannelCount) {
    if (offset + sizeof(channels) > length) {
      return 0;
    }
    memcpy(&channels, buffer + offset, sizeof(channels));
    offset += sizeof(channels);
  }
  void *storage = FUN_1400030d0(sizeof(LipSynchAnim));
  frames = storage ? FUN_1401d5260(storage, count, startingFrame, channels,
                                   hasModifiers)
                   : 0;
  for (int frame = 0; static_cast<unsigned>(frame) < count; ++frame) {
    for (unsigned channel = 0; channel < channels; ++channel) {
      if (offset + sizeof(float) > length) {
        delete frames;
        return 0;
      }
      memcpy(&frames->phonemes[frame][channel], buffer + offset, sizeof(float));
      offset += sizeof(float);
    }
    if (hasModifiers) {
      for (unsigned channel = 0; channel < 17; ++channel) {
        if (offset + sizeof(float) > length) {
          delete frames;
          return 0;
        }
        memcpy(&frames->modifiers[frame][channel], buffer + offset,
               sizeof(float));
        offset += sizeof(float);
      }
      float *weights = frames->modifiers[frame];
      weights[11] *= DAT_1436da078;
      weights[8] *= DAT_1436da078;
      weights[9] *= DAT_1436da078;
      weights[10] *= DAT_1436da078;
      weights[14] *= DAT_1436da090;
      weights[15] *= DAT_1436da0a8;
      weights[16] *= DAT_1436da0c0;
    }
  }
  return frames;
}
}   // namespace f4m_1401d6480

// @f4 0x1401d66f0
namespace f4m_1401d66f0 {
// A table of float rows written to a save buffer as a header followed by every row.
struct FloatTable
{
    uint32_t rowCount;
    uint32_t version;
    uint32_t columnCount;
    uint32_t unk0c;
    float** rows;
    void* unk18;
    void* unk20;
    bool extendedRows;

    bool FUN_1401d66f0(uint8_t* buffer, uint32_t bufferSize, bool tagged);
};

// Writes the table into the buffer, optionally preceded by a one-byte tag; fails when the buffer is too small.
bool FloatTable::FUN_1401d66f0(uint8_t* buffer, uint32_t bufferSize, bool tagged)
{
    int rowLength = columnCount;
    uint8_t* end = buffer + bufferSize;
    if (extendedRows)
        rowLength += 0x11;

    if (buffer + (tagged ? 1 : 0) + 3 * sizeof(uint32_t) + rowCount * rowLength * sizeof(float) <= end)
    {
        if (tagged)
        {
            *buffer = 2;
            ++buffer;
        }
        memcpy_s(buffer, end - buffer, &rowCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &version, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &columnCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);

        for (uint32_t row = 0; row < rowCount; ++row)
        {
            memcpy_s(buffer, end - buffer, rows[row], rowLength * 4);
            buffer += rowLength * 4;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1401d66f0

// @f4 0x1401d6810
namespace f4m_1401d6810 {
class BSIOStreamTraits {
public:
    unsigned int Read(void* apData, unsigned int aiSize);
};

class BSIStream {
public:
    void* vftable;
    BSIOStreamTraits m_traits;
};

class LipSynchAnim {
private:
    static bool Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize);
};

// src: PC_PDB_2019 0x1401d6810
bool LipSynchAnim::Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize) {
    (void)aiDecompSize;
    bool bRet = true;
    while (aiBufferSize != 0) {
        char c = 0;
        if (!arStream.m_traits.Read(&c, 1)) {
            bRet = false;
            break;
        }
        if (c != 0) {
            *apDest++ = c;
            --aiBufferSize;
        } else {
            unsigned short scount = 0;
            arStream.m_traits.Read(&scount, 2);
            memset(apDest, 0, scount);
            apDest += scount;
            aiBufferSize -= 3;
        }
    }
    return bRet;
}
}   // namespace f4m_1401d6810

// @f4 0x1401d68e0
namespace f4m_1401d68e0 {
class LipSynchAnim
{
    bool Compress(char* pBuffer, unsigned int& nBufferSize) const;
};

// src: PC_PDB_2019 0x1401d68e0
bool LipSynchAnim::Compress(char* pBuffer, unsigned int& nBufferSize) const
{
    if (!pBuffer || !nBufferSize)
        return false;

    MemoryManager::AutoScrapBuffer scrap(nBufferSize * 2, 8);
    char* output = static_cast<char*>(scrap.pPtr);
    const char* end = pBuffer + nBufferSize;
    char* const input = pBuffer;
    const char* zeroStart = nullptr;
    memset(output, 0, nBufferSize);

    unsigned int written = 0;
    for (++pBuffer; pBuffer < end; ++pBuffer)
    {
        if (*pBuffer == 0)
        {
            if (!zeroStart)
                zeroStart = pBuffer;
        }
        else
        {
            if (zeroStart)
            {
                output[written++] = 0;
                const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
                char* lengthSlot = output + written;
                written += sizeof(length); // Q14: Advance the count before writing the run length.
                zeroStart = nullptr; // Q14: Clear the run pointer before writing its saved length.
                memcpy(lengthSlot, &length, sizeof(length));
            }
            output[written++] = *pBuffer;
        }
    }

    if (zeroStart)
    {
        output[written++] = 0;
        const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
        char* const& lengthSlot = output + written; // Q14: Preserve the separate address calculation for the final run.
        memcpy(lengthSlot, &length, sizeof(length));
        written += sizeof(length);
    }

    const bool compressed = written < nBufferSize;
    if (compressed)
    {
        memcpy(input, output, written);
        nBufferSize = written;
    }
    return compressed;
}
}   // namespace f4m_1401d68e0

// @f4 0x1401d6a10
namespace f4m_1401d6a10 {
struct Localm28;
struct Arg3;

struct Localm28
{
	char pad00[0x20];
};

struct Arg3
{
	unsigned __int64 u0;
};

void FUN_141cc5c70(void*, unsigned __int64, unsigned char);
unsigned __int64 FUN_1401d5600(void*);
void FUN_141cc5dc0(void*);

void FUN_1401d6a10(unsigned __int64 auiArg0, void*, void*, Arg3* apArg3)
{
	Localm28 kLocalm28;
	FUN_141cc5c70(&kLocalm28, auiArg0, 1);
	unsigned __int64 r1 = FUN_1401d5600(&kLocalm28);
	apArg3->u0 = r1;
	FUN_141cc5dc0(&kLocalm28);
}
}   // namespace f4m_1401d6a10

// @f4 0x1401d6a50
namespace f4m_1401d6a50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401d5480(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1401d6a50(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        FUN_1401d5480(obj);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
    else
    {
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1401d6a50

// @f4 0x1401d6ad0
namespace f4m_1401d6ad0 {
struct Entry
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Container
{
    bool FUN_1401d6ad0(Entry* const& object);
};

bool Container::FUN_1401d6ad0(Entry* const& object)
{
    Entry* entry = object;
    if (entry != NULL && entry->unknown030 != 0)
        return false;
    return true;
}
}   // namespace f4m_1401d6ad0

// @f4 0x1401d6ba0
namespace f4m_1401d6ba0 {
struct TaskQueue;

struct QueueOwner
{
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

struct TaskManager
{
    virtual ~TaskManager();
    virtual void Flush();
};

struct ProcessContext
{
    void* owner;
};

struct HandleResult
{
    void* unk00;
};

extern TaskManager* DAT_1458d0790;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;

void FUN_1401d7eb0(TaskQueue* queue, ProcessContext* context);
void FUN_141b7d3d0(uint32_t id, HandleResult* result);

void FUN_1401d6ba0()
{
    DAT_1458d0790->Flush();
    QueueOwner* owner = reinterpret_cast<QueueOwner*>(reinterpret_cast<uint8_t*>(DAT_1458d0790) + 0x100);
    ProcessContext context = { owner };
    TaskQueue* queue = owner->GetQueue();
    for (int i = 0; i < 2; ++i)
        FUN_1401d7eb0(queue, &context);
    HandleResult result;
    FUN_141b7d3d0(DAT_1458dbb84, &result);
    FUN_141b7d3d0(DAT_1458dbba4, &result);
    if (DAT_1458d0790)
    {
        DAT_1458d0790->~TaskManager();
        DAT_1458d0790 = 0;
    }
}
}   // namespace f4m_1401d6ba0

// @f4 0x1401d6c40
namespace f4m_1401d6c40 {
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits {};
}
namespace BSResource {
enum ErrorCode { OK, NotFound, Pending = 6 };
struct FileID {
    unsigned file, ext;
    FileID(unsigned, unsigned) throw();
};
struct ID : FileID {
    unsigned dir;
    ID(unsigned file, unsigned ext, unsigned directory) : FileID(file, ext), dir(directory) {}
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs {
        char userArgs;
        BSFixedString name;
    };
};
template <class Storage, class Args> class Entry {
  public:
    ID NameID;
    volatile unsigned Ctrl;
};
template <class T, class DB> class RHandleType {
  public:
    T *pEntry;
    RHandleType &operator=(T *) throw();
};
typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs Args;
typedef Entry<LipSynchAnim *, Args> LipEntry;
typedef RHandleType<LipEntry, LipDB> LipHandle;
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
struct HandlePolicy {
    static void ReleaseReader(Cursor *) throw();
};
bool Exists(Cursor &, const ID &) throw();
}
}
template <class T, class P> class BSTSmartPointer {
  public:
    T *pPtr;
    ~BSTSmartPointer() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
};
namespace BSResource {
namespace SDirectory2 {
typedef BSTSmartPointer<Cursor, ReaderHandlePolicy> Reader;
Reader GetReader() throw();
}
struct CursorInitializer {
    SDirectory2::Reader &reader;
};
struct LipCache {
    char storage[0x80];
};
struct LipStreamer {};
struct LipEntryDatabase {
    char baseData[0x80];
    LipCache cache;
    LipStreamer streamer;
};
struct LipDBRoot {
    char databaseData[0x100];
    LipEntryDatabase base;
};
}
using namespace BSResource;
extern LipDBRoot *DAT_1458d0790;
extern unsigned DAT_1458dbb84, DAT_1458dbba4;
extern bool DAT_1436da0d8;
extern void (*DAT_1436d8c38)();
extern LipEntry *FUN_1401d9580(LipCache *, const ID &) throw();
extern LipEntry *FUN_1401d7a80(LipCache *, const ID &, const CursorInitializer &) throw();
extern ErrorCode FUN_141b6d750(const LipEntryDatabase *, LipEntry *, unsigned &, unsigned) throw();
extern bool FUN_1401dbaf0(LipStreamer *, LipEntry *, unsigned, const Args &) throw();
extern bool FUN_1401dac50(LipEntryDatabase *, unsigned, bool) throw();
extern bool FUN_1401da780(LipEntryDatabase *, LipEntry *, const Args &, bool) throw();
extern bool FUN_1401d7620(const ID &) throw();
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *) throw();
extern void FUN_141b41d70(BSFixedString *, const BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();

namespace LipSynchAnimDB {
static __forceinline ErrorCode RequestEntry(LipEntryDatabase &db, LipEntry *entry, LipHandle &arResult) {
    unsigned action = 0;
    ErrorCode result = FUN_141b6d750(&db, entry, action, 1);
    arResult = entry;
    if (action == 1) {
        Args args;
        BSFixedString empty;
        FUN_141b41d70(&args.name, *FUN_141b41d40(&empty, 0));
        FUN_141b41e60(&empty);
        result = Pending;
        while (!FUN_1401dbaf0(&db.streamer, entry, 1, args)) {
            if (!FUN_1401dac50(&db, 0, true)) {
                FUN_1401da780(&db, entry, args, false);
                result = (entry->Ctrl & 0x70000000) == 0x30000000 ? OK : NotFound;
                break;
            }
        }
        FUN_141b41e60(&args.name);
    }
    return result;
}
static __forceinline ErrorCode RequestID(const ID &id, LipHandle &arResult) {
    ErrorCode result = NotFound;
    LipEntryDatabase &db = DAT_1458d0790->base;
    LipEntry *entry = FUN_1401d9580(&db.cache, id);
    if (!entry) {
        SDirectory2::Reader reader = SDirectory2::GetReader();
        if (SDirectory2::Exists(*reader.pPtr, id)) {
            CursorInitializer init = {reader};
            entry = FUN_1401d7a80(&db.cache, id, init);
        }
    }
    if (entry) {
        if (arResult.pEntry == entry)
            arResult = 0;
        result = RequestEntry(db, entry, arResult);
        if (result == Pending)
            DAT_1436d8c38();
    }
    return result;
}

// src: PC_PDB_2019 0x1401d6c40
ErrorCode Request(const ID &arNameID, LipHandle &arResult) {
    ErrorCode result = NotFound;
    if (DAT_1436da0d8) {
        ID lipID(arNameID.file, DAT_1458dbb84, arNameID.dir);
        result = RequestID(lipID, arResult);
    }
    bool tryLv = false;
    if (result == NotFound)
        tryLv = !FUN_1401d7620(arNameID);
    if (tryLv) {
        ID lvID(arNameID.file, DAT_1458dbba4, arNameID.dir);
        return RequestID(lvID, arResult);
    }
    return result;
}
}
}   // namespace f4m_1401d6c40

// @f4 0x1401d6fb0
namespace f4m_1401d6fb0 {
struct SoundResource;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* FUN_141b7cd40(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
uint32_t FUN_1401d6c40(const ResourceId* id, SoundResource* resource);

uint32_t FUN_1401d6fb0(const char* filename, SoundResource* resource)
{
    RelativeSoundPath relative;
    relative.path = FUN_141b7cd40(relative.buffer, sizeof(relative.buffer), filename, "sound\\");
    ResourceId id;
    FUN_141b6f0e0(&id, relative.path);
    return FUN_1401d6c40(&id, resource);
}
}   // namespace f4m_1401d6fb0
