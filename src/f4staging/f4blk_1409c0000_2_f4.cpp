// src/f4staging/f4blk_1409c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1409c25f0
namespace f4m_1409c25f0 {
void* operator new[](size_t);

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    unsigned int QLength() const;

private:
    BSStringPool::Entry* pData;
};

// Field names describe their uses in the file format.
struct EmotionalStateData
{
    unsigned int uiUnknown00; // meaning unknown
    unsigned int stateCount;
    BSFixedString* names;
    unsigned int* records;
    unsigned int* offsets;
    unsigned int* values;
};

extern unsigned char* DAT_145a5e348; // pRawData
extern EmotionalStateData DAT_145a5e350; // state

namespace {
enum StateMachineResult { kError = -1, kSuccess = 0 };

// src: PC_PDB_2019 0x1409c25f0
StateMachineResult SetupStateMachineData(unsigned char* apData, unsigned int auiSize)
{
    StateMachineResult result = kError;
    if (apData) {
        const unsigned int* header = reinterpret_cast<const unsigned int*>(apData);
        if (*header++ == 0x57a7face) {
            EmotionalStateData building;
            building.uiUnknown00 = (*header++ == 1) ? 20 : *header++;
            building.stateCount = *header++;
            unsigned int recordOffset = *header++;
            if (recordOffset < auiSize) {
                building.records = reinterpret_cast<unsigned int*>(apData + recordOffset);
                const size_t offsetsStart = recordOffset + sizeof(unsigned int) * (building.stateCount * 54);
                building.offsets = reinterpret_cast<unsigned int*>(apData + offsetsStart);
                building.values = building.offsets + (building.stateCount + 1);
                building.names = new BSFixedString[building.stateCount];
                const char* name = reinterpret_cast<const char*>(header);
                for (unsigned int i = 0; i < building.stateCount; ++i) {
                    BSFixedString strtemp(name);
                    building.names[i] = strtemp;
                    name += strtemp.QLength() + 1;
                }

                DAT_145a5e348 = apData;
                DAT_145a5e350 = building;
                result = kSuccess;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1409c25f0

// @f4 0x1409c2bd0
namespace f4m_1409c2bd0 {
// Loads the emotional idle states from a file: reads the whole file into a buffer, parses it and rebuilds the
// phoneme and modifier tables from the states.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// src: PC_PDB_2019 (BSResource::Location)
class Location;

// The shared part of every resource stream.  src: modding community (BSResource::StreamBase)
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;

    // src: modding community
    void DecRef()
    {
        uint32_t expected;
        uint32_t newFlags;
        uint32_t current = flags;
        do {
            expected = current;
            newFlags = expected - 0x1000;
            current = _InterlockedCompareExchange(reinterpret_cast<long*>(&flags), newFlags, expected);
        } while (current != expected);
        if ((newFlags & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    // Marks the stream open (flag bits 1 to 3) and opens it.  src: reasoned name
    ErrorCode Open()
    {
        uint32_t oldFlags;
        do {
            oldFlags = flags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), oldFlags | 0xE, oldFlags) !=
                 static_cast<long>(oldFlags));
        return DoOpen();
    }

    // Clears the open bits and closes the stream.  src: reasoned name
    void Close()
    {
        uint32_t oldFlags;
        do {
            oldFlags = flags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), oldFlags & ~0xEu, oldFlags) !=
                 static_cast<long>(oldFlags));
        DoClose();
    }

    uint32_t totalSize;
    uint32_t flags;
};

// A readable resource stream.  src: modding community (BSResource::Stream)
class Stream : public StreamBase {
public:
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* out) const = 0;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const = 0;
};

}  // namespace BSResource

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* operator->() const { return object; }

    T* object;
};

namespace BSResource {

// src: PC_PDB_2019 0x141b7d440
ErrorCode GetOrCreateStream(const char* fileName, BSTSmartPointer<Stream>& stream, bool writable, Location* location);

}  // namespace BSResource

void FUN_1409c27e0();
uint32_t FUN_1409c25f0(char* buffer, uint32_t size);

// The text of the emotional idles file.
extern char* DAT_145a5e348;

namespace FaceEmotionalIdles {

// src: PC_PDB_2019 0x1409c2a40
void FillPhonemesAndModifiersFromStates();

void ReadFromFilename(const char* fileName);

}  // namespace FaceEmotionalIdles

// src: PC_PDB_2019 0x1409c2bd0
void FaceEmotionalIdles::ReadFromFilename(const char* fileName)
{
    BSTSmartPointer<BSResource::Stream> stream;
    if (BSResource::GetOrCreateStream(fileName, stream, false, 0) == BSResource::kNone) {
        FUN_1409c27e0();
        if (stream->Open() == BSResource::kNone) {
            uint32_t size = stream->totalSize;
            DAT_145a5e348 = static_cast<char*>(MemoryManager::Instance().Allocate(size, 0, false));
            size = stream->totalSize;
            uint64_t bytesRead = 0;
            if (!(stream->flags & 1) && stream->DoRead(DAT_145a5e348, size, bytesRead) == BSResource::kNone) {
                if (FUN_1409c25f0(DAT_145a5e348, stream->totalSize)) {
                    delete[] DAT_145a5e348;
                }
            }
            FillPhonemesAndModifiersFromStates();
            stream->Close();
        }
    }
}
}   // namespace f4m_1409c2bd0

// @f4 0x1409c2e90
namespace f4m_1409c2e90 {
// src: PC_PDB_2019 0x141b41d40
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;  // src: Interned string pointer used by the hash.
};

class MovementAgent {
public:
    static void RegisterSaveType(unsigned char type, const BSFixedString& name);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace MovementAgentSaveLoadCompatibility {
void InitSDM();
}

// src: The factory's fixed-capacity scatter table holds 64 key, value and chain entries.
struct MovementAgentCreator {
    const void* vtable;
};

struct MovementAgentFactoryEntry {
    BSFixedString key;
    const MovementAgentCreator* creator;
    MovementAgentFactoryEntry* next;
};

struct MovementAgentFactoryTable {
    MovementAgentFactoryEntry storage[64];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MovementAgentFactoryEntry* end;
    MovementAgentFactoryEntry* entries;
};

struct MovementAgentFactory {
    const void* vtable;
    MovementAgentFactoryTable creators;
};

struct NoOpPreviousValueFunctor {};

MovementAgentFactory& FUN_140282470();
void FUN_140282630(MovementAgentFactoryTable& table);
bool FUN_1402816e0(MovementAgentFactoryTable& table, MovementAgentFactoryEntry* entries, unsigned int hash,
                   const BSFixedString& name, const MovementAgentCreator* const& creator,
                   NoOpPreviousValueFunctor& previous);

void FUN_142bc6180();
void FUN_142bc6190();
void FUN_142bc61a0();
void FUN_142bc61b0();

extern BSFixedString DAT_145a5e380;
extern unsigned int DAT_145a5e388;
extern BSFixedString DAT_145a5e390;
extern unsigned int DAT_145a5e398;
extern MovementAgentCreator DAT_145a5e3a0;
extern unsigned int DAT_145a5e3a8;
extern MovementAgentCreator DAT_145a5e3b0;
extern const void* const DAT_142d108c8[];
extern const void* const DAT_142d10908[];
extern const void* const DAT_142d10948[];
extern const void* const DAT_142d10988[];

// src: Saves and restores the calling thread's allocation context.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

namespace GameMovementAgentSaveLoadCompatibility {
// src: PC_PDB_2019 0x1409c2e90
void InitSDM()
{
    ScopedMemoryContext memoryContext(76);
    MovementAgentSaveLoadCompatibility::InitSDM();

    if (!(DAT_145a5e3a8 & 1)) {
        DAT_145a5e3a8 |= 1;
        if (!(DAT_145a5e388 & 1)) {
            DAT_145a5e388 |= 1;
            new (&DAT_145a5e380) BSFixedString("Planner Horse Controls");
            atexit(FUN_142bc61a0);
        }

        DAT_145a5e3a0.vtable = DAT_142d108c8;
        const MovementAgentCreator* creator = &DAT_145a5e3a0;
        MovementAgentFactoryTable& table = FUN_140282470().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(DAT_145a5e380.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!FUN_1402816e0(table, table.entries, hash, DAT_145a5e380, creator, previous)) {
            FUN_140282630(table);
        }

        DAT_145a5e3a0.vtable = DAT_142d10908;
        MovementAgent::RegisterSaveType(0x89, DAT_145a5e380);
        atexit(FUN_142bc6180);
    }

    if (!(DAT_145a5e3a8 & 2)) {
        DAT_145a5e3a8 |= 2;
        if (!(DAT_145a5e398 & 1)) {
            DAT_145a5e398 |= 1;
            new (&DAT_145a5e390) BSFixedString("Planner Keep Offset");
            atexit(FUN_142bc61b0);
        }

        DAT_145a5e3b0.vtable = DAT_142d10948;
        const MovementAgentCreator* creator = &DAT_145a5e3b0;
        MovementAgentFactoryTable& table = FUN_140282470().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(DAT_145a5e390.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!FUN_1402816e0(table, table.entries, hash, DAT_145a5e390, creator, previous)) {
            FUN_140282630(table);
        }

        DAT_145a5e3b0.vtable = DAT_142d10988;
        MovementAgent::RegisterSaveType(0x8a, DAT_145a5e390);
        atexit(FUN_142bc6190);
    }

}
}
}   // namespace f4m_1409c2e90
