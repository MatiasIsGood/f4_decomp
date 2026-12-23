// src/f4staging/f4blk_140a10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a10350
namespace f4m_140a10350 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10350(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10350

// @f4 0x140a103a0
namespace f4m_140a103a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a103a0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a103a0

// @f4 0x140a103f0
namespace f4m_140a103f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a103f0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a103f0

// @f4 0x140a10440
namespace f4m_140a10440 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a10440(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10440

// @f4 0x140a10490
namespace f4m_140a10490 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10490(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10490

// @f4 0x140a104e0
namespace f4m_140a104e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a104e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a104e0

// @f4 0x140a10530
namespace f4m_140a10530 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10530(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10530

// @f4 0x140a10580
namespace f4m_140a10580 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a10580(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10580

// @f4 0x140a105d0
namespace f4m_140a105d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a105d0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a105d0

// @f4 0x140a10620
namespace f4m_140a10620 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a10620(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10620

// @f4 0x140a10670
namespace f4m_140a10670 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10670(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10670

// @f4 0x140a106c0
namespace f4m_140a106c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a106c0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a106c0

// @f4 0x140a10710
namespace f4m_140a10710 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10710(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10710

// @f4 0x140a10760
namespace f4m_140a10760 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a10760(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10760

// @f4 0x140a107b0
namespace f4m_140a107b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a107b0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a107b0

// @f4 0x140a10800
namespace f4m_140a10800 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a10800(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10800

// @f4 0x140a10850
namespace f4m_140a10850 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a10850(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10850

// @f4 0x140a108a0
namespace f4m_140a108a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a108a0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a108a0

// @f4 0x140a108f0
namespace f4m_140a108f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12710(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a605a0;   // the static object
extern LazyResult* DAT_145a60558;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a108f0(LazyArgument* argument)
{
    if (!DAT_145a60558) {
        DAT_145a60558 = FUN_140a12710(&DAT_145a605a0, argument);
    }
}
}   // namespace f4m_140a108f0

// @f4 0x140a10920
namespace f4m_140a10920 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a127c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60680;   // the static object
extern LazyResult* DAT_145a60568;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10920(LazyArgument* argument)
{
    if (!DAT_145a60568) {
        DAT_145a60568 = FUN_140a127c0(&DAT_145a60680, argument);
    }
}
}   // namespace f4m_140a10920

// @f4 0x140a10950
namespace f4m_140a10950 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12870(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60840;   // the static object
extern LazyResult* DAT_145a60588;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10950(LazyArgument* argument)
{
    if (!DAT_145a60588) {
        DAT_145a60588 = FUN_140a12870(&DAT_145a60840, argument);
    }
}
}   // namespace f4m_140a10950

// @f4 0x140a10980
namespace f4m_140a10980 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12920(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60920;   // the static object
extern LazyResult* DAT_145a60598;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10980(LazyArgument* argument)
{
    if (!DAT_145a60598) {
        DAT_145a60598 = FUN_140a12920(&DAT_145a60920, argument);
    }
}
}   // namespace f4m_140a10980

// @f4 0x140a109b0
namespace f4m_140a109b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a129d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60760;   // the static object
extern LazyResult* DAT_145a60578;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a109b0(LazyArgument* argument)
{
    if (!DAT_145a60578) {
        DAT_145a60578 = FUN_140a129d0(&DAT_145a60760, argument);
    }
}
}   // namespace f4m_140a109b0

// @f4 0x140a109e0
namespace f4m_140a109e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12a80(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60610;   // the static object
extern LazyResult* DAT_145a60560;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a109e0(LazyArgument* argument)
{
    if (!DAT_145a60560) {
        DAT_145a60560 = FUN_140a12a80(&DAT_145a60610, argument);
    }
}
}   // namespace f4m_140a109e0

// @f4 0x140a10a10
namespace f4m_140a10a10 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12b30(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a607d0;   // the static object
extern LazyResult* DAT_145a60580;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10a10(LazyArgument* argument)
{
    if (!DAT_145a60580) {
        DAT_145a60580 = FUN_140a12b30(&DAT_145a607d0, argument);
    }
}
}   // namespace f4m_140a10a10

// @f4 0x140a10a40
namespace f4m_140a10a40 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12be0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a608b0;   // the static object
extern LazyResult* DAT_145a60590;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10a40(LazyArgument* argument)
{
    if (!DAT_145a60590) {
        DAT_145a60590 = FUN_140a12be0(&DAT_145a608b0, argument);
    }
}
}   // namespace f4m_140a10a40

// @f4 0x140a10a70
namespace f4m_140a10a70 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12c90(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a606f0;   // the static object
extern LazyResult* DAT_145a60570;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10a70(LazyArgument* argument)
{
    if (!DAT_145a60570) {
        DAT_145a60570 = FUN_140a12c90(&DAT_145a606f0, argument);
    }
}
}   // namespace f4m_140a10a70

// @f4 0x140a10aa0
namespace f4m_140a10aa0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12710(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a605a0;   // the static object
extern LazyResult* DAT_145a60558;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10aa0(LazyArgument* argument)
{
    if (!DAT_145a60558) {
        DAT_145a60558 = FUN_140a12710(&DAT_145a605a0, argument);
    }
}
}   // namespace f4m_140a10aa0

// @f4 0x140a10ad0
namespace f4m_140a10ad0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a127c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60680;   // the static object
extern LazyResult* DAT_145a60568;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10ad0(LazyArgument* argument)
{
    if (!DAT_145a60568) {
        DAT_145a60568 = FUN_140a127c0(&DAT_145a60680, argument);
    }
}
}   // namespace f4m_140a10ad0

// @f4 0x140a10b00
namespace f4m_140a10b00 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12870(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60840;   // the static object
extern LazyResult* DAT_145a60588;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10b00(LazyArgument* argument)
{
    if (!DAT_145a60588) {
        DAT_145a60588 = FUN_140a12870(&DAT_145a60840, argument);
    }
}
}   // namespace f4m_140a10b00

// @f4 0x140a10b30
namespace f4m_140a10b30 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12920(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60920;   // the static object
extern LazyResult* DAT_145a60598;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10b30(LazyArgument* argument)
{
    if (!DAT_145a60598) {
        DAT_145a60598 = FUN_140a12920(&DAT_145a60920, argument);
    }
}
}   // namespace f4m_140a10b30

// @f4 0x140a10b60
namespace f4m_140a10b60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a129d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60760;   // the static object
extern LazyResult* DAT_145a60578;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10b60(LazyArgument* argument)
{
    if (!DAT_145a60578) {
        DAT_145a60578 = FUN_140a129d0(&DAT_145a60760, argument);
    }
}
}   // namespace f4m_140a10b60

// @f4 0x140a10b90
namespace f4m_140a10b90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12a80(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60610;   // the static object
extern LazyResult* DAT_145a60560;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10b90(LazyArgument* argument)
{
    if (!DAT_145a60560) {
        DAT_145a60560 = FUN_140a12a80(&DAT_145a60610, argument);
    }
}
}   // namespace f4m_140a10b90

// @f4 0x140a10bc0
namespace f4m_140a10bc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12b30(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a607d0;   // the static object
extern LazyResult* DAT_145a60580;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10bc0(LazyArgument* argument)
{
    if (!DAT_145a60580) {
        DAT_145a60580 = FUN_140a12b30(&DAT_145a607d0, argument);
    }
}
}   // namespace f4m_140a10bc0

// @f4 0x140a10bf0
namespace f4m_140a10bf0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12be0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a608b0;   // the static object
extern LazyResult* DAT_145a60590;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10bf0(LazyArgument* argument)
{
    if (!DAT_145a60590) {
        DAT_145a60590 = FUN_140a12be0(&DAT_145a608b0, argument);
    }
}
}   // namespace f4m_140a10bf0

// @f4 0x140a10c20
namespace f4m_140a10c20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a12c90(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a606f0;   // the static object
extern LazyResult* DAT_145a60570;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a10c20(LazyArgument* argument)
{
    if (!DAT_145a60570) {
        DAT_145a60570 = FUN_140a12c90(&DAT_145a606f0, argument);
    }
}
}   // namespace f4m_140a10c20

// @f4 0x140a10c50
namespace f4m_140a10c50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10c50(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10c50

// @f4 0x140a10cb0
namespace f4m_140a10cb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10cb0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10cb0

// @f4 0x140a10d10
namespace f4m_140a10d10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10d10(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10d10

// @f4 0x140a10d70
namespace f4m_140a10d70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10d70(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10d70

// @f4 0x140a10dd0
namespace f4m_140a10dd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10dd0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10dd0

// @f4 0x140a10e30
namespace f4m_140a10e30 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10e30(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10e30

// @f4 0x140a10e90
namespace f4m_140a10e90 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10e90(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10e90

// @f4 0x140a10ef0
namespace f4m_140a10ef0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10ef0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10ef0

// @f4 0x140a10f50
namespace f4m_140a10f50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10f50(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10f50

// @f4 0x140a10fb0
namespace f4m_140a10fb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a10fb0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10fb0
