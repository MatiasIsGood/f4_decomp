// src/f4staging/f4blk_141ae0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141aeb060
namespace f4m_141aeb060 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_141aeb060(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeb060

// @f4 0x141aeb110
namespace f4m_141aeb110 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_141aeb110(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeb110

// @f4 0x141aeb200
namespace f4m_141aeb200 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct SharedBuffer
{
    long referenceCount;
};

struct BufferReference
{
    SharedBuffer* buffer;
};

struct BufferBinding
{
    void* owner;
    BufferReference activeBuffer;

    void FUN_141aeb200(const BufferReference& newBuffer);
};

void BufferBinding::FUN_141aeb200(const BufferReference& newBuffer)
{
    SharedBuffer* replacement = newBuffer.buffer;
    SharedBuffer* previous = activeBuffer.buffer;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);

        activeBuffer.buffer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
}
}   // namespace f4m_141aeb200

// @f4 0x141aeb2c0
namespace f4m_141aeb2c0 {
struct Entry;

void FUN_141aeb2c0(Entry** entries, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*entries);
        Entry** source = entries + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(entries + (index + 8), bytes, entries + (index + 7), bytes);
    }
}
}   // namespace f4m_141aeb2c0

// @f4 0x141aeb330
namespace f4m_141aeb330 {
// An owned sub-object with a virtual getter and a flag word at +0xC.
struct Unk141aeb330Inner
{
	virtual void Unk00();
	virtual unsigned int Unk08();
	int unk08;
	unsigned int flags;
};

struct Unk141aeb330Obj
{
	char pad00[0x68];
	Unk141aeb330Inner* unk68;
	char pad70[0x94 - 0x70];
	unsigned char flags94;
	char pad95[0xbe - 0x95];
	unsigned char unkBE;
};

// True when obj is set, its sub-object (if flagged) does not exceed limit, bit 0x80 at +0x94 is clear and +0xBE is at most 0x80.
bool FUN_141aeb330(Unk141aeb330Obj* obj, unsigned int limit)
{
	if (obj) {
		Unk141aeb330Inner* inner = obj->unk68;
		if (!inner || !(inner->flags & 0x3000000) || inner->Unk08() <= limit) {
			if (!(obj->flags94 & 0x80) && obj->unkBE <= 0x80)
				return true;
		}
	}
	return false;
}
}   // namespace f4m_141aeb330

// @f4 0x141aeb390
namespace f4m_141aeb390 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Worker_141aeb390 {
    char unk00[0x50];
    void* done;        // 50
    void* wake;        // 58
    char unk60;        // 60
    bool waiting;      // 61
};

// src: Windows import (ReleaseSemaphore, WaitForSingleObject); wakes the worker and waits until it signals done. Name unknown.
void FUN_141aeb390(Worker_141aeb390* worker)
{
    worker->waiting = true;
    ReleaseSemaphore(worker->wake, 1, 0);
    WaitForSingleObject(worker->done, 0xffffffff);
    worker->waiting = false;
}
}   // namespace f4m_141aeb390

// @f4 0x141aeb410
namespace f4m_141aeb410 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141ae8450(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141aeb410(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141ae8450(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141aeb410

// @f4 0x141aeb6f0
namespace f4m_141aeb6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141aeb6f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141aeb6f0

// @f4 0x141aeb760
namespace f4m_141aeb760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141aeb760(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141aeb760

// @f4 0x141aeb9b0
namespace f4m_141aeb9b0 {
// src: RTTI
class BSIAudioEffectChain
{
public:
    BSIAudioEffectChain() {}
    virtual ~BSIAudioEffectChain();

    void FUN_141aeb9b0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIAudioEffectChain::FUN_141aeb9b0()
{
    this->BSIAudioEffectChain::BSIAudioEffectChain();
}
}   // namespace f4m_141aeb9b0

// @f4 0x141aeb9d0
namespace f4m_141aeb9d0 {
struct Element
{
    void* unknown000;
    uint32_t unknown008;
};

class Visitor
{
public:
    virtual uint32_t unknown000(void* source, uint32_t value);
};

extern uint32_t DAT_145b0d5a0;
extern Element** DAT_145b0d590;

void FUN_141aeb9d0(Visitor* object)
{
    uint32_t count = DAT_145b0d5a0;
    Element** data = DAT_145b0d590;
    Element** begin = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (Element** iterator = begin; iterator != end; ++iterator)
    {
        Element* element = *iterator;
        uint32_t result = object->unknown000(element->unknown000, element->unknown008);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141aeb9d0

// @f4 0x141aeba70
namespace f4m_141aeba70 {
extern unsigned int DAT_145b0d60c;
extern unsigned int DAT_145b0d608;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSOverdrive", cached in a function-local static)
unsigned int GetTypeCRC_BSOverdrive()
{
    if (!(DAT_145b0d60c & 1))
    {
        DAT_145b0d60c |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "BSOverdrive", 0, 0);
        DAT_145b0d608 = crc;
    }
    return DAT_145b0d608;
}
}   // namespace f4m_141aeba70

// @f4 0x141aebac0
namespace f4m_141aebac0 {
extern unsigned int DAT_145b0d60c;
extern unsigned int DAT_145b0d608;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSOverdrive type object's CRC getter (it does not use the object).
struct BSOverdrive_141aebac0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSOverdrive", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int BSOverdrive_141aebac0::GetTypeCRC() const
{
    if (!(DAT_145b0d60c & 1))
    {
        DAT_145b0d60c |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "BSOverdrive", 0, 0);
        DAT_145b0d608 = crc;
    }
    return DAT_145b0d608;
}
}   // namespace f4m_141aebac0

// @f4 0x141aebb10
namespace f4m_141aebb10 {
extern char DAT_145b0d5a8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aebb10() const;
};

const void* BGSProcedureRangeExecState::FUN_141aebb10() const
{
    return &DAT_145b0d5a8;
}
}   // namespace f4m_141aebb10

// @f4 0x141aebb20
namespace f4m_141aebb20 {
extern char DAT_145b0d5a8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141aebb20() const;
};

const void* BGSProcedureRangeExecState::FUN_141aebb20() const
{
    return &DAT_145b0d5a8;
}
}   // namespace f4m_141aebb20

// @f4 0x141aebb30
namespace f4m_141aebb30 {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0,
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (IBSTCreator: makes one object of its class)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTFactoryManager: the creators by class id, in a hash map; capacity at 0x0c, the end-of-chain entry at
// 0x18, the entries at 0xe0)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> >
{
public:
    struct Entry
    {
        Key kKey;
        const Creator* pValue;
        Entry* pNext;
    };

    // Copies the key's creator to arCreator; whether the key is registered.
    bool GetAt(const Key& arKey, const Creator*& arCreator) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arCreator = pEntry->pValue;
        return bFound;
    }

    // The entry of the key, or null.
    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // A new object of the class with the id, or null.
    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0xc0];
    Entry* pEntries;           // 0xe0
};

// src: PC_PDB_2019 (BSIAudioEffectParameters)
class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual BSIAudioEffectParameters* Clone() const = 0;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> AudioEffectFactory;

extern unsigned int DAT_145b0d60c;   // first-use guard of the class id
extern unsigned int DAT_145b0d608;   // the class id

namespace BSAudioEffects
{
    // src: PC_PDB_2019 (BSOverdriveParams, 24 bytes)
    class BSOverdriveParams : public BSIAudioEffectParameters
    {
    public:
        virtual BSIAudioEffectParameters* Clone() const;

        // The id the factory knows this class by: the CRC of its name.
        static unsigned int GetClassID()
        {
            if (!(DAT_145b0d60c & 1))
            {
                DAT_145b0d60c |= 1;
                unsigned int uiCRC;
                BSCRC32::GenerateCRC(uiCRC, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
                DAT_145b0d608 = uiCRC;
            }
            return DAT_145b0d608;
        }

        float fInGain;       // 0x08
        float fOutGain;      // 0x0c
        float fLowThresh;    // 0x10
        float fHighThresh;   // 0x14
    };

    // A new set of the same parameters, made by the factory.
    // src: PC_PDB_2019 0x141aebb30
    BSIAudioEffectParameters* BSOverdriveParams::Clone() const
    {
        const unsigned int uiClassID = GetClassID();
        BSIAudioEffectParameters* pNew = 0;
        const AudioEffectFactory::Entry* pEntry = AudioEffectFactory::QInstance().Find(uiClassID);
        if (pEntry && pEntry->pValue)
            pNew = pEntry->pValue->Create();
        BSOverdriveParams* pClone = static_cast<BSOverdriveParams*>(pNew);
        pClone->fInGain = fInGain;
        pClone->fOutGain = fOutGain;
        pClone->fLowThresh = fLowThresh;
        pClone->fHighThresh = fHighThresh;
        return pClone;
    }
}
}   // namespace f4m_141aebb30

// @f4 0x141aebcc0
namespace f4m_141aebcc0 {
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

class Target_141aebcc0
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

uint32_t FUN_141aebcc0(Target_141aebcc0* self)
{
	BSCounterStorage storage;
	self->Run(&storage);
	uint64_t result = FUN_141b590f0(&storage);
	FUN_141b58ea0(&storage);
	return (uint32_t)result;
}
}   // namespace f4m_141aebcc0

// @f4 0x141aebd20
namespace f4m_141aebd20 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int FUN_140466520(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = FUN_140466520(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct OverdriveParams {
    void* methods;
    float gain, mix, output, drive;
};

bool FUN_141aebd20(const OverdriveParams* effect, BinaryOutput* stream) {
    {
        unsigned version = 1;
        if (stream->put(version)) goto failed;
    }
    {
        float gain = effect->gain;
        if (stream->put(gain)) goto failed;
    }
    {
        float mix = effect->mix;
        if (stream->put(mix)) goto failed;
    }
    {
        float drive = effect->drive;
        if (stream->put(drive)) goto failed;
    }
    {
        float output = effect->output;
        if (stream->put(output)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace f4m_141aebd20

// @f4 0x141aebf40
namespace f4m_141aebf40 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;

    template <class T> BSStorageDefs::ErrorCode Read(T& value) const
    {
        T stored;
        const BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess) {
            value = stored;
        }
        return result;
    }
};

namespace BSAudioEffects
{
    class BSOverdriveParams
    {
    public:
        virtual bool Deserialize(const BSStorage& aStorage);

    private:
        float inputGain;
        float drive;
        float outputGain;
        float mix;
    };

    // src: PC_PDB_2019 0x141aebf40
    bool BSOverdriveParams::Deserialize(const BSStorage& aStorage)
    {
        unsigned int version = 0;
        bool readVersion = aStorage.Read(version) == BSStorageDefs::kSuccess;
        if (readVersion) {
            switch (version) {
            case 1:
                readVersion = aStorage.Read(inputGain) == BSStorageDefs::kSuccess &&
                    aStorage.Read(drive) == BSStorageDefs::kSuccess &&
                    aStorage.Read(mix) == BSStorageDefs::kSuccess &&
                    aStorage.Read(outputGain) == BSStorageDefs::kSuccess &&
                    aStorage.GetPosition() == aStorage.GetSize();
                break;
            default:
                readVersion = false;
                break;
            }
        }
        return readVersion;
    }
}
}   // namespace f4m_141aebf40
