// src/f4staging/f4blk_1412e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <memory>

// @f4 0x1412e4290
namespace f4m_1412e4290 {
namespace BSCRC32 {
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed) throw();
}

// src: reasoned layout for the scatter table used by ChangedFormIDs
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                break;
            }
            entry = entry->next;
            if (!entry) {
                break;
            }
            if (entry == sentinel) {
                entry = 0;
                break;
            }
        } while (entry);
        return entry;
    }

    void* allocatorContext;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    const Entry* sentinel;
    void* allocationContext;
    Entry* entries;
};

namespace BSScript {
// src: PC_PDB_2019, base of GameScript::HandlePolicy
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
};
}

namespace GameScript {
// src: PC_PDB_2019 0x1412e4290
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    unsigned int GetSaveRemappedFormID(unsigned int aSavedFormID) const;

private:
    mutable BSSpinLock kPersistLock;
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;
    BSTHashMap<unsigned __int64, bool> kQueuedPromotes;
    mutable BSSpinLock RemapLock;
    BSTHashMap<unsigned int, unsigned int> ChangedFormIDs;
};

// src: PC_PDB_2019 0x1412e4290
unsigned int HandlePolicy::GetSaveRemappedFormID(unsigned int aSavedFormID) const {
    BSAutoLock<BSSpinLock> lock(RemapLock);
    ChangedFormIDs.GetAt(aSavedFormID, aSavedFormID);
    return aSavedFormID;
}
}
}   // namespace f4m_1412e4290

// @f4 0x1412e4360
namespace f4m_1412e4360 {
// FUN_1412e4360: clears a lock-guarded hash table while a per-thread allocator context is switched to 0x12.
// Layout read from the code: spin lock at +0x70, hash table of 16-byte entries from +0x84.

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();
void FUN_1400362b0(void* key, void* value) throw();

// Per-thread memory context id, swapped for the duration of the clear.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct TableOwner {
    uint8_t pad00[0x70];
    BSSpinLock lock;
    uint8_t pad78[0x0C];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint8_t pad90[0x10];
    HashEntry* entries;

    void FUN_1412e4360();
};

struct MemoryContextScope {
    uint32_t saved;
    explicit MemoryContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    explicit SpinLockGuard(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        // the last holder clears the owner before dropping the count
        if (lock) {
            lock->Unlock();
        }
    }
};

void TableOwner::FUN_1412e4360()
{
    MemoryContextScope context(0x12);
    SpinLockGuard guard(&lock);
    HashEntry* entry = entries;
    if (entry) {
        for (uint32_t left = capacity; left; ) {
            --left;
            if (entry->next) {
                FUN_1400362b0(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_1412e4360

// @f4 0x1412e4490
namespace f4m_1412e4490 {
// Returns the fixed value 0x2; what the value means is not known yet.
int FUN_1412e4490()
{
    return 0x2;
}
}   // namespace f4m_1412e4490

// @f4 0x1412e44a0
namespace f4m_1412e44a0 {
struct WriteBuffer_1412e44a0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint16_t* current;                   
};

struct RecordStream_1412e44a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(uint32_t size, uint16_t* data);

    uint64_t unk08_;                     
    WriteBuffer_1412e44a0* buffer;       
    uint8_t direct;                      
};

struct RecordHandler_1412e44a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(RecordStream_1412e44a0* stream, uint32_t code);
};

int FUN_140466520(RecordStream_1412e44a0* stream, int size);
int FUN_1404447e0(RecordStream_1412e44a0* stream, uint32_t code);

static __forceinline bool writeWord_1412e44a0(RecordStream_1412e44a0* stream, uint16_t word)
{
    if (stream->direct != 0 && stream->buffer != 0)
    {
        if (FUN_140466520(stream, 2) != 0)
            return false;
        WriteBuffer_1412e44a0* buffer = stream->buffer;
        uint16_t value = word;
        *buffer->current = value;
        ++buffer->current;
        return true;
    }
    if (stream->unk28(2, &word) != 0)
        return false;
    return true;
}

bool FUN_1412e44a0(RecordHandler_1412e44a0* handler, RecordStream_1412e44a0* stream, uint64_t packed)
{
    uint16_t kind = (uint16_t)(packed >> 48);
    uint16_t sub = 0;
    uint32_t code = 0;
    bool flag = true;

    if (kind == 0)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 1)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 2)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 3)
    {
        flag = false;
        code = (uint32_t)packed;
    }

    bool ok = writeWord_1412e44a0(stream, kind) && writeWord_1412e44a0(stream, sub);

    if (flag)
    {
        if (ok && handler->unk28(stream, code))
            return true;
        return false;
    }
    if (ok && FUN_1404447e0(stream, code) == 0)
        return true;
    return false;
}
}   // namespace f4m_1412e44a0

// @f4 0x1412e4600
namespace f4m_1412e4600 {
struct Cls_1412e4600 {
    void* vtable;
    void* unk08;
};

extern "C" bool FUN_1412e4600(Cls_1412e4600* self, void* arg2, void** out)
{
    void* rcx = self->unk08;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[6])(rcx);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    void* local = rsi;
    bool bl = reinterpret_cast<bool(*)(void*, void*, void**)>(selfVtbl[4])(self, arg2, &local);
    void* rcx2 = self->unk08;
    void** vtbl2 = *reinterpret_cast<void***>(rcx2);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl2[11])(rcx2, local);
    *out = rax;
    if (rax == rsi) {
        *out = local;
    }
    return bl;
}
}   // namespace f4m_1412e4600

// @f4 0x1412e4690
namespace f4m_1412e4690 {
class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int aType, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, unsigned int& arType) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
};

class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const = 0;
    virtual void unk28();
    virtual bool ReadFormID(const BSStorage& aStorage, uint32_t& arFormID) const = 0;
};
}

namespace GameScript {
class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter {
public:
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const;

    const BSScript::IObjectHandlePolicy& TheHandlePolicy;
};
}

// src: PC_PDB_2019 0x1412e4690
bool GameScript::BaseHandleReaderWriter::ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const
{
    uint16_t usType = 0;
    uint16_t usSecondaryID = 0;
    uint32_t primaryID = 0;
    bool bResult = ReadValue(aStorage, usType);
    const bool bIsHandle = usType != 3;
    bResult = bResult && ReadValue(aStorage, usSecondaryID);
    if (bIsHandle)
        bResult = bResult && ReadFormID(aStorage, primaryID);
    else
        bResult = bResult && ReadValue(aStorage, primaryID);
    if (bResult) {
        if (usType == 1)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x1000000000000ULL;
        else if (usType == 2)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x2000000000000ULL;
        else if (usType == 0)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32);
        else if (usType == 3)
            arObjHandle = primaryID | 0x3000000000000ULL;
    } else {
        arObjHandle = TheHandlePolicy.EmptyHandle();
    }
    return bResult;
}
}   // namespace f4m_1412e4690

// @f4 0x1412e4830
namespace f4m_1412e4830 {
extern char DAT_142d8e388[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412e4830(char* p0, char* p1, char* p2)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    *reinterpret_cast<char**>((p0 + 0x10)) = p1;
    *reinterpret_cast<char**>(p0) = DAT_142d8e388;
    return p0;
}
}   // namespace f4m_1412e4830

// @f4 0x1412e4850
namespace f4m_1412e4850 {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
        void* data;
    };
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        template <class T>
        void Write(const T& value)
        {
            memcpy(current, &value, sizeof(T));
            current += sizeof(T);
        }

    private:
        size_t capacity;
        MemoryManager::AutoScrapBuffer buffer;
        unsigned char* current;
    };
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
    BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result;
        if (useStreamBuffer && streamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess)
                streamBuffer->Write(value);
        } else {
            result = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> streamBuffer;
    bool useStreamBuffer;
};

namespace BSScript
{
    struct IObjectHandlePolicy;
    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual unsigned short GetSaveVersion() const = 0;
        virtual bool WriteHandle(BSStorage&, uint64_t) const = 0;
        virtual bool ReadHandle(const BSStorage&, uint64_t&) const = 0;
        virtual bool ReadHandleNoRemap(const BSStorage&, uint64_t&) const = 0;
    };
}

class TESFile;
namespace GameScript
{
    class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage&, unsigned int) const = 0;
        virtual bool ReadFormID(const BSStorage&, unsigned int&) const = 0;
        BSScript::IObjectHandlePolicy* handlePolicy;
    };

    class DataFileHandleReaderWriter : public BaseHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage& storage, unsigned int formID) const;
        TESFile* file;
    };

    // src: PC_PDB_2019 0x1412e4850
    bool DataFileHandleReaderWriter::WriteFormID(BSStorage& storage, unsigned int formID) const
    {
        return storage.Write(formID) == BSStorageDefs::kSuccess;
    }
}
}   // namespace f4m_1412e4850

// @f4 0x1412e48d0
namespace f4m_1412e48d0 {
// GameScript::DataFileHandleReaderWriter::ReadFormID  // src: PDB 1.10.155

struct TESFile;  // src: PDB 1.10.155

void FUN_1401549f0(unsigned int* auiID, TESFile* aFile);  // TESForm::AddCompileIndex  // src: PDB 1.10.155

namespace BSStorageDefs {
enum ErrorCode : int  // src: PDB 1.10.155
{
    ERROR_NONE = 0,
    NOTSUPPORTED = 2,
};
}

struct BSStorage;  // src: PDB 1.10.155

struct BSStorageVtbl  // src: PDB 1.10.155
{
    void* reserved0[4];
    BSStorageDefs::ErrorCode (*Read)(BSStorage* aThis, unsigned __int64 aSize, unsigned __int8* aBuffer);
    void* reserved1[8];
};

struct BSStorage  // src: PDB 1.10.155
{
    BSStorageVtbl* vft;
};

namespace GameScript {
struct BaseHandleReaderWriter  // src: PDB 1.10.155
{
    void* vft;
    const void* TheHandlePolicy;
};

struct DataFileHandleReaderWriter : BaseHandleReaderWriter  // src: PDB 1.10.155
{
    TESFile* rkDestFile;

    bool FUN_1412e48d0(BSStorage* arkStorage, unsigned int* aruiFormID);
};
}  // namespace GameScript

bool GameScript::DataFileHandleReaderWriter::FUN_1412e48d0(BSStorage* arkStorage, unsigned int* aruiFormID)
{
    unsigned int formID;
    BSStorageDefs::ErrorCode status = arkStorage->vft->Read(arkStorage, 4, (unsigned __int8*)&formID);
    if (status == BSStorageDefs::ERROR_NONE)
        *aruiFormID = formID;
    bool success = (status == BSStorageDefs::ERROR_NONE);
    if (success)
        FUN_1401549f0(aruiFormID, rkDestFile);
    else
        *aruiFormID = 0;
    return success;
}
}   // namespace f4m_1412e48d0

// @f4 0x1412e4950
namespace f4m_1412e4950 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d8e3c8;
Obj* FUN_1412e4950(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d8e3c8; return self; }
}   // namespace f4m_1412e4950

// @f4 0x1412e4970
namespace f4m_1412e4970 {
void FUN_141359470(void* handle, unsigned int value);

// Forwards the handle and value to the shared writer helper.
struct SaveFileHandleReaderWriter
{
    virtual void FUN_1412e4970(void* handle, unsigned int value);
};

void SaveFileHandleReaderWriter::FUN_1412e4970(void* handle, unsigned int value)
{
    FUN_141359470(handle, value);
}
}   // namespace f4m_1412e4970

// @f4 0x1412e4990
namespace f4m_1412e4990 {
void FUN_141359530(void*, void*, void*);

void FUN_1412e4990(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141359530(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1412e4990

// @f4 0x1412e49b0
namespace f4m_1412e49b0 {
// src: REASONED extracts the most significant 16 bits of a 64-bit value.
uint16_t ReadHighWordOfQword(uint64_t value) {
    return static_cast<uint16_t>(value >> 48);
}
}   // namespace f4m_1412e49b0

// @f4 0x1412e49c0
namespace f4m_1412e49c0 {
// src: reasoned - checks whether the upper sixteen bits are zero.
bool HasZeroUpperWord(unsigned __int64 value)
{
    return static_cast<unsigned int>(value >> 48) == 0;
}
}   // namespace f4m_1412e49c0

// @f4 0x1412e49d0
namespace f4m_1412e49d0 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 1.
bool FUN_1412e49d0(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 1;
}
}   // namespace f4m_1412e49d0

// @f4 0x1412e49f0
namespace f4m_1412e49f0 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 2.
bool FUN_1412e49f0(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 2;
}
}   // namespace f4m_1412e49f0

// @f4 0x1412e4a10
namespace f4m_1412e4a10 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 3.
bool FUN_1412e4a10(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 3;
}
}   // namespace f4m_1412e4a10

// @f4 0x1412e4a30
namespace f4m_1412e4a30 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are clear, else 0xFFFF.
uint16_t FUN_1412e4a30(uint64_t handle)
{
    uint16_t result = 0xFFFF;
    if ((uint32_t)(handle >> 48) == 0)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4a30

// @f4 0x1412e4a60
namespace f4m_1412e4a60 {
// Reasoned: the low 32 bits of a 64-bit handle when its top 16 bits are clear, else 0.
uint32_t FUN_1412e4a60(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 0 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4a60

// @f4 0x1412e4a80
namespace f4m_1412e4a80 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 1, else 0.
uint16_t FUN_1412e4a80(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 1)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4a80

// @f4 0x1412e4aa0
namespace f4m_1412e4aa0 {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 1, else 0.
uint32_t FUN_1412e4aa0(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 1 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4aa0

// @f4 0x1412e4ac0
namespace f4m_1412e4ac0 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 2, else 0.
uint16_t FUN_1412e4ac0(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 2)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4ac0

// @f4 0x1412e4ae0
namespace f4m_1412e4ae0 {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 2, else 0.
uint32_t FUN_1412e4ae0(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 2 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4ae0

// @f4 0x1412e4b00
namespace f4m_1412e4b00 {
uint32_t FUN_1412e4b00(uint64_t value)
{
    uint32_t tag = (uint32_t)(value >> 48);
    return tag == 3 ? (uint32_t)value : 0xFFFFFFFF;
}
}   // namespace f4m_1412e4b00

// @f4 0x1412e4b20
namespace f4m_1412e4b20 {
struct Result0;

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* FUN_140152c90(unsigned int);
unsigned int FUN_1405d98e0(Result0*, unsigned int);

unsigned int FUN_1412e4b20(unsigned short auiArg0, unsigned int auiArg1)
{
	Result0* r0 = FUN_140152c90((unsigned int)auiArg1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u1a == 0x50)
	{
	if ((unsigned short)((unsigned short)auiArg0) != 0xffff)
	{
	return FUN_1405d98e0(v0, (unsigned short)((unsigned short)auiArg0));

	}
	}
	}
	return 0;
}
}   // namespace f4m_1412e4b20

// @f4 0x1412e4b70
namespace f4m_1412e4b70 {
// The object holding the two pointers.  src: reasoned name
struct Object {
    void* field0;   // +0x00
    void* field8;   // +0x08
};

// The source argument whose first pointer is stored.  src: reasoned name
struct Arg {
    void* field0;   // +0x00
};

extern "C" void FUN_1412e6000(Arg* arg, Object* self);

// Stores the argument's pointer and reports whether the object's own is clear.
// src: reasoned name
bool FUN_1412e4b70(Object* self, Arg* arg)
{
    self->field8 = arg->field0;
    FUN_1412e6000(arg, self);
    return self->field0 == NULL;
}
}   // namespace f4m_1412e4b70

// @f4 0x1412e4bb0
namespace f4m_1412e4bb0 {
extern "C" void FUN_140097c20(void* self, uint16_t* out16, uint32_t* out32);

struct Cls_1412e4bb0 {
    void* ptr00;
    void* ptr08;
    uint16_t u16_10;
    uint8_t unk12[6];
};

extern "C" uint32_t FUN_1412e4bb0(Cls_1412e4bb0* self, void* arg)
{
    uint16_t local30 = 0;
    uint32_t local40 = 0;
    uint32_t edi = 0;
    FUN_140097c20(arg, &local30, &local40);
    if (local30 == self->u16_10) {
        self->ptr00 = self->ptr08;
    }
    uint8_t dil = (self->ptr00 == nullptr) ? 1 : 0;
    return dil;
}
}   // namespace f4m_1412e4bb0

// @f4 0x1412e4c10
namespace f4m_1412e4c10 {
struct ResultPair {
    void* object;
    void* field8;
    uint16_t field10;
};

struct ResultArg {
    void* value;
    ResultPair* result;
};

void* FUN_140152c90(uint32_t formId);
void* FUN_1404011f0(void* object);
void* FUN_1401a5f80();
void FUN_1412e5c10(void* object, ResultPair* result);
void FUN_1412e5e50(void* object, ResultArg* arg);
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

void* FUN_1412e4c10(uint16_t arg0, uint32_t arg1)
{
    void* ret = 0;
    void* object = FUN_140152c90(arg1);
    if (object != 0) {
        void* vresult = (*(void* (**)(void*))((char*)*(void**)object + 0x198))(object);
        if (vresult != 0) {
            ResultPair result;
            result.object = ret;
            result.field8 = ret;
            result.field10 = arg0;

            void* fieldF8 = *(void**)((char*)vresult + 0xf8);
            if (fieldF8 != 0) {
                BSSpinLock* lock = (BSSpinLock*)((char*)fieldF8 + 0x78);
                FUN_141b10930(lock);
                FUN_1412e5c10((char*)fieldF8 + 0x58, &result);
                if (lock != 0) {
                    FUN_141b10bf0(lock);
                }
            } else {
                void* allocator = FUN_1404011f0(vresult);
                if (allocator != 0) {
                    ResultArg arg;
                    arg.value = FUN_1401a5f80();
                    arg.result = &result;
                    FUN_1412e5e50(allocator, &arg);
                }
            }

            ret = result.object;
        }
    }

    return ret;
}
}   // namespace f4m_1412e4c10

// @f4 0x1412e4f40
namespace f4m_1412e4f40 {
struct TargetStruct
{
    uint32_t unk00;
};

extern "C" bool FUN_1412e4f40(TargetStruct* self, uint32_t val)
{
    TargetStruct* target = *(TargetStruct**)self;
    if (target != nullptr)
    {
        if (target->unk00 == val)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1412e4f40
