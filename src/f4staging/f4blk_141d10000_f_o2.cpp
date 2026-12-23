// src/f4staging/f4blk_141d10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141d1f020
namespace f4m_141d1f020 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f020
template <>
void TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1f020

// @f4 0x141d1f0e0
namespace f4m_141d1f0e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f0e0
template <>
void TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1f0e0

// @f4 0x141d1f1a0
namespace f4m_141d1f1a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f1a0
template <>
void TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1f1a0

// @f4 0x141d1f260
namespace f4m_141d1f260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d1f260(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d1f260

// @f4 0x141d1f3f0
namespace f4m_141d1f3f0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" void FUN_141b1b9b0(void* self, void* node);
extern "C" void* FUN_141b1bb40(void* self, void* node);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141d1f3f0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

struct Node_141d1f3f0 {
    uint8_t unk00[0x1a];
    uint16_t unk1a;
};

extern "C" void* FUN_141d1f3f0(Cls_141d1f3f0* self, Cls_141d1f3f0* other)
{
    void* rbx;
    if (other->unk10 != 0) {
        rbx = other->unk08;
        if (rbx != nullptr) {
            if (static_cast<Node_141d1f3f0*>(rbx)->unk1a != 0) {
                goto done;
            }
        }
        rbx = other->unk00;
    } else {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x2000, false, false);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        FUN_141b1b9b0(other, rbx);
    }
done:
    if (rbx != nullptr) {
        return FUN_141b1bb40(other, rbx);
    }
    return nullptr;
}
}   // namespace f4m_141d1f3f0

// @f4 0x141d1f490
namespace f4m_141d1f490 {
// A block of the arena's circular block list.  src: reasoned name
struct ArenaBlock {
    char pad00[0x08];
    ArenaBlock* next;   // +0x08
};

// The arena owning the block list.  src: reasoned name
struct Arena {
    ArenaBlock* head;   // +0x00
};

extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

void FUN_141b0f450(void* memory, void* state);
uint64_t FUN_141b1b910(ArenaBlock* block);
void FUN_141b1b950(Arena* arena, ArenaBlock* block);
bool FUN_141b1bc20(Arena* arena, ArenaBlock* block, uint64_t address);

// Releases the arena block holding the address.  src: reasoned name
bool FUN_141d1f490(void* unused, uint64_t address, Arena* arena)
{
    ArenaBlock* head = arena->head;
    if (head != NULL) {
        ArenaBlock* block = head;
        do {
            uint64_t base = FUN_141b1b910(block);
            if (address >= base && address < base + 0x2000) {
                if (FUN_141b1bc20(arena, block, address)) {
                    FUN_141b1b950(arena, block);

                    uint64_t start = FUN_141b1b910(block);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

                    DAT_1438cc980.Deallocate((void*)start, false);
                }
                return true;
            }

            block = block->next;
        } while (block != head);
        return false;
    }
    return false;
}
}   // namespace f4m_141d1f490

// @f4 0x141d1f630
namespace f4m_141d1f630 {
extern "C" {
    void* FUN_141d1e720(void* param_rcx);
}

struct FUN_141d1f630_Param {
    uint8_t unk00[0x40];
    void* ptr_40;
};

struct FUN_141d1f630_Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" FUN_141d1f630_Result* FUN_141d1f630(FUN_141d1f630_Param* param_rcx)
{
    void* ptr = param_rcx->ptr_40;
    FUN_141d1f630_Result* result = static_cast<FUN_141d1f630_Result*>(FUN_141d1e720(ptr));

    if (result != nullptr)
    {
        uint64_t zero = 0;
        result->unk00 = zero;
        result->unk08 = zero;
        result->unk10 = zero;
        result->unk18 = static_cast<uint32_t>(zero);
        result->unk20 = zero;
        result->unk28 = 0xFFFFFFFFU;
    }
    else
    {
        result = nullptr;
    }

    return result;
}
}   // namespace f4m_141d1f630

// @f4 0x141d1f670
namespace f4m_141d1f670 {
// src: reasoned (a zeroed record)
struct Record_141d1f670
{
    Record_141d1f670() : unk00(NULL), unk08(NULL), unk10(NULL), unk18(0), unk20(0) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    unk10; // 0x10
    uint32_t unk18; // 0x18
    uint32_t unk1C;
    uint32_t unk20; // 0x20
    uint32_t unk24;
};

void* FUN_141d1e670(void* pool); // allocates a record from the pool

// src: reasoned
struct Owner_141d1f670
{
    Record_141d1f670* FUN_141d1f670();

    uint8_t unk00[0x40];
    void*   pool; // 0x40
};

// Allocates a new empty record from the owner's pool.
Record_141d1f670* Owner_141d1f670::FUN_141d1f670()
{
    void* block = FUN_141d1e670(pool);
    return block ? new (block) Record_141d1f670() : NULL;
}
}   // namespace f4m_141d1f670

// @f4 0x141d1f6b0
namespace f4m_141d1f6b0 {
namespace BSGraphics {
// A line shape.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct LineShape {
    LineShape() : vertexBuffer(0), indexBuffer(0), vertexDesc(0), indexCount(0) {}

    void* vertexBuffer;
    void* indexBuffer;
    uint64_t vertexDesc;
    uint32_t indexCount;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141d1e5c0();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
LineShape* ResourceCache<LineShape>::Get()
{
    void* memory = pool->FUN_141d1e5c0();
    return memory ? new (memory) LineShape : 0;
}
}
}   // namespace f4m_141d1f6b0

// @f4 0x141d1f6f0
namespace f4m_141d1f6f0 {
extern uint32_t DAT_146541f88;

class ID3D11ShaderResourceView;
class ID3D11Texture2D;
class ID3D11UnorderedAccessView;
class BSEventFlag;
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
template <uint32_t Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

struct TextureStreamData;

struct TextureHeader
{
    TextureHeader() : uiBits(0) {}
    uint64_t uiBits;
};

template <class T>
struct BSTAtomicValue
{
    BSTAtomicValue() : value(0) {}
    T value;
};

class Texture
{
public:
    Texture()
        : pSRView(nullptr)
        , pTexture2D(nullptr)
        , pUAView(nullptr)
        , pStreamData(nullptr)
        , pRequestEventToWait(nullptr)
        , uiRefCount(0)
    {
        uiCreationFrame = DAT_146541f88;
        uiMinLOD = 0;
        uiDegradeLevel = 0;
        usDesiredDegradeLevel = 0;
        usFlags = 0;
    }

    ID3D11ShaderResourceView* pSRView;
    ID3D11Texture2D* pTexture2D;
    ID3D11UnorderedAccessView* pUAView;
    TextureStreamData* pStreamData;
    BSEventFlag* pRequestEventToWait;
    TextureHeader Header;
    BSTAtomicValue<uint32_t> PendingRequests;
    uint32_t uiRefCount;
    uint32_t uiCreationFrame;
    uint8_t uiMinLOD;
    uint8_t uiDegradeLevel;
    uint8_t usDesiredDegradeLevel;
    uint8_t usFlags;
};

template <class T>
class ResourceCache
{
public:
    T* Get() const;

    char cAllocInstanceBuffer[64];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;
};

// src: PC_PDB_2019 0x141d1f6f0
template <>
Texture* ResourceCache<Texture>::Get() const
{
    return new (pAlloc->Allocate()) Texture();
}
}
}   // namespace f4m_141d1f6f0

// @f4 0x141d1f740
namespace f4m_141d1f740 {
struct Node_141d1f740
{
    Node_141d1f740() throw() : a(0), b(0), c(0), d(0) {}

    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint32_t d;         // 0x18
};

void* FUN_141d1e5c0(void* pool);

class Owner_141d1f740
{
public:
    Node_141d1f740* FUN_141d1f740();

    char pad00[0x40];
    void* pool;         // 0x40
};

Node_141d1f740* Owner_141d1f740::FUN_141d1f740()
{
    void* memory = FUN_141d1e5c0(pool);
    return memory ? new (memory) Node_141d1f740() : 0;
}
}   // namespace f4m_141d1f740

// @f4 0x141d1f7a0
namespace f4m_141d1f7a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141d1f7a0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141d1f7a0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141d1f7a0

// @f4 0x141d1f800
namespace f4m_141d1f800 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_141d1f800(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141d1f800

// @f4 0x141d1f9a0
namespace f4m_141d1f9a0 {
struct ID3D11Resource;
struct ID3D11Buffer;

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    uint32_t RowPitch;
    uint32_t DepthPitch;
};

enum D3D11_MAP {
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE = 2,
    D3D11_MAP_READ_WRITE = 3,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_MAP_WRITE_NO_OVERWRITE = 5
};

struct ID3D11DeviceContext {
    virtual long __stdcall QueryInterface(const void* riid, void** object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void __stdcall GetDevice(void** device);
    virtual long __stdcall GetPrivateData(const void* guid, uint32_t* size, void* data);
    virtual long __stdcall SetPrivateData(const void* guid, uint32_t size, const void* data);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* data);
    virtual void __stdcall VSSetConstantBuffers(uint32_t startSlot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void __stdcall PSSetShaderResources(uint32_t startSlot, uint32_t count, void* const* views);
    virtual void __stdcall PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall PSSetSamplers(uint32_t startSlot, uint32_t count, void* const* samplers);
    virtual void __stdcall VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall DrawIndexed(uint32_t indexCount, uint32_t startIndex, int32_t baseVertex);
    virtual void __stdcall Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual long __stdcall Map(ID3D11Buffer* resource, uint32_t subresource, D3D11_MAP mapType, uint32_t mapFlags, D3D11_MAPPED_SUBRESOURCE* mapped);
};

namespace BSGraphics {

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

// Per-thread renderer state.
struct ThreadState {
    uint64_t unk00;
    ID3D11Buffer* CustomConstantBuffers[64];    // 0x08, indexed by register count
    uint8_t unk208[0x1b50 - 0x208];
    ConstantGroup CustomConstantGroup;          // 0x1b50
};

}

extern __declspec(thread) BSGraphics::ThreadState* DAT_146a8cb20;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

namespace BSGraphics {

class Renderer {
public:
    ConstantGroup* GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData);

    bool bSkipNextPresent;
};

// src: PC_PDB_2019 0x141d1f9a0
ConstantGroup* Renderer::GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData)
{
    ThreadState* state = DAT_146a8cb20;
    ConstantGroup* group = &state->CustomConstantGroup;
    group->pBuffer = state->CustomConstantBuffers[auiNumRegisters];
    D3D11_MAPPED_SUBRESOURCE mappedData;
    DAT_146a8cb18->Map(group->pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *apfData = static_cast<float*>(mappedData.pData);
    return group;
}

}
}   // namespace f4m_141d1f9a0

// @f4 0x141d1fb70
namespace f4m_141d1fb70 {
// Scatter-table entry: key, value, and the next free entry. // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned __int64 key;          // 0x00 // src: PDB 1.10.155
    void* value;                   // 0x08 // src: PDB 1.10.155
    ScatterEntry* pNext;           // 0x10 // src: PDB 1.10.155
};

// Kernel counters: table size, free-slot count and the last slot probed. // src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved;         // 0x00
    unsigned int uiSize;           // 0x04 // src: PDB 1.10.155
    unsigned int uiFree;           // 0x08 // src: PDB 1.10.155
    unsigned int uiLastFree;       // 0x0c // src: PDB 1.10.155
};

// BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
ScatterEntry* FUN_141d1fb70(ScatterKernel* apKernel, ScatterEntry* apTable)
{
    unsigned int uiFree = apKernel->uiFree;
    ScatterEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiSizeMask = apKernel->uiSize - 1;
        do
        {
            apKernel->uiLastFree = uiSizeMask & (apKernel->uiLastFree - 1);
            if (apTable[apKernel->uiLastFree].pNext == nullptr)
                result = &apTable[apKernel->uiLastFree];
        } while (result == nullptr);
        apKernel->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace f4m_141d1fb70

// @f4 0x141d1fd30
namespace f4m_141d1fd30 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicLineShape {
    char resourceStorage[48];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fd30
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d1fd30

// @f4 0x141d1fdb0
namespace f4m_141d1fdb0 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicTriShape {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fdb0
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d1fdb0

// @f4 0x141d1fe30
namespace f4m_141d1fe30 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class LineShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fe30
template <>
void BSGraphics::ResourceCache<BSGraphics::LineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d1fe30

// @f4 0x141d1feb0
namespace f4m_141d1feb0 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class TriShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1feb0
template <>
void BSGraphics::ResourceCache<BSGraphics::TriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d1feb0

// @f4 0x141d1ff30
namespace f4m_141d1ff30 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438ca048;
extern void* DAT_1438ccdb0;
void FUN_141b0f450(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) UserPoolBase_FUN_141b1be00
{
public:
    UserPoolBase_FUN_141b1be00(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public UserPoolBase_FUN_141b1be00
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : UserPoolBase_FUN_141b1be00(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool38;

inline void* GetManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438ccdb0;
}

namespace BSGraphics {
class TriShapeDataAccess;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool38* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool38(GetManager(), auiSize);
        pAlloc = (Pool38*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<TriShapeDataAccess>::Init(unsigned int);
}
}   // namespace f4m_141d1ff30

// @f4 0x141d1ffd0
namespace f4m_141d1ffd0 {
void FUN_141d1ffd0(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0xff;
    uint64_t loopValue1 = arg1 + 0x2a0;
    uint64_t loopValue2 = static_cast<uint64_t>(16);
    for (;;) {
        *reinterpret_cast<uint64_t*>(loopValue1 - 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x280) = static_cast<uint64_t>(0);
        loopValue1 = loopValue1 + 0x8;
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x600) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x608) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x610) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x618) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x620) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x638) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x650) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x668) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x628) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x640) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x658) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x670) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x630) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x648) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x660) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x678) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x688) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x690) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x698) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x6a0) = static_cast<uint64_t>(0);
            return;
        }
    }
}
}   // namespace f4m_141d1ffd0
