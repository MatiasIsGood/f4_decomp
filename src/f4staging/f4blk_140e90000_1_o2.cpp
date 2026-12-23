// src/f4staging/f4blk_140e90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140e91010
namespace f4m_140e91010 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e91010(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e91010

// @f4 0x140e910a0
namespace f4m_140e910a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e910a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e910a0

// @f4 0x140e910f0
namespace f4m_140e910f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e910f0(ManagedObject* const& object)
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
}   // namespace f4m_140e910f0

// @f4 0x140e91170
namespace f4m_140e91170 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140e91170(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e91170

// @f4 0x140e91190
namespace f4m_140e91190 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e91190(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e91190

// @f4 0x140e911c0
namespace f4m_140e911c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141ba6950(void* object);

// src: RTTI (BSDoorHavokController, vtable slot 0 is its scalar deleting destructor)
class BSDoorHavokController
{
public:
	virtual ~BSDoorHavokController() { FUN_141ba6950(this); }

	void* FUN_140e911c0(unsigned int flags);
};

void* BSDoorHavokController::FUN_140e911c0(unsigned int flags)
{
	this->BSDoorHavokController::~BSDoorHavokController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e911c0

// @f4 0x140e91220
namespace f4m_140e91220 {
struct NiRTTI;
extern const NiRTTI DAT_145ac7aa0;

class BSDoorHavokController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDoorHavokController::GetRTTI() const
{
    return &DAT_145ac7aa0;
}
}   // namespace f4m_140e91220

// @f4 0x140e91230
namespace f4m_140e91230 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140e91230(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e91230

// @f4 0x140e91250
namespace f4m_140e91250 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140e91250(void **item);
};

bool HolderStub::FUN_140e91250(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140e91250

// @f4 0x140e91290
namespace f4m_140e91290 {
struct Pair140e91290 { int value; };

Pair140e91290* FUN_140e91290(Pair140e91290* self, Pair140e91290* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140e91290

// @f4 0x140e912a0
namespace f4m_140e912a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e912a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e912a0

// @f4 0x140e912f0
namespace f4m_140e912f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e912f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e912f0

// @f4 0x140e91340
namespace f4m_140e91340 {
class NiCloningProcess;
class NiObjectNET;

// src: PC_PDB_2019 (NiObject, 16 bytes)
class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (NiTimeController, 0x48 bytes: its flags at 0x10)
class NiTimeController : public NiObject
{
public:
    NiTimeController() throw();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& kCloning);

    struct Flags
    {
        void Set(unsigned short ausMask) { usValue |= ausMask; }
        unsigned short usValue;
    };
    Flags m_uFlags;                            // 0x10
    NiObjectNET* m_pkTarget;                   // 0x18
    unsigned char unknown_0020[0x48 - 0x20];
};

// src: PC_PDB_2019 (BSPlayerDistanceCheckController, 96 bytes)
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    typedef void (*DistanceCheckCallback)();

    BSPlayerDistanceCheckController()
    {
        for (int i = 0; i < 2; ++i)
            fCheckDistance[i] = -1.0f;
        fLastDistance = -1.0f;
        pfnCallback = 0;
        m_uFlags.Set(0x100);
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // The index is clamped to the last entry, as in the out-of-line copies of these two.
    void SetCheckDistance(unsigned int auiIndex, float afDistance)
    {
        if (auiIndex > 1)
            auiIndex = 1;
        fCheckDistance[auiIndex] = afDistance;
    }
    float GetCheckDistance(unsigned int auiIndex) const
    {
        unsigned int uiIndex = 1;
        if (auiIndex < uiIndex)
            uiIndex = auiIndex;
        return fCheckDistance[uiIndex];
    }

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    DistanceCheckCallback pfnCallback;   // 0x58
};

// src: PC_PDB_2019 0x140e91340
NiObject* BSPlayerDistanceCheckController::CreateClone(NiCloningProcess& kCloning)
{
    BSPlayerDistanceCheckController* pClone = new BSPlayerDistanceCheckController;
    // Q14: the callback is read through a __restrict copy of this, so its load may pass the clone's stores.
    BSPlayerDistanceCheckController* __restrict pSrc = this;
    float fFirst = GetCheckDistance(0);
    pClone->SetCheckDistance(0, fFirst);
    float fSecond = GetCheckDistance(1);
    pClone->pfnCallback = pSrc->pfnCallback;
    pClone->SetCheckDistance(1, fSecond);

    NiTimeController::CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace f4m_140e91340

// @f4 0x140e91440
namespace f4m_140e91440 {
extern uint8_t DAT_142d42ec8[];
void FUN_141ba68d0();

uint64_t * FUN_140e91440(uint64_t *argument1)

{
  FUN_141ba68d0();
  *argument1 = (uint64_t)DAT_142d42ec8;
  argument1[9] = 0xbf800000bf800000;
  *(uint32_t *)(argument1 + 10) = 0xbf800000;
  argument1[0xb] = 0;
  *(uint16_t *)(argument1 + 2) = *(uint16_t *)(argument1 + 2) | 0x100;
  return argument1;
}
}   // namespace f4m_140e91440

// @f4 0x140e914d0
namespace f4m_140e914d0 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    float unk48[0x10];
};

extern "C" void FUN_140e914d0(TargetStruct* self, float val, uint32_t index)
{
    uint32_t r8 = index;
    if (r8 > 1)
    {
        r8 = 1;
    }
    self->unk48[r8] = val;
}
}   // namespace f4m_140e914d0

// @f4 0x140e914f0
namespace f4m_140e914f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_140e914f0(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140e914f0

// @f4 0x140e91500
namespace f4m_140e91500 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void FUN_140e91500(UnkObject* self, void* value) {
    self->unk58 = value;
}
}   // namespace f4m_140e91500

// @f4 0x140e91680
namespace f4m_140e91680 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_140e91680(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_140e91680

// @f4 0x140e916e0
namespace f4m_140e916e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e916e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e916e0

// @f4 0x140e91760
namespace f4m_140e91760 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e91760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e91760

// @f4 0x140e917f0
namespace f4m_140e917f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140e917f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e917f0

// @f4 0x140e91810
namespace f4m_140e91810 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e91810(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e91810

// @f4 0x140e91860
namespace f4m_140e91860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e91860(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e91860

// @f4 0x140e918b0
namespace f4m_140e918b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e918b0(ManagedObject* const& object)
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
}   // namespace f4m_140e918b0

// @f4 0x140e91910
namespace f4m_140e91910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141ba6950(void* object);

// src: RTTI (BSPlayerDistanceCheckController, vtable slot 0 is its scalar deleting destructor)
class BSPlayerDistanceCheckController
{
public:
	virtual ~BSPlayerDistanceCheckController() { FUN_141ba6950(this); }

	void* FUN_140e91910(unsigned int flags);
};

void* BSPlayerDistanceCheckController::FUN_140e91910(unsigned int flags)
{
	this->BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e91910

// @f4 0x140e91970
namespace f4m_140e91970 {
struct NiRTTI;
extern const NiRTTI DAT_145ac7ad0;

class BSPlayerDistanceCheckController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPlayerDistanceCheckController::GetRTTI() const
{
    return &DAT_145ac7ad0;
}
}   // namespace f4m_140e91970

// @f4 0x140e91980
namespace f4m_140e91980 {
// FUN_140e91980: sets or clears flag 0x100 of the 16-bit flags at +0x10.
// src: reasoned (name unknown)
struct Object_140e91980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint16_t flags;  // 10

    void FUN_140e91980(bool a_set);
};

void Object_140e91980::FUN_140e91980(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_140e91980

// @f4 0x140e919a0
namespace f4m_140e919a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

// Stand-in for NiTimeController (src: RTTI); its default constructor is FUN_141ba68d0.
class NiTimeController_FUN_141ba68d0
{
public:
    NiTimeController_FUN_141ba68d0() throw();
    virtual ~NiTimeController_FUN_141ba68d0();

    char pad08[0x8];
    uint16_t flag0 : 1;
    uint16_t flag1 : 2;
    uint16_t flag3 : 1;
    uint16_t rest : 12;
    char pad12[0x48 - 0x12];
};

// src: RTTI (class name)
class BSSimpleScaleController : public NiTimeController_FUN_141ba68d0
{
public:
    BSSimpleScaleController() throw();
    virtual ~BSSimpleScaleController();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual BSSimpleScaleController* FUN_140e919a0(void* context);

    uint32_t value48;               // 0x48
    uint32_t value4c;               // 0x4c
    uint32_t value50;               // 0x50
    char pad54[4];
};

void FUN_141ba6410(BSSimpleScaleController* source, BSSimpleScaleController* clone, void* context);

BSSimpleScaleController::BSSimpleScaleController() throw()
{
    value48 = 0;
    value4c = 0;
    value50 = 0;
    flag0 = 1;
    flag3 = 0;
}

BSSimpleScaleController* BSSimpleScaleController::FUN_140e919a0(void* context)
{
    BSSimpleScaleController* clone = new BSSimpleScaleController();
    clone->value48 = value48;
    clone->value4c = value4c;
    FUN_141ba6410(this, clone, context);
    return clone;
}
}   // namespace f4m_140e919a0

// @f4 0x140e91a80
namespace f4m_140e91a80 {
uint64_t FUN_141ba68d0(uint64_t);

extern unsigned char DAT_142d43088[];

uint64_t FUN_140e91a80(uint64_t arg1)
{
    FUN_141ba68d0(arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d43088);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    const uint16_t value381 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7)))) | 1)));
    return arg1;
}
}   // namespace f4m_140e91a80

// @f4 0x140e91b70
namespace f4m_140e91b70 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_140e91b70(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_140e91b70

// @f4 0x140e91bb0
namespace f4m_140e91bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141ba6950(void* object);

// src: RTTI (BSSimpleScaleController, vtable slot 0 is its scalar deleting destructor)
class BSSimpleScaleController
{
public:
	virtual ~BSSimpleScaleController() { FUN_141ba6950(this); }

	void* FUN_140e91bb0(unsigned int flags);
};

void* BSSimpleScaleController::FUN_140e91bb0(unsigned int flags)
{
	this->BSSimpleScaleController::~BSSimpleScaleController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e91bb0

// @f4 0x140e91c20
namespace f4m_140e91c20 {
struct NiRTTI;
extern const NiRTTI DAT_145ac7b00;

class BSSimpleScaleController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSimpleScaleController::GetRTTI() const
{
    return &DAT_145ac7b00;
}
}   // namespace f4m_140e91c20

// @f4 0x140e91c30
namespace f4m_140e91c30 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    unsigned char pad20;
    unsigned char pad21;
    unsigned char pad22;
    unsigned char pad23;
    float unk24;
};

float FUN_140e91c30(C* self)
{
    return self->unk24;
}
}   // namespace f4m_140e91c30

// @f4 0x140e91c40
namespace f4m_140e91c40 {
void FUN_140e91c40(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) & static_cast<uint16_t>(0xfffe));
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) | static_cast<uint16_t>(arg2));
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) != 0)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) | 8);
        return;
    }
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) & static_cast<uint16_t>(0xfff7));
    return;
}
}   // namespace f4m_140e91c40

// @f4 0x140e91c70
namespace f4m_140e91c70 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_140e91c70
{
public:
    BitFieldMerge_140e91c70* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_140e91c70* BitFieldMerge_140e91c70::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_140e91c70

// @f4 0x140e91c90
namespace f4m_140e91c90 {
struct Object_141bd23d0 {
    char unk00[0x10];
    unsigned short flags;  // 10
};

// src: reasoned; replaces the masked bits of the +0x10 flags with value << shift, returning the object. Name unknown.
Object_141bd23d0* FUN_140e91c90(Object_141bd23d0* object, unsigned short value, unsigned short mask, unsigned char shift)
{
    object->flags = (value << shift) | (object->flags & ~mask);
    return object;
}
}   // namespace f4m_140e91c90

// @f4 0x140e91cb0
namespace f4m_140e91cb0 {
// CachedValueData::SaveGame  // src: PDB 1.10.155
struct CachedValueData {
  float fValue;
  bool bDirty;
};

// BGSSaveFormBuffer  // src: PDB 1.10.155
struct BGSSaveFormBuffer {
  void* vftable;
  char* pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

// BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155
void FUN_140d0a110(BGSSaveFormBuffer* apBuffer, unsigned int auiRequiredSize);

// CachedValueData::SaveGame  // src: PDB 1.10.155
void FUN_140e91cb0(CachedValueData* apThis, BGSSaveFormBuffer* apSaveGameBuffer) {
  float fValue = apThis->fValue;
  unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;
  if (newPosition > apSaveGameBuffer->iBufferSize)
    FUN_140d0a110(apSaveGameBuffer, newPosition);
  *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fValue;
  apSaveGameBuffer->iBufferPosition = newPosition;
  bool bDirty = apThis->bDirty;
  unsigned int finalPosition = newPosition + 1;
  if (finalPosition > apSaveGameBuffer->iBufferSize)
    FUN_140d0a110(apSaveGameBuffer, finalPosition);
  apSaveGameBuffer->pBuffer[apSaveGameBuffer->iBufferPosition] = (char)bDirty;
  apSaveGameBuffer->iBufferPosition = finalPosition;
}
}   // namespace f4m_140e91cb0

// @f4 0x140e91d30
namespace f4m_140e91d30 {
struct SaveStream;

void FUN_140d06e20(SaveStream* stream, void* data, uint32_t size, uint32_t count);

struct CountAndFlag
{
    uint32_t count;
    uint8_t flag;

    void FUN_140e91d30(SaveStream* stream);
};

// Writes the count and the flag byte to the stream.
void CountAndFlag::FUN_140e91d30(SaveStream* stream)
{
    FUN_140d06e20(stream, &count, 4, 4);
    FUN_140d06e20(stream, &flag, 1, 1);
}
}   // namespace f4m_140e91d30

// @f4 0x140e91da0
namespace f4m_140e91da0 {
struct Object;

struct Member30_Object
{
	char data[0x10];
};

struct Member40_Object
{
	char data[0x8];
};

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Object k30;
	Member40_Object k40;
	Member48_Object k48;
	Member58_Object k58;
};

extern unsigned int DAT_145a01634;
extern unsigned int DAT_145a01638;
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_140e92980(void*, unsigned int);

Object* FUN_140e91da0(Object* apThis)
{
	apThis->u0 = 0xbf800000;
	apThis->u4 = 0xbf800000;
	apThis->u8 = 0xbf800000;
	apThis->uc = 0xbf800000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u10 = 0xbf800000;
	apThis->u14 = 0xbf800000;
	FUN_141b10fd0(&apThis->k30);
	FUN_141b10d00(&apThis->k40);
	FUN_141b10fd0(&apThis->k48);
	FUN_141b10d00(&apThis->k58);
	FUN_140e92980(&apThis->k30, DAT_145a01634);
	FUN_140e92980(&apThis->k48, DAT_145a01638);
	return apThis;
}
}   // namespace f4m_140e91da0

// @f4 0x140e91e50
namespace f4m_140e91e50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_140e91e50(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m30;
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    Object3* sub2 = (Object3*)&apArg1->m48;
    if (sub2->m0 != 0)
    {
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        if (sub2->m0 != 0)
        {
            FUN_141b111f0(sub2);
            sub2->m10 = 0;
        }
    }
    FUN_141b10fc0(&sub2->m10);
    FUN_141b11250(sub2);
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
}
}   // namespace f4m_140e91e50

// @f4 0x140e91f50
namespace f4m_140e91f50 {
class CachedValueData;

extern uint32_t DAT_145a01634;
extern uint32_t DAT_145a01638;

template <class T, class Allocator>
struct BSTArray {
    Allocator allocator;
    uint32_t size;
    bool SetSize(uint32_t count);
};

struct CachedValues {
    float values[5];
    float lastValue;
    uint64_t pad[3];
    BSTArray<CachedValueData, BSTArrayHeapAllocator> arrays[2];

    // src: PDB 1.10.155 (CachedValues::Revert)
    void Revert();
};

void CachedValues::Revert()
{
    values[0] = -1.0f;
    values[1] = -1.0f;
    values[2] = -1.0f;
    values[3] = -1.0f;
    values[4] = -1.0f;
    pad[2] = 0;
    pad[0] = 0;
    pad[1] = 0;
    lastValue = -1.0f;
    CachedValues* self = this;
    if (self->arrays[0].allocator.data) {
        self->arrays[0].allocator.Deallocate();
        self->arrays[0].size = 0;
    }
    self->arrays[0].SetSize(DAT_145a01634);
    if (self->arrays[1].allocator.data) {
        self->arrays[1].allocator.Deallocate();
        self->arrays[1].size = 0;
    }
    self->arrays[1].SetSize(DAT_145a01638);
}
}   // namespace f4m_140e91f50

// @f4 0x140e91ff0
namespace f4m_140e91ff0 {
struct BGSSaveGameBuffer;
void FUN_140d0a110(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

struct BGSSaveGameBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            FUN_140d0a110(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
};

struct TESForm;
typedef TESForm* (*FormLookup)(uint32_t index);
TESForm* FUN_14069b280(uint32_t index);
TESForm* FUN_14069b310(uint32_t index);

struct IndexedValues {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;
};
void FUN_140e92750(BGSSaveGameBuffer*, const IndexedValues*, FormLookup);

class CachedValues {
public:
    float radius, width, length, forwardLength;
    float damagePerSecond, eyeLevel;
    float walkSpeed, runSpeed, jogSpeed, fastWalkSpeed;
    uint32_t booleanValues, flags;
    IndexedValues actorValueCache, permanentActorValueCache;
    void SaveGame(BGSSaveGameBuffer& buffer) const;
};
static_assert(sizeof(CachedValues) == 0x60, "actor cache layout");

// src: CommonLibF4 Actor::currentProcess, AIProcess::cachedValues and CachedValues.h.
// The two callbacks resolve the actor value associated with each cache entry.
void CachedValues::SaveGame(BGSSaveGameBuffer& buffer) const
{
    buffer.Write(flags);
    buffer.Write(booleanValues);
    buffer.Write(radius);
    buffer.Write(width);
    buffer.Write(length);
    buffer.Write(forwardLength);
    buffer.Write(damagePerSecond);
    buffer.Write(eyeLevel);
    buffer.Write(walkSpeed);
    buffer.Write(runSpeed);
    buffer.Write(jogSpeed);
    buffer.Write(fastWalkSpeed);
    FUN_140e92750(&buffer, &actorValueCache, FUN_14069b280);
    FUN_140e92750(&buffer, &permanentActorValueCache, FUN_14069b310);
}
}   // namespace f4m_140e91ff0
