// src/f4staging/f4blk_1407e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407eb140
namespace f4m_1407eb140 {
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
struct Unknown1407eb140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407eb140Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407eb140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail event.
extern Unknown1407eb140Array DAT_145a57db8;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d02fdc[];

// The event raised when the player is sent to jail.  src: PC_PDB_2019 0x1407eb140
class BGSJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the guard, the crime faction, the location and the bounty.
// src: PC_PDB_2019 0x1407eb140
void BGSJailEvent::CreateMembers()
{
    DAT_145a57db8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "hGuard", DAT_142d02fdc);
    DAT_145a57db8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
    DAT_145a57db8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57db8.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", DAT_142d02ff0);
}
}   // namespace f4m_1407eb140

// @f4 0x1407eb480
namespace f4m_1407eb480 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb480Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown1407eb480Entry {
    Unknown1407eb480Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407eb480Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown1407eb480Entry::Unknown1407eb480Entry(uint32_t kind, const char* name, const char* text)
{
    FUN_1407ee2a0(this, kind, name, text);
}

static const uint32_t kUnknown1407eb480EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb480Array {
    Unknown1407eb480Entry* Data() { return static_cast<Unknown1407eb480Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown1407eb480Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1407eb480EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1407eb480Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb480Array DAT_145a57e68;
extern const char DAT_142d02fec[];
extern const char DAT_142d02fdc[];

// Adds the location and actor entries to the global list.
void FUN_1407eb480()
{
    DAT_145a57e68.Add(2, "Location", DAT_142d02fec);
    DAT_145a57e68.Add(0, "Actor ", DAT_142d02fdc);
}
}   // namespace f4m_1407eb480

// @f4 0x1407ebbb0
namespace f4m_1407ebbb0 {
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
struct Unknown1407ebbb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ebbb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ebbb0Functor functor;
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
extern Unknown1407ebbb0Array DAT_145a57c58;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d03114[];

// The story manager event raised by the player removing an item from the inventory.  src: PC_PDB_2019 0x1407ebbb0
class BGSRemoveFromPlayerEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebbb0
void BGSRemoveFromPlayerEvent::CreateMembers()
{
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", DAT_142d02fdc);
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "ItemRef", DAT_142d02fe0);
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", DAT_142d03114);
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "RemoveType", DAT_142d02ff0);
    DAT_145a57c58.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", DAT_142d03008);
}
}   // namespace f4m_1407ebbb0

// @f4 0x1407ebe20
namespace f4m_1407ebe20 {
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
struct Unknown1407ebe20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ebe20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ebe20Functor functor;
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
extern Unknown1407ebe20Array DAT_145a57be0;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d030d8[];

// The story manager event raised by a script raising a story event.  src: PC_PDB_2019 0x1407ebe20
class BGSScriptEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebe20
void BGSScriptEvent::CreateMembers()
{
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(4), "Keyword", DAT_142d030d8);
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 1", DAT_142d02fdc);
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 2", DAT_142d02fe0);
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 1", DAT_142d02ff0);
    DAT_145a57be0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 2", DAT_142d03008);
}
}   // namespace f4m_1407ebe20
