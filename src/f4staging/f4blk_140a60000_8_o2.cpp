// src/f4staging/f4blk_140a60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a684c0
namespace f4m_140a684c0 {
class BSFixedString;
class BSFixedStringCS;
extern void FUN_141b41e60(BSFixedString*) throw();
extern void FUN_141b427e0(BSFixedStringCS*) throw();

class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};
class BSFixedStringCS {
    const void* entry;
public:
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};

struct XPChangeData {
    unsigned changeData[4];
};

template<class T> struct BSTOptional {
    T value;
    bool engaged;
    ~BSTOptional() {
        if (engaged) {
            value.~T();
            engaged = false;
        }
    }
};

class TESQuest;
class BGSQuestObjective;
struct MapMarkerData;
struct HUDNotificationEvent {
    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

namespace nsHUDTypes {
    class ObjectiveData {
        unsigned char objectiveState[16];
    };
}

extern nsHUDTypes::ObjectiveData* FUN_140b37b50(nsHUDTypes::ObjectiveData*, const HUDNotificationEvent&) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140a684c0
void BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>::ConstructItems<HUDNotificationEvent>(
    unsigned aiStartIndex, unsigned aiCount, HUDNotificationEvent aP0)
{
    nsHUDTypes::ObjectiveData* next = static_cast<nsHUDTypes::ObjectiveData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            FUN_140b37b50(next, aP0);
}
}   // namespace f4m_140a684c0

// @f4 0x140a685f0
namespace f4m_140a685f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a685f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a685f0

// @f4 0x140a68640
namespace f4m_140a68640 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68640(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68640

// @f4 0x140a68690
namespace f4m_140a68690 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68690(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68690

// @f4 0x140a686e0
namespace f4m_140a686e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a686e0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a686e0

// @f4 0x140a68730
namespace f4m_140a68730 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68730(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68730

// @f4 0x140a68780
namespace f4m_140a68780 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68780(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68780

// @f4 0x140a687d0
namespace f4m_140a687d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a687d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a687d0

// @f4 0x140a68820
namespace f4m_140a68820 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68820(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68820

// @f4 0x140a68870
namespace f4m_140a68870 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68870(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68870

// @f4 0x140a688c0
namespace f4m_140a688c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a688c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a688c0

// @f4 0x140a68910
namespace f4m_140a68910 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68910(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68910

// @f4 0x140a68960
namespace f4m_140a68960 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68960(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68960

// @f4 0x140a689b0
namespace f4m_140a689b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a689b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a689b0

// @f4 0x140a68a00
namespace f4m_140a68a00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68a00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68a00

// @f4 0x140a68a50
namespace f4m_140a68a50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68a50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68a50

// @f4 0x140a68aa0
namespace f4m_140a68aa0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68aa0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68aa0

// @f4 0x140a68af0
namespace f4m_140a68af0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68af0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68af0

// @f4 0x140a68b40
namespace f4m_140a68b40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68b40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68b40

// @f4 0x140a68b90
namespace f4m_140a68b90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68b90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68b90

// @f4 0x140a68be0
namespace f4m_140a68be0 {
struct PointerArray140a68be0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (index of the first element equal to item, or -1)
int PointerArray140a68be0_Find(PointerArray140a68be0* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a68be0

// @f4 0x140a68c30
namespace f4m_140a68c30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68c30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68c30

// @f4 0x140a68c80
namespace f4m_140a68c80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68c80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68c80

// @f4 0x140a68cd0
namespace f4m_140a68cd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a68cd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68cd0

// @f4 0x140a68d20
namespace f4m_140a68d20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a68d20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68d20

// @f4 0x140a68d70
namespace f4m_140a68d70 {
// addr: 0x140a68d70
// src: public symbol name, PC_PDB_2019 0x140a68d70
// BSTArray<NotificationInfo>::ForEachReverse with a functor that appends a copy of an event to the matching entry.

struct Event_140a68d70
{
    unsigned char data[0x40];
};

struct Info_140a68d70
{
    unsigned char pad00[0x18];
    unsigned char events[0x20];
    unsigned long long handle;
    unsigned char pad40[0x30];
};

struct Array_140a68d70
{
    Info_140a68d70* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int size;
};

struct EventData_140a68d70
{
    unsigned char pad00[0x10];
    unsigned long long handle;
};

struct Functor_140a68d70
{
    void* field00;
    EventData_140a68d70* event;
    bool* found;
};

Event_140a68d70* FUN_140a6c010(Event_140a68d70* apDest, const void* apSrc);
void FUN_140a67e80(void* apArray, Event_140a68d70* apItem);

int FUN_140a68d70(Array_140a68d70* apThis, Functor_140a68d70& arFunctor)
{
    int result = 1;
    for (int i = (int)apThis->size - 1; i >= 0; --i)
    {
        if (result != 1)
        {
            break;
        }
        Info_140a68d70& info = apThis->data[i];
        if (info.handle == arFunctor.event->handle)
        {
            Event_140a68d70 copy;
            FUN_140a67e80(info.events, FUN_140a6c010(&copy, arFunctor.event));
            *arFunctor.found = true;
        }
        result = (*arFunctor.found == false);
    }
    return result;
}
}   // namespace f4m_140a68d70

// @f4 0x140a68e10
namespace f4m_140a68e10 {
// Creates the shared instance on first use from the given argument.
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_145a64bf0;       // the instance
extern uint8_t DAT_145a64cc0[];   // its storage

void* FUN_140a6b6f0(void* storage, void* argument);

void FUN_140a68e10(void* argument)
{
    if (!DAT_145a64bf0)
        DAT_145a64bf0 = FUN_140a6b6f0(DAT_145a64cc0, argument);
}
}   // namespace f4m_140a68e10

// @f4 0x140a68e40
namespace f4m_140a68e40 {
extern unsigned char DAT_145a64f60[];
extern void* DAT_145a64c20;
void* FUN_140a6b7a0(void*, void*);

void FUN_140a68e40(void* apArg1)
{
    if (DAT_145a64c20 == 0)
    {
        DAT_145a64c20 = FUN_140a6b7a0(DAT_145a64f60, apArg1);
    }
}
}   // namespace f4m_140a68e40

// @f4 0x140a68e70
namespace f4m_140a68e70 {
extern unsigned char DAT_145a64e10[];
extern void* DAT_145a64c08;
void* FUN_140a6b850(void*, void*);

void FUN_140a68e70(void* apArg1)
{
    if (DAT_145a64c08 == 0)
    {
        DAT_145a64c08 = FUN_140a6b850(DAT_145a64e10, apArg1);
    }
}
}   // namespace f4m_140a68e70

// @f4 0x140a68ea0
namespace f4m_140a68ea0 {
extern unsigned char DAT_145a64da0[];
extern void* DAT_145a64c00;
void* FUN_140a6b900(void*, void*);

void FUN_140a68ea0(void* apArg1)
{
    if (DAT_145a64c00 == 0)
    {
        DAT_145a64c00 = FUN_140a6b900(DAT_145a64da0, apArg1);
    }
}
}   // namespace f4m_140a68ea0

// @f4 0x140a68ed0
namespace f4m_140a68ed0 {
extern unsigned char DAT_145a64d30[];
extern void* DAT_145a64bf8;
void* FUN_140a6b9b0(void*, void*);

void FUN_140a68ed0(void* apArg1)
{
    if (DAT_145a64bf8 == 0)
    {
        DAT_145a64bf8 = FUN_140a6b9b0(DAT_145a64d30, apArg1);
    }
}
}   // namespace f4m_140a68ed0

// @f4 0x140a68f00
namespace f4m_140a68f00 {
extern unsigned char DAT_145a64e80[];
extern void* DAT_145a64c10;
void* FUN_140a6ba60(void*, void*);

void FUN_140a68f00(void* apArg1)
{
    if (DAT_145a64c10 == 0)
    {
        DAT_145a64c10 = FUN_140a6ba60(DAT_145a64e80, apArg1);
    }
}
}   // namespace f4m_140a68f00

// @f4 0x140a68f30
namespace f4m_140a68f30 {
extern unsigned char DAT_145a64ef0[];
extern void* DAT_145a64c18;
void* FUN_140a6bb10(void*, void*);

void FUN_140a68f30(void* apArg1)
{
    if (DAT_145a64c18 == 0)
    {
        DAT_145a64c18 = FUN_140a6bb10(DAT_145a64ef0, apArg1);
    }
}
}   // namespace f4m_140a68f30

// @f4 0x140a68f60
namespace f4m_140a68f60 {
extern unsigned char DAT_145a64c50[];
extern void* DAT_145a64be8;
void* FUN_140a6bbc0(void*, void*);

void FUN_140a68f60(void* apArg1)
{
    if (DAT_145a64be8 == 0)
    {
        DAT_145a64be8 = FUN_140a6bbc0(DAT_145a64c50, apArg1);
    }
}
}   // namespace f4m_140a68f60

// @f4 0x140a68f90
namespace f4m_140a68f90 {
extern unsigned char DAT_145a650b0[];
extern void* DAT_145a64c38;
void* FUN_140a6bc70(void*, void*);

void FUN_140a68f90(void* apArg1)
{
    if (DAT_145a64c38 == 0)
    {
        DAT_145a64c38 = FUN_140a6bc70(DAT_145a650b0, apArg1);
    }
}
}   // namespace f4m_140a68f90

// @f4 0x140a68fc0
namespace f4m_140a68fc0 {
extern unsigned char DAT_145a65040[];
extern void* DAT_145a64c30;
void* FUN_140a6bd20(void*, void*);

void FUN_140a68fc0(void* apArg1)
{
    if (DAT_145a64c30 == 0)
    {
        DAT_145a64c30 = FUN_140a6bd20(DAT_145a65040, apArg1);
    }
}
}   // namespace f4m_140a68fc0

// @f4 0x140a68ff0
namespace f4m_140a68ff0 {
extern unsigned char DAT_145a64fd0[];
extern void* DAT_145a64c28;
void* FUN_140a6bdd0(void*, void*);

void FUN_140a68ff0(void* apArg1)
{
    if (DAT_145a64c28 == 0)
    {
        DAT_145a64c28 = FUN_140a6bdd0(DAT_145a64fd0, apArg1);
    }
}
}   // namespace f4m_140a68ff0
