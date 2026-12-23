// src/f4staging/f4blk_1416a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x1416a8190
namespace f4m_1416a8190 {
struct RWLock_8190 { void LockForWrite(); void UnlockWrite(); uint8_t pad0[0x10]; };
struct LoadingIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct LoadedIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct RefCounted_8190 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    volatile long m_refs;
};
struct EntryQueue_8190 { uint8_t pad0[0x18]; };
struct EntryDB_8190 {
    uint8_t pad0[0x22700];
    EntryQueue_8190 m_queues[32];
    volatile uint32_t m_index;
};

extern "C" RWLock_8190 DAT_145b02f50;
extern "C" void* DAT_145b02f58;
extern "C" uint32_t DAT_145b02f68;
extern "C" void* DAT_145b02f38;
extern "C" uint32_t DAT_145b02f48;
extern "C" EntryDB_8190* DAT_1438ccfd0;

void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
void FUN_141b10d10(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
void FUN_141b111f0(void*);
void FUN_1416aa1b0(void*);
void FUN_1416aa090(void*);
bool FUN_141b6e100(void*);
void FUN_140005280(void*, void*);

// src: PC_PDB_2019 0x1416a8190
void ClearIdleArrays()
{
    FUN_141b109b0(&DAT_145b02f50);
    void* loading = DAT_145b02f58;
    uint32_t zero = 0;
    if (loading) {
        uint32_t count = DAT_145b02f68;
        if (count) {
            void* cur = loading;
            uint64_t n = count;
            do {
                FUN_1416aa1b0(cur);
                cur = (uint8_t*)cur + 0x28;
                --n;
            } while (n);
        }
        FUN_141b111f0(&DAT_145b02f58);
        DAT_145b02f68 = zero;
    }
    while (DAT_145b02f48 > zero) {
        void* arr = DAT_145b02f38;
        void* entry = *(void**)((uint8_t*)arr + 8);
        if (entry) {
            *(void**)((uint8_t*)arr + 8) = (void*)zero;
            EntryDB_8190* db = DAT_1438ccfd0;
            if (FUN_141b6e100(entry)) {
                uint32_t slot = db->m_index + 0x1f;
                slot &= 0x1f;
                FUN_140005280(&db->m_queues[slot], entry);
            }
        }
        void* arr2 = DAT_145b02f38;
        RefCounted_8190* obj = *(RefCounted_8190**)((uint8_t*)arr2 + 0x10);
        if (obj && *(uint16_t*)((uint8_t*)obj + 0xa)) {
            long oldValue;
            long newValue;
            do {
                oldValue = obj->m_refs;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&obj->m_refs, newValue, oldValue) != oldValue);
            if (!(newValue & 0xffff))
                obj->vf3();
        }
        *(void**)((uint8_t*)arr2 + 0x10) = (void*)zero;
        uint32_t count = DAT_145b02f48;
        uint32_t moveCount = count;
        --moveCount;
        uint32_t n = 1;
        if (moveCount < n)
            n = moveCount;
        FUN_1416aa090(DAT_145b02f38);
        FUN_141b10d10(&DAT_145b02f48, DAT_145b02f38, zero, DAT_145b02f48 - n, n, 0x28);
        --DAT_145b02f48;
    }
    FUN_141b10c00(&DAT_145b02f50);
}
}   // namespace f4m_1416a8190

// @f4 0x1416a8310
namespace f4m_1416a8310 {
// src: PC_PDB_2019 0x1416a8310
class FixedLengthMemoryManagementPol;


template <class T, int N, class Policy>
class BSStringT {
public:
    T fixedBuffer[N];   // 0x0
    T* pData;           // 0x108
    uint32_t uiSize;    // 0x110

    explicit BSStringT(const T* apString) : pData(0), uiSize(0) { Set(apString, 0); }
    bool Set(const T* apString, uint64_t aSize);

    uint32_t Length() const {
        uint16_t size = (uint16_t)uiSize;
        if (size == 0xFFFF) {
            return (uint32_t)strlen(pData);
        }
        return size;
    }
    const T* c_str() const { return pData ? pData : ""; }
    void SetAt(uint64_t index, T c) {
        if (pData && index < Length())
            pData[index] = c;
    }
    void SetLast(T c) { SetAt(Length() - 1ULL, c); }
};

namespace BSResource { struct RequestHandle; }

struct AnimationDBArgs {
    void* pLoadArgs;
    BSFixedString dataName;
};

const char* FUN_141b41fe0(const BSFixedString* s);
unsigned int FUN_141b42170(const BSFixedString* s);
const BSFixedString& FUN_1414a5c70();
void FUN_141b41d70(BSFixedString* dst, const BSFixedString& src);
void FUN_141b41e60(BSFixedString* s);
int FUN_1414a6b80(const char* path, BSResource::RequestHandle& handle, bool a, unsigned int b, const AnimationDBArgs& args);

bool FUN_1416a8310(const BSFixedString& arAnimationFilename, BSResource::RequestHandle& arHandle)
{
    int result = 1;
    if (FUN_141b42170(&arAnimationFilename) != 0) {
        BSStringT<char, 260, FixedLengthMemoryManagementPol> animationFilename(FUN_141b41fe0(&arAnimationFilename));
        animationFilename.SetLast('t');
        {
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            FUN_141b41d70(&args.dataName, FUN_1414a5c70());
            result = FUN_1414a6b80(animationFilename.c_str(), arHandle, false, 1, args);
            FUN_141b41e60(&args.dataName);
        }
        if (result == 1) {
            animationFilename.SetLast('x');
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            FUN_141b41d70(&args.dataName, FUN_1414a5c70());
            result = FUN_1414a6b80(animationFilename.c_str(), arHandle, false, 1, args);
            FUN_141b41e60(&args.dataName);
        }
    }
    return result != 1;
}
}   // namespace f4m_1416a8310

// @f4 0x1416a85b0
namespace f4m_1416a85b0 {
extern "C" void FUN_141b109b0(void* self);
extern "C" void FUN_141b10c00(void* self);
extern "C" void FUN_1416a8b20(void* self, void* a, bool flag);
extern "C" char DAT_145b02f50;
extern "C" char DAT_145b02f38;

extern "C" uint32_t FUN_1416a85b0(void* self, void* arg)
{
    FUN_141b109b0(&DAT_145b02f50);
    void* v = *reinterpret_cast<void**>(self);
    struct {
        void* a;
        void* b;
    } pair;
    pair.a = arg;
    pair.b = v;
    FUN_1416a8b20(&DAT_145b02f38, &pair, true);
    FUN_141b10c00(&DAT_145b02f50);
    return 1;
}
}   // namespace f4m_1416a85b0

// @f4 0x1416a8870
namespace f4m_1416a8870 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1416a8870(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416a8870

// @f4 0x1416a8900
namespace f4m_1416a8900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416a8900(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416a8900

// @f4 0x1416a8950
namespace f4m_1416a8950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416a8950(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416a8950

// @f4 0x1416a89b0
namespace f4m_1416a89b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void* FUN_1416a94f0(void*, int, int, void*, void*, void*, void*, void*);
int FUN_141b10d80(void*, void*, int, int);

int FUN_1416a89b0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    StackObj40 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    int result = FUN_141b10d80(&apArg1->m10, &tmp, value, 0x28);
    if (result != -1)
    {
        FUN_1416a94f0(apArg1, result, 1, apArg2, apArg3, apArg4, apArg5, apArg6);
    }
    return result;
}
}   // namespace f4m_1416a89b0

// @f4 0x1416a8ea0
namespace f4m_1416a8ea0 {
// src: PC_PDB_2019 0x1416aa090
// Field names are inferred from the animation data and the invalid-handle test.
struct LoadedIdleAnimData
{
    const char* animationFilename;
    void* animationBinding;
    void* animationGraph;
    uint64_t idleHandle;
    void* animationTriggers;

    ~LoadedIdleAnimData();
};

// src: PC_PDB_2019 0x1416a8ea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count);
};

// src: reasoned name for the array's element iterator
class IdleAnimIterator
{
public:
    IdleAnimIterator(LoadedIdleAnimData* item = nullptr) : item(item) {}
    ~IdleAnimIterator() {}

    IdleAnimIterator& SetEnd(const BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>& array)
    {
        item = array.size == 0 ? nullptr : static_cast<LoadedIdleAnimData*>(array.data) + array.size;
        return *this;
    }

    LoadedIdleAnimData* item;
};

// src: PC_PDB_2019 0x1416a8ea0
void FUN_1416a8ea0(BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>* array,
                  const void* aFunctor, bool abRemoveFast)
{
    typedef LoadedIdleAnimData Item;
    IdleAnimIterator current(array->size == 0 ? nullptr : static_cast<Item*>(array->data));
    // Q14: Keep the end iterator temporary alive through the loop comparison.
    while (current.item != (array != nullptr ? IdleAnimIterator().SetEnd(*array).item : nullptr))
    {
        if (current.item->idleHandle == UINT32_MAX)
        {
            if (abRemoveFast)
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                uint32_t remaining = array->size - index - 1;
                uint32_t count = remaining < 1 ? remaining : 1;
                static_cast<Item*>(array->data)[index].~Item();
                array->MoveItems(array->data, index, array->size - count, count, sizeof(Item));
                --array->size;
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                array->Remove(index, 1);
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
        }
        else
        {
            ++current.item;
        }
    }
}
}   // namespace f4m_1416a8ea0
