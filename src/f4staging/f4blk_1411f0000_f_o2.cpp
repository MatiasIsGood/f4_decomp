// src/f4staging/f4blk_1411f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411ff0d0
namespace f4m_1411ff0d0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff0d0;

struct Flags_FUN_1411ff0d0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff0d0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff0d0* self, Flags_FUN_1411ff0d0 flags); // 0xA8
};

struct Made_FUN_1411ff0d0
{
	MadeVtbl_FUN_1411ff0d0* vtbl;
};

struct Counted_FUN_1411ff0d0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff0d0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff0d0* counted; // 0x40
};

struct Source_FUN_1411ff0d0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff0d0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411ff0d0* source, Flags_FUN_1411ff0d0 flags);
bool FUN_1403f4d70(Source_FUN_1411ff0d0* source);
Made_FUN_1411ff0d0* FUN_141209db0(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* FUN_14120c070(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* FUN_14120af20(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);
Made_FUN_1411ff0d0* FUN_14120d2e0(void* memory, Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff0d0* FUN_1411ff0d0(Source_FUN_1411ff0d0* source, void* target, void* extra, Flags_FUN_1411ff0d0 flags)
{
	Made_FUN_1411ff0d0* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? FUN_141209db0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? FUN_14120c070(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? FUN_14120af20(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? FUN_14120d2e0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff0d0

// @f4 0x1411ff310
namespace f4m_1411ff310 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct CombatFlags {
    unsigned __int64 Flags;
};

struct CombatGroup {
    char _pad0[0x30];
    unsigned int iSize;
};

struct CombatController {
    char _pad0[0x40];
    CombatGroup* pCombatGroup;
};

struct Actor {
    char _pad0[0x328];
    CombatController* pCombatController;
};

struct CombatPathDestinationLocation {
};

struct CombatPathVTable {
    char _pad0[0xa8];
    void (*BuildRequest)(void*, unsigned __int64);
};

struct CombatPath {
    CombatPathVTable* vtbl;
};

char FUN_1403f4d70(Actor*);
char FUN_1411f9580(Actor*, unsigned __int64);
void* FUN_141209ec0(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* FUN_14120b030(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* FUN_14120c180(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* FUN_14120d410(void*, Actor*, const CombatPathDestinationLocation*, unsigned __int64);
void* FUN_141b0efd0(void*, unsigned __int64, int, int);
void FUN_141b0f450(unsigned char*, unsigned*);

// CreateCombatPath<CombatPathRequestRotatePath, CombatPathDestinationLocation>  // src: PDB 1.10.155
CombatPath* FUN_1411ff310(Actor* apActor, const CombatPathDestinationLocation* arDestination, CombatFlags aParameters)
{
    CombatPath* path;

    if (FUN_1411f9580(apActor, aParameters.Flags) != 0)
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              FUN_1403f4d70(apActor) != 0)))
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(DAT_1438cc980, 0xf8, 0, 0);
            if (mem)
            {
                path = (CombatPath*)FUN_141209ec0(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(DAT_1438cc980, 0xa0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)FUN_14120c180(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }
    else
    {
        if (((unsigned char)(aParameters.Flags >> 15) & 1) &&
            (((unsigned char)(aParameters.Flags >> 34) & 1) ||
             (apActor->pCombatController != nullptr &&
              apActor->pCombatController->pCombatGroup->iSize > 1 &&
              FUN_1403f4d70(apActor) != 0)))
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(DAT_1438cc980, 0xc0, 0, 0);
            if (mem)
            {
                path = (CombatPath*)FUN_14120b030(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(DAT_1438cc980, 0x68, 0, 0);
            if (mem)
            {
                path = (CombatPath*)FUN_14120d410(mem, apActor, arDestination, aParameters.Flags);
                goto done;
            }
        }
    }

    path = nullptr;

done:
    path->vtbl->BuildRequest(path, aParameters.Flags);
    return path;
}
}   // namespace f4m_1411ff310

// @f4 0x1411ff520
namespace f4m_1411ff520 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff520;

struct Flags_FUN_1411ff520
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff520
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff520* self, Flags_FUN_1411ff520 flags); // 0xA8
};

struct Made_FUN_1411ff520
{
	MadeVtbl_FUN_1411ff520* vtbl;
};

struct Counted_FUN_1411ff520
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff520
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff520* counted; // 0x40
};

struct Source_FUN_1411ff520
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff520* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411ff520* source, Flags_FUN_1411ff520 flags);
bool FUN_1403f4d70(Source_FUN_1411ff520* source);
Made_FUN_1411ff520* FUN_141209fb0(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* FUN_14120c260(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* FUN_14120b120(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);
Made_FUN_1411ff520* FUN_14120d500(void* memory, Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff520* FUN_1411ff520(Source_FUN_1411ff520* source, void* target, Flags_FUN_1411ff520 flags)
{
	Made_FUN_1411ff520* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_141209fb0(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_14120c260(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? FUN_14120b120(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x88);
			made = memory ? FUN_14120d500(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff520

// @f4 0x1411ff730
namespace f4m_1411ff730 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ff730;

struct Flags_FUN_1411ff730
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ff730
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ff730* self, Flags_FUN_1411ff730 flags); // 0xA8
};

struct Made_FUN_1411ff730
{
	MadeVtbl_FUN_1411ff730* vtbl;
};

struct Counted_FUN_1411ff730
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ff730
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ff730* counted; // 0x40
};

struct Source_FUN_1411ff730
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ff730* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411ff730* source, Flags_FUN_1411ff730 flags);
bool FUN_1403f4d70(Source_FUN_1411ff730* source);
Made_FUN_1411ff730* FUN_14120a110(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* FUN_14120c3b0(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* FUN_14120b280(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);
Made_FUN_1411ff730* FUN_14120d660(void* memory, Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ff730* FUN_1411ff730(Source_FUN_1411ff730* source, void* target, Flags_FUN_1411ff730 flags)
{
	Made_FUN_1411ff730* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? FUN_14120a110(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? FUN_14120c3b0(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_14120b280(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? FUN_14120d660(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ff730

// @f4 0x1411ff940
namespace f4m_1411ff940 {
// Picks one of four handler types from two checks, allocates and builds it,
// then hands the flags to the new handler.

struct HandlerFlags
{
    uint64_t bits;
};

struct HandlerCount
{
    uint64_t unk00[6];
    uint32_t count;              // +0x30
};

struct HandlerInfo
{
    uint64_t      unk00[8];
    HandlerCount* counts;        // +0x40
};

class Handler
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetFlags(HandlerFlags flags);   // +0xa8
};

class HandlerOwner
{
public:
    Handler* FUN_1411ff940(void* data, HandlerFlags flags);
    bool UseFullHandler(HandlerFlags flags);

    uint64_t     unk00[101];
    HandlerInfo* info;           // +0x328
};

bool     FUN_1411f9580(HandlerOwner* owner, HandlerFlags flags);
bool     FUN_1403f4d70(HandlerOwner* owner);
void     FUN_141b0f450(void* heap, uint32_t* state);
void*    FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, bool aligned);
Handler* FUN_14120a200(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* FUN_14120c490(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* FUN_14120b370(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
Handler* FUN_14120d750(void* mem, HandlerOwner* owner, void* data, HandlerFlags flags);
extern uint8_t  DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* HandlerAlloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline bool HandlerOwner::UseFullHandler(HandlerFlags flags)
{
    if ((bool)((flags.bits >> 15) & 1)) {
        if ((bool)((flags.bits >> 34) & 1))
            return true;
        if (info && info->counts->count > 1 && FUN_1403f4d70(this))
            return true;
    }
    return false;
}

Handler* HandlerOwner::FUN_1411ff940(void* data, HandlerFlags flags)
{
    Handler* handler;
    if (FUN_1411f9580(this, flags)) {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0x110);
            handler = mem ? FUN_14120a200(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0xb8);
            handler = mem ? FUN_14120c490(mem, this, data, flags) : 0;
        }
    } else {
        if (UseFullHandler(flags)) {
            void* mem = HandlerAlloc(0xd8);
            handler = mem ? FUN_14120b370(mem, this, data, flags) : 0;
        } else {
            void* mem = HandlerAlloc(0x80);
            handler = mem ? FUN_14120d750(mem, this, data, flags) : 0;
        }
    }
    handler->SetFlags(flags);
    return handler;
}
}   // namespace f4m_1411ff940

// @f4 0x1411ffb50
namespace f4m_1411ffb50 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ffb50;

struct Flags_FUN_1411ffb50
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ffb50
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ffb50* self, Flags_FUN_1411ffb50 flags); // 0xA8
};

struct Made_FUN_1411ffb50
{
	MadeVtbl_FUN_1411ffb50* vtbl;
};

struct Counted_FUN_1411ffb50
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ffb50
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ffb50* counted; // 0x40
};

struct Source_FUN_1411ffb50
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ffb50* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411ffb50* source, Flags_FUN_1411ffb50 flags);
bool FUN_1403f4d70(Source_FUN_1411ffb50* source);
Made_FUN_1411ffb50* FUN_14120a340(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* FUN_14120c5d0(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* FUN_14120b4b0(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);
Made_FUN_1411ffb50* FUN_14120d890(void* memory, Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ffb50* FUN_1411ffb50(Source_FUN_1411ffb50* source, void* target, Flags_FUN_1411ffb50 flags)
{
	Made_FUN_1411ffb50* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? FUN_14120a340(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? FUN_14120c5d0(memory, source, target, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_14120b4b0(memory, source, target, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? FUN_14120d890(memory, source, target, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ffb50

// @f4 0x1411ffd60
namespace f4m_1411ffd60 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411ffd60;

struct Flags_FUN_1411ffd60
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411ffd60
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411ffd60* self, Flags_FUN_1411ffd60 flags); // 0xA8
};

struct Made_FUN_1411ffd60
{
	MadeVtbl_FUN_1411ffd60* vtbl;
};

struct Counted_FUN_1411ffd60
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411ffd60
{
	uint8_t pad00[0x40];
	Counted_FUN_1411ffd60* counted; // 0x40
};

struct Source_FUN_1411ffd60
{
	uint8_t pad00[0x328];
	Holder_FUN_1411ffd60* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411ffd60* source, Flags_FUN_1411ffd60 flags);
bool FUN_1403f4d70(Source_FUN_1411ffd60* source);
Made_FUN_1411ffd60* FUN_14120a430(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* FUN_14120c6b0(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* FUN_14120b5a0(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);
Made_FUN_1411ffd60* FUN_14120d980(void* memory, Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411ffd60* FUN_1411ffd60(Source_FUN_1411ffd60* source, void* target, void* extra, Flags_FUN_1411ffd60 flags)
{
	Made_FUN_1411ffd60* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_14120a430(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_14120c6b0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_14120b5a0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_14120d980(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411ffd60

// @f4 0x1411fffa0
namespace f4m_1411fffa0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fffa0;

struct Flags_FUN_1411fffa0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fffa0
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fffa0* self, Flags_FUN_1411fffa0 flags); // 0xA8
};

struct Made_FUN_1411fffa0
{
	MadeVtbl_FUN_1411fffa0* vtbl;
};

struct Counted_FUN_1411fffa0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fffa0
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fffa0* counted; // 0x40
};

struct Source_FUN_1411fffa0
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fffa0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411fffa0* source, Flags_FUN_1411fffa0 flags);
bool FUN_1403f4d70(Source_FUN_1411fffa0* source);
Made_FUN_1411fffa0* FUN_14120a500(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* FUN_14120c780(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* FUN_14120b670(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);
Made_FUN_1411fffa0* FUN_14120da80(void* memory, Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fffa0* FUN_1411fffa0(Source_FUN_1411fffa0* source, void* target, void* extra, Flags_FUN_1411fffa0 flags)
{
	Made_FUN_1411fffa0* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? FUN_14120a500(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? FUN_14120c780(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_14120b670(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_14120da80(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fffa0
