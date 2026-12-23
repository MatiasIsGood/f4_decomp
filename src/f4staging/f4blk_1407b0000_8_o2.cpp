// src/f4staging/f4blk_1407b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407b80f0
namespace f4m_1407b80f0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1407b5970(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1407b80f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1407b5970(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1407b80f0

// @f4 0x1407b8240
namespace f4m_1407b8240 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1407b8240
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1407b2a00(HashMap_1407b8240* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1407b6ab0(HashMap_1407b8240* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1407b8240(HashMap_1407b8240* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1407b2a00(map, map->entries, hash, key, value, &existed))
    {
        FUN_1407b6ab0(map);
    }
}
}   // namespace f4m_1407b8240

// @f4 0x1407b82d0
namespace f4m_1407b82d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1407b82d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1407b2b70(HashMap_1407b82d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1407b6bc0(HashMap_1407b82d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1407b82d0(HashMap_1407b82d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1407b2b70(map, map->entries, hash, key, value, &existed))
    {
        FUN_1407b6bc0(map);
    }
}
}   // namespace f4m_1407b82d0

// @f4 0x1407b8570
namespace f4m_1407b8570 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1407b8570 {
    volatile long raw;
};

bool FUN_1407b8570(LockVal_1407b8570* lockVal, uint32_t* spinCount) {
    LockVal_1407b8570 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1407b8570 expected;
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
}   // namespace f4m_1407b8570

// @f4 0x1407b8630
namespace f4m_1407b8630 {
struct Object;

struct Object
{
	char pad00[0x22490];
	unsigned __int64 u22490;
};

unsigned __int64 FUN_1407b2060(unsigned __int64);
void FUN_1407b6f50(unsigned __int64);

void FUN_1407b8630(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u22490)
	{
	unsigned __int64 r0 = FUN_1407b2060(auiArg1);
	apThis->u22490 = r0;
	}
	FUN_1407b6f50(auiArg1);
}
}   // namespace f4m_1407b8630

// @f4 0x1407b86a0
namespace f4m_1407b86a0 {
// ?$EntryDB@UDBTraits@BGSBttDB@@@BSResource, virtual function slot 5.
// src: RTTI

int FUN_1407b86a0()
{
    return 0;
}
}   // namespace f4m_1407b86a0

// @f4 0x1407b86b0
namespace f4m_1407b86b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1407b86b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407b86b0

// @f4 0x1407b86d0
namespace f4m_1407b86d0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1407b86d0(void **item);
};

bool HolderStub::FUN_1407b86d0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407b86d0

// @f4 0x1407b8710
namespace f4m_1407b8710 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1407b8710(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407b8710

// @f4 0x1407b8720
namespace f4m_1407b8720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407b8720(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407b8720

// @f4 0x1407b8770
namespace f4m_1407b8770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407b8770(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407b8770

// @f4 0x1407b87e0
namespace f4m_1407b87e0 {
// The named object a source is for: slot 58 (vtable offset 0x1D0) gives its file name.
class B87E0Named {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFileName();  // 58
};

// What the source points at: the named object at +0x08.
struct B87E0SourceData {
    void* unk00;          // 00
    B87E0Named* named;    // 08
};

// The source.
struct B87E0Source {
    B87E0SourceData* data;  // 00
};

// A pair of streams opened for a source: the source, two indices and the two streams.
struct B87E0Streams {
    B87E0Source* source;   // 00
    int32_t index1;        // 08
    int32_t index2;        // 0C
    void* first;           // 10
    void* second;          // 18
};

void FUN_1407cab20(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the first path
void FUN_1407cab60(char* buffer, uint32_t size, const char* name, uint16_t index1, int16_t index2, uint32_t unk);  // the second path
void FUN_141c96040(const char* path, void** stream, bool read, void* unk1, uint32_t mode, uint32_t unk2, bool unk3,
                   bool unk4, bool unk5);  // opens a stream

// src: reasoned name (opens a source's two streams; the real name is not known yet).
// Records the source and indices, then opens the stream for each of the source's two paths.
B87E0Streams* FUN_1407b87e0(B87E0Streams* streams, B87E0Source* source, uint32_t unk, int16_t index1, int16_t index2)
{
    streams->source = source;
    streams->index1 = index1;
    streams->index2 = index2;
    streams->first = NULL;
    streams->second = NULL;
    B87E0Named* named = source->data->named;
    char path[0x104];
    FUN_1407cab20(path, sizeof(path), named->GetFileName(), index1, index2, unk);
    FUN_141c96040(path, &streams->first, true, NULL, 3, 0, false, true, false);
    FUN_1407cab60(path, sizeof(path), named->GetFileName(), index1, index2, unk);
    FUN_141c96040(path, &streams->second, true, NULL, 3, 0, false, false, false);
    return streams;
}
}   // namespace f4m_1407b87e0

// @f4 0x1407b8950
namespace f4m_1407b8950 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
};

void FUN_1407ab2b0(void*, void*);

Object* FUN_1407b8950(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	FUN_1407ab2b0(&apThis->k10, &apArg1->k10);
	FUN_1407ab2b0(&apThis->k18, &apArg1->k18);
	return apThis;
}
}   // namespace f4m_1407b8950

// @f4 0x1407b89a0
namespace f4m_1407b89a0 {
extern "C" void FUN_141c97460(void* self, bool flag);
extern "C" char DAT_145a40030;

extern "C" void FUN_1407b89a0(void* self)
{
    FUN_141c97460(reinterpret_cast<uint8_t*>(self) + 0x10, true);
    FUN_141c97460(reinterpret_cast<uint8_t*>(self) + 0x18, true);
    FUN_141c97460(&DAT_145a40030, true);
}
}   // namespace f4m_1407b89a0

// @f4 0x1407b89e0
namespace f4m_1407b89e0 {
// The module TLS index and the per-thread tag slot at .tls + 0x9c0.
extern unsigned DAT_1467347b4;                    // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // per-thread tag  // src: PDB 1.10.155

extern const unsigned char DAT_142c9bf88[];       // BSStream vftable
extern unsigned char DAT_1438cc980[];             // cbuffer
extern unsigned DAT_1438cce00;                    // uiinitFence
extern unsigned char DAT_145a40030[];             // NoiseTextureHandle  // src: PDB 1.10.155

// BSResourceNiBinaryStream::BSResourceNiBinaryStream  // src: PDB 1.10.155
void FUN_141b93840(void* stream, void* arpStream, bool a3, bool a4);
// NiStream::NiStream  // src: PDB 1.10.155
void FUN_141bb8f90(void* obj);
// BSTextureDB::WaitFor  // src: PDB 1.10.155
void FUN_141c97460(const void* handle, bool wait);
// BSStream::Load  // src: PDB 1.10.155
bool FUN_141cdfe20(void* stream, const char* name, void* source);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* buffer, void* fence);
// MemoryManager::Allocate  // src: PDB 1.10.155
void* FUN_141b0efd0(void* pool, unsigned size, unsigned align, bool clear);
// BGSTerrainChunk::BGSTerrainChunk  // src: PDB 1.10.155
void* FUN_1407b90e0(void* chunk, void* node, void* stream, int cellX, int cellY);
// BGSTerrainManager::SetNeedsImmediateUpdate  // src: PDB 1.10.155
void FUN_1407c1fe0(void* manager, const int* cellX, const int* cellY);
// BSTScatterTableBase::~BSTScatterTableBase  // src: PDB 1.10.155
void FUN_14054a150(void* map);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* pool, void* block, bool aligned);
// NiStream::~NiStream  // src: PDB 1.10.155
void FUN_141bb91c0(void* obj);
// BSResourceNiBinaryStream::~BSResourceNiBinaryStream  // src: PDB 1.10.155
void FUN_141b93a00(void* obj);

struct BGSTerrainNode;
struct BGSTerrainChunk;

namespace BSResource { struct Stream; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class U>
struct BSTSmartPointer
{
    T* pPtr;
};

// BGSBtrDB::DBTraits  // src: PC_PDB_2019 0x1407b89e0
struct BGSBtrDB
{
    struct DBTraits
    {
        // BGSBtrDB::DBTraits::ArgsType  // src: PDB 1.10.155
        struct ArgsType
        {
            BGSTerrainNode* pNode;   // 0x00
            int iCellX;              // 0x08
            int iCellY;              // 0x0C
            char Diffuse[8];         // 0x10
            char Normal[8];          // 0x18
        };                           // 0x20

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           const char* apNameText,
                           const ArgsType& arArgs,
                           BGSTerrainChunk*& arResult);
    };
};

// BGSTerrainNode  // src: PDB 1.10.155
struct BGSTerrainNode
{
    void* pManager;          // 0x00
    char pad[0x40];
    short sBaseCellX;        // 0x48
    short sBaseCellY;        // 0x4A
};

// BGSTerrainChunk  // src: PDB 1.10.155
struct BGSTerrainChunk
{
    BGSTerrainNode* pNode;   // 0x00
    char pad[0x18];
    bool bDoneLoading;       // 0x20
    char pad2[7];
};                           // 0x28

// NiStream with its BSStream base subobject  // src: PDB 1.10.155
struct StreamObject
{
    const unsigned char* vftable;  // 0x000
    char pad[0x6F0];
    void* pObjectRefMap;           // 0x6F8
    void* spNodeRefObject;         // 0x700
};                                 // 0x708

// BSResourceNiBinaryStream  // src: PDB 1.10.155
struct BinaryStreamObject
{
    char data[0x38];
};

// BSStreamObjectRefMap  // src: PDB 1.10.155
struct ObjectRefMap
{
    char pad[8];
    char mPol;
};

// Reference-counted stream node; the second vtable slot is DeleteThis.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // 0x08
};

// Saves the thread-local tag on entry; the caller restores it when done.
struct TagGuard
{
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x52; }
};

// BGSBtrDB::DBTraits::Create  // src: PC_PDB_2019 0x1407b89e0
void BGSBtrDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                                const char* apNameText,
                                const ArgsType& arArgs,
                                BGSTerrainChunk*& arResult)
{
    TagGuard guard;

    BinaryStreamObject nibinaryStream;
    StreamObject kstream;
    FUN_141b93840(&nibinaryStream, &arpStream, true, false);
    FUN_141bb8f90(&kstream);

    kstream.vftable = DAT_142c9bf88;
    kstream.spNodeRefObject = nullptr;
    kstream.pObjectRefMap = nullptr;

    FUN_141c97460(&arArgs.Diffuse, true);
    FUN_141c97460(&arArgs.Normal, true);
    FUN_141c97460(DAT_145a40030, true);

    if (FUN_141cdfe20(&kstream, apNameText, &nibinaryStream))
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
        BGSTerrainChunk* chunk = (BGSTerrainChunk*)mem;
        if (chunk != nullptr)
            chunk = (BGSTerrainChunk*)FUN_1407b90e0(chunk, arArgs.pNode, &kstream, arArgs.iCellX, arArgs.iCellY);
        arResult = chunk;

        BGSTerrainNode* node = chunk->pNode;
        chunk->bDoneLoading = true;

        int cellY = node->sBaseCellY;
        int cellX = node->sBaseCellX;
        FUN_1407c1fe0(node->pManager, &cellX, &cellY);
    }

    void* pObjectRefMap = kstream.pObjectRefMap;
    kstream.vftable = DAT_142c9bf88;
    if (pObjectRefMap != nullptr)
    {
        FUN_14054a150(&((ObjectRefMap*)pObjectRefMap)->mPol);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pObjectRefMap, false);
    }
    NiRefObject* refObject = (NiRefObject*)kstream.spNodeRefObject;
    kstream.pObjectRefMap = nullptr;
    if (refObject != nullptr && _InterlockedDecrement(&refObject->m_uiRefCount) == 0)
        refObject->DeleteThis();

    FUN_141bb91c0(&kstream);
    FUN_141b93a00(&nibinaryStream);

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_1407b89e0

// @f4 0x1407b8be0
namespace f4m_1407b8be0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1407b9370(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1407b8be0(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        FUN_1407b9370(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407b8be0

// @f4 0x1407b8c60
namespace f4m_1407b8c60 {
// Always reports success.
bool FUN_1407b8c60()
{
    return true;
}
}   // namespace f4m_1407b8c60

// @f4 0x1407b8c70
namespace f4m_1407b8c70 {
extern unsigned char DAT_145a40070[];
void FUN_14010b510(__int64, __int64);
void FUN_1407bb2b0(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

void FUN_1407b8c70(__int64 a0, int a1)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(a1));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        FUN_1407bb2b0((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
            v1029_in1 = (unsigned char)FUN_141b6e100((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 82688));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)9952);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                FUN_14010b510((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_1407b8c70

// @f4 0x1407b8d20
namespace f4m_1407b8d20 {
extern "C" void FUN_141b7d160(void* self, int32_t value);
extern "C" void* FUN_1407bc200(void* self);
extern "C" void FUN_141b7d350(uint32_t value, void* ptr);

extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_145a40080;
extern "C" uint32_t DAT_145a40044;

extern "C" void FUN_1407b8d20()
{
    uint64_t local;
    FUN_141b7d160(&local, 0);
    void* ptr = DAT_145a40070;
    if (ptr == nullptr) {
        ptr = FUN_1407bc200(&DAT_145a40080);
        DAT_145a40070 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    FUN_141b7d350(DAT_145a40044, DAT_145a40070);
}
}   // namespace f4m_1407b8d20

// @f4 0x1407b8d80
namespace f4m_1407b8d80 {
extern "C" void FUN_141b7d3d0(uint32_t a, void* b);
extern "C" void FUN_1407bb9d0(void* self, void* p);
extern "C" uint32_t DAT_145a40044;
extern "C" void* DAT_145a40070;

extern "C" void FUN_1407b8d80()
{
    uint8_t local[8];
    FUN_141b7d3d0(DAT_145a40044, local);
    void* obj = DAT_145a40070;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
    void* base = DAT_145a40070;
    uint64_t count = 0x80;
    void* cur = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(base) + 0x100);
    void* end = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(cur) + 0x13600);
    do {
        FUN_1407bb9d0(end, &cur);
        --count;
    } while (count != 0);
    void* p = DAT_145a40070;
    if (p != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(p, 0);
        DAT_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407b8d80

// @f4 0x1407b8f90
namespace f4m_1407b8f90 {
// src: PC_PDB_2019 0x1407b8f90

struct Context_1407b8f90;

struct VTableObject_1407b8f90
{
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unk18() = 0;
    virtual void unk19() = 0;
    virtual void unk1a() = 0;
    virtual void unk1b() = 0;
    virtual void unk1c() = 0;
    virtual void unk1d() = 0;
    virtual void unk1e() = 0;
    virtual void unk1f() = 0;
    virtual void unk20() = 0;
    virtual void unk21() = 0;
    virtual void unk22() = 0;
    virtual void unk23() = 0;
    virtual void unk24() = 0;
    virtual void unk25() = 0;
    virtual void unk26() = 0;
    virtual void unk27() = 0;
    virtual void unk28() = 0;
    virtual void unk29() = 0;
    virtual void unk2a() = 0;
    virtual void unk2b() = 0;
    virtual void unk2c() = 0;
    virtual void unk2d() = 0;
    virtual void unk2e() = 0;
    virtual void unk2f() = 0;
    virtual void unk30() = 0;
    virtual void unk31() = 0;
    virtual void unk32() = 0;
    virtual void unk33() = 0;
    virtual void unk34() = 0;
    virtual void unk35() = 0;
    virtual void unk36() = 0;
    virtual void unk37() = 0;
    virtual void unk38() = 0;
    virtual void unk39() = 0;
    virtual void* obtain() = 0;
};

struct Holder_1407b8f90
{
    void* unk00;                         
    VTableObject_1407b8f90* target;      
};

struct Request_1407b8f90
{
    Holder_1407b8f90* holder;            
};

struct Global_1407b8f90
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unka0;                      
    uint64_t unka8;                      
    uint64_t unkb0;                      
    uint64_t unkb8;                      
    uint64_t unkc0;                      
    uint64_t unkc8;                      
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
    void* table;                         
};

struct ParseState_1407b8f90
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    char buffer[0x104];                  
};

extern Global_1407b8f90* DAT_145a40070;

bool FUN_141b6d6f0();
int32_t FUN_1407b8e10(Context_1407b8f90* context, Request_1407b8f90* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
int32_t FUN_1407c0d30(Global_1407b8f90* global, Context_1407b8f90* context, uint32_t zero, int32_t code);
void FUN_1407caae0(char* buffer, uint32_t size, void* resource, uint16_t arg4, uint16_t arg5, uint32_t flags);
void* FUN_1407b87e0(void* output, Request_1407b8f90* request, uint32_t flags, uint16_t arg4, uint16_t arg5);
void* FUN_141b6f0e0(void* output, const char* text);
int32_t FUN_1407bdf90(void* table, const char* text, void* parsed, Context_1407b8f90* context, bool flag, void* value);
void FUN_1407bcc70(void* output);
void FUN_1407bcdb0(Context_1407b8f90* context, uint32_t zero);

struct BGSBtrDB
{
    static int32_t Demand(Context_1407b8f90* context, Request_1407b8f90* request,
                          uint32_t flags, uint16_t arg4, uint16_t arg5);
};

int32_t BGSBtrDB::Demand(Context_1407b8f90* context, Request_1407b8f90* request,
                        uint32_t flags, uint16_t arg4, uint16_t arg5)
{
    uint16_t a4 = arg4;
    uint32_t fl = flags;
    Request_1407b8f90* req = request;
    Context_1407b8f90* ctx = context;

    if (FUN_141b6d6f0())
    {
        int32_t code = FUN_1407b8e10(ctx, req, fl, a4, arg5);
        if (code == 6)
            return FUN_1407c0d30(DAT_145a40070, ctx, 0, code + 1);
        return code;
    }

    Holder_1407b8f90* holder = req->holder;
    VTableObject_1407b8f90* target = holder->target;
    void* resource = target->obtain();

    ParseState_1407b8f90 state;
    FUN_1407caae0(state.buffer, 0x104, resource, a4, arg5, fl);
    Global_1407b8f90* global = DAT_145a40070;
    void* parsed = FUN_1407b87e0(&state.unk10, req, fl, a4, arg5);
    void* key = FUN_141b6f0e0(&state, state.buffer + 5);
    int32_t result = FUN_1407bdf90(&global->table, state.buffer + 5, key, ctx, false, parsed);
    FUN_1407bcc70(&state.unk10);
    if (result != 0)
        FUN_1407bcdb0(ctx, 0);
    return result;
}
}   // namespace f4m_1407b8f90
