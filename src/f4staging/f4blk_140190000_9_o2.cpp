// src/f4staging/f4blk_140190000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140199d70
namespace f4m_140199d70 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct FUN_140199d70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" FUN_140199d70_Struct* FUN_140199d70(FUN_140199d70_Struct* self, const uint64_t* src, const uint64_t* src2, const void* str, uint8_t flag)
{
    self->unk00 = src[0];
    self->unk08 = src[1];
    self->unk10 = src2[0];
    FUN_141b41d70(&self->unk18, str);
    self->unk20 = flag;
    return self;
}
}   // namespace f4m_140199d70

// @f4 0x140199dc0
namespace f4m_140199dc0 {
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t) throw();
void FUN_141b10f40(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t, uint32_t) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b114b0(void*) throw();
void FUN_14019c030(uint32_t, int, int, void*, void*, void*) throw();
bool FUN_14019c380(void*, uint32_t, void*, void*) throw();
void FUN_14002aee0(void*, void*) throw();
void FUN_14002b010(void*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <typename T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t initialCapacity) {
        allocator = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(static_cast<BSTArrayBase*>(this));
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(static_cast<BSTArrayBase*>(this), &functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            if (size) {
                uint64_t count = size;
                do {
                    p->~T();
                    ++p;
                    --count;
                } while (count);
            }
            FUN_141b114b0(static_cast<BSScrapArrayAllocator*>(this));
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }

    void Reserve(uint32_t newCapacity) {
        if (newCapacity > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            FUN_141b10f40(static_cast<BSTArrayBase*>(this), &functor, capacity, newCapacity, sizeof(T));
        }
    }
};

struct Entry {
    BSFixedString str1;
    BSFixedString str2;
    void* ptr;
    uint64_t unk18;
};

struct OutEntry {
    uint64_t data[5];
};

struct InteractionCombatDataCollectFunctor {
    virtual void Run() {}
    void* ptr;
    void* out;
    bool found;
};

struct Context {
    uint8_t pad0[0x14];
    uint32_t id;
};

bool FUN_140199dc0(Context* ctx, uint32_t arg2, void* arg3, void* arg4, BSScrapArray<OutEntry>* outArray)
{
    bool result = false;
    BSScrapArray<void*> arr1(0x10);
    BSScrapArray<Entry> arr2(0x10);

    FUN_14019c030(ctx->id, 1, 0, arg3, arg4, &arr1);
    if (FUN_14019c380(ctx, arg2, &arr1, &arr2)) {
        outArray->Reserve(outArray->size + 0x20);
        for (uint32_t i = 0; i < arr2.size; ++i) {
            Entry& entry = static_cast<Entry*>(arr2.data)[i];
            InteractionCombatDataCollectFunctor functor;
            functor.ptr = entry.ptr;
            functor.out = outArray;
            functor.found = false;
            FUN_14002aee0(&entry.str2, &functor);
            result = functor.found || result;
            FUN_14002b010(&functor);
        }
    }
    return result;
}
}   // namespace f4m_140199dc0
