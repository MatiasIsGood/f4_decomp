// src/f4staging/f4blk_141b70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141b76010
namespace f4m_141b76010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSThreadEvent {
    struct ThreadEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UThreadEvent@BSThreadEvent@@@@)
template <>
class BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSThreadEvent::ThreadEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSThreadEvent::ThreadEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSThreadEvent::ThreadEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76010

// @f4 0x141b76060
namespace f4m_141b76060 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class AsyncReaderStream;
    }
}

void FUN_141b75460(BSResource::Archive2::AsyncReaderStream* object);  // BSResource::Archive2::AsyncReaderStream's destructor

// src: RTTI (slot 0 of BSResource::Archive2::AsyncReaderStream's vtable, .?AVAsyncReaderStream@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::AsyncReaderStream* object, unsigned int flags)
{
    FUN_141b75460(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76060

// @f4 0x141b760c0
namespace f4m_141b760c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (.?AVAsyncStream@BSResource@@)
namespace BSResource {
    class AsyncStream : public BSResource::StreamBase {
    public:
        virtual ~AsyncStream() {}
    };
}

// src: RTTI (slot 0 of BSResource::AsyncStream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::AsyncStream* object, unsigned int flags)
{
    object->BSResource::AsyncStream::~AsyncStream();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b760c0

// @f4 0x141b76110
namespace f4m_141b76110 {
struct Object;

struct Object
{
    uint8_t pad0[0x156];
    unsigned short m156; // +0x156
    uint8_t pad158[0x8];
    unsigned char m160; // +0x160
    uint8_t pad161[0x7];
    unsigned char m168; // +0x168
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

Object* FUN_141b76110(Object* apArg1, int apArg2)
{
    if (apArg1->m156 == 0)
    {
        FUN_141b41e60(&apArg1->m160);
    }
    FUN_141b41e60(&apArg1->m168);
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
}   // namespace f4m_141b76110

// @f4 0x141b76190
namespace f4m_141b76190 {
struct Object;

struct Object
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

Object* FUN_141b76190(Object* apArg1, int apArg2)
{
    if (apArg1->me == 0)
    {
        FUN_141b41e60(&apArg1->m18);
    }
    FUN_141b41e60(&apArg1->m20);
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
}   // namespace f4m_141b76190

// @f4 0x141b76200
namespace f4m_141b76200 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class Index;
    }
}

void FUN_141b75600(BSResource::Archive2::Index* object);  // BSResource::Archive2::Index's destructor

// src: RTTI (slot 0 of BSResource::Archive2::Index's vtable, .?AVIndex@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::Index* object, unsigned int flags)
{
    FUN_141b75600(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76200

// @f4 0x141b76260
namespace f4m_141b76260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141b76260(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141b76260

// @f4 0x141b762c0
namespace f4m_141b762c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b756f0(void*, int);

void* FUN_141b762c0(void* apArg1, int apArg2)
{
    FUN_141b756f0(apArg1, apArg2);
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
}   // namespace f4m_141b762c0

// @f4 0x141b76320
namespace f4m_141b76320 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b8cfb0(void* object);

namespace BSResource
{
	namespace Archive2
	{
		namespace Manager
		{
// src: RTTI (BSResource::Archive2::Manager::MemoryCacheLocation, vtable slot 0 is its scalar deleting destructor)
			class MemoryCacheLocation
			{
			public:
				virtual ~MemoryCacheLocation() { FUN_141b8cfb0(this); }

				void* FUN_141b76320(unsigned int flags);
			};

			void* MemoryCacheLocation::FUN_141b76320(unsigned int flags)
			{
				this->MemoryCacheLocation::~MemoryCacheLocation();
				if (flags & 1) {
					if (DAT_1438cce00 != 2)
						FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
					FUN_141b0f2e0(&DAT_1438cc980, this, false);
				}
				return this;
			}
		}
	}
}
}   // namespace f4m_141b76320

// @f4 0x141b76380
namespace f4m_141b76380 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class ReaderStream;
    }
}

void FUN_141b70490(BSResource::Archive2::ReaderStream* object);  // BSResource::Archive2::ReaderStream's destructor

// src: RTTI (slot 0 of BSResource::Archive2::ReaderStream's vtable, .?AVReaderStream@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::ReaderStream* object, unsigned int flags)
{
    FUN_141b70490(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76380

// @f4 0x141b763e0
namespace f4m_141b763e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b586a0(void*, int);

void* FUN_141b763e0(void* apArg1, int apArg2)
{
    FUN_141b586a0(apArg1, apArg2);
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
}   // namespace f4m_141b763e0

// @f4 0x141b76440
namespace f4m_141b76440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (.?AVStream@BSResource@@)
namespace BSResource {
    class Stream : public BSResource::StreamBase {
    public:
        virtual ~Stream() {}
    };
}

// src: RTTI (slot 0 of BSResource::Stream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Stream* object, unsigned int flags)
{
    object->BSResource::Stream::~Stream();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76440

// @f4 0x141b76490
namespace f4m_141b76490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (slot 0 of BSResource::StreamBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::StreamBase* object, unsigned int flags)
{
    object->BSResource::StreamBase::~StreamBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76490

// @f4 0x141b764e0
namespace f4m_141b764e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    namespace SDirectory2 {
        class ThreadCursor;
    }
}

void FUN_141b758f0(BSResource::SDirectory2::ThreadCursor* object);  // BSResource::SDirectory2::ThreadCursor's destructor

// src: RTTI (slot 0 of BSResource::SDirectory2::ThreadCursor's vtable, .?AVThreadCursor@SDirectory2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::SDirectory2::ThreadCursor* object, unsigned int flags)
{
    FUN_141b758f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b764e0

// @f4 0x141b76560
namespace f4m_141b76560 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(data)[index]) BSTEventSinkBSResource_ArchiveRegisteredEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b76560

// @f4 0x141b765c0
namespace f4m_141b765c0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_ClearRegistryEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::Add(BSTEventSinkBSResource_Archive2_ClearRegistryEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_ClearRegistryEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b765c0

// @f4 0x141b76620
namespace f4m_141b76620 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_RegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::Add(BSTEventSinkBSResource_Archive2_RegisteredEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_RegisteredEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b76620

// @f4 0x141b76680
namespace f4m_141b76680 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_StreamOpenedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::Add(BSTEventSinkBSResource_Archive2_StreamOpenedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_StreamOpenedEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b76680

// @f4 0x141b766e0
namespace f4m_141b766e0 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSResource_SDirectory2_Cursor* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSResource_SDirectory2_CursorPtrArray::Add(BSResource_SDirectory2_Cursor* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSResource_SDirectory2_Cursor*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSResource_SDirectory2_Cursor**>(data)[index]) BSResource_SDirectory2_Cursor*(item);
    }
    return index;
}
}   // namespace f4m_141b766e0

// @f4 0x141b76740
namespace f4m_141b76740 {
// src: PDB 1.10.155
struct BSStringPoolEntry;

struct BSFixedStringData {
    BSStringPoolEntry* pData;
};

struct ResourceID {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

struct EntryHeader {
    ResourceID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};

struct IndexEntry {
    EntryHeader Header;
    char Buffer[16];
    BSFixedStringData StringName;
};

struct ScrapHeap;
struct ObjectArena {
    ScrapHeap* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

extern "C" IndexEntry* FUN_141b7b660(ObjectArena* arena);
extern "C" void FUN_141b41d70(BSFixedStringData* dst, const BSFixedStringData* src);

// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::Add  // src: PDB 1.10.155
unsigned int FUN_141b76740(ObjectArena* arena, const IndexEntry* arElem)
{
    IndexEntry* p = FUN_141b7b660(arena);
    if (p != nullptr) {
        p->Header.NameID.uiFile = arElem->Header.NameID.uiFile;
        p->Header.NameID.uiExt = arElem->Header.NameID.uiExt;
        p->Header.NameID.uiDir = arElem->Header.NameID.uiDir;
        p->Header.DataFileIndex = arElem->Header.DataFileIndex;
        p->Header.ChunkCount = arElem->Header.ChunkCount;
        p->Header.ChunkOffsetOrType = arElem->Header.ChunkOffsetOrType;
        FUN_141b41d70(&p->StringName, &arElem->StringName);
        if (arElem->Header.ChunkOffsetOrType != 0) {
            char* outBuffer = p->Buffer;
            if (outBuffer != nullptr) {
                *(BSStringPoolEntry**)outBuffer = *(BSStringPoolEntry**)&arElem->Buffer[0];
                *(BSStringPoolEntry**)&outBuffer[8] = *(BSStringPoolEntry**)&arElem->Buffer[8];
            }
        } else {
            char* outBuffer = p->Buffer;
            if (outBuffer != nullptr) {
                *(BSStringPoolEntry**)outBuffer = *(BSStringPoolEntry**)&arElem->Buffer[0];
                FUN_141b41d70((BSFixedStringData*)&outBuffer[8], (const BSFixedStringData*)&arElem->Buffer[8]);
            }
        }
    }
    return arena->Size - 1;
}
}   // namespace f4m_141b76740

// @f4 0x141b767f0
namespace f4m_141b767f0 {
// src: PC_PDB_2019 0x141b767f0

namespace BSResource
{
    struct ID;

    class Stream;
    class AsyncStream;
}

// The refcount policy of the engine's smart pointer.  src: RTTI (template argument)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A pointer that keeps its target alive while it holds it.  src: PC_PDB_2019
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer const& operator=(BSTSmartPointer const& arspOther);
    T* operator->() const { return pPtr; }

    T* pPtr;                             // 0x00
};

namespace BSResource
{
    // The file part of an ID: the 64-bit name hash, as the archive stores it.
    struct FileID
    {
        unsigned int uiFile0;            // 0x00  low half of the name hash
        unsigned int uiFile1;            // 0x04  high half of the name hash

        unsigned __int64 GetFile() const { return ((unsigned __int64)uiFile1 << 32) | uiFile0; }
        void SetFile(unsigned __int64 auiFile)
        {
            uiFile0 = (unsigned int)auiFile;
            uiFile1 = (unsigned int)(auiFile >> 32);
        }
    };

    // A resource name: the hash plus the directory the name lives in.
    struct ID : FileID
    {
        unsigned int uiDir;              // 0x08
    };
}

// The empty-table sentinel a fresh scatter table points at.
extern uint32_t DAT_143845978[];

// The table's key accessor, taken straight from the traits argument.
template <class T, class TAccess>
struct BSTSmallIndexScatterTableTraits
{
    typedef T Type;
};

// Shared allocation helpers of the index scatter tables.  src: PC_PDB_2019
struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int aCount);
};

// An open-addressed table of indices, keyed by the name IDs of its owner.
template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::Type ItemType;

    // Inserts one index, resizing the table when it is full.
    void Insert(unsigned int aIndex, ItemType const& arItem)
    {
        if (pData == DAT_143845978)
        {
            pData = BSTSmallIndexScatterTableUtil::NewTable(2);
            uiFreeCount = 2;
        }
        else if (BaseInsert(aIndex, arItem))
        {
            return;
        }
        else
        {
            Resize(arItem);
        }

        BaseInsert(aIndex, arItem);
    }

private:
    bool BaseInsert(unsigned int aIndex, ItemType const& arItem);
    void Resize(ItemType const& arItem);

public:
    uint8_t pad00[8];                    // 0x00
    unsigned int* pData;                 // 0x08
    unsigned int uiMask;                 // 0x10  (unused here: the table builds it)
    unsigned int uiCapacity;             // 0x14
    unsigned int uiFreeCount;            // 0x18
    unsigned int uiCursor;               // 0x1c
};

namespace BSResource
{
    // The base stream the archive index keeps open for each data file.
    class Stream
    {
    public:
        virtual void Unused00();
        virtual void Unused01();
        virtual void Unused02();
        virtual void Unused03();
        virtual void Unused04();
        virtual void Unused05();
        virtual void Unused06();
        virtual void Unused07();
        virtual void Unused08();
        virtual void Unused09();
        virtual void Unused10();
        virtual void Unused11();
        virtual void Unused12();
        virtual void Unused13();
        virtual void Unused14();
        virtual void Unused15();
        virtual void DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspAsync);
    };

    class AsyncStream;
}

namespace BSResource
{
    namespace Archive2
    {
        // One archive's file index: the open data files, their names and the
        // index scatter table that maps a name ID to its data file.
        class Index
        {
        public:
            // Pulls the name hash out of an element of the ID array.
            struct NameIDAccess
            {
            };

            void AddDataFile(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> const& arspStream,
                             ID const& aNameID,
                             unsigned int aDataFileIndex);

            uint8_t pad00[0x10];             // 0x00  the two event-sink bases
            BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;  // 0x10
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];                   // 0x30
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];         // 0x830
            ID DataFileNameIDA[256];                                                                  // 0x1030
            unsigned int DataFileCount;                                                               // 0x1c30
        };

        void Index::AddDataFile(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> const& arspStream,
                                ID const& aNameID,
                                unsigned int aDataFileIndex)
        {
            DataFileA[aDataFileIndex] = arspStream;
            arspStream->DoCreateAsync(AsyncDataFileA[aDataFileIndex]);

            if (aDataFileIndex == DataFileCount)
            {
                ID* pNameID = &DataFileNameIDA[aDataFileIndex];
                pNameID->uiDir = aNameID.uiDir;
                pNameID->SetFile(aNameID.GetFile());
                NameTable.Insert(aDataFileIndex, DataFileNameIDA);
                ++DataFileCount;
            }
        }
    }
}
}   // namespace f4m_141b767f0

// @f4 0x141b76d90
namespace f4m_141b76d90 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace f4m_141b76d90

// @f4 0x141b76dd0
namespace f4m_141b76dd0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
}
}   // namespace f4m_141b76dd0

// @f4 0x141b76e10
namespace f4m_141b76e10 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
}
}   // namespace f4m_141b76e10

// @f4 0x141b76e50
namespace f4m_141b76e50 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
}
}   // namespace f4m_141b76e50

// @f4 0x141b76e90
namespace f4m_141b76e90 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_SDirectory2_CursorPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace f4m_141b76e90
