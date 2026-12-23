// src/f4staging/f4blk_142740000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1427425b0
namespace f4m_1427425b0 {
struct Node_1427425b0 {
    char pad00[8];
    Node_1427425b0* next;  // 08
    char pad10[0x18];
    char key[8];           // 28
};
struct Object_1427425b0 {
    char pad00[0x60];
    Node_1427425b0* nodes;  // 60
};
void** FUN_1426ef0f0(void* key);
void FUN_1426ed3c0(void* handle, Object_1427425b0* object);
void FUN_142703b30(Object_1427425b0* object);

// For each node: releases the handle its key resolves to (FUN_1426ed3c0), then runs FUN_142703b30.
void FUN_1427425b0(void* self, Object_1427425b0* object)
{
    Node_1427425b0* node = object->nodes;
    while (node) {
        void** handle = FUN_1426ef0f0(node->key);
        if (*handle) {
            FUN_1426ed3c0(*handle, object);
        }
        node = node->next;
        FUN_142703b30(object);
    }
}
}   // namespace f4m_1427425b0

// @f4 0x142742610
namespace f4m_142742610 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool alignedBlock);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const void* DAT_142d8dfc8[];

void FUN_1400244d0(BSSpinLock* lock, const char* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);

struct Stack
{
    long refCount;
    uint8_t unk04[0x7c];
    uint32_t stackID;
};

void FUN_142703a20(Stack* stack);

// Counted pointer to a stack, released by hand.
struct StackPointer
{
    Stack* object;

    void Release()
    {
        Stack* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            FUN_142703a20(current);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, current, false);
        }
    }
};

// Receives the value of a removed table entry.
struct StackPointerOut
{
    StackPointer* target;
};

struct StackTableEntry;

struct StackTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    StackTableEntry* sentinel;
    uint64_t unk18;
    StackTableEntry* entries;

    bool FUN_14274ed90(StackTableEntry* table, uint32_t hash, const uint32_t& key, StackPointerOut& out);

    bool Remove(const uint32_t& key, StackPointer& value)
    {
        uint32_t crc;
        FUN_141b107a0(crc, key, 0);
        StackPointerOut out = { &value };
        return FUN_14274ed90(entries, crc, key, out);
    }
};

struct CachedString
{
    const char* data;
};

void FUN_141b41ca0(CachedString* text);
void FUN_141b41e60(CachedString* text);

// Error message whose text is a captured buffer.
struct ErrorMessage
{
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);

struct ErrorLogger
{
    void FUN_14270a8f0(ErrorMessage* message, uint32_t severity);
};

struct SavedContext
{
    uint32_t value;
};

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        lock->Unlock();
    }
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    ErrorLogger* errorLogger;
    uint8_t unk88[0xbd58 - 0x88];
    BSSpinLock stackLock;
    uint8_t unkbd60[8];
    StackTable stacks;

    void FUN_142742610(Stack* stack);
};

// Drops a finished stack from the table of live stacks, warning when it is not there.
void VirtualMachine::FUN_142742610(Stack* stack)
{
    if (stack)
    {
        SpinLockScope scope = { &stackLock };
        FUN_1400244d0(scope.lock, 0);
        uint32_t stackID = stack->stackID;
        uint32_t key = stackID;
        StackPointer removed = { 0 };
        if (!stacks.Remove(key, removed) || !removed.object)
        {
            SavedContext saved = { DAT_146a8c9c0 };
            DAT_146a8c9c0 = 0x12;
            char buffer[1024];
            FormatTextBuffer(buffer, sizeof(buffer), "warning: stack id %u has already been cleaned up - ignoring cleanup request", stackID);
            ErrorLogger* logger = errorLogger;
            ErrorMessage message;
            FUN_14270a120(&message);
            message.vtable = DAT_142d8dfc8;
            message.text = buffer;
            FUN_141b41ca0(&message.message);
            logger->FUN_14270a8f0(&message, 1);
            FUN_141b41e60(&message.message);
            FUN_14270a140(&message);
            DAT_146a8c9c0 = saved.value;
        }
        removed.Release();
        if (scope.lock)
            scope.Unlock();
    }
}
}   // namespace f4m_142742610

// @f4 0x142742800
namespace f4m_142742800 {
// A small array that keeps its single element in the data field until it grows.
struct TaggedArray
{
    unsigned int m_size;      // 0x00
    unsigned int m_capacity;  // 0x04
    union
    {
        void* m_data;         // 0x08, heap block while m_size > 1
        void* m_inline;       // 0x08, the one inline element otherwise
    };

    void* At(unsigned int index)
    {
        void** items = m_size > 1 ? (void**)m_data : &m_inline;
        return items[index];
    }
};

extern "C" void FUN_1426ed780(void* item);
extern "C" void FUN_142763480(TaggedArray* items);

// Releases every tagged object the array holds, then frees the array itself.
void FUN_142742800(void* unused, TaggedArray* items)
{
    for (unsigned int i = 0; i < items->m_size; ++i)
    {
        unsigned long long item = (unsigned long long)items->At(i) & ~1ULL;
        if (item)
            FUN_1426ed780((void*)item);
    }
    FUN_142763480(items);
}
}   // namespace f4m_142742800
