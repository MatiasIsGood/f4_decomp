// src/f4staging/f4blk_141b80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141b80270
namespace f4m_141b80270 {
// src: PC_PDB_2019
class MemoryManager;
extern MemoryManager DAT_1438cc980; // src: PC_PDB_2019 cbuffer
extern unsigned int DAT_1438cce00; // src: PC_PDB_2019 uiinitFence

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

public:
    static void* AllocateUnaligned(size_t size)
    {
        return Instance().Allocate(size, 0, false);
    }
};

namespace BSResource
{
// src: reasoned names for the engine's dispatch tables
struct LocationVTable;
struct StreamVTable;

extern const LocationVTable DAT_142c5bb68; // src: RTTI Location
extern const LocationVTable DAT_142e13a58; // src: RTTI DevNull
extern const StreamVTable DAT_142e139a8; // src: RTTI NullStream

// src: RTTI
class Location
{
protected:
    Location() : dispatchTable(&DAT_142c5bb68), mounted(false) {}

    const LocationVTable* dispatchTable;

    bool mounted; // src: reasoned name for the location state
};

// src: RTTI
class Stream
{
public:
    void AddRef()
    {
        const long refCountIncrement = 0x1000;
        long previous = flags;
        long expected;
        do {
            expected = previous;
            previous = _InterlockedCompareExchange(&flags, expected + refCountIncrement, expected);
        } while (previous != expected);
    }

protected:
    explicit Stream(long initialFlags) : totalSize(0), flags(initialFlags) {}

    const StreamVTable* dispatchTable;

    unsigned int totalSize; // src: reasoned name for the empty stream size
    long flags; // src: reasoned name for the packed stream state and reference count
};

// src: reasoned name for the stream ownership wrapper
class StreamPtr
{
public:
    explicit StreamPtr(Stream* stream) : stream(stream)
    {
        if (stream)
            stream->AddRef();
    }

private:
    Stream* stream;
};

namespace
{
// src: RTTI
class DevNull;
}

} // namespace BSResource

extern BSResource::DevNull* DAT_145c07ec8; // src: PC_PDB_2019 pinstanceS

// src: RTTI
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{};

// src: RTTI
template <class T, class Operation>
struct BSTSDMTraits
{
    typedef T Singleton;
    typedef Operation SingletonOperation;
};

// src: RTTI
template <class Traits>
struct BSTSingletonSDMBase : Traits, Traits::SingletonOperation
{
    BSTSingletonSDMBase()
    {
        DAT_145c07ec8 = static_cast<typename Traits::Singleton*>(this);
    }
};

// src: RTTI
template <class T>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>>
{};

namespace BSResource
{
namespace
{
// src: RTTI
class DevNull : public Location, public BSTSingletonSDM<DevNull>
{
public:
    DevNull();

private:
    // src: RTTI
    struct NullStream : Stream
    {
        explicit NullStream(long initialFlags) : Stream(initialFlags)
        {
            dispatchTable = &DAT_142e139a8;
        }

        static void* operator new(size_t size)
        {
            return MemoryManager::AllocateUnaligned(size);
        }
    };

    StreamPtr readStream; // src: reasoned name for the default null stream
    StreamPtr writeStream; // src: reasoned name for the writable null stream
};

// src: PC_PDB_2019 0x141b80270
DevNull::DevNull()
    : readStream((dispatchTable = &DAT_142e13a58, new NullStream(0))), writeStream(new NullStream(1))
{}
}
}
}   // namespace f4m_141b80270

// @f4 0x141b803d0
namespace f4m_141b803d0 {
extern "C" char DAT_142e13ac0[];

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

struct VtblStore {
    VtblStore(void* self) { *(void**)self = DAT_142e13ac0; }
};

class FUN_141b803d0;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern FUN_141b803d0* DAT_145c07ed8;
extern "C" char DAT_142e13ac0[];

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTEventSourceData : VtblStore {
    BSTEventSourceData(void* self) : VtblStore(self), notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class __declspec(novtable) FUN_141b803d0 : public BSTSingletonSDM<FUN_141b803d0, &DAT_145c07ed8>,
                                          public BSTEventSourceData {
public:
    FUN_141b803d0();

    virtual ~FUN_141b803d0();
};

FUN_141b803d0::FUN_141b803d0() : BSTEventSourceData(this)
{
}
}   // namespace f4m_141b803d0

// @f4 0x141b80460
namespace f4m_141b80460 {
struct RegisteredTable;

extern RegisteredTable* DAT_145c07ed0;
extern const void* DAT_143847680[];

// Publishes the instance as soon as it is constructed.
template <class T>
struct RegisteredInstance {
    RegisteredInstance() { DAT_145c07ed0 = static_cast<T*>(this); }
};

// The engine's spin lock, constructed out of line (both words zeroed).
struct SpinLock_FUN_141b10910 : BSSpinLock {
    SpinLock_FUN_141b10910();
};

struct RegisteredTable : RegisteredInstance<RegisteredTable> {
    uint32_t unk00;
    SpinLock_FUN_141b10910 lock;     // 0x04
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    const void* const* table;   // 0x28

    RegisteredTable();
};

RegisteredTable::RegisteredTable()
{
    unk1C = 0;
    unk20 = 0;
    table = DAT_143847680;
    unk24 = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0xC30) = 0;
}
}   // namespace f4m_141b80460

// @f4 0x141b80520
namespace f4m_141b80520 {
extern unsigned char DAT_142c5bb68[];
extern unsigned char DAT_142e13938[];
extern void* DAT_145c07ec0;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

struct FUN_141b80520 {
    void* vt;
    uint8_t flag;
    FUN_141b80520();
};

FUN_141b80520::FUN_141b80520()
{
    (&this->flag)[0] = 0;
    ((void**)this)[0] = (void*)DAT_142c5bb68;
    void* node = (uint8_t*)this + 0x10;
    if (node != nullptr)
        DAT_145c07ec0 = (uint8_t*)node - 0x10;
    else
        DAT_145c07ec0 = nullptr;
    void* array = (uint8_t*)this + 0x18;
    ((void**)this)[0] = (void*)DAT_142e13938;
    FUN_141b10fd0(array);
    FUN_141b10d00((uint8_t*)array + 0x10);
    *((uint64_t*)((uint8_t*)this + 0x30)) = 0;
}
}   // namespace f4m_141b80520

// @f4 0x141b80650
namespace f4m_141b80650 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b80650();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_NameFoundEventPtrArray::FUN_141b80650()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b80650

// @f4 0x141b806b0
namespace f4m_141b806b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141b806b0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141b806b0

// @f4 0x141b80780
namespace f4m_141b80780 {
struct TableEntry
{
    const void* key;
    void* value;
    TableEntry* chain;
};

struct InlineTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const TableEntry* chainEnd;
    TableEntry inlineEntries[128];
    TableEntry* entries;
};

void FUN_141b82ba0(TableEntry* entry, void** value);

void FUN_141b80780(InlineTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->chain)
            {
                FUN_141b82ba0(entry, &entry->value);
                entry->chain = nullptr;
            }
            ++entry;
        }
        table->capacity = table->freeCount = 0;
        table->entries = nullptr;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace f4m_141b80780

// @f4 0x141b80a40
namespace f4m_141b80a40 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145c07ed8;
extern void* DAT_142e13ac0[];
unsigned __int64 FUN_141b806b0(void*);

void FUN_141b80a40(Object* apThis)
{
	apThis->pVtable = DAT_142e13ac0;
	unsigned __int64 r0 = FUN_141b806b0(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145c07ed8 = 0;
}
}   // namespace f4m_141b80a40

// @f4 0x141b80a70
namespace f4m_141b80a70 {
extern "C" {
    void FUN_141b80780(void* param_rcx);
}

extern "C" uint64_t DAT_145c07ed0;

void FUN_141b80a70(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    FUN_141b80780(param_rcx_adj);
    DAT_145c07ed0 = 0;
}
}   // namespace f4m_141b80a70

// @f4 0x141b80ab0
namespace f4m_141b80ab0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e13858;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" uint64_t DAT_145c07eb8;

struct Cls_141b80ab0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[0x17];
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void FUN_141b80ab0(Cls_141b80ab0* self)
{
    void* node = self->unk20;
    self->vtable = &DAT_142e13858;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, cur, false);
    }
    node = self->unk28;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, cur, false);
    }
    node = self->unk30;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, cur, false);
    }
    DAT_145c07eb8 = 0;
    self->vtable = &DAT_142c5bb68;
    if (self->unk08 != 0) {
        reinterpret_cast<void(*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b80ab0

// @f4 0x141b80d10
namespace f4m_141b80d10 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern void* DAT_142e13828[];
void FUN_141b71640(unsigned __int64);

void FUN_141b80d10(Object* apThis)
{
	FUN_141b71640(apThis->u18);
	apThis->pVtable = DAT_142e13828;
}
}   // namespace f4m_141b80d10

// @f4 0x141b80db0
namespace f4m_141b80db0 {
extern "C" uint64_t FUN_141b41fe0(void* self);

extern "C" int FUN_141b80db0(void* self, void* a, void* b)
{
    int edi = 0;
    uint64_t rbx = FUN_141b41fe0(a);
    uint64_t rax = FUN_141b41fe0(b);
    if (rbx > rax) {
        return edi + 1;
    }
    uint64_t rbx2 = FUN_141b41fe0(b);
    uint64_t rax2 = FUN_141b41fe0(a);
    if (rbx2 > rax2) {
        edi = -1;
    }
    return edi;
}
}   // namespace f4m_141b80db0

// @f4 0x141b80e20
namespace f4m_141b80e20 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class AsyncStream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);
        virtual ErrorCode DoCreateAsyncStream(const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens an asynchronous stream on one location; a null path is invalid.
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateAsyncStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e20
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >;
    }
}
}   // namespace f4m_141b80e20

// @f4 0x141b80e70
namespace f4m_141b80e70 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens a stream on one location; a null path is invalid.
        template <class T>
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, T& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e70
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<Stream> >;
    }
}
}   // namespace f4m_141b80e70

// @f4 0x141b80f40
namespace f4m_141b80f40 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_141b80f40(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b80f40

// @f4 0x141b80f90
namespace f4m_141b80f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b80980(void*, int);

void* FUN_141b80f90(void* apArg1, int apArg2)
{
    FUN_141b80980(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b80f90

// @f4 0x141b80ff0
namespace f4m_141b80ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13ac0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c07ed8;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b806b0(void*, int);

void* FUN_141b80ff0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13ac0;
    FUN_141b806b0(&apArg1->m10, apArg2);
    DAT_145c07ed8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b80ff0
