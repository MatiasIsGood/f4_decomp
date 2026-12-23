// src/f4staging/f4blk_1407e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407e9060
namespace f4m_1407e9060 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab54;
extern char DAT_145a57e80;

void FUN_1407eb300();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9060(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb300();
    DAT_14374ab54 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e80, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9060

// @f4 0x1407e9100
namespace f4m_1407e9100 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab98;
extern char DAT_145a57cd8;

void FUN_1407eb380();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9100(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb380();
    DAT_14374ab98 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57cd8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9100

// @f4 0x1407e91a0
namespace f4m_1407e91a0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab58;
extern char DAT_145a57e68;

void FUN_1407eb480();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e91a0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb480();
    DAT_14374ab58 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e68, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e91a0

// @f4 0x1407e9240
namespace f4m_1407e9240 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab2c;
extern char DAT_145a57da0;

void FUN_1407eb580();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9240(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb580();
    DAT_14374ab2c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57da0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9240

// @f4 0x1407e92e0
namespace f4m_1407e92e0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab8c;
extern char DAT_145a57c90;

void FUN_1407eb730();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e92e0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb730();
    DAT_14374ab8c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c90, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e92e0

// @f4 0x1407e9380
namespace f4m_1407e9380 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab68;
extern char DAT_145a57f00;

void FUN_1407eb880();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9380(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb880();
    DAT_14374ab68 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57f00, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9380

// @f4 0x1407e9420
namespace f4m_1407e9420 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab28;
extern char DAT_145a57d88;

void FUN_1407eb980();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9420(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb980();
    DAT_14374ab28 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57d88, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9420

// @f4 0x1407e94c0
namespace f4m_1407e94c0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab18;
extern char DAT_145a57d20;

void FUN_1407eba00();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e94c0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eba00();
    DAT_14374ab18 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57d20, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e94c0

// @f4 0x1407e9560
namespace f4m_1407e9560 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab84;
extern char DAT_145a57c58;

void FUN_1407ebbb0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9560(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ebbb0();
    DAT_14374ab84 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c58, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9560

// @f4 0x1407e9600
namespace f4m_1407e9600 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab70;
extern char DAT_145a57be0;

void FUN_1407ebe20();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9600(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ebe20();
    DAT_14374ab70 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57be0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9600

// @f4 0x1407e96a0
namespace f4m_1407e96a0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab34;
extern char DAT_145a57dd0;

void FUN_1407ec090();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e96a0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ec090();
    DAT_14374ab34 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57dd0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e96a0

// @f4 0x1407e9740
namespace f4m_1407e9740 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab50;
extern char DAT_145a57e98;

void FUN_1407ec250();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e9740(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ec250();
    DAT_14374ab50 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e98, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e9740

// @f4 0x1407e97e0
namespace f4m_1407e97e0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab3c;
extern char DAT_145a57e00;

void FUN_1407ec2d0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e97e0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ec2d0();
    DAT_14374ab3c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e00, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e97e0

// @f4 0x1407e9af0
namespace f4m_1407e9af0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9af0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9af0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407e9af0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9af0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9af0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9af0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9af0Entry* slot = static_cast<Unknown1407e9af0Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9af0Array DAT_145a57e38;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407e9af0()
{
    DAT_145a57e38.Add(0, "ArestingGuard", DAT_142d02fdc);
    DAT_145a57e38.Add(0, "Criminal", DAT_142d02fe0);
    DAT_145a57e38.Add(2, "Location", DAT_142d02fec);
    DAT_145a57e38.Add(3, "iCrimeType", DAT_142d02ff0);
}
}   // namespace f4m_1407e9af0

// @f4 0x1407e9ca0
namespace f4m_1407e9ca0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9ca0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9ca0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407e9ca0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9ca0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9ca0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9ca0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9ca0Entry* slot = static_cast<Unknown1407e9ca0Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9ca0Array DAT_145a57eb0;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407e9ca0()
{
    DAT_145a57eb0.Add(0, "ActorSeesObject", DAT_142d02fdc);
    DAT_145a57eb0.Add(0, "Object", DAT_142d02fe0);
    DAT_145a57eb0.Add(2, "Location", DAT_142d02fec);
    DAT_145a57eb0.Add(3, "iCommanded", DAT_142d02ff0);
}
}   // namespace f4m_1407e9ca0

// @f4 0x1407e9e50
namespace f4m_1407e9e50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9e50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407e9e50Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407e9e50Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9e50Array {
    Unknown1407e9e50Entry* Data() const { return static_cast<Unknown1407e9e50Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9e50Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407e9e50Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9e50Array DAT_145a57d58;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Actor" and "Gold Value" entries to the list.
void FUN_1407e9e50()
{
    DAT_145a57d58.Add(0, "Actor", DAT_142d02fdc);
    DAT_145a57d58.Add(3, "Gold Value", DAT_142d02ff0);
}
}   // namespace f4m_1407e9e50

// @f4 0x1407e9f50
namespace f4m_1407e9f50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9f50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e9f50Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407e9f50Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e9f50Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e9f50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e9f50Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e9f50Entry* slot = static_cast<Unknown1407e9f50Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e9f50Array DAT_145a57e50;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407e9f50()
{
    DAT_145a57e50.Add(0, "CastingActor", DAT_142d02fdc);
    DAT_145a57e50.Add(0, "SpellTarget", DAT_142d02fe0);
    DAT_145a57e50.Add(2, "Location", DAT_142d02fec);
    DAT_145a57e50.Add(1, "SpellForm", DAT_142d03114);
}
}   // namespace f4m_1407e9f50
