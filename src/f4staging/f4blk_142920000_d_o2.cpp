// src/f4staging/f4blk_142920000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d030
namespace f4m_14292d030 {
// Values up to 5 stay; 8 stays; everything else becomes 1.
int32_t FUN_14292d030(int32_t value)
{
    if (value > 5 && value != 8) {
        value = 1;
    }
    return value;
}
}   // namespace f4m_14292d030

// @f4 0x14292d050
namespace f4m_14292d050 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_1430a2100[];

Object* FUN_14292d050(Object* apThis)
{
	apThis->u8 = 0x14;
	apThis->pVtable = DAT_1430a2100;
	return apThis;
}
}   // namespace f4m_14292d050

// @f4 0x14292d070
namespace f4m_14292d070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSysInfoSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSSysInfoSystemUtility
{
public:
	virtual ~BSSysInfoSystemUtility() {}

	void* FUN_14292d070(unsigned int flags);
};

void* BSSysInfoSystemUtility::FUN_14292d070(unsigned int flags)
{
	this->BSSysInfoSystemUtility::~BSSysInfoSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d070

// @f4 0x14292d0c0
namespace f4m_14292d0c0 {
class BSSysInfoSystemUtility;

void FUN_14292d0c0(BSSysInfoSystemUtility*)
{
}
}   // namespace f4m_14292d0c0

// @f4 0x14292d0d0
namespace f4m_14292d0d0 {
class BSSysInfoSystemUtility;

void FUN_14292d0d0(BSSysInfoSystemUtility*)
{
}
}   // namespace f4m_14292d0d0

// @f4 0x14292d0e0
namespace f4m_14292d0e0 {
extern int DAT_146734380;
extern unsigned char DAT_1430a2120[];
extern void* DAT_146734368;
void* FUN_142936bcc(void (*)());
void FUN_142c0bdd0();

void* FUN_14292d0e0()
{
    if ((DAT_146734380 & 1) == 0)
    {
        DAT_146734380 = DAT_146734380 | 1;
        DAT_146734368 = DAT_1430a2120;
        FUN_142936bcc(FUN_142c0bdd0);
    }
    return &DAT_146734368;
}
}   // namespace f4m_14292d0e0

// @f4 0x14292d130
namespace f4m_14292d130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14292d730(void*, int);

void* FUN_14292d130(void* apArg1, int apArg2)
{
    FUN_14292d730(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14292d130

// @f4 0x14292d190
namespace f4m_14292d190 {
extern int DAT_1467343a0;
extern unsigned char DAT_146734388[];
void FUN_14292d800(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0bde0();

void* FUN_14292d190()
{
    if ((DAT_1467343a0 & 1) == 0)
    {
        DAT_1467343a0 = DAT_1467343a0 | 1;
        FUN_14292d800(DAT_146734388);
        FUN_142936bcc(FUN_142c0bde0);
    }
    return DAT_146734388;
}
}   // namespace f4m_14292d190

// @f4 0x14292d1e0
namespace f4m_14292d1e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2158[];
}

void FUN_14292d1e0(void* self)
{
    *(void**)self = DAT_1430a2158;
}
}   // namespace f4m_14292d1e0

// @f4 0x14292d200
namespace f4m_14292d200 {
struct DispatchObject14292d200 { const void* dispatch; };
extern const char DAT_1430a2158[];

DispatchObject14292d200* FUN_14292d200(DispatchObject14292d200* self)
{
    self->dispatch = DAT_1430a2158;
    return self;
}
}   // namespace f4m_14292d200

// @f4 0x14292d220
namespace f4m_14292d220 {
class BSAwardsSystemUtility {
public:
    virtual void DoInitialize();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoInitialize()
{
}
}   // namespace f4m_14292d220

// @f4 0x14292d230
namespace f4m_14292d230 {
class BSAwardsSystemUtility {
public:
    virtual void DoClearAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoClearAward(int id)
{
}
}   // namespace f4m_14292d230

// @f4 0x14292d240
namespace f4m_14292d240 {
class BSAwardsSystemUtility {
public:
    virtual void DoDestroy();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoDestroy()
{
}
}   // namespace f4m_14292d240

// @f4 0x14292d250
namespace f4m_14292d250 {
class BSSteamAwardsSystemUtility {
public:
    virtual void DoRegister();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSSteamAwardsSystemUtility::DoRegister()
{
}
}   // namespace f4m_14292d250

// @f4 0x14292d260
namespace f4m_14292d260 {
class BSAwardsSystemUtility {
public:
    virtual void DoUnlockAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoUnlockAward(int id)
{
}
}   // namespace f4m_14292d260

// @f4 0x14292d270
namespace f4m_14292d270 {
class BSAwardsSystemUtility;

bool FUN_14292d270(const BSAwardsSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292d270

// @f4 0x14292d280
namespace f4m_14292d280 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAwardsSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSAwardsSystemUtility
{
public:
	virtual ~BSAwardsSystemUtility() {}

	void* FUN_14292d280(unsigned int flags);
};

void* BSAwardsSystemUtility::FUN_14292d280(unsigned int flags)
{
	this->BSAwardsSystemUtility::~BSAwardsSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d280

// @f4 0x14292d2d0
namespace f4m_14292d2d0 {
extern int DAT_146734428;
extern unsigned char DAT_146734408[];
void FUN_14292d3d0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0be20();

void* FUN_14292d2d0()
{
    if ((DAT_146734428 & 1) == 0)
    {
        DAT_146734428 = DAT_146734428 | 1;
        FUN_14292d3d0(DAT_146734408);
        FUN_142936bcc(FUN_142c0be20);
    }
    return DAT_146734408;
}
}   // namespace f4m_14292d2d0

// @f4 0x14292d320
namespace f4m_14292d320 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a21b8[];
}

void FUN_14292d320(void* self)
{
    *(void**)self = DAT_1430a21b8;
}
}   // namespace f4m_14292d320

// @f4 0x14292d340
namespace f4m_14292d340 {
class TaskState {
public:
    virtual void onFirst() = 0;
    virtual void onActivate() = 0;
    virtual void onDeactivate() = 0;

    int unk08;
    int unk0c;
    int unk10;
    volatile int unk14;
    bool unk18;
    bool unk19;
};

void FUN_14292d340(TaskState* self, bool enable) {
    if (self->unk18)
        return;
    if (self->unk14 != 0 && (self->unk14 != 2 || enable != 1 || self->unk19))
        return;
    self->onDeactivate();
    self->unk19 = enable;
    self->unk14 = 1;
    self->unk18 = true;
    self->onActivate();
}
}   // namespace f4m_14292d340

// @f4 0x14292d3a0
namespace f4m_14292d3a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_14292d3a0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292d3a0

// @f4 0x14292d3b0
namespace f4m_14292d3b0 {
void *FUN_14292d3b0(const void *object, uint32_t index) {
  const char *bytes = static_cast<const char *>(object);
  void *const *entries = *reinterpret_cast<void *const *const *>(bytes + 8);
  if (entries && index < *reinterpret_cast<const uint32_t *>(bytes + 0x10)) {
    return entries[index];
  }
  return nullptr;
}
}   // namespace f4m_14292d3b0

// @f4 0x14292d3d0
namespace f4m_14292d3d0 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned short u18;
};
extern void* DAT_1430a21b8[];

Object* FUN_14292d3d0(Object* apThis)
{
	apThis->pVtable = DAT_1430a21b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_14292d3d0

// @f4 0x14292d3f0
namespace f4m_14292d3f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSCacheDriveSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSCacheDriveSystemUtility
{
public:
	virtual ~BSCacheDriveSystemUtility() {}

	void* FUN_14292d3f0(unsigned int flags);
};

void* BSCacheDriveSystemUtility::FUN_14292d3f0(unsigned int flags)
{
	this->BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d3f0

// @f4 0x14292d440
namespace f4m_14292d440 {
class BSCacheDriveSystemUtility;

void FUN_14292d440(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d440

// @f4 0x14292d450
namespace f4m_14292d450 {
class BSCacheDriveSystemUtility;

void FUN_14292d450(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d450

// @f4 0x14292d460
namespace f4m_14292d460 {
class BSCacheDriveSystemUtility;

void FUN_14292d460(BSCacheDriveSystemUtility*)
{
}
}   // namespace f4m_14292d460

// @f4 0x14292d470
namespace f4m_14292d470 {
extern int DAT_1467344d8;
extern unsigned char DAT_146734430[];
void FUN_14292d980(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0be30();

void* FUN_14292d470()
{
    if ((DAT_1467344d8 & 1) == 0)
    {
        DAT_1467344d8 = DAT_1467344d8 | 1;
        FUN_14292d980(DAT_146734430);
        FUN_142936bcc(FUN_142c0be30);
    }
    return DAT_146734430;
}
}   // namespace f4m_14292d470

// @f4 0x14292d4c0
namespace f4m_14292d4c0 {
// src: PC_PDB_2019 0x14292d4c0
// Original source file: BSSystemUtilities/BSSystemUtilitiesStrings.cpp
class BSSystemUtilitiesStrings
{
public:
    BSSystemUtilitiesStrings() throw()
    {
        for (int i = 0; i < 16; ++i)
            pcStrings[i] = 0;
    }

    static BSSystemUtilitiesStrings& QInstance();

    virtual void Initialize();

    const char* pcStrings[16];
};

extern unsigned int DAT_146734568;
extern BSSystemUtilitiesStrings DAT_1467344e0;

extern "C" void FUN_142c0be40();
extern "C" void __cdecl FUN_142936bcc(void (__cdecl*)());

BSSystemUtilitiesStrings& BSSystemUtilitiesStrings::QInstance()
{
    if ((DAT_146734568 & 1) == 0)
    {
        DAT_146734568 |= 1;
        DAT_1467344e0.BSSystemUtilitiesStrings::BSSystemUtilitiesStrings();
        FUN_142936bcc(FUN_142c0be40);
    }
    return DAT_1467344e0;
}
}   // namespace f4m_14292d4c0

// @f4 0x14292d540
namespace f4m_14292d540 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_14292d540(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292d540

// @f4 0x14292d550
namespace f4m_14292d550 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);

struct SlotArray_14292d550
{
    uint64_t unk00;
    void* slots[16];
};

void FUN_14292d550(SlotArray_14292d550* array)
{
    for (uint32_t i = 0; i < 16; ++i)
    {
        void* item = array->slots[i];
        if (item != nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, item, false);
            array->slots[i] = nullptr;
        }
    }
}
}   // namespace f4m_14292d550

// @f4 0x14292d5d0
namespace f4m_14292d5d0 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

struct StringTable14292d5d0 {
    void* header;
    char* strings[1];

    void SetString(int index, const char* text);
};

// src: reasoned name (frees the slot's old copy and stores a heap copy of the new string)
void StringTable14292d5d0::SetString(int index, const char* text)
{
    char*& slot = strings[index];
    char* old = slot;
    if (old) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, old, false);
        slot = 0;
    }
    if (text) {
        size_t size = strlen(text) + 1;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        slot = static_cast<char*>(FUN_141b0efd0(DAT_1438cc980, size, 0, false));
        memset(slot, 0, size);
        strcpy_s(slot, size, text);
    }
}
}   // namespace f4m_14292d5d0

// @f4 0x14292d6b0
namespace f4m_14292d6b0 {
extern unsigned char DAT_1430a21e0[];

uint64_t FUN_14292d6b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430a21e0);
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x8), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(16));
    return arg1;
}
}   // namespace f4m_14292d6b0

// @f4 0x14292d6e0
namespace f4m_14292d6e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSystemUtilitiesStrings, vtable slot 0 is its scalar deleting destructor)
class BSSystemUtilitiesStrings
{
public:
	virtual ~BSSystemUtilitiesStrings() {}

	void* FUN_14292d6e0(unsigned int flags);
};

void* BSSystemUtilitiesStrings::FUN_14292d6e0(unsigned int flags)
{
	this->BSSystemUtilitiesStrings::~BSSystemUtilitiesStrings();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d6e0

// @f4 0x14292d730
namespace f4m_14292d730 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2120[];
}

void FUN_14292d730(void* self)
{
    *(void**)self = DAT_1430a2120;
}
}   // namespace f4m_14292d730

// @f4 0x14292d750
namespace f4m_14292d750 {
class BSGameStreamUtility;

bool FUN_14292d750(const BSGameStreamUtility*)
{
    return true;
}
}   // namespace f4m_14292d750

// @f4 0x14292d760
namespace f4m_14292d760 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned int u10;
};



void FUN_14292d760(Object* apThis, unsigned char auiArg1, void*, void*, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6, unsigned char auiArg7)
{
	apThis->u9 = (unsigned char)auiArg1;
	apThis->uc = (unsigned int)auiArg4;
	apThis->u10 = (unsigned int)auiArg5;
	apThis->ua = (unsigned char)((unsigned char)auiArg6);
	apThis->u8 = (unsigned char)((unsigned char)auiArg7);
}
}   // namespace f4m_14292d760

// @f4 0x14292d790
namespace f4m_14292d790 {
class BSGameStreamUtility;

void FUN_14292d790(BSGameStreamUtility*)
{
}
}   // namespace f4m_14292d790

// @f4 0x14292d7a0
namespace f4m_14292d7a0 {
extern float DAT_142c48d60;

float FUN_14292d7a0()
{
    return DAT_142c48d60;
}
}   // namespace f4m_14292d7a0

// @f4 0x14292d7b0
namespace f4m_14292d7b0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual float unknown020();
};

struct Object : Interface
{
    uint8_t unknown008[1];
    uint8_t flag009;
};

extern float DAT_142c48d60;

uint8_t FUN_14292d7b0(Object* object)
{
    if (object->flag009 != 0)
        return 1;
    return object->unknown020() >= DAT_142c48d60;
}
}   // namespace f4m_14292d7b0

// @f4 0x14292d7e0
namespace f4m_14292d7e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2200[];
}

void FUN_14292d7e0(void* self)
{
    *(void**)self = DAT_1430a2200;
}
}   // namespace f4m_14292d7e0

// @f4 0x14292d800
namespace f4m_14292d800 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned __int64 u10;
};
extern void* DAT_1430a2200[];

Object* FUN_14292d800(Object* apThis)
{
	apThis->pVtable = DAT_1430a2200;
	apThis->u8 = 0;
	apThis->uc = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14292d800

// @f4 0x14292d820
namespace f4m_14292d820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSMsgDialogSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSMsgDialogSystemUtility
{
public:
	virtual ~BSMsgDialogSystemUtility() {}

	void* FUN_14292d820(unsigned int flags);
};

void* BSMsgDialogSystemUtility::FUN_14292d820(unsigned int flags)
{
	this->BSMsgDialogSystemUtility::~BSMsgDialogSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d820

// @f4 0x14292d870
namespace f4m_14292d870 {
class BSMsgDialogSystemUtility;

void FUN_14292d870(BSMsgDialogSystemUtility*)
{
}
}   // namespace f4m_14292d870

// @f4 0x14292d880
namespace f4m_14292d880 {
class BSMsgDialogSystemUtility;

void FUN_14292d880(BSMsgDialogSystemUtility*)
{
}
}   // namespace f4m_14292d880

// @f4 0x14292d890
namespace f4m_14292d890 {
class BSMsgDialogSystemUtility;

void FUN_14292d890(BSMsgDialogSystemUtility*)
{
}
}   // namespace f4m_14292d890

// @f4 0x14292d8a0
namespace f4m_14292d8a0 {
class BSMsgDialogSystemUtility;

int FUN_14292d8a0(const BSMsgDialogSystemUtility*)
{
    return 0;
}
}   // namespace f4m_14292d8a0

// @f4 0x14292d8b0
namespace f4m_14292d8b0 {
class BSMsgDialogSystemUtility;

void FUN_14292d8b0(BSMsgDialogSystemUtility*)
{
}
}   // namespace f4m_14292d8b0

// @f4 0x14292d8c0
namespace f4m_14292d8c0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2238[];
}

void FUN_14292d8c0(void* self)
{
    *(void**)self = DAT_1430a2238;
}
}   // namespace f4m_14292d8c0

// @f4 0x14292d8e0
namespace f4m_14292d8e0 {
// Disc-boot settings holder for BSDiscBootSystemUtility.obj
// (this function is BSDiscBootSystemUtility::Initialize, src: PDB 1.10.155).
class BSDiscBootSystemUtility {
public:
    virtual void Unk00();
    virtual void FUN_14292d8e0(const char* apcDefaultTitleID, int auiDefaultParentalLevel,
                               bool abAllowDiscEjectChange);
    virtual void Destroy();

    char cTitleID[64];            // src: PDB 1.10.155
    char cLeadTitleID[64];        // src: PDB 1.10.155
    bool bMultilingual;           // src: PDB 1.10.155
    int iParentalLevel;           // src: PDB 1.10.155
    bool bAllowDiscEjectChange;   // src: PDB 1.10.155
    void (*pNotificationCallback)(int);  // src: PDB 1.10.155
    bool bDiscBooted;             // src: PDB 1.10.155
};

// Resets the utility and stores the supplied title id, parental level and eject policy.
void BSDiscBootSystemUtility::FUN_14292d8e0(const char* apcDefaultTitleID,
                                            int auiDefaultParentalLevel,
                                            bool abAllowDiscEjectChange) {
    Destroy();
    if (apcDefaultTitleID != nullptr) {
        if (cTitleID[0] == 0) {
            strcpy_s(cTitleID, sizeof(cTitleID), apcDefaultTitleID);
        }
        strcpy_s(cLeadTitleID, sizeof(cLeadTitleID), apcDefaultTitleID);
    }
    if (iParentalLevel == -1) {
        iParentalLevel = auiDefaultParentalLevel;
    }
    bAllowDiscEjectChange = abAllowDiscEjectChange;
}
}   // namespace f4m_14292d8e0

// @f4 0x14292d970
namespace f4m_14292d970 {
class BSDiscBootSystemUtility;

void FUN_14292d970(BSDiscBootSystemUtility*)
{
}
}   // namespace f4m_14292d970

// @f4 0x14292d980
namespace f4m_14292d980 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Tells whether the game started from a disc.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSDiscBootSystemUtility {
public:
    BSDiscBootSystemUtility();

    virtual ~BSDiscBootSystemUtility();
    char path[0x80];
    bool booted;
    int32_t discIndex;
    bool checked;
    void* handle;
    bool ready;
};

// src: modding community (Buffout 4 PDB)
BSDiscBootSystemUtility::BSDiscBootSystemUtility() : booted(false), discIndex(-1), checked(false), handle(0), ready(false)
{
    path[0] = 0;
}
}   // namespace f4m_14292d980

// @f4 0x14292d9c0
namespace f4m_14292d9c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSDiscBootSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSDiscBootSystemUtility
{
public:
	virtual ~BSDiscBootSystemUtility() {}

	void* FUN_14292d9c0(unsigned int flags);
};

void* BSDiscBootSystemUtility::FUN_14292d9c0(unsigned int flags)
{
	this->BSDiscBootSystemUtility::~BSDiscBootSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d9c0

// @f4 0x14292da50
namespace f4m_14292da50 {
enum FutErrorCodeE : int { FUT_ERROR_NONE = 0 };
extern int DAT_146734580;
extern char DAT_146734584;
void FUN_1429367b0(const char* file, int line);
void FreeDefaultAlignedAllocation(void* block);
// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE err, std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt)
{
    {
        if (DAT_146734580 == 0)
        {
            uint64_t n = *(uint64_t*)((uint8_t*)&txt + 0x10);
            DAT_146734580 = err;
            if ((uint32_t)n >= 0x100)
                FUN_1429367b0("lastError.cpp", 0x44);
            uint32_t len = (uint32_t)n < 0x100 ? (uint32_t)n : 0xff;
            const char* src = *(uint64_t*)((uint8_t*)&txt + 0x18) >= 0x10 ? *(const char**)&txt : (const char*)&txt;
            memcpy(&DAT_146734584, src, len);
            (&DAT_146734584)[len] = 0;
        }
    }
}
}   // namespace f4m_14292da50

// @f4 0x14292db10
namespace f4m_14292db10 {
enum FutErrorCodeE
{
    FUT_ERROR_NONE = 0
};

struct FutErrorC
{
    FutErrorCodeE code;
    char text[1];
};

extern FutErrorC DAT_146734580;

// src: PC_PDB_2019 0x14292db10
FutErrorCodeE futGetLastError(std::string& txt)
{
    txt.assign(DAT_146734580.text);
    return DAT_146734580.code;
}
}   // namespace f4m_14292db10

// @f4 0x14292db60
namespace f4m_14292db60 {
void FUN_1402627d0(void* message, const char* text, size_t length);
void FUN_14148ffb0(void* message, const char* text, size_t length);

extern const char DAT_142d4bc7c[];  // " : "
extern int DAT_146734580;          // lastError.code
extern char DAT_146734584[];       // lastError.txt

bool futGetLastErrorMessage(std::string& txt)  // src: PC_PDB_2019 0x14292db60
{
    switch (DAT_146734580)
    {
    case 0:
        FUN_1402627d0(&txt, "No errors", 9);
        break;
    case 1:
        FUN_1402627d0(&txt, "File corrupt", 12);
        break;
    case 2:
        FUN_1402627d0(&txt, "File of incorrect type", 22);
        break;
    case 3:
        FUN_1402627d0(&txt, "File not found", 14);
        break;
    case 4:
        FUN_1402627d0(&txt, "File not readable", 17);
        break;
    case 5:
        FUN_1402627d0(&txt, "File not writeable", 18);
        break;
    case 6:
        FUN_1402627d0(&txt, "File write error", 16);
        break;
    case 7:
        FUN_1402627d0(&txt, "File seek error", 15);
        break;
    case 8:
        FUN_1402627d0(&txt, "OpenGL initialization error", 27);
        break;
    case 9:
        FUN_1402627d0(&txt, "Cannot load incompatible model", 30);
        break;
    case 10:
        FUN_1402627d0(&txt, "Out of memory", 13);
        break;
    case 11:
        FUN_1402627d0(&txt, "Error", 5);
        break;
    case 12:
        FUN_1402627d0(&txt, "Dimension of the image is not power of 2", 40);
        break;
    default:
        FUN_1402627d0(&txt, "Undocumented error", 18);
        break;
    }

    if (DAT_146734580 == 0)
        return true;

    size_t iLen = (size_t)-1;
    size_t iEnd = strlen(DAT_146734584);
    if (iEnd != 0)
    {
        FUN_14148ffb0(&txt, DAT_142d4bc7c, 3);
        if (DAT_146734584[0] == 0)
        {
            iLen = 0;
        }
        else
        {
            iLen = strlen(DAT_146734584);
        }
        FUN_14148ffb0(&txt, DAT_146734584, iLen);
    }
    return false;
}
}   // namespace f4m_14292db60

// @f4 0x14292dd50
namespace f4m_14292dd50 {
// The C++ library's string as far as this unit uses it (VS2012 layout).  src: PC_PDB_2019 (class name)
namespace std {
    template <class Elem>
    struct char_traits;
    template <class T>
    class allocator;

    template <class Elem, class Traits, class Alloc>
    class basic_string {
    public:
        enum {
            _BUF_SIZE = 16
        };

        basic_string() { _Tidy(); }
        ~basic_string() { _Tidy(true); }

        void _Tidy(bool _Built = false)
        {
            if (_Built && _BUF_SIZE <= _Myres) {
                ::operator delete(_Bx._Ptr);
            }
            _Myres = _BUF_SIZE - 1;
            _Mysize = 0;
            _Bx._Buf[0] = Elem();
        }

        union {
            Elem _Buf[_BUF_SIZE];
            Elem* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;
    };
}

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

// src: PC_PDB_2019 (function names)
bool futGetLastErrorMessage(String& arMessage);

// fr2Assert (bound in the shared symbol map)
void FUN_1429367a0(const char* apSystem, int aiLine, const char* apMessage);

// src: PC_PDB_2019 0x14292dd50
void futPrintLastError()
{
    String txt;
    futGetLastErrorMessage(txt);
    FUN_1429367a0("FUT System", 0, "Error");
}
}   // namespace f4m_14292dd50

// @f4 0x14292ddc0
namespace f4m_14292ddc0 {
void FreeDefaultAlignedAllocation(void* ptr);

namespace std
{
	template<class _Elem> struct char_traits;
	template<class _Ty> class allocator;
	template<class _Elem, class _Traits, class _Alloc> class basic_string;
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

extern int DAT_146734580;

bool futGetLastErrorMessage(std::string& a1);
void FUN_1429367a0(const char* a1, int a2, const char* a3);

struct LocalString
{
	char buf[16];
	size_t size;
	size_t capacity;

	LocalString()
	{
		capacity = 15;
		size = 0;
		buf[0] = 0;
	}

	~LocalString()
	{
		if (capacity >= 0x10)
		{
			FreeDefaultAlignedAllocation(*(void**)&buf[0]);
		}
	}
};

// src: PC_PDB_2019 0x14292ddc0
void futAssertLastError()
{
	if (DAT_146734580 != 0)
	{
		{
			LocalString str;
			futGetLastErrorMessage(*(std::string*)&str);
			FUN_1429367a0("FUT System", 0, "Error");
		}
		exit(-1);
	}
}
}   // namespace f4m_14292ddc0

// @f4 0x14292de40
namespace f4m_14292de40 {
// src: PC_PDB_2019 0x14292de40
// FutBinaryFileC::FutBinaryFileC(std::basic_string<char,...> const& a_fileId)
// FaceGen/binaryFile.cpp

namespace std {

template<class C> struct char_traits {};
template<class T> class allocator {};

template<class C, class Traits, class Alloc>
class basic_string
{
    union Bx { C buf[16]; C* ptr; } _Bx;
    size_t _Mysize;
    size_t _Myres;
public:
    basic_string()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx.buf[0] = 0;
    }
    ~basic_string();
    basic_string& assign(const basic_string& s, size_t pos, size_t n) throw(...);
    basic_string& operator=(const basic_string& s)
    {
        if (this != &s)
            assign(s, 0, (size_t)-1);
        return *this;
    }
    size_t size() const { return _Mysize; }
    C& operator[](size_t i)
    {
        C* p = _Bx.buf;
        if (_Myres >= 16)
            p = _Bx.ptr;
        return p[i];
    }
};

}

extern "C" void FUN_1429367b0(char const* file, int line);

class FutBinaryFileC
{
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fname;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fileId;
    void* fptr;
public:
    FutBinaryFileC(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId);
    virtual void vf();
};

FutBinaryFileC::FutBinaryFileC(
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId)
{
    fileId = a_fileId;
    if (fileId.size() != 8)
        FUN_1429367b0("binaryFile.cpp", 31);
    fptr = 0;
    fileId[5] = '0';
}
}   // namespace f4m_14292de40

// @f4 0x14292def0
namespace f4m_14292def0 {
struct Str {
    union { void* p; char buf[0x10]; };
    uint64_t size;   // +0x10
    uint64_t cap;    // +0x18
};

struct Self {
    char pad[0x28];
    Str str;         // +0x28
    void* field48;   // +0x48
};

void FUN_1429367b0(const char*, int);
void FUN_140262680(Str*, const Str*, uint64_t, uint64_t);

void FUN_14292def0(Self* self, Str* other)
{
    if (other->size != 8)
        FUN_1429367b0("binaryFile.cpp", 0x2d);
    if (self->field48 != 0)
        FUN_1429367b0("binaryFile.cpp", 0x2e);
    Str* s = &self->str;
    if (s != other)
        FUN_140262680(s, other, 0, (uint64_t)-1);
    if (s->cap >= 0x10)
        ((char*)s->p)[5] = '0';
    else
        s->buf[5] = '0';
}
}   // namespace f4m_14292def0
