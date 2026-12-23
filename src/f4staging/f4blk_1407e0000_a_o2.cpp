// src/f4staging/f4blk_1407e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1407ea100
namespace f4m_1407ea100 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea100Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ea100Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407ea100Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fec[];
extern const char DAT_142d030c0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea100Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea100Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea100Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea100Entry* slot = static_cast<Unknown1407ea100Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea100Array DAT_145a57ba8;

// Fills the table with the Actor, Old Location and New Location entries.
void FUN_1407ea100()
{
    DAT_145a57ba8.Add(0, "Actor", DAT_142d02fdc);
    DAT_145a57ba8.Add(2, "Old Location", DAT_142d02fec);
    DAT_145a57ba8.Add(2, "New Location", DAT_142d030c0);
}
}   // namespace f4m_1407ea100

// @f4 0x1407ea260
namespace f4m_1407ea260 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea260Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ea260Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407ea260Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea260Array {
    Unknown1407ea260Entry* Data() const { return static_cast<Unknown1407ea260Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea260Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea260Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea260Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea260Array DAT_145a57bc8;
extern const char DAT_142d02fec[];

// Adds the "Location" entry to the list.
void FUN_1407ea260()
{
    DAT_145a57bc8.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407ea260

// @f4 0x1407ea2e0
namespace f4m_1407ea2e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea2e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ea2e0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407ea2e0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fec[];
extern const char DAT_142d03180[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea2e0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea2e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea2e0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea2e0Entry* slot = static_cast<Unknown1407ea2e0Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea2e0Array DAT_145a57c70;

// Fills the table with the Actor, Old Location and New Location entries.
void FUN_1407ea2e0()
{
    DAT_145a57c70.Add(0, "Workbench", DAT_142d02fdc);
    DAT_145a57c70.Add(2, "BenchLocation", DAT_142d02fec);
    DAT_145a57c70.Add(1, "CreatedObject", DAT_142d03180);
}
}   // namespace f4m_1407ea2e0

// @f4 0x1407ea650
namespace f4m_1407ea650 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea650Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ea650Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407ea650Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea650Array {
    Unknown1407ea650Entry* Data() const { return static_cast<Unknown1407ea650Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ea650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea650Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea650Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea650Array DAT_145a57cc0;
extern const char DAT_142d03114[];

// Adds the "Infection" entry to the list.
void FUN_1407ea650()
{
    DAT_145a57cc0.Add(1, "Infection", DAT_142d03114);
}
}   // namespace f4m_1407ea650

// @f4 0x1407ea6d0
namespace f4m_1407ea6d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea6d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown1407ea6d0Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_1407ee2a0(Unknown1407ea6d0Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown1407ea6d0Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown1407ea6d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ea6d0Item* item = static_cast<Unknown1407ea6d0Item*>(allocator.data) + index;
            if (item) {
                FUN_1407ee2a0(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea6d0Array DAT_145a57bf8;
extern const uint32_t DAT_142d02fec;
extern const uint32_t DAT_142d02fdc;
extern const uint32_t DAT_142d02fe0;

// Fills the table with its three entries: the location and the two actors.
void FUN_1407ea6d0()
{
    DAT_145a57bf8.Add(2, "Location", &DAT_142d02fec);
    DAT_145a57bf8.Add(0, "Actor 1", &DAT_142d02fdc);
    DAT_145a57bf8.Add(0, "Actor 2", &DAT_142d02fe0);
}
}   // namespace f4m_1407ea6d0

// @f4 0x1407ea820
namespace f4m_1407ea820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown1407ea820Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown1407ea820Entry* FUN_1407ee2a0(Unknown1407ea820Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ea820Array {
    Unknown1407ea820Entry* Data() const { return static_cast<Unknown1407ea820Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown1407ea820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ea820Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ea820Entry* entry = &Data()[index];
            if (entry) {
                FUN_1407ee2a0(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ea820Array DAT_145a57cf0;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];

// Fills the table of entries.
void FUN_1407ea820()
{
    DAT_145a57cf0.Add(0, "Actor", DAT_142d02fdc);
    DAT_145a57cf0.Add(0, "Dead Actor", DAT_142d02fe0);
    DAT_145a57cf0.Add(2, "Location", DAT_142d02fec);
}
}   // namespace f4m_1407ea820

// @f4 0x1407eab70
namespace f4m_1407eab70 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* DAT_145a57d70;
extern uint32_t DAT_145a57d78;
extern uint32_t DAT_145a57d80;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_1407ee2a0(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void FUN_1407eab70() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &DAT_145a57d70;
    uint32_t idx = FUN_141b10d80(&DAT_145a57d80, &functor, DAT_145a57d78, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(DAT_145a57d70) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            FUN_1407ee2a0(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eab70

// @f4 0x1407eabf0
namespace f4m_1407eabf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eabf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eabf0Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eabf0Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eabf0Array {
    Unknown1407eabf0Entry* Data() const { return static_cast<Unknown1407eabf0Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eabf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eabf0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eabf0Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eabf0Array DAT_145a57ee8;
extern const char DAT_142d02fdc[];
extern const char DAT_142d02ff0[];

// Adds the "Computer" and "Success" entries to the list.
void FUN_1407eabf0()
{
    DAT_145a57ee8.Add(0, "Computer", DAT_142d02fdc);
    DAT_145a57ee8.Add(3, "Success", DAT_142d02ff0);
}
}   // namespace f4m_1407eabf0

// @f4 0x1407eacf0
namespace f4m_1407eacf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eacf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown1407eacf0Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_1407ee2a0(Unknown1407eacf0Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown1407eacf0Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown1407eacf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eacf0Item* item = static_cast<Unknown1407eacf0Item*>(allocator.data) + index;
            if (item) {
                FUN_1407ee2a0(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eacf0Array DAT_145a57c10;
extern const uint32_t DAT_142d02fec;
extern const uint32_t DAT_142d02fdc;
extern const uint32_t DAT_142d02fe0;

// Fills the table with its three entries: the location and the two actors.
void FUN_1407eacf0()
{
    DAT_145a57c10.Add(2, "Location", &DAT_142d02fec);
    DAT_145a57c10.Add(0, "Actor 1", &DAT_142d02fdc);
    DAT_145a57c10.Add(0, "Actor 2", &DAT_142d02fe0);
}
}   // namespace f4m_1407eacf0

// @f4 0x1407eae40
namespace f4m_1407eae40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eae40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eae40Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eae40Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eae40Array {
    Unknown1407eae40Entry* Data() const { return static_cast<Unknown1407eae40Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eae40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eae40Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eae40Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eae40Array DAT_145a57d08;
extern const char DAT_142d02ff0[];

// Adds the "New Level" entry to the list.
void FUN_1407eae40()
{
    DAT_145a57d08.Add(3, "New Level", DAT_142d02ff0);
}
}   // namespace f4m_1407eae40

// @f4 0x1407eaec0
namespace f4m_1407eaec0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eaec0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407eaec0Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eaec0Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407eaec0Array {
    Unknown1407eaec0Entry* Data() const { return static_cast<Unknown1407eaec0Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407eaec0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407eaec0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407eaec0Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eaec0Array DAT_145a57ca8;
extern const char DAT_142d02fdc[];
extern const char DAT_142d03114[];

// Adds the "Transmitting Actor" and "Infection" entries to the list.
void FUN_1407eaec0()
{
    DAT_145a57ca8.Add(0, "Transmitting Actor", DAT_142d02fdc);
    DAT_145a57ca8.Add(1, "Infection", DAT_142d03114);
}
}   // namespace f4m_1407eaec0

// @f4 0x1407eafc0
namespace f4m_1407eafc0 {
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
extern void* DAT_145a57d38;
extern uint32_t DAT_145a57d40;
extern uint32_t DAT_145a57d48;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_1407ee2a0(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor_1407eab70 {
    const void* vftable;
    void* allocator;
};

void FUN_1407eafc0() {
    Functor_1407eab70 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = &DAT_145a57d38;
    uint32_t idx = FUN_141b10d80(&DAT_145a57d48, &functor, DAT_145a57d40, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(DAT_145a57d38) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            FUN_1407ee2a0(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace f4m_1407eafc0
