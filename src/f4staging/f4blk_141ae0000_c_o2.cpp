// src/f4staging/f4blk_141ae0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141aec0a0
namespace f4m_141aec0a0 {
float FUN_142936e64(float, float, float);

float FUN_141aec0a0(float arg1, float arg2)
{
    const float value41 = 2.0f;
    const float value201 = 1.0f;
    const float callResult391 = FUN_142936e64((value201 - (value201 / (arg2 * value41))), (arg2 * value41), (value201 / (arg2 * value41)));
    const float value441 = 0.318309873f;
    return (callResult391 * (arg1 * value441));
}
}   // namespace f4m_141aec0a0

// @f4 0x141aec0f0
namespace f4m_141aec0f0 {
extern unsigned int DAT_145b0d614;
extern unsigned int DAT_145b0d610;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static)
unsigned int GetTypeCRC_BSStateVariableFilter()
{
    if (!(DAT_145b0d614 & 1))
    {
        DAT_145b0d614 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "BSStateVariableFilter", 0, 0);
        DAT_145b0d610 = crc;
    }
    return DAT_145b0d610;
}
}   // namespace f4m_141aec0f0

// @f4 0x141aec140
namespace f4m_141aec140 {
extern unsigned int DAT_145b0d614;
extern unsigned int DAT_145b0d610;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSStateVariableFilter type object's CRC getter (it does not use the object).
struct BSStateVariableFilter_141aec140 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int BSStateVariableFilter_141aec140::GetTypeCRC() const
{
    if (!(DAT_145b0d614 & 1))
    {
        DAT_145b0d614 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "BSStateVariableFilter", 0, 0);
        DAT_145b0d610 = crc;
    }
    return DAT_145b0d610;
}
}   // namespace f4m_141aec140

// @f4 0x141aec190
namespace f4m_141aec190 {
extern char DAT_145b0d5c8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aec190() const;
};

const void* BGSProcedureRangeExecState::FUN_141aec190() const
{
    return &DAT_145b0d5c8;
}
}   // namespace f4m_141aec190

// @f4 0x141aec1a0
namespace f4m_141aec1a0 {
extern char DAT_145b0d5c8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aec1a0() const;
};

const void* BGSProcedureRangeExecState::FUN_141aec1a0() const
{
    return &DAT_145b0d5c8;
}
}   // namespace f4m_141aec1a0

// @f4 0x141aec1b0
namespace f4m_141aec1b0 {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kNone = 0
    };

    unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiInitialCRC);
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiInitialCRC);
}

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual BSIAudioEffectParameters* Clone() const = 0;
};

struct IBSTCreator_AudioParams
{
    virtual ~IBSTCreator_AudioParams();
    virtual BSIAudioEffectParameters* Create() const = 0;
};

struct FactoryEntry
{
    uint32_t key;
    IBSTCreator_AudioParams* value;
    FactoryEntry* pNext;
};

struct FactoryManager
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const FactoryEntry* pSentinel;
    uint8_t pad20[0xc0];
    FactoryEntry* pEntries;
};

FactoryManager& FUN_1402cb120();

extern uint32_t DAT_145b0d610;
extern uint32_t DAT_145b0d614;

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual BSIAudioEffectParameters* Clone() const;

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

inline uint32_t GetFilterTypeCRC()
{
    if ((DAT_145b0d614 & 1) == 0)
    {
        DAT_145b0d614 |= 1;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, "BSStateVariableFilter", BSCRC32::kNone, 0);
        DAT_145b0d610 = crc;
    }
    return DAT_145b0d610;
}

inline uint32_t CalcHash(uint32_t auiKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

inline const FactoryEntry* FindEntryInChain(const FactoryEntry* pEntry, uint32_t uiKey, const FactoryEntry* pSentinel)
{
    const FactoryEntry* pFound = 0;
    do
    {
        if (pEntry->key == uiKey)
        {
            pFound = pEntry;
            break;
        }
        pEntry = pEntry->pNext;
    } while (pEntry && pEntry != pSentinel);
    return pFound;
}

// src: PC_PDB_2019 0x141aec1b0
BSIAudioEffectParameters* BSAudioEffects::BSStateVariableFilterParams::Clone() const
{
    uint32_t uiKey = GetFilterTypeCRC();
    BSIAudioEffectParameters* pCreated = 0;
    FactoryManager& rFactory = FUN_1402cb120();
    uint32_t uiHash = CalcHash(uiKey);
    if (rFactory.pEntries)
    {
        const FactoryEntry* pEntry = &rFactory.pEntries[uiHash & (rFactory.uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            const FactoryEntry* pFound = FindEntryInChain(pEntry, uiKey, rFactory.pSentinel);
            if (pFound && pFound->value)
            {
                pCreated = pFound->value->Create();
            }
        }
    }
    BSStateVariableFilterParams* pClone = static_cast<BSStateVariableFilterParams*>(pCreated);
    pClone->fCenterFreq = fCenterFreq;
    pClone->fQValue = fQValue;
    pClone->eFilterMode = eFilterMode;
    return pClone;
}
}   // namespace f4m_141aec1b0

// @f4 0x141aec330
namespace f4m_141aec330 {
struct BSIntrusiveRefCounted
{
	BSIntrusiveRefCounted() : refCount(0) {}
	uint32_t refCount;     // 0x08
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	BSStorage() : info(0) {}
	virtual void v0();

	void* info;         // 0x10
};

class BSCounterStorage : public BSStorage
{
public:
	BSCounterStorage() : flag(0), b(0), c(0) {}
	virtual void v0();

	uint8_t flag;       // 0x18
	uint64_t b;         // 0x20
	uint64_t c;         // 0x28
};

class Target_141aec330
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void Run(BSCounterStorage* storage);
};

uint64_t FUN_141b590f0(BSCounterStorage* storage) throw();
void FUN_141b58ea0(BSCounterStorage* storage) throw();

uint32_t FUN_141aec330(Target_141aec330* self)
{
	BSCounterStorage storage;
	self->Run(&storage);
	uint64_t result = FUN_141b590f0(&storage);
	FUN_141b58ea0(&storage);
	return (uint32_t)result;
}
}   // namespace f4m_141aec330

// @f4 0x141aec390
namespace f4m_141aec390 {
// Storage the audio-effect parameters serialize through. The stream buffer is the byte
// window PrepareStreamBuffer grows; pvCurrent is where the next value lands.
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSucceeded = 0,
    };

    struct StreamBuffer
    {
        void* unk00;
        void* unk08;
        float* pvCurrent;
    };
}

class BSIntrusiveRefCounted
{
public:
    volatile int iRefCount;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual BSStorageDefs::ErrorCode Write(unsigned long long uiSize, const void* pvData);

    // Append one value: straight into the stream buffer when there is one, otherwise
    // through the storage's own write. Four bytes for every parameter field.
    template <class T>
    __forceinline bool Put(T value);

    BSIntrusiveRefCounted refCounted;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// Growing the stream buffer is private to BSStorage; called through its address.
extern BSStorageDefs::ErrorCode FUN_140466520(BSStorage* pStorage, unsigned long long uiSize);

template <class T>
__forceinline bool BSStorage::Put(T value)
{
    if (UseStreamBuffer && upStreamBuffer) {
        if (FUN_140466520(this, sizeof(T)) != 0) {
            return false;
        }
        BSStorageDefs::StreamBuffer* buf = upStreamBuffer;
        *(T*)buf->pvCurrent = value;
        buf->pvCurrent += 1;
    } else {
        if (Write(sizeof(T), &value) != 0) {
            return false;
        }
    }
    return true;
}

namespace BSAudioEffects
{
    class BSIAudioEffectParameters
    {
    public:
        virtual ~BSIAudioEffectParameters();
        virtual int unk08();
        virtual int unk10();
        virtual int unk18();
        virtual int unk20();
        virtual int unk28();
    };

    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kModeLowPass = 0,
            kModeHighPass = 1,
        };

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;

        virtual bool Serialize(BSStorage& arBuffer) const;
    };

    // src: PC_PDB_2019 0x141aec390
    bool BSStateVariableFilterParams::Serialize(BSStorage& arBuffer) const
    {
        // The parameters are written as a version word, then the two filter floats and
        // the filter mode, each four bytes wide.
        if (!arBuffer.Put((uint32_t)1)) {
            goto fail;
        }
        if (!arBuffer.Put(fCenterFreq)) {
            goto fail;
        }
        if (!arBuffer.Put(fQValue)) {
            goto fail;
        }
        if (!arBuffer.Put(eFilterMode)) {
            goto fail;
        }
        return true;

    fail:
        return false;
    }
}
}   // namespace f4m_141aec390

// @f4 0x141aec540
namespace f4m_141aec540 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, int aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiBytes, uint8_t* apBuffer) const;

    template <class T>
    bool ReadValue(T& arValue) const
    {
        T tmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&tmp));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = tmp;
        return eResult == BSStorageDefs::kSuccess;
    }
};

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual bool Deserialize(const BSStorage& arBuffer);

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

// src: PC_PDB_2019 0x141aec540
bool BSAudioEffects::BSStateVariableFilterParams::Deserialize(const BSStorage& arBuffer)
{
    uint32_t uiVersion = 0;
    bool bResult = arBuffer.ReadValue(uiVersion);
    if (bResult)
    {
        switch (uiVersion)
        {
        case 1:
            {
            bResult = arBuffer.ReadValue(fCenterFreq) && arBuffer.ReadValue(fQValue);
            uint32_t uiMode = 0;
            bResult = bResult && arBuffer.ReadValue(uiMode);
            eFilterMode = (FILTER_MODE)uiMode;
            bResult = bResult && arBuffer.GetPosition() == arBuffer.GetSize();
            }
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141aec540

// @f4 0x141aec680
namespace f4m_141aec680 {
extern uint32_t DAT_145b0d61c;
extern uint32_t DAT_145b0d618;

void FUN_141b10470(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the delay effect: the hash of its name, computed on first use.
uint32_t FUN_141aec680()
{
    if (!(DAT_145b0d61c & 1))
    {
        DAT_145b0d61c |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "BSDelayEffect", 0, 0);
        DAT_145b0d618 = hash;
    }
    return DAT_145b0d618;
}
}   // namespace f4m_141aec680

// @f4 0x141aec6d0
namespace f4m_141aec6d0 {
extern unsigned int DAT_145b0d61c;
extern unsigned int DAT_145b0d618;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSDelayEffect type object's CRC getter (it does not use the object).
struct BSDelayEffect_141aec6d0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSDelayEffect", cached in a function-local static)
unsigned int BSDelayEffect_141aec6d0::GetTypeCRC() const
{
    if (!(DAT_145b0d61c & 1))
    {
        DAT_145b0d61c |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "BSDelayEffect", 0, 0);
        DAT_145b0d618 = crc;
    }
    return DAT_145b0d618;
}
}   // namespace f4m_141aec6d0

// @f4 0x141aec720
namespace f4m_141aec720 {
extern char DAT_145b0d5e8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aec720() const;
};

const void* BGSProcedureRangeExecState::FUN_141aec720() const
{
    return &DAT_145b0d5e8;
}
}   // namespace f4m_141aec720

// @f4 0x141aec730
namespace f4m_141aec730 {
extern char DAT_145b0d5e8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aec730() const;
};

const void* BGSProcedureRangeExecState::FUN_141aec730() const
{
    return &DAT_145b0d5e8;
}
}   // namespace f4m_141aec730

// @f4 0x141aec740
namespace f4m_141aec740 {
// src: PC_PDB_2019 0x141aec740
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects {
// src: PC_PDB_2019 0x141aec740
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    static unsigned int GetKeyS(); // src: PC_PDB_2019 0x141aec680
    virtual BSIAudioEffectParameters* Clone() const;

private:
    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32 {
enum ForceCaseMode {
    PreserveCase // src: reasoned name for the default CRC mode
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed) throw();
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed); // src: PC_PDB_2019 0x141b107a0
}

// src: RTTI and PC_PDB_2019 0x141aed920
template <class Product>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual Product* Create() const = 0;
};

// src: PC_PDB_2019 0x1402cb120
template <class Singleton>
class BSTSingletonImplicit {
public:
    static Singleton& QInstance();
};

// src: PC_PDB_2019 0x1402cb120
template <class Key, class Creator, int CapacityBits, template <class> class Singleton>
class BSTFactoryManager {
public:
    // src: reasoned names for the creator table and its collision chains
    struct Entry {
        Key key;
        const Creator* creator;
        Entry* next;
    };

    // src: reasoned names for looking up an effect's registered creator
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);

        if (!entries) {
            return nullptr;
        }

        const Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry || !entry->next) {
            return nullptr;
        }

        do {
            if (entry->key == key) {
                goto found;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        entry = nullptr;

    found:
        return entry;
    }

    // src: reasoned names for the scatter table layout
    uint64_t reserved;
    unsigned int reservedFlags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry inlineEntries[1 << CapacityBits];
    Entry* entries;
};

extern unsigned int DAT_145b0d618; // src: cached "BSDelayEffect" CRC
extern unsigned int DAT_145b0d61c; // src: initialization flags for the cached CRC

inline unsigned int BSAudioEffects::BSDelayEffectParams::GetKeyS() {
    const unsigned int initialized = 1;
    const unsigned int flags = DAT_145b0d61c;
    if (!(flags & initialized)) {
        DAT_145b0d61c = flags | initialized;
        unsigned int key;
        BSCRC32::GenerateCRC(key, "BSDelayEffect", BSCRC32::PreserveCase, 0);
        DAT_145b0d618 = key;
        return key;
    }
    return DAT_145b0d618;
}

// src: PC_PDB_2019 0x141aec740
BSIAudioEffectParameters* BSAudioEffects::BSDelayEffectParams::Clone() const {
    const unsigned int key = GetKeyS();

    typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> Factory;
    BSIAudioEffectParameters* result = nullptr;
    Factory& factory = BSTSingletonImplicit<Factory>::QInstance();
    const Factory::Entry* entry = factory.Find(key);
    if (entry) {
        const IBSTCreator<BSIAudioEffectParameters>* creator = entry->creator;
        if (creator) {
            result = creator->Create();
        }
    }

    *static_cast<BSDelayEffectParams*>(result) = *this;
    return result;
}
}   // namespace f4m_141aec740

// @f4 0x141aec8c0
namespace f4m_141aec8c0 {
class BSCounterStorage;

extern "C" uint64_t FUN_141b590f0(BSCounterStorage* aStorage);
extern "C" void FUN_141b58ea0(BSCounterStorage* aStorage);

class BSStorage
{
public:
    BSStorage() : field08(0), field10(0), field18(0) {}
    virtual void vf0();

    uint32_t field08;
    void* field10;
    uint8_t field18;
};

class BSCounterStorage : public BSStorage
{
public:
    BSCounterStorage() : field20(0), field28(0) {}

    void* field20;
    void* field28;
};

namespace BSAudioEffects
{
class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Serialize(BSCounterStorage& aStorage) const;
    virtual unsigned int QSerializationSize() const;
};

class BSDelayEffectParams : public BSIAudioEffectParameters
{
public:
    virtual unsigned int QSerializationSize() const;

    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141aec8c0
unsigned int BSAudioEffects::BSDelayEffectParams::QSerializationSize() const
{
    BSCounterStorage storage;
    Serialize(storage);
    uint64_t size = FUN_141b590f0(&storage);
    FUN_141b58ea0(&storage);
    return static_cast<unsigned int>(size);
}
}   // namespace f4m_141aec8c0

// @f4 0x141aec920
namespace f4m_141aec920 {
namespace BSStorageDefs {
enum ErrorCode {
  kNone = 0
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

class BSIAudioEffectParameters {
public:
  virtual ~BSIAudioEffectParameters();
  virtual bool Serialize(BSStorage &arBuffer) const = 0;
};

namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
  virtual bool Serialize(BSStorage &arBuffer) const;
  float WetPct;
  float FeedbackPct;
  unsigned int DelayMS;
};
} // namespace BSAudioEffects

// src: PC_PDB_2019 0x141aec920
bool BSAudioEffects::BSDelayEffectParams::Serialize(BSStorage &arBuffer) const {
  {
    unsigned version = 1;
    if (arBuffer.WriteData(version))
      goto failed;
  }
  {
    float wetPct = WetPct;
    if (arBuffer.WriteData(wetPct))
      goto failed;
  }
  {
    float feedbackPct = FeedbackPct;
    if (arBuffer.WriteData(feedbackPct))
      goto failed;
  }
  {
    unsigned delayMS = DelayMS;
    if (arBuffer.WriteData(delayMS))
      goto failed;
  }
  return true;
failed:
  return false;
}
}   // namespace f4m_141aec920

// @f4 0x141aecad0
namespace f4m_141aecad0 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kSeekSet = 0 };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;                                                    // +0x08
    virtual unsigned __int64 GetPosition() const;                                                // +0x10
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, BSStorageDefs::SeekMode aeMode) const;   // +0x18
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;         // +0x20

    template <class T>
    __forceinline bool ReadValue(T& arValue) const
    {
        T kValue;
        if (Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue)) != BSStorageDefs::kSuccess)
            return false;
        arValue = kValue;
        return true;
    }

    template <class T>
    bool ReadVersion(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult == BSStorageDefs::kSuccess;
    }

    char pad08[0x18];
};

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual bool Deserialize(const BSStorage& arBuffer) = 0;
};

namespace BSAudioEffects
{
    class BSDelayEffectParams : public BSIAudioEffectParameters
    {
    public:
        virtual bool Deserialize(const BSStorage& arBuffer);

        float WetPct;          // +0x08
        float FeedbackPct;     // +0x0c
        unsigned int DelayMS;  // +0x10
    };
}

// src: PC_PDB_2019 0x141aecad0
bool BSAudioEffects::BSDelayEffectParams::Deserialize(const BSStorage& arBuffer)
{
    unsigned int uiVersion = 0;
    bool bResult = arBuffer.ReadVersion(uiVersion);
    if (bResult) {
        switch (uiVersion) {
        case 1:
            bResult = arBuffer.ReadValue(WetPct) && arBuffer.ReadValue(FeedbackPct) && arBuffer.ReadValue(DelayMS)
                && arBuffer.GetPosition() == arBuffer.GetSize();
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141aecad0

// @f4 0x141aecc10
namespace f4m_141aecc10 {
class Callback
{
public:
    virtual uint32_t unknown000(void* data, uint32_t value);
};

class Visitor
{
public:
    Callback* callback;
};

class Item
{
public:
    void* data;
    uint32_t value;
};

class ItemArray
{
public:
    uint32_t FUN_141aecc10(Visitor* visitor) const;

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_141aecc10(Visitor* visitor) const
{
    uint32_t result = 1;
    Item* const* begin = count == 0 ? 0 : items;
    Item* const* end = count == 0 ? 0 : items + count;
    for (Item* const* element = begin; element != end; ++element)
    {
        Item* item = *element;
        Callback* callback = visitor->callback;
        uint32_t value = item->value;
        result = callback->unknown000(item->data, value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141aecc10

// @f4 0x141aecc90
namespace f4m_141aecc90 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141aedac0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_141aecc90(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_141aedac0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141aecc90

// @f4 0x141aece00
namespace f4m_141aece00 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_141aecc90(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_141aedb80(void* self);

extern "C" void FUN_141aece00(void* self, uint32_t* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *a, 0);
    uint32_t r14d = local;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    if (!FUN_141aecc90(self, rdx, r14d, a, b, c)) {
        do {
            FUN_141aedb80(self);
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
        } while (!FUN_141aecc90(self, rdx, r14d, a, b, c));
    }
}
}   // namespace f4m_141aece00

// @f4 0x141aecea0
namespace f4m_141aecea0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e095f8[];
extern const void* const DAT_142e09618[];

struct FixedString141aecea0 {
    const char* data;
};

struct FactoryManager141aecea0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecea0* FUN_1402cb120();
// Register a creator under a name.
void FUN_141aedd90(void* factories, const FixedString141aecea0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecea0 {
    const void* const* vftable;

    AutoRegisterCreator141aecea0* FUN_141aecea0(const FixedString141aecea0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecea0* AutoRegisterCreator141aecea0::FUN_141aecea0(const FixedString141aecea0& name)
{
    vftable = DAT_142e095f8;
    void* self = this;
    FUN_141aedd90(FUN_1402cb120()->factories, name, self);
    vftable = DAT_142e09618;
    return this;
}
}   // namespace f4m_141aecea0

// @f4 0x141aecef0
namespace f4m_141aecef0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e09510[];
extern const void* const DAT_142e09530[];

struct FixedString141aecef0 {
    const char* data;
};

struct FactoryManager141aecef0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecef0* FUN_1402cb120();
// Register a creator under a name.
void FUN_141aedd90(void* factories, const FixedString141aecef0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecef0 {
    const void* const* vftable;

    AutoRegisterCreator141aecef0* FUN_141aecef0(const FixedString141aecef0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecef0* AutoRegisterCreator141aecef0::FUN_141aecef0(const FixedString141aecef0& name)
{
    vftable = DAT_142e09510;
    void* self = this;
    FUN_141aedd90(FUN_1402cb120()->factories, name, self);
    vftable = DAT_142e09530;
    return this;
}
}   // namespace f4m_141aecef0

// @f4 0x141aecf40
namespace f4m_141aecf40 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142e09588[];
extern const void* const DAT_142e095a8[];

struct FixedString141aecf40 {
    const char* data;
};

struct FactoryManager141aecf40 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141aecf40* FUN_1402cb120();
// Register a creator under a name.
void FUN_141aedd90(void* factories, const FixedString141aecf40& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141aecf40 {
    const void* const* vftable;

    AutoRegisterCreator141aecf40* FUN_141aecf40(const FixedString141aecf40& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141aecf40* AutoRegisterCreator141aecf40::FUN_141aecf40(const FixedString141aecf40& name)
{
    vftable = DAT_142e09588;
    void* self = this;
    FUN_141aedd90(FUN_1402cb120()->factories, name, self);
    vftable = DAT_142e095a8;
    return this;
}
}   // namespace f4m_141aecf40

// @f4 0x141aecf90
namespace f4m_141aecf90 {
namespace BSAudioEffects
{
    class BSDelayEffectParams;
}
class BSIAudioEffectParameters;

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> DelayEffectCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<DelayEffectCreator, AudioEffectFactoryManager> DelayEffectFactory;

struct AudioEffectFactoryMap
{
    void FUN_141aedd90(const uint32_t& key, DelayEffectFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* FUN_1402cb120();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_1402cb120()->factories.FUN_141aedd90(key, this);
    }

    AutoRegisterFactory* FUN_141aecf90(const uint32_t& key);
};

template <>
DelayEffectFactory* DelayEffectFactory::FUN_141aecf90(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_141aecf90

// @f4 0x141aecfe0
namespace f4m_141aecfe0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142e09510[];

struct Key141aecfe0 {
    const void* data;
};

struct FactoryManager141aecfe0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager141aecfe0* FUN_1402cb120();
// Register a creator under a key.
void FUN_141aedd90(void* factories, const Key141aecfe0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory141aecfe0 {
    const void* const* vftable;

    AutoRegisterFactory141aecfe0* FUN_141aecfe0(const Key141aecfe0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory141aecfe0* AutoRegisterFactory141aecfe0::FUN_141aecfe0(const Key141aecfe0& key)
{
    vftable = DAT_142e09510;
    void* self = this;
    FUN_141aedd90(FUN_1402cb120()->factories, key, self);
    return this;
}
}   // namespace f4m_141aecfe0
