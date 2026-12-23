// src/f4staging/f4blk_142be0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142be10c0
namespace f4m_142be10c0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee24a0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7fb8;
extern ElementArray DAT_145ac7fa0;
extern ElementArray DAT_145ac7f88;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee24a0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be10c0() {
    DestroyArray(&DAT_145ac7fb8);
    DestroyArray(&DAT_145ac7fa0);
    DestroyArray(&DAT_145ac7f88);
}
}   // namespace f4m_142be10c0

// @f4 0x142be11b0
namespace f4m_142be11b0 {
extern BSTArrayHeapAllocator DAT_145ac8a38;
extern uint32_t DAT_145ac8a48;
extern BSTArrayHeapAllocator DAT_145ac8a20;
extern uint32_t DAT_145ac8a30;
extern BSTArrayHeapAllocator DAT_145ac8a08;
extern uint32_t DAT_145ac8a18;

extern void FUN_140ee24b0(BSTArrayHeapAllocator*, int, uint32_t);
extern void FUN_141b10fc0(uint32_t*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

void FUN_142be11b0()
{
    if (DAT_145ac8a38.data != 0) {
        FUN_140ee24b0(&DAT_145ac8a38, 0, DAT_145ac8a48);
        DAT_145ac8a38.Deallocate();
        DAT_145ac8a48 = 0;
    }
    FUN_141b10fc0(&DAT_145ac8a48);
    FUN_141b11250(&DAT_145ac8a38);
    if (DAT_145ac8a20.data != 0) {
        FUN_140ee24b0(&DAT_145ac8a20, 0, DAT_145ac8a30);
        DAT_145ac8a20.Deallocate();
        DAT_145ac8a30 = 0;
    }
    FUN_141b10fc0(&DAT_145ac8a30);
    FUN_141b11250(&DAT_145ac8a20);
    if (DAT_145ac8a08.data != 0) {
        FUN_140ee24b0(&DAT_145ac8a08, 0, DAT_145ac8a18);
        DAT_145ac8a08.Deallocate();
        DAT_145ac8a18 = 0;
    }
    FUN_141b10fc0(&DAT_145ac8a18);
    FUN_141b11250(&DAT_145ac8a08);
}
}   // namespace f4m_142be11b0

// @f4 0x142be12a0
namespace f4m_142be12a0 {
struct ArrayStorage
{
    void* entries;
};

struct ArrayCount
{
    uint32_t size;
};

extern ArrayStorage DAT_145ac8018;
extern ArrayStorage DAT_145ac8000;
extern ArrayStorage DAT_145ac7fe8;
extern ArrayCount DAT_145ac8028;
extern ArrayCount DAT_145ac8010;
extern ArrayCount DAT_145ac7ff8;

void FUN_140ee24c0(ArrayStorage* storage, uint32_t start, uint32_t count);
void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(ArrayCount* count);
void FUN_141b11250(ArrayStorage* storage);

inline void DestroyArray(ArrayStorage& storage, ArrayCount& count)
{
    if (storage.entries)
    {
        FUN_140ee24c0(&storage, 0, count.size);
        FUN_141b111f0(&storage);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
    FUN_141b11250(&storage);
}

void FUN_142be12a0()
{
    DestroyArray(DAT_145ac8018, DAT_145ac8028);
    DestroyArray(DAT_145ac8000, DAT_145ac8010);
    DestroyArray(DAT_145ac7fe8, DAT_145ac7ff8);
}
}   // namespace f4m_142be12a0

// @f4 0x142be1390
namespace f4m_142be1390 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee24d0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8078;
extern ElementArray DAT_145ac8060;
extern ElementArray DAT_145ac8048;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee24d0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1390() {
    DestroyArray(&DAT_145ac8078);
    DestroyArray(&DAT_145ac8060);
    DestroyArray(&DAT_145ac8048);
}


}   // namespace f4m_142be1390

// @f4 0x142be1480
namespace f4m_142be1480 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee24e0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac80d8;
extern ElementArray DAT_145ac80c0;
extern ElementArray DAT_145ac80a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee24e0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1480() {
    DestroyArray(&DAT_145ac80d8);
    DestroyArray(&DAT_145ac80c0);
    DestroyArray(&DAT_145ac80a8);
}


}   // namespace f4m_142be1480

// @f4 0x142be1570
namespace f4m_142be1570 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee24f0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8138;
extern ElementArray DAT_145ac8120;
extern ElementArray DAT_145ac8108;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee24f0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1570() {
    DestroyArray(&DAT_145ac8138);
    DestroyArray(&DAT_145ac8120);
    DestroyArray(&DAT_145ac8108);
}


}   // namespace f4m_142be1570

// @f4 0x142be1660
namespace f4m_142be1660 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2500(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8198;
extern ElementArray DAT_145ac8180;
extern ElementArray DAT_145ac8168;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2500(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1660() {
    DestroyArray(&DAT_145ac8198);
    DestroyArray(&DAT_145ac8180);
    DestroyArray(&DAT_145ac8168);
}


}   // namespace f4m_142be1660

// @f4 0x142be1750
namespace f4m_142be1750 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2510(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac81f8;
extern ElementArray DAT_145ac81e0;
extern ElementArray DAT_145ac81c8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2510(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1750() {
    DestroyArray(&DAT_145ac81f8);
    DestroyArray(&DAT_145ac81e0);
    DestroyArray(&DAT_145ac81c8);
}


}   // namespace f4m_142be1750

// @f4 0x142be1840
namespace f4m_142be1840 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2520(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8258;
extern ElementArray DAT_145ac8240;
extern ElementArray DAT_145ac8228;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2520(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1840() {
    DestroyArray(&DAT_145ac8258);
    DestroyArray(&DAT_145ac8240);
    DestroyArray(&DAT_145ac8228);
}


}   // namespace f4m_142be1840

// @f4 0x142be1930
namespace f4m_142be1930 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2530(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac82b8;
extern ElementArray DAT_145ac82a0;
extern ElementArray DAT_145ac8288;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2530(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1930() {
    DestroyArray(&DAT_145ac82b8);
    DestroyArray(&DAT_145ac82a0);
    DestroyArray(&DAT_145ac8288);
}


}   // namespace f4m_142be1930

// @f4 0x142be1a20
namespace f4m_142be1a20 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2540(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8318;
extern ElementArray DAT_145ac8300;
extern ElementArray DAT_145ac82e8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2540(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1a20() {
    DestroyArray(&DAT_145ac8318);
    DestroyArray(&DAT_145ac8300);
    DestroyArray(&DAT_145ac82e8);
}


}   // namespace f4m_142be1a20

// @f4 0x142be1b10
namespace f4m_142be1b10 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2550(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8378;
extern ElementArray DAT_145ac8360;
extern ElementArray DAT_145ac8348;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2550(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1b10() {
    DestroyArray(&DAT_145ac8378);
    DestroyArray(&DAT_145ac8360);
    DestroyArray(&DAT_145ac8348);
}


}   // namespace f4m_142be1b10

// @f4 0x142be1c00
namespace f4m_142be1c00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2560(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac83d8;
extern ElementArray DAT_145ac83c0;
extern ElementArray DAT_145ac83a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2560(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1c00() {
    DestroyArray(&DAT_145ac83d8);
    DestroyArray(&DAT_145ac83c0);
    DestroyArray(&DAT_145ac83a8);
}


}   // namespace f4m_142be1c00

// @f4 0x142be1cf0
namespace f4m_142be1cf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2570(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8438;
extern ElementArray DAT_145ac8420;
extern ElementArray DAT_145ac8408;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2570(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1cf0() {
    DestroyArray(&DAT_145ac8438);
    DestroyArray(&DAT_145ac8420);
    DestroyArray(&DAT_145ac8408);
}


}   // namespace f4m_142be1cf0

// @f4 0x142be1de0
namespace f4m_142be1de0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2580(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8498;
extern ElementArray DAT_145ac8480;
extern ElementArray DAT_145ac8468;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2580(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1de0() {
    DestroyArray(&DAT_145ac8498);
    DestroyArray(&DAT_145ac8480);
    DestroyArray(&DAT_145ac8468);
}


}   // namespace f4m_142be1de0

// @f4 0x142be1ed0
namespace f4m_142be1ed0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2590(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac84f8;
extern ElementArray DAT_145ac84e0;
extern ElementArray DAT_145ac84c8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2590(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1ed0() {
    DestroyArray(&DAT_145ac84f8);
    DestroyArray(&DAT_145ac84e0);
    DestroyArray(&DAT_145ac84c8);
}


}   // namespace f4m_142be1ed0

// @f4 0x142be1fc0
namespace f4m_142be1fc0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25a0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8a98;
extern ElementArray DAT_145ac8a80;
extern ElementArray DAT_145ac8a68;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25a0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be1fc0() {
    DestroyArray(&DAT_145ac8a98);
    DestroyArray(&DAT_145ac8a80);
    DestroyArray(&DAT_145ac8a68);
}


}   // namespace f4m_142be1fc0
