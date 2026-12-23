// src/f4staging/f4blk_1411f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411fe160
namespace f4m_1411fe160 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The creation flags handed to every node type.
struct NodeFlags
{
    uint64_t bits;

    bool IsSet(uint32_t bit) const { return ((bits >> bit) & 1) != 0; }
};

// A node built by the factory.
struct FactoryNode
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Initialize(NodeFlags flags);  // 0xa8
};

struct OwnerCounts
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;  // 0x30
};

struct OwnerData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    OwnerCounts* counts;  // 0x40
};

// The object the nodes are created for.
struct NodeOwner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    OwnerData* data;  // 0x328
};

bool FUN_1411f9580(NodeOwner* owner, NodeFlags flags);
bool FUN_1403f4d70(NodeOwner* owner);
FactoryNode* FUN_1412097d0(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* FUN_14120baa0(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* FUN_14120a940(void* memory, NodeOwner* owner, void* source, NodeFlags flags);
FactoryNode* FUN_14120cbe0(void* memory, NodeOwner* owner, void* source, NodeFlags flags);

static inline bool UsesSharedNode(NodeOwner* owner, NodeFlags flags)
{
    if (!flags.IsSet(15))
        return false;
    if (flags.IsSet(34))
        return true;
    return owner->data && owner->data->counts->count > 1 && FUN_1403f4d70(owner);
}

static inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Creates the node type the owner and flags call for, and initialises it with the flags.
FactoryNode* FUN_1411fe160(NodeOwner* owner, void* source, NodeFlags flags)
{
    FactoryNode* node;
    if (FUN_1411f9580(owner, flags))
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xf8);
            node = memory ? FUN_1412097d0(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0xa0);
            node = memory ? FUN_14120baa0(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UsesSharedNode(owner, flags))
        {
            void* memory = AllocateNode(0xc0);
            node = memory ? FUN_14120a940(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = AllocateNode(0x68);
            node = memory ? FUN_14120cbe0(memory, owner, source, flags) : 0;
        }
    }
    node->Initialize(flags);
    return node;
}
}   // namespace f4m_1411fe160

// @f4 0x1411fe370
namespace f4m_1411fe370 {
struct CreatedObject;

struct CreateFlags
{
	uint64_t bits;
};

struct CreatedObjectVtbl
{
	char unk000[0xA8];
	void (*Init)(CreatedObject* self, CreateFlags flags);
};

struct CreatedObject
{
	CreatedObjectVtbl* vtbl;
};

struct ModelCounts
{
	char unk00[0x30];
	uint32_t count;
};

struct ModelData
{
	char unk00[0x40];
	ModelCounts* counts;
};

struct CreatorOwner
{
	char unk000[0x328];
	ModelData* model;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
bool FUN_1411f9580(CreatorOwner* owner, CreateFlags flags);
bool FUN_1403f4d70(CreatorOwner* owner);
CreatedObject* FUN_1412098c0(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120bb90(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120aa30(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120ccf0(void* memory, CreatorOwner* owner, void* source, CreateFlags flags);

static void* AllocateObject(size_t size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

CreatedObject* FUN_1411fe370(CreatorOwner* owner, void* source, CreateFlags flags)
{
	CreatedObject* object;
	if (FUN_1411f9580(owner, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && FUN_1403f4d70(owner))))
		{
			void* memory = AllocateObject(0x110);
			object = memory ? FUN_1412098c0(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0xB8);
			object = memory ? FUN_14120bb90(memory, owner, source, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (owner->model && owner->model->counts->count > 1 && FUN_1403f4d70(owner))))
		{
			void* memory = AllocateObject(0xD8);
			object = memory ? FUN_14120aa30(memory, owner, source, flags) : 0;
		}
		else
		{
			void* memory = AllocateObject(0x80);
			object = memory ? FUN_14120ccf0(memory, owner, source, flags) : 0;
		}
	}
	object->vtbl->Init(object, flags);
	return object;
}
}   // namespace f4m_1411fe370

// @f4 0x1411fe580
namespace f4m_1411fe580 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe580;

struct Flags_FUN_1411fe580
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe580
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe580* self, Flags_FUN_1411fe580 flags); // 0xA8
};

struct Made_FUN_1411fe580
{
	MadeVtbl_FUN_1411fe580* vtbl;
};

struct Counted_FUN_1411fe580
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe580
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe580* counted; // 0x40
};

struct Source_FUN_1411fe580
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe580* holder; // 0x328
};

// vtable of CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>
extern char DAT_142d81cd8;

struct Ref_FUN_1411fe580
{
	void* vtbl;
	long refCount; // 0x08
};

struct Target_FUN_1411fe580
{
	Ref_FUN_1411fe580* ref; // 0x00
	uint32_t value;         // 0x08
};

struct Path_FUN_1411fe580
{
	void* vtbl;
	uint8_t pad08[0x38];
	Ref_FUN_1411fe580* ref; // 0x40
	uint32_t value;         // 0x48
};

bool FUN_1411f9580(Source_FUN_1411fe580* source, Flags_FUN_1411fe580 flags);
bool FUN_1403f4d70(Source_FUN_1411fe580* source);
Made_FUN_1411fe580* FUN_141209a10(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
Made_FUN_1411fe580* FUN_14120bce0(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
Made_FUN_1411fe580* FUN_14120ab80(void* memory, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags);
void FUN_1411d8e50(void* memory, Source_FUN_1411fe580* source, Flags_FUN_1411fe580 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static Made_FUN_1411fe580* ConstructPath(Path_FUN_1411fe580* path, Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags)
{
	FUN_1411d8e50(path, source, flags);
	path->ref = target->ref;
	if (target->ref)
		_InterlockedIncrement(&target->ref->refCount);
	path->value = target->value;
	path->vtbl = &DAT_142d81cd8;
	return (Made_FUN_1411fe580*)path;
}

Made_FUN_1411fe580* FUN_1411fe580(Source_FUN_1411fe580* source, Target_FUN_1411fe580* target, Flags_FUN_1411fe580 flags)
{
	Made_FUN_1411fe580* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? FUN_141209a10(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? FUN_14120bce0(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? FUN_14120ab80(memory, source, target, flags) : 0;
		}
		else
		{
			Path_FUN_1411fe580* path = (Path_FUN_1411fe580*)HeapAllocate(0x50);
			made = path ? ConstructPath(path, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe580

// @f4 0x1411fe7c0
namespace f4m_1411fe7c0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe7c0;

struct Flags_FUN_1411fe7c0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe7c0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe7c0* self, Flags_FUN_1411fe7c0 flags); // 0xA8
};

struct Made_FUN_1411fe7c0
{
	MadeVtbl_FUN_1411fe7c0* vtbl;
};

struct Counted_FUN_1411fe7c0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe7c0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe7c0* counted; // 0x40
};

struct Source_FUN_1411fe7c0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe7c0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411fe7c0* source, Flags_FUN_1411fe7c0 flags);
bool FUN_1403f4d70(Source_FUN_1411fe7c0* source);
Made_FUN_1411fe7c0* FUN_141209a90(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* FUN_14120bd60(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* FUN_14120ac00(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);
Made_FUN_1411fe7c0* FUN_14120cf10(void* memory, Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fe7c0* FUN_1411fe7c0(Source_FUN_1411fe7c0* source, void* target, Flags_FUN_1411fe7c0 flags)
{
	Made_FUN_1411fe7c0* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? FUN_141209a90(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? FUN_14120bd60(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xB8);
			made = memory ? FUN_14120ac00(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x60);
			made = memory ? FUN_14120cf10(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe7c0

// @f4 0x1411fe9d0
namespace f4m_1411fe9d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fe9d0;

struct Flags_FUN_1411fe9d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fe9d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fe9d0* self, Flags_FUN_1411fe9d0 flags); // 0xA8
};

struct Made_FUN_1411fe9d0
{
	MadeVtbl_FUN_1411fe9d0* vtbl;
};

struct Counted_FUN_1411fe9d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fe9d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fe9d0* counted; // 0x40
};

struct Source_FUN_1411fe9d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fe9d0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411fe9d0* source, Flags_FUN_1411fe9d0 flags);
bool FUN_1403f4d70(Source_FUN_1411fe9d0* source);
Made_FUN_1411fe9d0* FUN_141209b20(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* FUN_14120bdf0(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* FUN_14120ac90(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);
Made_FUN_1411fe9d0* FUN_14120cfd0(void* memory, Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fe9d0* FUN_1411fe9d0(Source_FUN_1411fe9d0* source, void* target, void* extra, Flags_FUN_1411fe9d0 flags)
{
	Made_FUN_1411fe9d0* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_141209b20(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_14120bdf0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_14120ac90(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_14120cfd0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fe9d0

// @f4 0x1411fec10
namespace f4m_1411fec10 {
// Factory for the multi-goal combat paths with location destinations: picks one of
// four path kinds from a type test and two flag bits, allocates it on the default
// heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// CombatPathT<..., CombatPathRequestMultiGoal, CombatPathDestinationLocations> vtables
extern char DAT_142d7ebd8; // CombatPath
extern char DAT_142d7ecd8; // CombatCoveredPath
extern char DAT_142d7edd8; // CombatSharedPathT<CombatPath>
extern char DAT_142d7eed8; // CombatSharedPathT<CombatCoveredPath>

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Flags_FUN_1411fec10
{
	uint64_t bits;
};

struct Made_FUN_1411fec10;

struct MadeVtbl_FUN_1411fec10
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fec10* self, Flags_FUN_1411fec10 flags); // 0xA8
};

struct Made_FUN_1411fec10
{
	MadeVtbl_FUN_1411fec10* vtbl;
};

struct Counted_FUN_1411fec10
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fec10
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fec10* counted; // 0x40
};

struct Source_FUN_1411fec10
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fec10* holder; // 0x328
};

// Destination part: a cleared pointer followed by the copied location list.
struct Destination_FUN_1411fec10
{
	void* current;
	uint8_t locations[0x18];
};

template <unsigned int DestOffset>
struct Path_FUN_1411fec10
{
	void* vtbl;
	uint8_t pad08[DestOffset - 8];
	Destination_FUN_1411fec10 destination;
};

bool FUN_1411f9580(Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
bool FUN_1403f4d70(Source_FUN_1411fec10* source);
void FUN_140860220(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void FUN_1408ab4a0(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void FUN_140860350(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void FUN_1411d8e50(void* memory, Source_FUN_1411fec10* source, Flags_FUN_1411fec10 flags);
void FUN_141208910(void* locations, const void* source);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <unsigned int DestOffset>
static Made_FUN_1411fec10* FinishPath(Path_FUN_1411fec10<DestOffset>* path, const void* target, void* vtbl)
{
	path->destination.current = 0;
	FUN_141208910(path->destination.locations, target);
	path->vtbl = vtbl;
	return (Made_FUN_1411fec10*)path;
}

Made_FUN_1411fec10* FUN_1411fec10(Source_FUN_1411fec10* source, const void* target, Flags_FUN_1411fec10 flags)
{
	Made_FUN_1411fec10* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			Path_FUN_1411fec10<0xD0>* path = (Path_FUN_1411fec10<0xD0>*)HeapAllocate(0xF0);
			if (path)
			{
				FUN_140860220(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7eed8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_1411fec10<0x78>* path = (Path_FUN_1411fec10<0x78>*)HeapAllocate(0x98);
			if (path)
			{
				FUN_1408ab4a0(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7ecd8);
			}
			else
				made = 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			Path_FUN_1411fec10<0x98>* path = (Path_FUN_1411fec10<0x98>*)HeapAllocate(0xB8);
			if (path)
			{
				FUN_140860350(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7edd8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_1411fec10<0x40>* path = (Path_FUN_1411fec10<0x40>*)HeapAllocate(0x60);
			if (path)
			{
				FUN_1411d8e50(path, source, flags);
				made = FinishPath(path, target, &DAT_142d7ebd8);
			}
			else
				made = 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fec10

// @f4 0x1411feec0
namespace f4m_1411feec0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411feec0;

struct Flags_FUN_1411feec0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411feec0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411feec0* self, Flags_FUN_1411feec0 flags); // 0xA8
};

struct Made_FUN_1411feec0
{
	MadeVtbl_FUN_1411feec0* vtbl;
};

struct Counted_FUN_1411feec0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411feec0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411feec0* counted; // 0x40
};

struct Source_FUN_1411feec0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411feec0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411feec0* source, Flags_FUN_1411feec0 flags);
bool FUN_1403f4d70(Source_FUN_1411feec0* source);
Made_FUN_1411feec0* FUN_141209cf0(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* FUN_14120bfc0(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* FUN_14120ae60(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);
Made_FUN_1411feec0* FUN_14120d1f0(void* memory, Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411feec0* FUN_1411feec0(Source_FUN_1411feec0* source, void* target, Flags_FUN_1411feec0 flags)
{
	Made_FUN_1411feec0* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x128);
			made = memory ? FUN_141209cf0(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_14120bfc0(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xF0);
			made = memory ? FUN_14120ae60(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x98);
			made = memory ? FUN_14120d1f0(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411feec0
