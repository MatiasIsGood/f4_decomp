// src/f4staging/f4blk_140a30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a3e320
namespace f4m_140a3e320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3e320(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3e320

// @f4 0x140a3e3a0
namespace f4m_140a3e3a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3e3a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3e3a0

// @f4 0x140a3e430
namespace f4m_140a3e430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a3e430(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a3e430

// @f4 0x140a3e480
namespace f4m_140a3e480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a3e480(ManagedObject* const& object)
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
}   // namespace f4m_140a3e480

// @f4 0x140a3e500
namespace f4m_140a3e500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a3e500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3e500

// @f4 0x140a3e520
namespace f4m_140a3e520 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a3e520(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3e520

// @f4 0x140a3e810
namespace f4m_140a3e810 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3e810(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e810

// @f4 0x140a3e860
namespace f4m_140a3e860 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3e860(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e860

// @f4 0x140a3e8b0
namespace f4m_140a3e8b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3e8b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e8b0

// @f4 0x140a3e900
namespace f4m_140a3e900 {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int FUN_140a3e900(Element* const& item) const;
};

// Returns the index of the first entry equal to item, or -1 when the array does not hold it.
int ElementArray::FUN_140a3e900(Element* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<Element**>(data)[i] == item) {
            index = static_cast<int>(i);
        }
    }
    return index;
}
}   // namespace f4m_140a3e900

// @f4 0x140a3e950
namespace f4m_140a3e950 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3e950(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e950

// @f4 0x140a3e9a0
namespace f4m_140a3e9a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3e9a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e9a0

// @f4 0x140a3e9f0
namespace f4m_140a3e9f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3e9f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e9f0

// @f4 0x140a3ea40
namespace f4m_140a3ea40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3ea40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ea40

// @f4 0x140a3ea90
namespace f4m_140a3ea90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3ea90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ea90

// @f4 0x140a3eae0
namespace f4m_140a3eae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3eae0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eae0

// @f4 0x140a3eb30
namespace f4m_140a3eb30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3eb30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eb30

// @f4 0x140a3eb80
namespace f4m_140a3eb80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3eb80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eb80

// @f4 0x140a3ebd0
namespace f4m_140a3ebd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3ebd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ebd0

// @f4 0x140a3ec20
namespace f4m_140a3ec20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3ec20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ec20

// @f4 0x140a3ec70
namespace f4m_140a3ec70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3ec70(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ec70

// @f4 0x140a3ecc0
namespace f4m_140a3ecc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3ecc0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ecc0

// @f4 0x140a3ed10
namespace f4m_140a3ed10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3ed10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ed10

// @f4 0x140a3ed60
namespace f4m_140a3ed60 {
struct ArrayItem;

// BSTArray<ArrayItem*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayItem** items() const { return static_cast<ArrayItem**>(data); }
};

// Index of the first element equal to item, or -1.
int FUN_140a3ed60(const ItemArray* array, ArrayItem* const* item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i)
    {
        if (array->items()[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a3ed60

// @f4 0x140a3edb0
namespace f4m_140a3edb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3edb0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3edb0

// @f4 0x140a3ee00
namespace f4m_140a3ee00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3ee00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ee00

// @f4 0x140a3ee50
namespace f4m_140a3ee50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a3ee50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ee50

// @f4 0x140a3eea0
namespace f4m_140a3eea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a3eea0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eea0

// @f4 0x140a3eef0
namespace f4m_140a3eef0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a40fb0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61bc0;   // the static object
extern LazyResult* DAT_145a61b68;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3eef0(LazyArgument* argument)
{
    if (!DAT_145a61b68) {
        DAT_145a61b68 = FUN_140a40fb0(&DAT_145a61bc0, argument);
    }
}
}   // namespace f4m_140a3eef0

// @f4 0x140a3ef20
namespace f4m_140a3ef20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41060(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ca0;   // the static object
extern LazyResult* DAT_145a61b78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3ef20(LazyArgument* argument)
{
    if (!DAT_145a61b78) {
        DAT_145a61b78 = FUN_140a41060(&DAT_145a61ca0, argument);
    }
}
}   // namespace f4m_140a3ef20

// @f4 0x140a3ef50
namespace f4m_140a3ef50 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41110(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61e60;   // the static object
extern LazyResult* DAT_145a61b98;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3ef50(LazyArgument* argument)
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = FUN_140a41110(&DAT_145a61e60, argument);
    }
}
}   // namespace f4m_140a3ef50

// @f4 0x140a3ef80
namespace f4m_140a3ef80 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a411c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d80;   // the static object
extern LazyResult* DAT_145a61b88;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3ef80(LazyArgument* argument)
{
    if (!DAT_145a61b88) {
        DAT_145a61b88 = FUN_140a411c0(&DAT_145a61d80, argument);
    }
}
}   // namespace f4m_140a3ef80

// @f4 0x140a3efb0
namespace f4m_140a3efb0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41270(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61c30;   // the static object
extern LazyResult* DAT_145a61b70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3efb0(LazyArgument* argument)
{
    if (!DAT_145a61b70) {
        DAT_145a61b70 = FUN_140a41270(&DAT_145a61c30, argument);
    }
}
}   // namespace f4m_140a3efb0

// @f4 0x140a3efe0
namespace f4m_140a3efe0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a41320(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61f40;   // the static object
extern LazyResult* DAT_145a61ba8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a3efe0(LazyArgument* argument)
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = FUN_140a41320(&DAT_145a61f40, argument);
    }
}
}   // namespace f4m_140a3efe0
