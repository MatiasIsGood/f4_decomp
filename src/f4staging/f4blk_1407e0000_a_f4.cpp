// src/f4staging/f4blk_1407e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407ea440
namespace f4m_1407ea440 {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea440Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ea440Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ea440Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown1407ea440Array DAT_145a57e20;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// src: PC_PDB_2019 0x1407ea440
class BGSCrimeGoldEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim, the criminal, the crime faction, the gold value and the crime type.
// src: PC_PDB_2019 0x1407ea440
void BGSCrimeGoldEvent::CreateMembers()
{
    DAT_145a57e20.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", DAT_142d02fdc);
    DAT_145a57e20.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Criminal", DAT_142d02fe0);
    DAT_145a57e20.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "CrimeFaction", DAT_142d03114);
    DAT_145a57e20.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "GoldValue", DAT_142d02ff0);
    DAT_145a57e20.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "iCrimeType", DAT_142d03008);
}

}   // namespace f4m_1407ea440

// @f4 0x1407ea970
namespace f4m_1407ea970 {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ea970Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ea970Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ea970Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail escape event.
extern Unknown1407ea970Array DAT_145a57de8;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];

// The event raised when the player escapes from jail.  src: PC_PDB_2019 0x1407ea970
class BGSEscapeJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location and the crime faction.
// src: PC_PDB_2019 0x1407ea970
void BGSEscapeJailEvent::CreateMembers()
{
    DAT_145a57de8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57de8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
}
}   // namespace f4m_1407ea970

// @f4 0x1407eaa70
namespace f4m_1407eaa70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eaa70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown1407eaa70Entry {
    Unknown1407eaa70Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eaa70Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown1407eaa70Entry::Unknown1407eaa70Entry(uint32_t kind, const char* name, const char* text)
{
    FUN_1407ee2a0(this, kind, name, text);
}

static const uint32_t kUnknown1407eaa70EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown1407eaa70Array {
    Unknown1407eaa70Entry* Data() { return static_cast<Unknown1407eaa70Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown1407eaa70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1407eaa70EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1407eaa70Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eaa70Array DAT_145a57c28;
extern const char DAT_142d02fec[];
extern const char DAT_142d02fdc[];

// Adds the location and actor entries to the global list.
void FUN_1407eaa70()
{
    DAT_145a57c28.Add(2, "Location", DAT_142d02fec);
    DAT_145a57c28.Add(0, "Actor ", DAT_142d02fdc);
}
}   // namespace f4m_1407eaa70
