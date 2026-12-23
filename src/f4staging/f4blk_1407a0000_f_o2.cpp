// src/f4staging/f4blk_1407a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1407af040
namespace f4m_1407af040 {
struct HashKey_1407af040
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407af040** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407af040* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407af040** FUN_1407af040(HashTable* table, const HashKey_1407af040* key, HashKey_1407af040* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407af040** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407af040** slot = &table->entries[index];
        HashKey_1407af040* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1407af040

// @f4 0x1407af220
namespace f4m_1407af220 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* FUN_1407af220(uint64_t key);
};

HashEntry* HashTable2048::FUN_1407af220(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x144a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x14498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace f4m_1407af220

// @f4 0x1407af330
namespace f4m_1407af330 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1407af330 {
    volatile long raw;
};

bool FUN_1407af330(LockVal_1407af330* lockVal, uint32_t* spinCount) {
    LockVal_1407af330 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1407af330 expected;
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
}   // namespace f4m_1407af330

// @f4 0x1407af420
namespace f4m_1407af420 {
struct StreamRequest;

// Streamer: storage layout of the streamer object; only the lowest scheduled
// request is referenced here.
struct Streamer {
    unsigned char pad[0x14490];
    StreamRequest* pLowest;  // src: PDB 1.10.155
};

StreamRequest* FUN_1407a9d20(StreamRequest* apReq);
void FUN_1407ae0d0(StreamRequest* apReq);

// BSResource::Streamer::UnscheduleRequest  src: PDB 1.10.155
// Drops a request from the scheduler, re-pointing the lowest entry to the
// next node when the removed one was it, then removes it from the tree.
void FUN_1407af420(Streamer* this_, StreamRequest* apReq)
{
    if (apReq == this_->pLowest)
        this_->pLowest = FUN_1407a9d20(apReq);
    FUN_1407ae0d0(apReq);
}
}   // namespace f4m_1407af420

// @f4 0x1407af490
namespace f4m_1407af490 {
// src: RTTI ?$EntryDB@UDBTraits@BGSBtoDB@@@BSResource, virtual function slot 5.
int FUN_1407af490() {
    return 0;
}
}   // namespace f4m_1407af490

// @f4 0x1407af4a0
namespace f4m_1407af4a0 {
struct RefOwner;

bool FUN_141b6e600(void* ref, bool flag, uint32_t type, void* owner);
void FUN_1407ac940(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int FUN_1407af4a0(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!FUN_141b6e600(ref, flag, type, owner))
        {
            FUN_1407ac940(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1407af4a0

// @f4 0x1407af6e0
namespace f4m_1407af6e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct WaypointList {
    void FUN_1407b3af0();
};

struct WaypointMap {
    void FUN_1407b3bb0();
};

struct PatrolData {
    __forceinline ~PatrolData() {
        map.FUN_1407b3bb0();
        list.FUN_1407b3af0();
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    static void operator delete(void* memory) { GetMemoryManager()->Deallocate(memory, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unk14[0xc];
    WaypointList list;
    uint8_t unk21[0x2f];
    WaypointMap map;
};

struct PatrolHolder {
    void FUN_1407af6e0();

    PatrolData* data;
};

// Destroys the patrol data and clears the pointer.
void PatrolHolder::FUN_1407af6e0() {
    PatrolData* current = data;
    if (current) {
        delete current;
    }
    data = 0;
}
}   // namespace f4m_1407af6e0

// @f4 0x1407af790
namespace f4m_1407af790 {
// Always true (a trivial override).
bool FUN_1407af790()
{
    return true;
}
}   // namespace f4m_1407af790

// @f4 0x1407af7a0
namespace f4m_1407af7a0 {
extern "C" void FUN_141b7d160(void* self, int32_t value);
extern "C" void* FUN_1407b31a0(void* self);
extern "C" void FUN_141b7d350(uint32_t value, void* ptr);

extern "C" void* DAT_145a1cc18;
extern "C" uint8_t DAT_145a1cc20;
extern "C" uint32_t DAT_145a1cc0c;

extern "C" void FUN_1407af7a0()
{
    uint64_t local;
    FUN_141b7d160(&local, 0);
    void* ptr = DAT_145a1cc18;
    if (ptr == nullptr) {
        ptr = FUN_1407b31a0(&DAT_145a1cc20);
        DAT_145a1cc18 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    FUN_141b7d350(DAT_145a1cc0c, DAT_145a1cc18);
}
}   // namespace f4m_1407af7a0

// @f4 0x1407af800
namespace f4m_1407af800 {
extern "C" void FUN_141b7d3d0(uint32_t a, void* b);
extern "C" void FUN_1407b2310(void* self, void* arg);
extern "C" uint32_t DAT_145a1cc0c;
extern "C" void* DAT_145a1cc18;

extern "C" void FUN_1407af800()
{
    uint64_t local;
    FUN_141b7d3d0(DAT_145a1cc0c, &local);
    uint8_t* base = static_cast<uint8_t*>(DAT_145a1cc18) + 0x100;
    uint64_t slot = reinterpret_cast<uint64_t>(base);
    uint8_t* rdi = base + 0x22600;
    uint64_t count = 0x80;
    do {
        FUN_1407b2310(rdi, &slot);
        --count;
    } while (count != 0);
    void* rcx = DAT_145a1cc18;
    if (rcx != nullptr) {
        void** vtbl = *static_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rcx, 0);
        DAT_145a1cc18 = nullptr;
    }
}
}   // namespace f4m_1407af800

// @f4 0x1407af880
namespace f4m_1407af880 {
// BGSBttDB::Request, 0x1407af880 (408 bytes).
// Stand-ins for the BSResource types of BGSDistantTreeBlock.cpp (none of them is in include/ yet).

class BGSTerrainNode;
class BGSTerrainManager;
class BGSDistantTreeBlock;

enum ErrorCode
{
    EC_SUCCESS = 0,
    EC_NOTFOUND = 1,
    EC_BUSY = 6
};

// BSResource::ID
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock*, ...>>: one entry pointer
struct TreeBlockHandle
{
    BGSDistantTreeBlock* pEntry;
};

// BGSBttDB::DBTraits::ArgsType
struct TreeBlockArgs
{
    BGSTerrainNode* pNode;
    int iLevel;
};

// BSResource::REntryCache<EntryCacheTraits<BGSDistantTreeBlock*, ...>>: only its address is used
struct TreeBlockEntryCache
{
    void* unk00;
};

// src: PC_PDB_2019 (EntryDBBase<EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>>: 0x80 bytes after
// the IEntryDB part of EntryDB). Q14: the entry cache is a member of EntryDB right after this part; it is named here
// so that Request reaches it from its own this pointer.
class TreeBlockEntryDBBase
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    TreeBlockEntryCache Cache;

    __forceinline ErrorCode Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs);
};

// src: PC_PDB_2019 (EntryDB<BGSBttDB::DBTraits>: the IEntryDB base part, 0x100 bytes, layout not read yet; then
// the EntryDBBase part at +0x100)
class TreeBlockEntryDB
{
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    unsigned __int64 unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    TreeBlockEntryDBBase Base;
};

extern void (*DAT_1436d8c38)();
BSResourceID* FUN_141b6f0e0(BSResourceID* pID, const char* apPath);
void FUN_1407cad10(char* apName, unsigned int auiSize, const char* apEditorID, short asCellX, short asCellY, int aiLevel);
BGSDistantTreeBlock* FUN_1407b4640(TreeBlockEntryCache* pCache, const BSResourceID* pID);
BGSDistantTreeBlock* FUN_1407b1b50(TreeBlockEntryCache* pCache, const BSResourceID* pID, const void* apFunctor);
void FUN_141b71700(void** apReader);
bool FUN_141b72000(void* pCursor, const BSResourceID* pID);
void FUN_141b715e0(void* pCursor);
void FUN_1407b4020(TreeBlockHandle* pHandle, BGSDistantTreeBlock* pEntry);
ErrorCode FUN_141b6d750(TreeBlockEntryDBBase* pBase, BGSDistantTreeBlock* pEntry, int* pAction, unsigned int auiFlags);
ErrorCode FUN_1407b69a0(TreeBlockEntryDBBase* pBase, const char* apName, BGSDistantTreeBlock* pEntry, unsigned int auiFlags, const TreeBlockArgs* pArgs);

// The body of EntryDBBase::Request, inlined into BGSBttDB::Request below.
__forceinline ErrorCode TreeBlockEntryDBBase::Request(TreeBlockHandle& arResult, BSResourceID* pID, const char* apPath, TreeBlockArgs& arArgs)
{
    ErrorCode e = EC_NOTFOUND;
    BGSDistantTreeBlock* pEntry = FUN_1407b4640(&Cache, pID);
    if (pEntry == nullptr)
    {
        // BSTSmartPointer<SDirectory2::Cursor> (pointer-sized); its destructor is the ReleaseReader call below
        void* pReader;
        FUN_141b71700(&pReader);
        if (FUN_141b72000(pReader, pID))
        {
            // the retrieve lambda captures the reader smart pointer by reference: the closure is that one pointer
            void* Retrieve = &pReader;
            pEntry = FUN_1407b1b50(&Cache, pID, &Retrieve);
        }
        FUN_141b715e0(pReader);
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
            FUN_1407b4020(&arResult, nullptr);

        int iAction = 0;
        e = FUN_141b6d750(this, pEntry, &iAction, 0);
        FUN_1407b4020(&arResult, pEntry);
        if (iAction == 1)
            e = FUN_1407b69a0(this, apPath, pEntry, 0, &arArgs);

        if (e == EC_BUSY)
            DAT_1436d8c38();
    }
    return e;
}

// src: PC_PDB_2019 (class BGSTerrainManager: constructed with the TESWorldSpace*)
class BGSTerrainManager
{
public:
    void* unk00;
    TESForm* pWorld;
};

// src: PC_PDB_2019 (class BGSTerrainNode, 80 bytes; the five handles are BSResource::RHandleType<...> objects,
// each one entry pointer: BGSTerrainChunk, BGSDistantObjectBlock, BGSDistantTreeBlock, BGSTerrainChunk, BGSDistantObjectBlock)
class BGSTerrainNode
{
public:
    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

extern TreeBlockEntryDB* DAT_145a1cc18;

namespace BGSBttDB
{
// src: PC_PDB_2019 0x1407af880
ErrorCode Request(TreeBlockHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY)
{
    char name[0x104];
    FUN_1407cad10(name, 0x104, apNode->pManager->pWorld->GetFormEditorID(), asCellX, asCellY, aiLevel);

    TreeBlockArgs kArgs;
    kArgs.pNode = apNode;
    kArgs.iLevel = aiLevel;

    TreeBlockEntryDB* pDB = DAT_145a1cc18;

    BSResourceID kID;
    BSResourceID* pID = FUN_141b6f0e0(&kID, name + 5);

    ErrorCode ec = pDB->Base.Request(arResult, pID, name + 5, kArgs);
    if (ec != EC_SUCCESS && ec != EC_BUSY)
        FUN_1407b4020(&arResult, nullptr);
    return ec;
}
}
}   // namespace f4m_1407af880

// @f4 0x1407afa20
namespace f4m_1407afa20 {
// addr: 0x1407afa20
// src: public symbol names and reasoned layout

extern const unsigned char DAT_143749114[];
extern const unsigned char DAT_143749118[];
extern uint32_t DAT_145a1cbd0;
extern void FUN_141b10fd0(void* p);
extern void FUN_141b10d00(void* p);

struct Table_1407afa20 {
    uint8_t head[0xc];
    uint8_t a[8];
    uint32_t b;
    const void* alloc;
    uint8_t mid[8];
    uint8_t c[8];
    Table_1407afa20(const void* p) {
        alloc = p;
        *(uint64_t*)a = 0;
        b = 0;
        *(uint64_t*)c = 0;
    }
};

struct Alloc_1407afa20 {
    BSTArrayHeapAllocator a;
    Alloc_1407afa20() { FUN_141b10fd0(this); }
};

struct Base_1407afa20 {
    BSTArrayBase a;
    Base_1407afa20() { FUN_141b10d00(this); }
};

struct TreeBlock_1407afa20 {
    Alloc_1407afa20 allocator;
    Base_1407afa20 base;
    uint8_t pad14[4];
    Table_1407afa20 t1;
    Table_1407afa20 t2;
    void* f78;
    uint16_t f80;
    uint8_t f82;
    TreeBlock_1407afa20(void* node, uint32_t level);
};

TreeBlock_1407afa20::TreeBlock_1407afa20(void* node, uint32_t level)
    : t1(DAT_143749114), t2(DAT_143749118) {
    f78 = node;
    f80 = 0;
    f82 = 1;
    DAT_145a1cbd0 = level;
}
}   // namespace f4m_1407afa20

// @f4 0x1407afab0
namespace f4m_1407afab0 {
extern "C" void FUN_1407b3bb0(void* self);
extern "C" void FUN_1407b3af0(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);

extern "C" void FUN_1407afab0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1407b3bb0(p + 0x50);
    FUN_1407b3af0(p + 0x20);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(p));
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
    }
    FUN_141b10fc0(p + 0x10);
    FUN_141b11250(p);
}
}   // namespace f4m_1407afab0

// @f4 0x1407afe10
namespace f4m_1407afe10 {
// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BGSDistantTreeBlock
{
public:
    struct TreeType
    {
        char data[0x28];
    };

    static void AddType(const TreeType& type);

private:
    static void AllocateStaticDataForTreeType(TreeType& type);
};

// The registered tree types.
extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> DAT_145a1cbf0;

// src: PC_PDB_2019 0x1407afe10
void BGSDistantTreeBlock::AddType(const TreeType& type)
{
    uint32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x53;
    DAT_145a1cbf0.Add(type);
    AllocateStaticDataForTreeType(DAT_145a1cbf0[DAT_145a1cbf0.size - 1]);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1407afe10
