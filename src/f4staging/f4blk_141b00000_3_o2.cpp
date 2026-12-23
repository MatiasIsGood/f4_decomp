// src/f4staging/f4blk_141b00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141b031a0
namespace f4m_141b031a0 {
// src: PC_PDB_2019 0x141b031a0 RiffFile::ScanRiff (library brief, PDB facts drop edec9b8)
// Bethesda RiffFileUtils.obj, the game's own Visual C++ 2012 /O2 build. Stand-in types from the offsets used.

struct RiffHeader {            // the 12-byte RIFF file header
    unsigned int uiRiffId;
    unsigned int uiSize;
    unsigned int uiFormType;   // 'WAVE' or 'XWMA'
};
struct RiffChunkHeader {
    unsigned int uiId;
    unsigned int uiSize;
};
struct XAudio2CompatibleFormat {
    unsigned short wFormatTag;
};

namespace RiffFile {
struct RiffMetaData {
    XAudio2CompatibleFormat* pFormat;   // +0x00
    char pad08[0x1C];
    unsigned int uiSamples;             // +0x24
    char pad28[4];
    unsigned int uiDataSize;            // +0x2c
    char pad30[8];
    unsigned int uiFlags;               // +0x38: 1 valid, 2 RIFF header parsed, 4 format parsed
};
void ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed);
}

// ParseChunk lives in an anonymous namespace (decorated ?ParseChunk@?A0xf866a25e@@...): called by address.
bool FUN_141b03500(RiffChunkHeader& arHeader, unsigned char* apData, unsigned int auiSize, unsigned int auiOffset, RiffFile::RiffMetaData& arResults);

void RiffFile::ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed)
{
    unsigned int uiParsed = 0;
    bool bOk = apRawBuffer != 0;
    if (bOk) {
        unsigned int uiFlags = arResults.uiFlags;
        bool bHeaderParsed = ((uiFlags >> 1) & 1) != 0;
        if (!bHeaderParsed) {
            bOk = auiBufferSize > 0x3C;
            if (bOk) {
                unsigned int uiFormType = ((RiffHeader*)apRawBuffer)->uiFormType;
                uiParsed += sizeof(RiffHeader);
                bOk = uiFormType == 0x414D5758 || uiFormType == 0x45564157;   // 'XWMA', 'WAVE'
                uiFlags |= 2;
                arResults.uiFlags = uiFlags;
            }
        }
        while (bOk) {
            if (uiParsed + sizeof(RiffChunkHeader) >= auiBufferSize)
                break;
            RiffChunkHeader* pHeader = (RiffChunkHeader*)((unsigned char*)apRawBuffer + uiParsed);
            uiParsed += sizeof(RiffChunkHeader);
            bOk = FUN_141b03500(*pHeader, (unsigned char*)apRawBuffer + uiParsed, auiBufferSize - uiParsed, uiParsed + auiFileOffset, arResults);
            uiParsed += pHeader->uiSize;
        }
    }
    aruiBytesParsed = uiParsed;
    bool bFormatParsed = ((arResults.uiFlags >> 2) & 1) != 0;
    int bValid = 0;   // Q14: int, not bool: the original tests the full 32-bit register after seta
    if (bOk && bFormatParsed && arResults.uiSamples > 0) {
        bValid = 1;
        if (0x161 == arResults.pFormat->wFormatTag)   // WMA audio needs a data chunk
            bValid = arResults.uiDataSize > 0;
    }
    if (bValid)
        arResults.uiFlags |= 1;
    else
        arResults.uiFlags &= ~1u;
}
}   // namespace f4m_141b031a0

// @f4 0x141b032f0
namespace f4m_141b032f0 {
uint32_t FUN_141b032f0()
{
    return 8;
}
}   // namespace f4m_141b032f0

// @f4 0x141b03300
namespace f4m_141b03300 {
namespace RiffFile {
class WAVView {
public:
    unsigned __int64 uiDataOffset,uiSampleCount;unsigned int uiSampleRate;unsigned short usBytesPerSample,usChannels;bool bIsValid;
    WAVView(const unsigned char* apBuffer,unsigned __int64 auiBufSize);
};
namespace {
enum ChunkID {RiffChunk=0x46464952,WaveType=0x45564157,FormatChunk=0x20746d66,DataChunk=0x61746164};
struct PCMFormat {
    unsigned short formatTag,channels;unsigned int sampleRate,bytesPerSecond;unsigned short blockAlign,bitsPerSample;
};
template<class T>inline T Read(const unsigned char*& cursor){T value=*reinterpret_cast<const T*>(cursor);cursor+=sizeof(T);return value;}
}
// src: PC_PDB_2019 0x141b03300
WAVView::WAVView(const unsigned char* apBuffer,unsigned __int64 auiBufSize):uiDataOffset(0),uiSampleCount(0),uiSampleRate(0),usBytesPerSample(0),usChannels(0),bIsValid(false) {
    bool valid=apBuffer && auiBufSize>12;
    const unsigned char* cursor=apBuffer;
    const unsigned char* end=apBuffer+auiBufSize;
    if(valid) {
        unsigned int id=Read<unsigned int>(cursor);
        unsigned int size=Read<unsigned int>(cursor);
        unsigned int wave=Read<unsigned int>(cursor);
        valid=id==RiffChunk && static_cast<unsigned __int64>(size)+8==auiBufSize && wave==WaveType;
    }
    bool haveFormat=false;
    while(valid) {
        if(cursor+8>=end)break;
        unsigned int id=Read<unsigned int>(cursor);
        unsigned int size=Read<unsigned int>(cursor);
        switch(id) {
        case FormatChunk:
            valid=cursor+size<end;
            if(valid) {
                const unsigned char* formatCursor=cursor;
                unsigned short formatTag=Read<unsigned short>(formatCursor);
                unsigned short channels=Read<unsigned short>(formatCursor);
                unsigned int sampleRate=Read<unsigned int>(formatCursor);
                unsigned int bytesPerSecond=Read<unsigned int>(formatCursor);
                unsigned short blockAlign=Read<unsigned short>(formatCursor);
                unsigned short bits=Read<unsigned short>(formatCursor);
                unsigned short bytesPerSample=static_cast<unsigned short>(bits>>3);
                if(!haveFormat && formatTag==1 && static_cast<int>(bits)%8==0 && channels*bytesPerSample==blockAlign && blockAlign*sampleRate==bytesPerSecond) {
                    valid=true;uiSampleRate=sampleRate;usBytesPerSample=bytesPerSample;usChannels=channels;haveFormat=true;
                }else valid=false;
            }
            break;
        case DataChunk:
            valid=haveFormat;
            if(haveFormat) {
                uiDataOffset=cursor-apBuffer;
                uiSampleCount=size/(usChannels*usBytesPerSample);
            }
            cursor=end;
            break;
        }
        cursor+=size;
    }
    bIsValid=valid;
}
}
}   // namespace f4m_141b03300

// @f4 0x141b03500
namespace f4m_141b03500 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b03500Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown141b03500Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown141b03500Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown141b03500Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A RIFF sound file.  src: PC_PDB_2019 RiffFile
class RiffFile {
public:
    // The wave format, as XAudio2 takes it (52 bytes).  src: PC_PDB_2019 RiffFile::XAudio2CompatibleFormat
    union XAudio2CompatibleFormat;

    // What the chunks of a file describe.  src: PC_PDB_2019 RiffFile::RiffMetaData
    struct RiffMetaData {
        enum {
            FLAG_HAS_FORMAT = 4,
            FLAG_HAS_LOOP = 8
        };

        XAudio2CompatibleFormat& rFormatData;
        Unknown141b03500Array<uint32_t> CuePointsA;
        uint32_t uiDataIndex;
        uint32_t uiDataSize;
        uint32_t uiDPDSIndex;
        uint32_t uiDPDSPackets;
        uint32_t uiPCMLoopBegin;
        uint32_t uiPCMLoopEnd;
        uint32_t uiFlags;
    };
};

static const uint32_t kUnknown141b03500FormatSize = 52;

namespace {

// The header of a RIFF chunk.  src: PC_PDB_2019 0x141b03500 (parameter type)
struct RiffChunkHeader {
    uint32_t uiID;
    uint32_t uiSize;
};

// The chunk ids.
enum {
    RIFF_CHUNK_CUE = 0x20657563,
    RIFF_CHUNK_FMT = 0x20746d66,
    RIFF_CHUNK_DATA = 0x61746164,
    RIFF_CHUNK_SMPL = 0x6c706d73,
    RIFF_CHUNK_DPDS = 0x73647064
};

// The wave format tags.
enum {
    WAVE_FORMAT_PCM = 1,
    WAVE_FORMAT_WMAUDIO2 = 0x161,
    WAVE_FORMAT_XMA2 = 0x166,
    WAVE_FORMAT_EXTENSIBLE = 0xfffe
};

// One cue point of a cue chunk.
struct Unknown141b03500CuePoint {
    uint32_t dwName;
    uint32_t dwPosition;
    uint32_t fccChunk;
    uint32_t dwChunkStart;
    uint32_t dwBlockStart;
    uint32_t dwSampleOffset;
};

// A cue chunk: the count, then the points.
struct Unknown141b03500CueChunk {
    uint32_t dwCuePoints;
    Unknown141b03500CuePoint Points[1];
};

// A sampler chunk; only its first loop is read.
struct Unknown141b03500SamplerChunk {
    uint32_t dwManufacturer;
    uint32_t dwProduct;
    uint32_t dwSamplePeriod;
    uint32_t dwMIDIUnityNote;
    uint32_t dwMIDIPitchFraction;
    uint32_t dwSMPTEFormat;
    uint32_t dwSMPTEOffset;
    uint32_t cSampleLoops;
    uint32_t cbSamplerData;
    uint32_t dwIdentifier;
    uint32_t dwType;
    uint32_t dwStart;
    uint32_t dwEnd;
    uint32_t dwFraction;
    uint32_t dwPlayCount;
};

// Whether a format chunk of this size holds a format XAudio2 can play.
inline bool Unknown141b03500IsValidFormat(const uint8_t* apBuffer, uint32_t auiSize)
{
    bool bValid = auiSize >= 14;
    if (bValid) {
        switch (*reinterpret_cast<const uint16_t*>(apBuffer)) {
        case WAVE_FORMAT_PCM:
            bValid = auiSize >= 16;
            break;
        case WAVE_FORMAT_WMAUDIO2:
            bValid = auiSize != 40;
            break;
        case WAVE_FORMAT_XMA2:
            bValid = auiSize == kUnknown141b03500FormatSize;
            break;
        case WAVE_FORMAT_EXTENSIBLE:
            bValid = auiSize >= 40;
            break;
        default:
            bValid = false;
            break;
        }
    }
    return bValid;
}

// Reads one chunk of a RIFF sound file into the results.  False when the chunk is malformed.
// src: PC_PDB_2019 0x141b03500
bool ParseChunk(RiffChunkHeader& arChunkHdr, uint8_t* apBuffer, uint32_t auiBufSize, uint32_t auiCurrFilePos, RiffFile::RiffMetaData& arResults)
{
    bool bResult = true;
    switch (arChunkHdr.uiID) {
    case RIFF_CHUNK_CUE: {
        const Unknown141b03500CueChunk* pCues = reinterpret_cast<const Unknown141b03500CueChunk*>(apBuffer);
        uint32_t uiCount = pCues->dwCuePoints;
        if (uiCount) {
            Unknown141b03500Array<uint32_t>& rCuePoints = arResults.CuePointsA;
            rCuePoints.SetAllocSize(uiCount);
            uint32_t uiPrevious = 0;
            bool bAscending = true;
            const Unknown141b03500CuePoint* pPoint = pCues->Points;
            for (uint32_t i = 0; bAscending && i < pCues->dwCuePoints; ++i, ++pPoint) {
                uint32_t uiOffset = pPoint->dwSampleOffset;
                bAscending = uiOffset > uiPrevious;
                if (bAscending) {
                    Unknown141b03500Functor functor;
                    functor.vtable = DAT_142c4a948;
                    functor.allocator = &rCuePoints.allocator;
                    uint32_t index = rCuePoints.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), rCuePoints.allocator.capacity, sizeof(uint32_t));
                    functor.vtable = DAT_142c496c8;
                    if (index != 0xffffffff) {
                        uint32_t* slot = static_cast<uint32_t*>(rCuePoints.allocator.data) + index;
                        if (slot) {
                            *slot = uiOffset;
                        }
                    }
                    uiPrevious = uiOffset;
                }
            }
        }
        break;
    }
    case RIFF_CHUNK_FMT: {
        uint32_t uiSize = arChunkHdr.uiSize;
        bResult = Unknown141b03500IsValidFormat(apBuffer, uiSize);
        if (bResult) {
            uint32_t uiCopySize = kUnknown141b03500FormatSize;
            memcpy_s(&arResults.rFormatData, kUnknown141b03500FormatSize, apBuffer, uiSize < uiCopySize ? uiSize : uiCopySize);
            int iRemaining = static_cast<int>(kUnknown141b03500FormatSize - arChunkHdr.uiSize);
            if (iRemaining > 0) {
                memset(reinterpret_cast<uint8_t*>(&arResults.rFormatData) + arChunkHdr.uiSize, 0, iRemaining);
            }
            arResults.uiFlags |= RiffFile::RiffMetaData::FLAG_HAS_FORMAT;
        }
        break;
    }
    case RIFF_CHUNK_DATA:
        bResult = (arResults.uiFlags >> 2) & 1;
        if (bResult) {
            arResults.uiDataIndex = auiCurrFilePos;
            arResults.uiDataSize = arChunkHdr.uiSize;
        }
        break;
    case RIFF_CHUNK_SMPL: {
        const Unknown141b03500SamplerChunk* pSampler = reinterpret_cast<const Unknown141b03500SamplerChunk*>(apBuffer);
        if (pSampler->cSampleLoops > 0) {
            arResults.uiPCMLoopBegin = pSampler->dwStart;
            arResults.uiPCMLoopEnd = pSampler->dwEnd;
            arResults.uiFlags |= RiffFile::RiffMetaData::FLAG_HAS_LOOP;
        }
        break;
    }
    case RIFF_CHUNK_DPDS:
        bResult = arChunkHdr.uiSize <= auiBufSize;
        if (bResult) {
            bResult = arResults.uiDataSize == 0;
            if (bResult) {
                arResults.uiDPDSIndex = auiCurrFilePos;
                arResults.uiDPDSPackets = arChunkHdr.uiSize >> 2;
            }
        }
        break;
    }
    return bResult;
}

}
}   // namespace f4m_141b03500

// @f4 0x141b037f0
namespace f4m_141b037f0 {
// src: PC_PDB_2019 0x141b037f0
// BSAudio/XAudio2/BSXAudio2AudioEffect.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSCXAPOWrapper;

namespace BSXAudio2AudioEffects
{
    typedef BSCXAPOWrapper* (*CreateEffectFunc)();

    BSCXAPOWrapper* GetEffect(unsigned int auiID);
}

// the registered effect factories, by effect ID
extern BSTHashMap<unsigned int, BSXAudio2AudioEffects::CreateEffectFunc, BSTDefaultScatterTable> DAT_143843ce0;

BSCXAPOWrapper* BSXAudio2AudioEffects::GetEffect(unsigned int auiID)
{
    BSCXAPOWrapper* pEffect = 0;
    CreateEffectFunc pfnCreate;
    if (DAT_143843ce0.GetValue(auiID, pfnCreate))
        pEffect = pfnCreate();
    return pEffect;
}
}   // namespace f4m_141b037f0

// @f4 0x141b03880
namespace f4m_141b03880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d750;
void FUN_141b052a0(void *object);

void FUN_141b03880() { FUN_141b052a0(&DAT_145b0d750); }
}   // namespace f4m_141b03880

// @f4 0x141b038a0
namespace f4m_141b038a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0dc60;
void FUN_141b053b0(void *object);

void FUN_141b038a0() { FUN_141b053b0(&DAT_145b0dc60); }
}   // namespace f4m_141b038a0

// @f4 0x141b038c0
namespace f4m_141b038c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0e4e0;
void FUN_141b05180(void *object);

void FUN_141b038c0() { FUN_141b05180(&DAT_145b0e4e0); }
}   // namespace f4m_141b038c0

// @f4 0x141b038d0
namespace f4m_141b038d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141b038d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141b038d0

// @f4 0x141b03940
namespace f4m_141b03940 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141b03940(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141b03940

// @f4 0x141b03a00
namespace f4m_141b03a00 {
struct ScatterEntry_141b03a00 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_141b03a00* next;

    void Set(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_141b03a00* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_141b03a00;
extern ScatterEntry_141b03a00* FUN_141b04870(ScatterTable_141b03a00* table, ScatterEntry_141b03a00* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141b03a00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b03a00* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_141b03a00* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable_141b03a00::InsertEntry(ScatterEntry_141b03a00* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* outOld) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b03a00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b03a00* cur = entry;
            do {
                if (cur->key == *key) {
                    *outOld = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141b03a00* freeEntry = FUN_141b04870(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141b03a00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b03a00), entry, sizeof(ScatterEntry_141b03a00));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b03a00

// @f4 0x141b03b80
namespace f4m_141b03b80 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141b03a00(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141b054e0(Object* object);

// Retries an operation until it succeeds.
void FUN_141b03b80(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141b03a00(object, object->field_20, value, id, arg, extra))
        FUN_141b054e0(object);
}
}   // namespace f4m_141b03b80

// @f4 0x141b03c10
namespace f4m_141b03c10 {
struct XAPO_REGISTRATION_PROPERTIES;
struct XAPOVirtualTable; // src: reasoned name for the effect's virtual interface

extern const XAPO_REGISTRATION_PROPERTIES DAT_1438438b0;
extern const XAPOVirtualTable DAT_142e0a448;

// src: PC_PDB_2019 0x141b016c4
struct CXAPOBase
{
    const XAPOVirtualTable* virtualFunctions;

    // src: reasoned names for the XAPO base state
    long referenceCount;
    int locked;
    const XAPO_REGISTRATION_PROPERTIES* registration;
    unsigned int inputFrameSize;
    unsigned int outputFrameSize;
    const void* mixFunction;
    const void* mixMatrix;
};

extern "C" CXAPOBase* FUN_141b016c4(
    CXAPOBase* effect, const XAPO_REGISTRATION_PROPERTIES* registrationProperties);

namespace
{
    // src: RTTI
    struct BSDelayEffect_XAPO
    {
        BSDelayEffect_XAPO()
        {
            FUN_141b016c4(&base, &DAT_1438438b0);
            base.virtualFunctions = &DAT_142e0a448;
            delayEnd = delaySamples;
            delayCursor = delaySamples;
            delayDuration = 0.0;
            playbackTime = 0.0;
            memset(delaySamples, 0, sizeof(delaySamples));
        }

        CXAPOBase base;

        // src: reasoned names for the delay line and its state
        float delaySamples[9600];
        float* delayEnd;
        float* delayCursor;
        double delayDuration;
        double playbackTime;
    };

    template <class Effect, int Capacity>
    struct BSCXAPOCache
    {
        BSCXAPOCache();

        // src: reasoned name for the preallocated effects
        Effect effects[Capacity];
    };

    // src: PC_PDB_2019 0x141b03c10
    template <>
    BSCXAPOCache<BSDelayEffect_XAPO, 8>::BSCXAPOCache()
    {
    }
}
}   // namespace f4m_141b03c10

// @f4 0x141b03cb0
namespace f4m_141b03cb0 {
extern "C" void FUN_141b016c4(void* element, void* arg);
extern "C" uint8_t DAT_143843050[];
extern "C" uint8_t DAT_142e0a308[];

// One overdrive XAPO element.  src: reasoned name
struct Element
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;   // 0x30
    float m_fField34;      // 0x34
    float m_fField38;      // 0x38
    float m_fField3c;      // 0x3c
    float m_fField40;      // 0x40
    float m_fField44;      // 0x44
    float m_fField48;      // 0x48
    uint8_t m_auGap4c[4];
};

// src: reasoned name
struct Self
{
    Element m_kElements[16];
};

// src: reasoned name — constructs the sixteen XAPO elements.
Self* FUN_141b03cb0(Self* self)
{
    Element* element = self->m_kElements;
    for (int i = 15; i >= 0; --i)
    {
        FUN_141b016c4(element, DAT_143843050);
        element->m_pVtable = DAT_142e0a308;
        element->m_uField30 = 0;
        element->m_fField34 = 1.0f;
        element->m_fField38 = 1.0f;
        element->m_fField3c = 0.25f;
        element->m_fField40 = 0.75f;
        element->m_fField44 = 2.0f;
        element->m_fField48 = 3.0f;
        ++element;
    }

    return self;
}
}   // namespace f4m_141b03cb0

// @f4 0x141b03f40
namespace f4m_141b03f40 {
extern unsigned char DAT_143843ce8[];
extern void* DAT_143843d08;
unsigned char FUN_141b03a00(void*, void*, int, void*, void*, void*);
void FUN_141b054e0(void*);
void FUN_141b107a0(void*, int, int);

void* FUN_141b03f40(void* apArg1, int apArg2, void* apArg3)
{
    int tmp;
    unsigned char tmp2[16];
    FUN_141b107a0(&tmp, apArg2, 0);
    int value = tmp;
    if ((FUN_141b03a00(DAT_143843ce8, DAT_143843d08, tmp, &apArg2, &apArg3, tmp2)) == 0)
    {
        do
        {
            FUN_141b054e0(DAT_143843ce8);
        } while ((FUN_141b03a00(DAT_143843ce8, DAT_143843d08, value, &apArg2, &apArg3, tmp2)) == 0);
    }
    return apArg1;
}
}   // namespace f4m_141b03f40

// @f4 0x141b03ff0
namespace f4m_141b03ff0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b016c4(ConstructedObject* object);

extern const char DAT_142e0a208;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141b03ff0(ConstructedObject* object)
{
    FUN_141b016c4(object);
    object->vtable = &DAT_142e0a208;
    return object;
}
}   // namespace f4m_141b03ff0
