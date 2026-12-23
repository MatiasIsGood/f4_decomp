// src/f4staging/f4blk_141c80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141c8d010
namespace f4m_141c8d010 {
void FUN_141c8d010(int64_t argument1,uint32_t argument2,int64_t argument3)



{

  int64_t value1;

  

  value1 = argument1 + (uint64_t)argument2 * 0x28;

  if (value1 != 0) {

    memcpy_s((void*)(value1), (size_t)(0x14), (const void*)(argument3), (size_t)(0x14));

    *(uint64_t *)(value1 + 0x18) = *(uint64_t *)(argument3 + 0x18);

    *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(argument3 + 0x20);

  }

  *(uint64_t *)(argument1 + 800 + (uint64_t)(argument2 + 1) * 8) = *(uint64_t *)(argument3 + 0x28);

  return;

}
}   // namespace f4m_141c8d010

// @f4 0x141c8d0e0
namespace f4m_141c8d0e0 {
// A record of the wide parallel array.  src: reasoned name
struct Record {
    unsigned char bytes[0x28];  // 0x00
};

// Opens a one-element gap at the given index in both parallel arrays: the wide
// records at 0x000 and the pointer array at 0x328.  src: reasoned name
void InsertRecordSlot(char* self, uint32_t begin, uint32_t end)
{
    uint32_t count = end - begin;
    if (!count)
        return;
    Record* recs = (Record*)self;
    memmove_s(recs + begin + 1, count * sizeof(Record), recs + begin, count * sizeof(Record));
    void** src = (void**)(self + 0x328);
    void** dst = (void**)(self + 0x330);
    memmove_s(dst + begin, count * sizeof(void*), src + begin, count * sizeof(void*));
}
}   // namespace f4m_141c8d0e0

// @f4 0x141c8d180
namespace f4m_141c8d180 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_141c8d180 {
    volatile long raw;
};

bool FUN_141c8d180(LockVal_141c8d180* lockVal, uint32_t* spinCount) {
    LockVal_141c8d180 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_141c8d180 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_141c8d180

// @f4 0x141c8d2b0
namespace f4m_141c8d2b0 {
struct Object_141c8d2b0 {
    uint32_t lo;
    uint32_t hi;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

struct Table_141c8d2b0 {
    uint64_t unk00;
    Object_141c8d2b0 entries[1];
};

void FUN_140125260(void* dst, const void* src);

bool FUN_141c8d2b0(Object_141c8d2b0* table, Object_141c8d2b0* src, uint32_t index, Object_141c8d2b0* dst)
{
    Object_141c8d2b0* a = &table[index];
    Object_141c8d2b0* b = src;

    dst->unk08 = a->unk08;
    uint64_t key = ((uint64_t)a->hi << 32) | a->lo;
    dst->lo = (uint32_t)key;
    dst->hi = (uint32_t)(key >> 32);
    FUN_140125260(&dst->unk10, &a->unk10);
    dst->unk0c = a->unk0c;
    dst->unk18 = a->unk18;
    dst->unk20 = a->unk20;
    dst->unk24 = a->unk24;

    a->unk08 = b->unk08;
    uint64_t key2 = ((uint64_t)b->hi << 32) | b->lo;
    a->lo = (uint32_t)key2;
    a->hi = (uint32_t)(key2 >> 32);
    FUN_140125260(&a->unk10, &b->unk10);
    a->unk0c = b->unk0c;
    a->unk18 = b->unk18;
    a->unk20 = b->unk20;
    a->unk24 = b->unk24;

    return true;
}
}   // namespace f4m_141c8d2b0

// @f4 0x141c8d3a0
namespace f4m_141c8d3a0 {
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

void FUN_141c8c020(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141c8d3a0(EventSinkLists* source, void* sink)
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
            FUN_141c8c020(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141c8d3a0

// @f4 0x141c8d5a0
namespace f4m_141c8d5a0 {
// Reports that no special handling is requested.
int FUN_141c8d5a0()
{
    return 0;
}
}   // namespace f4m_141c8d5a0

// @f4 0x141c8d5b0
namespace f4m_141c8d5b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_141c8d5b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_141c8d5b0(Source_141c8d5b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_141c8d5b0

// @f4 0x141c8d5d0
namespace f4m_141c8d5d0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_141c8d5d0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_141c8d5d0

// @f4 0x141c8d600
namespace f4m_141c8d600 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b13f70(void*, uint32_t, uint32_t);

void FUN_141c8d600(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), value2 * value3, 8);
}
}   // namespace f4m_141c8d600

// @f4 0x141c8d660
namespace f4m_141c8d660 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141c8d660(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141c8d660

// @f4 0x141c8d6b0
namespace f4m_141c8d6b0 {
extern "C" {
    void* FUN_141b7cd40(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* FUN_141c8d6b0(TargetObject* self, void* param2) {
    const char* mesh_path = "meshes\\";
    void* result = FUN_141b7cd40(self, 0x104, (const char*)param2, mesh_path);
    ((TargetObject*)self)->unk_field_33 = result;
    return self;
}
}   // namespace f4m_141c8d6b0

// @f4 0x141c8d6f0
namespace f4m_141c8d6f0 {
// Does nothing (an empty override or callback).
void FUN_141c8d6f0()
{
}
}   // namespace f4m_141c8d6f0

// @f4 0x141c8dbf0
namespace f4m_141c8dbf0 {
class Counted_141c8dbf0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset). Name unknown.
void FUN_141c8dbf0(Counted_141c8dbf0** pointer)
{
    Counted_141c8dbf0* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_141c8dbf0

// @f4 0x141c8dc20
namespace f4m_141c8dc20 {
struct Object_141c8dc20;
struct Object2_141c8dc20;

struct Object_141c8dc20
{
    Object2_141c8dc20* m0; // +0x0
};

struct Object2_141c8dc20
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern __declspec(thread) unsigned char DAT_146a8cb10;

bool FUN_141c8dc20(void* apArg1, Object_141c8dc20* apArg2)
{
    if ((DAT_146a8cb10 == 0 && apArg2->m0 != 0) && apArg2->m0->m8 != 1)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141c8dc20

// @f4 0x141c8dc60
namespace f4m_141c8dc60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1458d3370;
extern void* DAT_142c57bc8[];

void FUN_141c8dc60(Object* apThis)
{
	apThis->pVtable = DAT_142c57bc8;
	DAT_1458d3370 = 0;
}
}   // namespace f4m_141c8dc60

// @f4 0x141c8dc80
namespace f4m_141c8dc80 {
struct Arg4;

struct Arg4
{
	unsigned int u0;
};



Arg4* FUN_141c8dc80(void*, void*, void*, void*, Arg4* apArg4)
{
	apArg4->u0 = 0;
	return apArg4;
}
}   // namespace f4m_141c8dc80

// @f4 0x141c8dca0
namespace f4m_141c8dca0 {
extern "C" void FUN_141b7d160(void* self, int32_t value);
extern "C" void* FUN_141c8fcd0(void* self);
extern "C" void FUN_141b7d350(uint32_t value, void* ptr);

extern "C" void* DAT_1458cd0a0;
extern "C" uint8_t DAT_145e4fce0;
extern "C" uint32_t DAT_145e4fcd4;

extern "C" void FUN_141c8dca0()
{
    uint64_t local;
    FUN_141b7d160(&local, 0);
    void* ptr = DAT_1458cd0a0;
    if (ptr == nullptr) {
        ptr = FUN_141c8fcd0(&DAT_145e4fce0);
        DAT_1458cd0a0 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    FUN_141b7d350(DAT_145e4fcd4, DAT_1458cd0a0);
}
}   // namespace f4m_141c8dca0

// @f4 0x141c8dd00
namespace f4m_141c8dd00 {
class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void Shutdown();
    };

    struct EntryBase
    {
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    bool UnregisterDBExtension(unsigned int auiExt, IEntryDB*& arpDB);

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        unsigned char pad00[0x18];
        void Push(TEntry* apEntry);
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB;

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;

        RHandleType() : pEntry(0) {}
        inline ~RHandleType();
    };
}

namespace BSModelDB
{
    struct DBTraits {};

    typedef BSResource::EntryDB<DBTraits> ModelDBType;
    typedef BSResource::EntryDBTraits<DBTraits, ModelDBType> ModelDBTraits;
    typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;
    typedef BSResource::RHandleType<ModelEntry, ModelDBType> ModelHandle;

    void KillSDM();
}

extern "C" void FUN_141c8f7d0(void* apBucketQueue, void** appBase);
extern "C" void FUN_141c8f560(void* apCache, void* apVisitor);

namespace BSResource
{
    struct EntryDBBaseImpl
    {
        unsigned char pad00[0x80];
        unsigned char Cache[0x88580];
        EntryQueue<BSModelDB::ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;
    };

    template <>
    class EntryDB<BSModelDB::DBTraits> : public IEntryDB
    {
    public:
        unsigned char pad08[0xF8];
        EntryDBBaseImpl Base;
    };
}

extern unsigned int DAT_145e4fcd4;
extern BSModelDB::ModelDBType* DAT_1458cd0a0;
extern __declspec(thread) bool DAT_146a8cb10;

template <>
inline BSResource::RHandleType<BSModelDB::ModelEntry, BSModelDB::ModelDBType>::~RHandleType()
{
    BSModelDB::ModelEntry* p = pEntry;
    if (p)
    {
        BSModelDB::ModelDBType* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(p))
        {
            unsigned int uiPrev = pDB->Base.uiQueueIndex;
            // Q14: prevent MSVC from folding (uiQueueIndex - 1) & 511 into dec; and
            for (int i = 0; i < 1; ++i)
                uiPrev += 511;
            pDB->Base.aQueues[uiPrev & 511].Push(p);
        }
    }
}

struct BoolWrap { bool v; };
struct ClearCacheVisitor
{
    BoolWrap& rbFound;
    BSModelDB::ModelHandle& rHandle;
    ClearCacheVisitor(BoolWrap& a, BSModelDB::ModelHandle& b) : rbFound(a), rHandle(b) {}
};

// src: PC_PDB_2019 0x141c8dd00
void BSModelDB::KillSDM()
{
    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(DAT_145e4fcd4, pDB);
    DAT_1458cd0a0->Shutdown();

    {
        DAT_146a8cb10 = true;
        BSResource::EntryDBBaseImpl* pBase = &DAT_1458cd0a0->Base;
        BSResource::EntryQueue<ModelEntry>* pQueues = pBase->aQueues;
        for (int i = 0; i < 512; ++i)
            FUN_141c8f7d0(pQueues, reinterpret_cast<void**>(&pBase));
        DAT_146a8cb10 = false;

        BoolWrap bFound = {};
        ModelHandle hEntry;
        ClearCacheVisitor visitor(bFound, hEntry);
        FUN_141c8f560(DAT_1458cd0a0->Base.Cache, &visitor);
    }

    if (DAT_1458cd0a0)
    {
        DAT_1458cd0a0->~EntryDB();
        DAT_1458cd0a0 = 0;
    }
}
}   // namespace f4m_141c8dd00

// @f4 0x141c8de20
namespace f4m_141c8de20 {
// src: PC_PDB_2019
class NiNode;
template <class T>
class NiPointer;

enum ENUM_LOD_MULT : int;

namespace BSModelDB
{
    // src: PC_PDB_2019
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    // src: PC_PDB_2019 type; reasoned names for values
    enum ErrorCode
    {
        kSuccess = 0,
        kNotExist = 1,
        kBusy = 6
    };

    // src: PC_PDB_2019 type; reasoned names for the hashed path components
    struct ID
    {
        explicit ID(const char* name);

        unsigned int file;
        unsigned int extension;
        unsigned int directory;
    };

    // src: PC_PDB_2019
    const char* PrepareName(char* buffer, unsigned int capacity, const char* name, const char* prefix);

    // src: reasoned from the prepared name and its backing storage
    struct NameContext
    {
        char buffer[260];
        const char* name;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class CreationArgs>
    class Entry;

    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        EntryType* pEntry;
    };

    typedef EntryDB<BSModelDB::DBTraits> ModelDatabase;
    typedef EntryDBTraits<BSModelDB::DBTraits, ModelDatabase> ModelEntryTraits;
    typedef Entry<NiPointer<NiNode>, ModelEntryTraits::CArgs> ModelEntry;
    typedef RHandleType<ModelEntry, ModelDatabase> ModelHandle;

}

namespace BSModelDB
{
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

namespace BSResource
{
    // src: PC_PDB_2019
    template <class Traits>
    class EntryDBBase
    {
        ErrorCode Request(const char* name, const ID& id, ModelHandle& result, bool useName,
                          unsigned int priority, const BSModelDB::DBTraits::ArgsType& args);

        friend ErrorCode BSModelDB::Request(const char*, ModelHandle&, const BSModelDB::DBTraits::ArgsType&,
                                            unsigned int);
    };

    // src: reasoned layout of the opaque state preceding the request database
    struct __declspec(align(256)) EntryDBState
    {
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        EntryDBState state;
        // src: reasoned from the request interface within the singleton
        EntryDBBase<ModelEntryTraits> requests;
    };
}

extern BSResource::ModelDatabase* DAT_1458cd0a0;
// src: reasoned name use flag
extern bool DAT_145e4fcb0;
// src: reasoned notification callback
extern void (*DAT_1436d8c38)();

namespace BSModelDB
{
    // src: PC_PDB_2019
    void Prepare(BSResource::ModelHandle& result, const DBTraits::ArgsType& args);

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority)
    {
        BSResource::ErrorCode result = BSResource::kNotExist;
        if (apNameText && *apNameText)
        {
            BSResource::NameContext ctx;
            ctx.name = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
            BSResource::ID id(ctx.name);

            const bool useName = DAT_145e4fcb0;
            if (useName)
            {
                // Q14: Fetch the singleton before constructing the name-based ID.
                BSResource::ModelDatabase* database = DAT_1458cd0a0;
                const char* name = ctx.name;
                result = database->requests.Request(name, BSResource::ID(name), arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    DAT_1436d8c38();
            }
            else
            {
                result = DAT_1458cd0a0->requests.Request(nullptr, id, arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    DAT_1436d8c38();
            }
        }

        if (result == BSResource::kSuccess)
            Prepare(arResult, arArgs);

        return result;
    }
}
}   // namespace f4m_141c8de20
