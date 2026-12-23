#include "f4_common.h"
#include <string.h>
#include <new>

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1405ce8b0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct Table_1405ce8b0
{
    void** slots;           // 0x00
    void* pad08;
    void* pad10;
    uint32_t capacity;      // 0x18
    uint32_t size;          // 0x1c
    uint32_t pad20;

    Table_1405ce8b0() : slots(0), pad08(0), pad10(0), capacity(0), size(0), pad20(0) {}
    static void* operator new(size_t size) { return Allocate_1405ce8b0(size); }
};

struct Owner_1405ce8b0
{
    void* pad00;
    Table_1405ce8b0* table;     // 0x08

    void FUN_1405ce8b0(uint32_t count);
};

void* operator new[](size_t size)
{
    return Allocate_1405ce8b0(size);
}

void Owner_1405ce8b0::FUN_1405ce8b0(uint32_t count)
{
    if (!table)
        table = new Table_1405ce8b0();
    if (!table->slots)
    {
        table->slots = new void*[count];
        memset(table->slots, 0, count * sizeof(void*));
        table->capacity = count;
    }
}
