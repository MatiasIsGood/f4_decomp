// src/f4staging/f4blk_1407e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1407eb040
namespace f4m_1407eb040 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb040Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb040Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eb040Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb040Array {
    Unknown1407eb040Entry* Data() const { return static_cast<Unknown1407eb040Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb040Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb040Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb040Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb040Array DAT_145a57ec8;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Actor in IronSights" and "Weapon Aimed" entries to the list.
void FUN_1407eb040()
{
    DAT_145a57ec8.Add(0, "Actor in IronSights", DAT_142d02fdc);
    DAT_145a57ec8.Add(1, "Weapon Aimed", DAT_142d03114);
}
}   // namespace f4m_1407eb040

// @f4 0x1407eb300
namespace f4m_1407eb300 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb300Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eb300Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb300Array {
    Unknown1407eb300Entry* Data() const { return static_cast<Unknown1407eb300Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb300Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb300Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb300Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb300Array DAT_145a57e80;
extern const char DAT_142d02fec[];

// Adds the "Location" entry to the list.
void FUN_1407eb300()
{
    DAT_145a57e80.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407eb300

// @f4 0x1407eb380
namespace f4m_1407eb380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb380Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eb380Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb380Array {
    Unknown1407eb380Entry* Data() const { return static_cast<Unknown1407eb380Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb380Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb380Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb380Array DAT_145a57cd8;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Actor" and "Voice Power" entries to the list.
void FUN_1407eb380()
{
    DAT_145a57cd8.Add(0, "Actor", DAT_142d02fdc);
    DAT_145a57cd8.Add(1, "Voice Power", DAT_142d03114);
}
}   // namespace f4m_1407eb380

// @f4 0x1407eb580
namespace f4m_1407eb580 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb580Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407eb580Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407eb580Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb580Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb580Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb580Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eb580Entry* slot = static_cast<Unknown1407eb580Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb580Array DAT_145a57da0;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407eb580()
{
    DAT_145a57da0.Add(0, "hCriminal", DAT_142d02fdc);
    DAT_145a57da0.Add(0, "hGuard", DAT_142d02fe0);
    DAT_145a57da0.Add(1, "pCrimeGroup", DAT_142d03114);
    DAT_145a57da0.Add(3, "Crime Gold", DAT_142d02ff0);
}
}   // namespace f4m_1407eb580

// @f4 0x1407eb730
namespace f4m_1407eb730 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb730Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown1407eb730Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown1407eb730Entry* FUN_1407ee2a0(Unknown1407eb730Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb730Array {
    Unknown1407eb730Entry* Data() const { return static_cast<Unknown1407eb730Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown1407eb730Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb730Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eb730Entry* entry = &Data()[index];
            if (entry) {
                FUN_1407ee2a0(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb730Array DAT_145a57c90;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02ff0[];

// Fills the table of entries.
void FUN_1407eb730()
{
    DAT_145a57c90.Add(0, "Actor", DAT_142d02fdc);
    DAT_145a57c90.Add(0, "Lock Object", DAT_142d02fe0);
    DAT_145a57c90.Add(3, "Is Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407eb730

// @f4 0x1407eb880
namespace f4m_1407eb880 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb880Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eb880Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eb880Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb880Array {
    Unknown1407eb880Entry* Data() const { return static_cast<Unknown1407eb880Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eb880Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eb880Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eb880Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb880Array DAT_145a57f00;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Target" and "Success" entries to the list.
void FUN_1407eb880()
{
    DAT_145a57f00.Add(0, "Target", DAT_142d02fdc);
    DAT_145a57f00.Add(3, "Success", DAT_142d02ff0);
}
}   // namespace f4m_1407eb880

// @f4 0x1407eb980
namespace f4m_1407eb980 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* DAT_145a57d88;
extern uint32_t DAT_145a57d90;
extern uint32_t DAT_145a57d98;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_1407ee2a0(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void FUN_1407eb980() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &DAT_145a57d88;
    uint32_t idx = FUN_141b10d80(&DAT_145a57d98, &functor, DAT_145a57d90, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(DAT_145a57d88) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            FUN_1407ee2a0(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eb980

// @f4 0x1407eba00
namespace f4m_1407eba00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eba00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407eba00Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407eba00Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407eba00Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eba00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eba00Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407eba00Entry* slot = static_cast<Unknown1407eba00Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eba00Array DAT_145a57d20;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407eba00()
{
    DAT_145a57d20.Add(0, "NPC 1", DAT_142d02fdc);
    DAT_145a57d20.Add(0, "NPC 2", DAT_142d02fe0);
    DAT_145a57d20.Add(3, "Old Relationship", DAT_142d02ff0);
    DAT_145a57d20.Add(3, "New Relationship", DAT_142d03008);
}
}   // namespace f4m_1407eba00
