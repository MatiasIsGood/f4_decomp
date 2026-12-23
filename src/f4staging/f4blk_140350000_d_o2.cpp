// src/f4staging/f4blk_140350000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14035d080
namespace f4m_14035d080 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// The NIF combiner's task queue; the queued count sits at +0xc0.  src: STRING "Queued %u NIFs for combination."
struct NifCombineQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool FUN_14035d080(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool NifCombineQueue::FUN_14035d080(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u NIFs for combination.", queuedCount);
    return true;
}
}   // namespace f4m_14035d080

// @f4 0x14035d0b0
namespace f4m_14035d0b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask
{
public:
    virtual ~IOTask();

    char pad08[0x34 - 0x08];
    volatile long iState;          // +34
};

class QueuedFile : public IOTask
{
public:
    bool QQueueing() const;
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);
};

extern "C" IOManager* DAT_145fff088;   // IOManager singleton

namespace BSResource
{
    enum ErrorCode { };

    template <class StorageType, class CArgs>
    class Entry
    {
    public:
        char pad00[0x0c];
        volatile unsigned int uiFlags;   // +0C, bits 28-30 hold the load state
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;

        ErrorCode Force(const HandleType& arHandle);
    };
}

class BGSCombinedCellGeometryDB
{
public:
    class ModelDB
    {
    public:
        struct DBTraits
        {
            struct StorageType;
        };
        class QueuedHandles;
    };
};

typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelEntryDB;
extern "C" ModelEntryDB* DAT_1458d08a8;   // EntryDB<ModelDB::DBTraits>::pinstanceS

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* GetData() { return (uiCapacityAndLocal & 0x80000000) ? reinterpret_cast<T*>(LocalData) : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiCapacityAndLocal;              // +00, top bit set: elements are stored locally
    union
    {
        T* pHeap;
        char LocalData[sizeof(T) * N];
    };                                            // +08
    unsigned int uiSize;
};

template <class DB, unsigned int N>
class BSQueuedResourceCollection : public QueuedFile
{
public:
    struct QueuedHandle
    {
        typename DB::HandleType Handle;
        void* pUnk08;
        void* pUnk10;
    };

    char pad38[0x78 - 0x38];
    unsigned int uiPending;                       // +78
    char pad7C[0x88 - 0x7C];
    BSTSmallArray<QueuedHandle, N> Handles;       // +88
};

class BGSCombinedCellGeometryDB::ModelDB::QueuedHandles : public BSQueuedResourceCollection<ModelEntryDB, 2>
{
protected:
    virtual void DoOnChildrenFinished();
};

// src: PC_PDB_2019 0x14035d0b0
void BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::DoOnChildrenFinished()
{
    const long iOldState = iState;
    if (!QQueueing() && (unsigned long)iOldState <= 1 && _InterlockedCompareExchange(&iState, 3, iOldState) == iOldState)
    {
        _mm_mfence();
        const unsigned int uiThreadID = GetCurrentThreadId();
        if (uiThreadID == DAT_145fff088->GetThreadID())
        {
            unsigned int uiRemaining = uiPending;
            const unsigned int uiCount = Handles.GetSize();
            for (unsigned int i = 0; uiRemaining && i < uiCount; ++i)
            {
                const ModelEntryDB::EntryType* pEntry = Handles[i].Handle.pEntry;
                if (pEntry)
                {
                    const unsigned int uiState = pEntry->uiFlags & 0x70000000;
                    if (uiState == 0x10000000 || uiState == 0x20000000)
                    {
                        DAT_1458d08a8->Force(Handles[i].Handle);
                        --uiRemaining;
                    }
                }
            }
            uiPending = 0;
        }
        if (uiPending == 0)
        {
            iState = 5;
            if (iOldState == 1)
                DAT_145fff088->RemoveTask(this);
        }
        else
        {
            iState = iOldState;
        }
    }
}
}   // namespace f4m_14035d0b0

// @f4 0x14035d1f0
namespace f4m_14035d1f0 {
// Does nothing (an empty override or callback).
void FUN_14035d1f0()
{
}
}   // namespace f4m_14035d1f0

// @f4 0x14035d200
namespace f4m_14035d200 {
extern "C" void FUN_140364d90(void* self);
extern "C" void FUN_140364e60(void* self);

struct RefCounted_14035d200 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14035d200 {
    uint8_t unk00[8];
    uint8_t unk08[0x58];
    RefCounted_14035d200* ptr60;
    uint8_t unk68[0x30];
};

extern "C" void FUN_14035d200(Cls_14035d200* self)
{
    RefCounted_14035d200* p = self->ptr60;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14035d200*)>(p->vtable[1])(p);
        }
    }
    FUN_140364d90(reinterpret_cast<uint8_t*>(self) + 0x38);
    FUN_140364e60(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_14035d200

// @f4 0x14035d240
namespace f4m_14035d240 {
// Stand-in for the 0x28-byte block of the owner that has its own initialiser.
struct InnerBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
};

// Stand-in for the object being set up.
struct InitTarget
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    InnerBlock unk38;
    void* unk60;
};

extern uint32_t DAT_1436e7aac;
void FUN_1403626e0(InnerBlock* block);

// Clears the counters and the links and sets up the embedded block.
InitTarget* FUN_14035d240(InitTarget* self)
{
    self->unk18 = &DAT_1436e7aac;
    self->unk0C = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk28 = 0;
    FUN_1403626e0(&self->unk38);
    self->unk60 = 0;
    return self;
}
}   // namespace f4m_14035d240

// @f4 0x14035d2a0
namespace f4m_14035d2a0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void FUN_141b0f450(void* allocator, int32_t* state);
void FUN_141b0f2e0(void* allocator, void* block, int flags);
void FUN_140364d90(void* member);
void FUN_140364e60(void* member);

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_14035d2a0
{
    virtual ~NiRefObject_14035d2a0();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Data_14035d2a0
{
    uint64_t               unk00;
    uint8_t                list08[0x30]; // 0x08
    uint8_t                list38[0x28]; // 0x38
    NiRefObject_14035d2a0* object;       // 0x60
};

// src: reasoned
struct Holder_14035d2a0
{
    void FUN_14035d2a0();

    Data_14035d2a0* data; // 0x00
};

// Destroys the held data and returns its block to the allocator.
void Holder_14035d2a0::FUN_14035d2a0()
{
    Data_14035d2a0* d = data;
    if (d)
    {
        NiRefObject_14035d2a0* object = d->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        FUN_140364d90(d->list38);
        FUN_140364e60(d->list08);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, d, 0);
    }
}
}   // namespace f4m_14035d2a0

// @f4 0x14035d320
namespace f4m_14035d320 {
// Always true (a trivial override).
bool FUN_14035d320()
{
    return true;
}
}   // namespace f4m_14035d320

// @f4 0x14035d330
namespace f4m_14035d330 {
// src: PC_PDB_2019 0x14035d330
// BGSCombinedCellGeometryDB::CheckHandleForCell
// (Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp)
//
// Reports the state of a cell's combined-geometry handle. A handle with no usable
// entry is looked up again in the database cache by the cell's key; when the
// cache has the entry, the handle takes it and its state is reported instead.

class TESObjectCELL;

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE      = 0,
        ERROR_NOT_EXIST = 1,
        ERROR_BUSY      = 6
    };

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int file;   // 0x0
        unsigned int ext;    // 0x4
    };

    struct ID : FileID
    {
        // From a 64-bit key: the low half (without its low seven bits) is the
        // file id, the high half the directory id.
        explicit ID(unsigned __int64 auiKey)
            : FileID(static_cast<unsigned int>(auiKey) & 0xffffff80, 0), dir(static_cast<unsigned int>(auiKey >> 32))
        {
        }

        unsigned int dir;    // 0x8
    };

    struct EntryBase
    {
        enum
        {
            STATE_MASK    = 0x70000000,
            STATE_LOADED  = 0x30000000,
            STATE_READY   = 0x40000000,
            STATE_DROPPED = 0x50000000
        };

        unsigned char pad_00[0xc];
        unsigned int  uiCtrl;      // 0x0c
    };

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // The entry database, as far as this function uses it: the entry cache.
    template <class TTraits>
    class EntryDB
    {
    public:
        unsigned char pad_000[0x180];
        unsigned char kCache;   // 0x180 REntryCache<...>
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        // No entry, or a dropped one, reads as not existing; a loaded entry as
        // no error; anything else is still busy.
        ErrorCode QState() const
        {
            ErrorCode eState = ERROR_NOT_EXIST;
            if (pEntry)
            {
                unsigned int uiState = pEntry->uiCtrl & EntryBase::STATE_MASK;
                if (uiState != EntryBase::STATE_DROPPED)
                {
                    if (uiState == EntryBase::STATE_LOADED || uiState == EntryBase::STATE_READY)
                        eState = ERROR_NONE;
                    else
                        eState = ERROR_BUSY;
                }
            }
            return eState;
        }

        TEntry* pEntry;   // 0x0
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits;

    typedef BSResource::EntryDB<DBTraits>                                                   DB;
    typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>        DataEntry;
    typedef BSResource::RHandleType<DataEntry, DB>                                          Handle;

    struct CDXInfoKey
    {
        CDXInfoKey(const TESObjectCELL& arCell);

        unsigned __int64 uiKey;         // 0x0
        unsigned __int64 uiUnknown08;   // 0x8
    };

    BSResource::ErrorCode CheckHandleForCell(Handle& arHandle, const TESObjectCELL* apCell);
}

extern BGSCombinedCellGeometryDB::DB* DAT_1458e3f80;   // the database's instance pointer

// BSResource::REntryCache<...>::AcquireIfAvailOrBusy
BGSCombinedCellGeometryDB::DataEntry* FUN_140366fb0(void* apCache, const BSResource::ID* apID);
// BSResource::RHandleType<...>::operator=
BGSCombinedCellGeometryDB::Handle& FUN_140365c10(BGSCombinedCellGeometryDB::Handle* apThis, BGSCombinedCellGeometryDB::DataEntry* apEntry);

BSResource::ErrorCode BGSCombinedCellGeometryDB::CheckHandleForCell(Handle& arHandle, const TESObjectCELL* apCell)
{
    BSResource::ErrorCode eResult = arHandle.QState();
    if (eResult == BSResource::ERROR_NOT_EXIST)
    {
        CDXInfoKey cellKey(*apCell);
        BSResource::ID id(cellKey.uiKey);
        DataEntry* pEntry = FUN_140366fb0(&DAT_1458e3f80->kCache, &id);
        bool bFound = pEntry != 0;
        if (arHandle.pEntry == pEntry)
            FUN_140365c10(&arHandle, 0);
        FUN_140365c10(&arHandle, pEntry);
        if (bFound)
            eResult = arHandle.QState();
    }
    return eResult;
}
}   // namespace f4m_14035d330

// @f4 0x14035db90
namespace f4m_14035db90 {
extern unsigned __int64 DAT_1458e3f88;
void FUN_14035e370(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int);

void FUN_14035db90(unsigned int auiArg0, unsigned int auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	FUN_14035e370(DAT_1458e3f88, (unsigned int)auiArg0, (unsigned int)auiArg1, (unsigned int)auiArg2, auiArg3, (unsigned int)auiArg4);
}
}   // namespace f4m_14035db90

// @f4 0x14035dbc0
namespace f4m_14035dbc0 {
extern void* DAT_1458d08a8;
extern void* DAT_1458e3f80;

void FUN_14036a780(void*, uint32_t);
void FUN_14036a830(void*, uint32_t);

void FUN_14035dbc0(uint8_t value)
{
    if (DAT_1458e3f80 != 0) {
        FUN_14036a780(DAT_1458e3f80, value);
    }
    if (DAT_1458d08a8 != 0) {
        FUN_14036a830(DAT_1458d08a8, value);
    }
}
}   // namespace f4m_14035dbc0

// @f4 0x14035dc10
namespace f4m_14035dc10 {
struct CombinedCellGeometryIndex;

struct GeometryEntryCursor
{
    uint64_t* index;
};

extern CombinedCellGeometryIndex DAT_145975e30;
extern CombinedCellGeometryIndex* DAT_1458e3f88;

CombinedCellGeometryIndex* FUN_140363cb0(CombinedCellGeometryIndex* storage);
void FUN_140361f20(const char* cellNames, const GeometryEntryCursor& cursor);

void FUN_14035dc10(const char* cellNames, uint64_t firstIndex)
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = FUN_140363cb0(&DAT_145975e30);

    uint64_t index = firstIndex;
    GeometryEntryCursor cursor = { &index };
    FUN_140361f20(cellNames, cursor);
}
}   // namespace f4m_14035dc10

// @f4 0x14035dcd0
namespace f4m_14035dcd0 {
// Initialises the geometry databases' single instances and points the
// model database at the resource root location.

extern void *FUN_141b7d160(void **locationOut, bool useOverride);
extern void *FUN_140362c70(void *buffer);
extern void *FUN_140362ce0(void *buffer);
extern void *FUN_140363cb0(void *buffer);
extern void *FUN_140364710(void *buffer);

extern void *DAT_1458d08a8;      // model database instance
extern void *DAT_1458e3f80;      // resource index list instance
extern void *DAT_1458e3f88;      // cell data extractor instance
extern void *DAT_1458e3f90;      // unpacker instance
extern unsigned char DAT_1458e3fa0[];  // model database static buffer
extern unsigned char DAT_1459747a0[];  // resource index list static buffer
extern unsigned char DAT_145975e30[];  // cell data extractor static buffer
extern unsigned char DAT_145975e70[];  // unpacker static buffer

// Entry database of the combined cell geometry model; only the root
// location belongs to this function.  // src: PDB 1.10.155
struct CombinedCellGeometryModelDB {
  unsigned char unk000[0x100];
  void *pRootLocation;
};

void FUN_14035dcd0(void) {
  void *pRoot;  // filled in by GetLocationRoot

  FUN_141b7d160(&pRoot, false);

  CombinedCellGeometryModelDB *pModelDB =
      (CombinedCellGeometryModelDB *)DAT_1458d08a8;
  if (!pModelDB) {
    pModelDB = (CombinedCellGeometryModelDB *)FUN_140362ce0(DAT_1458e3fa0);
    DAT_1458d08a8 = pModelDB;
  }
  pModelDB->pRootLocation = pRoot;

  if (!DAT_1458e3f80)
    DAT_1458e3f80 = FUN_140362c70(DAT_1459747a0);
  if (!DAT_1458e3f88)
    DAT_1458e3f88 = FUN_140363cb0(DAT_145975e30);
  if (!DAT_1458e3f90)
    DAT_1458e3f90 = FUN_140364710(DAT_145975e70);
}
}   // namespace f4m_14035dcd0

// @f4 0x14035dd70
namespace f4m_14035dd70 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14035dd70_7a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14035dd70_4b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14035dd70_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_140365a70(uint64_t);

extern uint64_t DAT_1458e3f90;
extern uint64_t DAT_1458d08a8;
extern uint64_t DAT_1458e3f80;
extern uint64_t DAT_1458e3f38;

void FUN_14035dd70()
{
    const uint64_t value61 = DAT_1458e3f90;
    if (!(value61 == 0)) {
        FUN_140365a70(value61);
        DAT_1458e3f90 = static_cast<uint64_t>(0);
    }
    const uint64_t value321 = DAT_1458d08a8;
    if (!(value321 == 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321);
        reinterpret_cast<DispatchInterface14035dd70_31*>(value321)->Invoke(0);
        DAT_1458d08a8 = static_cast<uint64_t>(0);
    }
    const uint64_t value581 = DAT_1458e3f80;
    if (!(value581 == 0)) {
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value581);
        reinterpret_cast<DispatchInterface14035dd70_4b*>(value581)->Invoke(0);
        DAT_1458e3f80 = static_cast<uint64_t>(0);
    }
    const uint64_t value841 = DAT_1458e3f38;
    if (!(value841 == 0)) {
        DAT_1458e3f38 = static_cast<uint64_t>(0);
        const uint32_t atomicValue1031 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value));
        if (!(atomicValue1031 != 0)) {
            const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(value841);
            reinterpret_cast<DispatchInterface14035dd70_7a*>(value841)->Invoke(1);
        }
    }
}
}   // namespace f4m_14035dd70

// @f4 0x14035de00
namespace f4m_14035de00 {
// Does nothing (an empty override or callback).
void FUN_14035de00()
{
}
}   // namespace f4m_14035de00

// @f4 0x14035de10
namespace f4m_14035de10 {
struct Localm28;
class Object;

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52(unsigned int);
};

extern char DAT_146723180[];
void FUN_141ba3be0(unsigned __int64, void*);
void FUN_141b97a60(unsigned __int64, void*);

void FUN_14035de10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	FUN_141ba3be0(auiArg2, &kLocalm28);
	apThis->V52(0);
	FUN_141b97a60(auiArg1, DAT_146723180);
}
}   // namespace f4m_14035de10
