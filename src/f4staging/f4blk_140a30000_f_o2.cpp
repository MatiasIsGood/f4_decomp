// src/f4staging/f4blk_140a30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a3f010
namespace f4m_140a3f010 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a413d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61fb0;   // the static object
extern LazyResult* DAT_145a61bb0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f010(LazyArgument* argument)
{
    if (!DAT_145a61bb0) {
        DAT_145a61bb0 = FUN_140a413d0(&DAT_145a61fb0, argument);
    }
}
}   // namespace f4m_140a3f010

// @f4 0x140a3f040
namespace f4m_140a3f040 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41480(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61df0;   // the static object
extern LazyResult* DAT_145a61b90;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f040(LazyArgument* argument)
{
    if (!DAT_145a61b90) {
        DAT_145a61b90 = FUN_140a41480(&DAT_145a61df0, argument);
    }
}
}   // namespace f4m_140a3f040

// @f4 0x140a3f070
namespace f4m_140a3f070 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41530(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d10;   // the static object
extern LazyResult* DAT_145a61b80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f070(LazyArgument* argument)
{
    if (!DAT_145a61b80) {
        DAT_145a61b80 = FUN_140a41530(&DAT_145a61d10, argument);
    }
}
}   // namespace f4m_140a3f070

// @f4 0x140a3f0a0
namespace f4m_140a3f0a0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a415e0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62020;   // the static object
extern LazyResult* DAT_145a61bb8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f0a0(LazyArgument* argument)
{
    if (!DAT_145a61bb8) {
        DAT_145a61bb8 = FUN_140a415e0(&DAT_145a62020, argument);
    }
}
}   // namespace f4m_140a3f0a0

// @f4 0x140a3f0d0
namespace f4m_140a3f0d0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41690(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ed0;   // the static object
extern LazyResult* DAT_145a61ba0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f0d0(LazyArgument* argument)
{
    if (!DAT_145a61ba0) {
        DAT_145a61ba0 = FUN_140a41690(&DAT_145a61ed0, argument);
    }
}
}   // namespace f4m_140a3f0d0

// @f4 0x140a3f100
namespace f4m_140a3f100 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a40fb0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61bc0;   // the static object
extern LazyResult* DAT_145a61b68;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f100(LazyArgument* argument)
{
    if (!DAT_145a61b68) {
        DAT_145a61b68 = FUN_140a40fb0(&DAT_145a61bc0, argument);
    }
}
}   // namespace f4m_140a3f100

// @f4 0x140a3f130
namespace f4m_140a3f130 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41060(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ca0;   // the static object
extern LazyResult* DAT_145a61b78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f130(LazyArgument* argument)
{
    if (!DAT_145a61b78) {
        DAT_145a61b78 = FUN_140a41060(&DAT_145a61ca0, argument);
    }
}
}   // namespace f4m_140a3f130

// @f4 0x140a3f160
namespace f4m_140a3f160 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41110(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61e60;   // the static object
extern LazyResult* DAT_145a61b98;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f160(LazyArgument* argument)
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = FUN_140a41110(&DAT_145a61e60, argument);
    }
}
}   // namespace f4m_140a3f160

// @f4 0x140a3f190
namespace f4m_140a3f190 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a411c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d80;   // the static object
extern LazyResult* DAT_145a61b88;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f190(LazyArgument* argument)
{
    if (!DAT_145a61b88) {
        DAT_145a61b88 = FUN_140a411c0(&DAT_145a61d80, argument);
    }
}
}   // namespace f4m_140a3f190

// @f4 0x140a3f1c0
namespace f4m_140a3f1c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41270(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61c30;   // the static object
extern LazyResult* DAT_145a61b70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f1c0(LazyArgument* argument)
{
    if (!DAT_145a61b70) {
        DAT_145a61b70 = FUN_140a41270(&DAT_145a61c30, argument);
    }
}
}   // namespace f4m_140a3f1c0

// @f4 0x140a3f1f0
namespace f4m_140a3f1f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41320(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61f40;   // the static object
extern LazyResult* DAT_145a61ba8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f1f0(LazyArgument* argument)
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = FUN_140a41320(&DAT_145a61f40, argument);
    }
}
}   // namespace f4m_140a3f1f0

// @f4 0x140a3f220
namespace f4m_140a3f220 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a413d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61fb0;   // the static object
extern LazyResult* DAT_145a61bb0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f220(LazyArgument* argument)
{
    if (!DAT_145a61bb0) {
        DAT_145a61bb0 = FUN_140a413d0(&DAT_145a61fb0, argument);
    }
}
}   // namespace f4m_140a3f220

// @f4 0x140a3f250
namespace f4m_140a3f250 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41480(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61df0;   // the static object
extern LazyResult* DAT_145a61b90;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f250(LazyArgument* argument)
{
    if (!DAT_145a61b90) {
        DAT_145a61b90 = FUN_140a41480(&DAT_145a61df0, argument);
    }
}
}   // namespace f4m_140a3f250

// @f4 0x140a3f280
namespace f4m_140a3f280 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41530(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d10;   // the static object
extern LazyResult* DAT_145a61b80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f280(LazyArgument* argument)
{
    if (!DAT_145a61b80) {
        DAT_145a61b80 = FUN_140a41530(&DAT_145a61d10, argument);
    }
}
}   // namespace f4m_140a3f280

// @f4 0x140a3f2b0
namespace f4m_140a3f2b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a415e0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62020;   // the static object
extern LazyResult* DAT_145a61bb8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f2b0(LazyArgument* argument)
{
    if (!DAT_145a61bb8) {
        DAT_145a61bb8 = FUN_140a415e0(&DAT_145a62020, argument);
    }
}
}   // namespace f4m_140a3f2b0

// @f4 0x140a3f2e0
namespace f4m_140a3f2e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41690(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ed0;   // the static object
extern LazyResult* DAT_145a61ba0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3f2e0(LazyArgument* argument)
{
    if (!DAT_145a61ba0) {
        DAT_145a61ba0 = FUN_140a41690(&DAT_145a61ed0, argument);
    }
}
}   // namespace f4m_140a3f2e0

// @f4 0x140a3f370
namespace f4m_140a3f370 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f370(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f370

// @f4 0x140a3f3d0
namespace f4m_140a3f3d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f3d0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f3d0

// @f4 0x140a3f430
namespace f4m_140a3f430 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f430(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f430

// @f4 0x140a3f490
namespace f4m_140a3f490 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f490(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f490

// @f4 0x140a3f4f0
namespace f4m_140a3f4f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f4f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f4f0

// @f4 0x140a3f550
namespace f4m_140a3f550 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f550(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f550

// @f4 0x140a3f5b0
namespace f4m_140a3f5b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f5b0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f5b0

// @f4 0x140a3f610
namespace f4m_140a3f610 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f610(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f610

// @f4 0x140a3f670
namespace f4m_140a3f670 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f670(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f670

// @f4 0x140a3f6d0
namespace f4m_140a3f6d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_140a3f6d0(void* const& item) const;
};

bool PointerArray::FUN_140a3f6d0(void* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void* const*>(data)[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_140a3f6d0

// @f4 0x140a3f730
namespace f4m_140a3f730 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f730(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f730

// @f4 0x140a3f790
namespace f4m_140a3f790 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f790(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f790

// @f4 0x140a3f7f0
namespace f4m_140a3f7f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f7f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f7f0

// @f4 0x140a3f850
namespace f4m_140a3f850 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f850(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f850

// @f4 0x140a3f8b0
namespace f4m_140a3f8b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f8b0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f8b0

// @f4 0x140a3f910
namespace f4m_140a3f910 {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_140a3f910(Element* const& item) const;
};

// Returns whether the array holds the given pointer.
bool ElementArray::FUN_140a3f910(Element* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<Element**>(data)[i] == item)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f910

// @f4 0x140a3f970
namespace f4m_140a3f970 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f970(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f970

// @f4 0x140a3f9d0
namespace f4m_140a3f9d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3f9d0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f9d0

// @f4 0x140a3fa30
namespace f4m_140a3fa30 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3fa30(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fa30

// @f4 0x140a3fa90
namespace f4m_140a3fa90 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3fa90(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fa90

// @f4 0x140a3faf0
namespace f4m_140a3faf0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3faf0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3faf0

// @f4 0x140a3fb50
namespace f4m_140a3fb50 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a3fb50(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fb50

// @f4 0x140a3fbb0
namespace f4m_140a3fbb0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b98;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61e60;
Owner* FUN_140a41110(Pool* pool, Part* part);
void FUN_140a450c0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a3fbb0(Item* item)
{
    if (!DAT_145a61b98)
        DAT_145a61b98 = FUN_140a41110(&DAT_145a61e60, &DAT_1458cec18->part);
    FUN_140a450c0(&DAT_145a61b98->part, item);
}
}   // namespace f4m_140a3fbb0

// @f4 0x140a3fc00
namespace f4m_140a3fc00 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b88;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61d80;
Owner* FUN_140a411c0(Pool* pool, Part* part);
void FUN_140a453c0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a3fc00(Item* item)
{
    if (!DAT_145a61b88)
        DAT_145a61b88 = FUN_140a411c0(&DAT_145a61d80, &DAT_1458cec18->part);
    FUN_140a453c0(&DAT_145a61b88->part, item);
}
}   // namespace f4m_140a3fc00

// @f4 0x140a3fc50
namespace f4m_140a3fc50 {
struct Manager140a3fc50 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fc50 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fc50* DAT_145a61ba8;
extern Source140a3fc50* DAT_1458cec18;
extern char DAT_145a61f40[];
Manager140a3fc50* FUN_140a41320(void* storage, void* source);
void FUN_140a456c0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a3fc50(void* item)
{
    Manager140a3fc50* manager = DAT_145a61ba8;
    if (manager == NULL)
    {
        manager = FUN_140a41320(DAT_145a61f40, DAT_1458cec18->data);
        DAT_145a61ba8 = manager;
    }
    FUN_140a456c0(manager->items, item);
}
}   // namespace f4m_140a3fc50

// @f4 0x140a3fca0
namespace f4m_140a3fca0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61bb0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61fb0;
Owner* FUN_140a413d0(Pool* pool, Part* part);
void FUN_140a459c0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a3fca0(Item* item)
{
    if (!DAT_145a61bb0)
        DAT_145a61bb0 = FUN_140a413d0(&DAT_145a61fb0, &DAT_1458cec18->part);
    FUN_140a459c0(&DAT_145a61bb0->part, item);
}
}   // namespace f4m_140a3fca0

// @f4 0x140a3fcf0
namespace f4m_140a3fcf0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61bb8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a62020;
Owner* FUN_140a415e0(Pool* pool, Part* part);
void FUN_140a45cc0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a3fcf0(Item* item)
{
    if (!DAT_145a61bb8)
        DAT_145a61bb8 = FUN_140a415e0(&DAT_145a62020, &DAT_1458cec18->part);
    FUN_140a45cc0(&DAT_145a61bb8->part, item);
}
}   // namespace f4m_140a3fcf0

// @f4 0x140a3fd40
namespace f4m_140a3fd40 {
struct Manager140a3fd40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fd40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fd40* DAT_145a61b68;
extern Source140a3fd40* DAT_1458cec18;
extern char DAT_145a61bc0[];
Manager140a3fd40* FUN_140a40fb0(void* storage, void* source);
void FUN_140a46a80(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a3fd40(void* item)
{
    Manager140a3fd40* manager = DAT_145a61b68;
    if (manager == NULL)
    {
        manager = FUN_140a40fb0(DAT_145a61bc0, DAT_1458cec18->data);
        DAT_145a61b68 = manager;
    }
    FUN_140a46a80(manager->items, item);
}
}   // namespace f4m_140a3fd40

// @f4 0x140a3fd90
namespace f4m_140a3fd90 {
struct Manager140a3fd90 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fd90 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fd90* DAT_145a61b78;
extern Source140a3fd90* DAT_1458cec18;
extern char DAT_145a61ca0[];
Manager140a3fd90* FUN_140a41060(void* storage, void* source);
void FUN_140a46c30(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a3fd90(void* item)
{
    Manager140a3fd90* manager = DAT_145a61b78;
    if (manager == NULL)
    {
        manager = FUN_140a41060(DAT_145a61ca0, DAT_1458cec18->data);
        DAT_145a61b78 = manager;
    }
    FUN_140a46c30(manager->items, item);
}
}   // namespace f4m_140a3fd90

// @f4 0x140a3fe30
namespace f4m_140a3fe30 {
extern unsigned __int64 DAT_1458cec18;
extern unsigned __int64 DAT_145a61b90;
extern unsigned char DAT_145a61df0[];

__int64 FUN_140a41480(__int64, __int64);  // BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::EventSource<HUDMessageDisplayDataEvent>
void FUN_140a46f90(__int64, __int64);  // BSTEventSource<HUDMessageDisplayDataEvent>::RegisterSink

// BSTGlobalEvent::RegisterSink<HUDMessageDisplayDataEvent>  // src: PDB 1.10.155
void FUN_140a3fe30(void* apSink)
{
    __int64 v1 = DAT_145a61b90;
    if ( !v1 )
    {
        v1 = FUN_140a41480((__int64)DAT_145a61df0, DAT_1458cec18 + 16);
        DAT_145a61b90 = v1;
    }
    FUN_140a46f90(v1 + 16, (__int64)apSink);
}
}   // namespace f4m_140a3fe30

// @f4 0x140a3fed0
namespace f4m_140a3fed0 {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* DAT_145a61ba0;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61ed0;

EventRegistry* FUN_140a41690(EventRegistry* storage, EventSource* parent);
void FUN_140a472f0(EventSource* source, EventSink* sink);

void FUN_140a3fed0(EventSink* sink)
{
    EventRegistry* registry = DAT_145a61ba0;
    if (!registry)
    {
        registry = FUN_140a41690(&DAT_145a61ed0, &DAT_1458cec18->source);
        DAT_145a61ba0 = registry;
    }

    return FUN_140a472f0(&registry->source, sink);
}
}   // namespace f4m_140a3fed0

// @f4 0x140a3ffe0
namespace f4m_140a3ffe0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a3ffe0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a3ffe0
