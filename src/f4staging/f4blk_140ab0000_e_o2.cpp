// src/f4staging/f4blk_140ab0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140abe560
namespace f4m_140abe560 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe560(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe560

// @f4 0x140abe5b0
namespace f4m_140abe5b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe5b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe5b0

// @f4 0x140abe600
namespace f4m_140abe600 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe600(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe600

// @f4 0x140abe650
namespace f4m_140abe650 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe650(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe650

// @f4 0x140abe6a0
namespace f4m_140abe6a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe6a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe6a0

// @f4 0x140abe6f0
namespace f4m_140abe6f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe6f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe6f0

// @f4 0x140abe740
namespace f4m_140abe740 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe740(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe740

// @f4 0x140abe790
namespace f4m_140abe790 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe790(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe790

// @f4 0x140abe7e0
namespace f4m_140abe7e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe7e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe7e0

// @f4 0x140abe830
namespace f4m_140abe830 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe830(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe830

// @f4 0x140abe880
namespace f4m_140abe880 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe880(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe880

// @f4 0x140abe8d0
namespace f4m_140abe8d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe8d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe8d0

// @f4 0x140abe920
namespace f4m_140abe920 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe920(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe920

// @f4 0x140abe970
namespace f4m_140abe970 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abe970(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe970

// @f4 0x140abe9c0
namespace f4m_140abe9c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abe9c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe9c0

// @f4 0x140abea10
namespace f4m_140abea10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abea10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abea10

// @f4 0x140abea60
namespace f4m_140abea60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abea60(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abea60

// @f4 0x140abeab0
namespace f4m_140abeab0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abeab0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeab0

// @f4 0x140abeb00
namespace f4m_140abeb00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abeb00(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeb00

// @f4 0x140abeb50
namespace f4m_140abeb50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abeb50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeb50

// @f4 0x140abeba0
namespace f4m_140abeba0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abeba0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeba0

// @f4 0x140abebf0
namespace f4m_140abebf0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abebf0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abebf0

// @f4 0x140abec40
namespace f4m_140abec40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abec40(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abec40

// @f4 0x140abec90
namespace f4m_140abec90 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abec90(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abec90

// @f4 0x140abece0
namespace f4m_140abece0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140abece0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abece0

// @f4 0x140abed30
namespace f4m_140abed30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140abed30(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abed30

// @f4 0x140abeda0
namespace f4m_140abeda0 {
extern unsigned char DAT_145a668f0[];
extern void* DAT_145a663a0;
void* FUN_140ac2ca0(void*, void*);

void FUN_140abeda0(void* apArg1)
{
    if (DAT_145a663a0 == 0)
    {
        DAT_145a663a0 = FUN_140ac2ca0(DAT_145a668f0, apArg1);
    }
}
}   // namespace f4m_140abeda0

// @f4 0x140abedd0
namespace f4m_140abedd0 {
extern unsigned char DAT_145a66500[];
extern void* DAT_145a66358;
void* FUN_140ac2d50(void*, void*);

void FUN_140abedd0(void* apArg1)
{
    if (DAT_145a66358 == 0)
    {
        DAT_145a66358 = FUN_140ac2d50(DAT_145a66500, apArg1);
    }
}
}   // namespace f4m_140abedd0

// @f4 0x140abee00
namespace f4m_140abee00 {
extern unsigned char DAT_145a665e0[];
extern void* DAT_145a66368;
void* FUN_140ac2e00(void*, void*);

void FUN_140abee00(void* apArg1)
{
    if (DAT_145a66368 == 0)
    {
        DAT_145a66368 = FUN_140ac2e00(DAT_145a665e0, apArg1);
    }
}
}   // namespace f4m_140abee00

// @f4 0x140abee30
namespace f4m_140abee30 {
extern unsigned char DAT_145a66880[];
extern void* DAT_145a66398;
void* FUN_140ac2eb0(void*, void*);

void FUN_140abee30(void* apArg1)
{
    if (DAT_145a66398 == 0)
    {
        DAT_145a66398 = FUN_140ac2eb0(DAT_145a66880, apArg1);
    }
}
}   // namespace f4m_140abee30

// @f4 0x140abee60
namespace f4m_140abee60 {
extern unsigned char DAT_145a66570[];
extern void* DAT_145a66360;
void* FUN_140ac2f60(void*, void*);

void FUN_140abee60(void* apArg1)
{
    if (DAT_145a66360 == 0)
    {
        DAT_145a66360 = FUN_140ac2f60(DAT_145a66570, apArg1);
    }
}
}   // namespace f4m_140abee60

// @f4 0x140abee90
namespace f4m_140abee90 {
extern unsigned char DAT_145a66490[];
extern void* DAT_145a66350;
void* FUN_140ac3010(void*, void*);

void FUN_140abee90(void* apArg1)
{
    if (DAT_145a66350 == 0)
    {
        DAT_145a66350 = FUN_140ac3010(DAT_145a66490, apArg1);
    }
}
}   // namespace f4m_140abee90

// @f4 0x140abeec0
namespace f4m_140abeec0 {
extern unsigned char DAT_145a666c0[];
extern void* DAT_145a66378;
void* FUN_140ac30c0(void*, void*);

void FUN_140abeec0(void* apArg1)
{
    if (DAT_145a66378 == 0)
    {
        DAT_145a66378 = FUN_140ac30c0(DAT_145a666c0, apArg1);
    }
}
}   // namespace f4m_140abeec0

// @f4 0x140abeef0
namespace f4m_140abeef0 {
extern unsigned char DAT_145a667a0[];
extern void* DAT_145a66388;
void* FUN_140ac3170(void*, void*);

void FUN_140abeef0(void* apArg1)
{
    if (DAT_145a66388 == 0)
    {
        DAT_145a66388 = FUN_140ac3170(DAT_145a667a0, apArg1);
    }
}
}   // namespace f4m_140abeef0

// @f4 0x140abef20
namespace f4m_140abef20 {
extern unsigned char DAT_145a66420[];
extern void* DAT_145a66348;
void* FUN_140ac3220(void*, void*);

void FUN_140abef20(void* apArg1)
{
    if (DAT_145a66348 == 0)
    {
        DAT_145a66348 = FUN_140ac3220(DAT_145a66420, apArg1);
    }
}
}   // namespace f4m_140abef20

// @f4 0x140abef50
namespace f4m_140abef50 {
extern unsigned char DAT_145a66810[];
extern void* DAT_145a66390;
void* FUN_140ac32d0(void*, void*);

void FUN_140abef50(void* apArg1)
{
    if (DAT_145a66390 == 0)
    {
        DAT_145a66390 = FUN_140ac32d0(DAT_145a66810, apArg1);
    }
}
}   // namespace f4m_140abef50

// @f4 0x140abef80
namespace f4m_140abef80 {
extern unsigned char DAT_145a66730[];
extern void* DAT_145a66380;
void* FUN_140ac3380(void*, void*);

void FUN_140abef80(void* apArg1)
{
    if (DAT_145a66380 == 0)
    {
        DAT_145a66380 = FUN_140ac3380(DAT_145a66730, apArg1);
    }
}
}   // namespace f4m_140abef80

// @f4 0x140abefb0
namespace f4m_140abefb0 {
extern unsigned char DAT_145a663b0[];
extern void* DAT_145a66340;
void* FUN_140ac3430(void*, void*);

void FUN_140abefb0(void* apArg1)
{
    if (DAT_145a66340 == 0)
    {
        DAT_145a66340 = FUN_140ac3430(DAT_145a663b0, apArg1);
    }
}
}   // namespace f4m_140abefb0

// @f4 0x140abefe0
namespace f4m_140abefe0 {
extern unsigned char DAT_145a66650[];
extern void* DAT_145a66370;
void* FUN_140ac34e0(void*, void*);

void FUN_140abefe0(void* apArg1)
{
    if (DAT_145a66370 == 0)
    {
        DAT_145a66370 = FUN_140ac34e0(DAT_145a66650, apArg1);
    }
}
}   // namespace f4m_140abefe0
