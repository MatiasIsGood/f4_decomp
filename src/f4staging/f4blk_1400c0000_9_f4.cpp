// src/f4staging/f4blk_1400c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1400c9ff0
namespace f4m_1400c9ff0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class BGSMaterialType {
public:
    char pad[0x50];
    BGSMaterialType* pParent;
};



template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

class BSMagicShaderParticles;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

extern const BSFixedString& FUN_1404b3570(const BGSMaterialType* self);
extern unsigned FUN_141b42170(const BSFixedString* self);
extern void FUN_141b10830(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void FUN_141b10d00(BSTArrayBase* self);
extern bool FUN_141b10d50(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern BSFixedString& FUN_141b41ed0(BSFixedString* self, const BSFixedString& aRhs);
extern const char* FUN_141b41fe0(const BSFixedString* self);
extern BSMagicShaderParticles* FUN_1401cc590(void* self);
extern void FUN_1401cc650(BSMagicShaderParticles* self, const char* apSourceNIF, bool abForce);
void* AllocateDefaultAlignedBytes(unsigned __int64 size);

static inline void* AllocateValue(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

class BSTSmallArrayParticles : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase {
public:
    __forceinline BSTSmallArrayParticles()
    {
        capacity = 0x80000000;
        FUN_141b10d00(this);
        {
            size = 0;
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > functor(this);
            if (FUN_141b10d50(this, functor, 5, 8))
                size = 5;
        }
    }
    BSMagicShaderParticles*& At(size_t offset)
    {
        char* buffer = (capacity & 0x80000000u) ? reinterpret_cast<char*>(local) : reinterpret_cast<char*>(heap);
        return *reinterpret_cast<BSMagicShaderParticles**>(buffer + offset);
    }
};

// Q14: null-preserving form of the walk's start; the plain copy stores the parameter register instead of the walk register
static __forceinline const BGSMaterialType* GetWalkStart(const BGSMaterialType* apMaterialType)
{
    if (!apMaterialType)
        return 0;
    return apMaterialType;
}

struct Entry {
    const BGSMaterialType* key;
    BSTSmallArrayParticles* value;
    Entry* next;
};
struct NoOpPreviousValueFunctor {};
struct Kernel;
extern bool FUN_1400d0080(Kernel* self, Entry* apTable, unsigned auiHashValue, const BGSMaterialType* const& aKey, BSTSmallArrayParticles* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void FUN_1400db360(Kernel* self);

struct Kernel {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const BGSMaterialType* key)
    {
        unsigned hash;
        FUN_141b10830(hash, (unsigned __int64)key, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    __forceinline bool Lookup(const BGSMaterialType* key, BSTSmallArrayParticles*& out)
    {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            out = e->value;
        return hit;
    }
    __forceinline void SetAt(const BGSMaterialType* hashKey, const BGSMaterialType* const& key, BSTSmallArrayParticles* const& value)
    {
        unsigned hash;
        FUN_141b10830(hash, (unsigned __int64)hashKey, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!FUN_1400d0080(this, entries, hashValue, key, value, handler))
            FUN_1400db360(this);
    }
};

extern Kernel DAT_1436d2ee8;

struct lambda_41d616da5f1e99a5fc907ff0b36b7749 {
    int operator()(const BGSMaterialType* apForm) const;
};

// src: PC_PDB_2019 0x1400c9ff0
int lambda_41d616da5f1e99a5fc907ff0b36b7749::operator()(const BGSMaterialType* apForm) const
{
    BSTSmallArrayParticles* pnewMaterialTypeFXA = 0;
    const BGSMaterialType* pmaterialType = apForm;
    BSFixedString breakableFXFilePath(FUN_1404b3570(apForm));
    BSTSmallArrayParticles* pparentMaterialTypeFXA;
    if (FUN_141b42170(&breakableFXFilePath) && !DAT_1436d2ee8.Find(apForm)) {
        void* mem = AllocateValue(0x38);
        pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
        pparentMaterialTypeFXA = pnewMaterialTypeFXA;
        DAT_1436d2ee8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
    } else {
        const BGSMaterialType* pcurrentMaterial = GetWalkStart(apForm);
        const BGSMaterialType* pparentMaterial = pcurrentMaterial;
        while (pcurrentMaterial && !FUN_141b42170(&FUN_1404b3570(pcurrentMaterial))) {
            pcurrentMaterial = pcurrentMaterial->pParent;
            pparentMaterial = pcurrentMaterial;
        }
        if (pcurrentMaterial && FUN_141b42170(&FUN_1404b3570(pcurrentMaterial))) {
            FUN_141b41ed0(&breakableFXFilePath, FUN_1404b3570(pcurrentMaterial));
            if (!DAT_1436d2ee8.Lookup(pcurrentMaterial, pparentMaterialTypeFXA)) {
                void* mem = AllocateDefaultAlignedBytes(0x38);
                pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
                DAT_1436d2ee8.SetAt(pcurrentMaterial, pparentMaterial, pparentMaterialTypeFXA);
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
            }
            DAT_1436d2ee8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
        }
    }
    if (pnewMaterialTypeFXA) {
        size_t offset = 0;
        for (unsigned i = 0; i < 5; ++i, offset += sizeof(void*)) {
            void* mem = AllocateValue(0x20);
            pnewMaterialTypeFXA->At(offset) = mem ? FUN_1401cc590(mem) : 0;
            const char* path = FUN_141b41fe0(&breakableFXFilePath);
            FUN_1401cc650(pnewMaterialTypeFXA->At(offset), path, false);
        }
    }
    return 1;
}
}   // namespace f4m_1400c9ff0
