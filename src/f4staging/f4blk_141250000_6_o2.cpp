// src/f4staging/f4blk_141250000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412560f0
namespace f4m_1412560f0 {
extern char* DAT_145c08fd8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412560f0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    if (value1 == 0) {
        char* value2 = DAT_145c08fd8;
        *reinterpret_cast<uint32_t*>((arg0 + 0x50)) = 0;
        *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 1;
        *reinterpret_cast<char**>((arg0 + 0x44)) = value2;
    }
}
}   // namespace f4m_1412560f0

// @f4 0x141256290
namespace f4m_141256290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_141256290(unsigned int flags);
};

void* BSInputEventUser::FUN_141256290(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141256290

// @f4 0x141256350
namespace f4m_141256350 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141256350(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141256350

// @f4 0x1412563a0
namespace f4m_1412563a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412563a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412563a0

// @f4 0x141256410
namespace f4m_141256410 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_141256410(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_141256410

// @f4 0x141256470
namespace f4m_141256470 {
// FUN_141256470: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141256470;

class Checker_141256470 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141256470* a_item);  // 20
};

struct Callback_141256470 {
    bool*              result;   // 00
    Checker_141256470* checker;  // 08

    uint32_t FUN_141256470(void* a_key, Item_141256470* a_item);
};

uint32_t Callback_141256470::FUN_141256470(void* a_key, Item_141256470* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141256470

// @f4 0x141256530
namespace f4m_141256530 {
void FUN_1408245e0(void* member);
extern char DAT_142d85088[];
extern char DAT_142c5fba8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d85088, destroys the member at offset 0x28
// with FUN_1408245e0, then restores the base vtable DAT_142c5fba8).
void FUN_141256530(void** object)
{
    object[0] = DAT_142d85088;
    FUN_1408245e0(reinterpret_cast<char*>(object) + 0x28);
    object[0] = DAT_142c5fba8;
}
}   // namespace f4m_141256530

// @f4 0x141256570
namespace f4m_141256570 {
struct CameraContext;
struct CameraTransition {
    char fields[0x20];
};

struct VatsCameraState {
    char base[0x28];
    CameraTransition transition;
    float blend[4];
    float speed;
};

extern CameraContext* DAT_145aa4388;
extern void FUN_140ea0cc0(CameraContext*, bool);
extern void FUN_140824610(CameraTransition*);

void FUN_141256570(VatsCameraState* state)
{
    FUN_140ea0cc0(DAT_145aa4388, false);
    FUN_140824610(&state->transition);
    for (unsigned i = 0; i < 4; ++i)
        state->blend[i] = 0.0f;
    state->speed = 1.0f;
}
}   // namespace f4m_141256570

// @f4 0x1412565b0
namespace f4m_1412565b0 {
struct Member28
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	unsigned __int64 u48;
};
void FUN_140824680(void* apThis);

void FUN_1412565b0(Object* apThis)
{
	FUN_140824680(&apThis->k28);
	apThis->u48 = 0;
}
}   // namespace f4m_1412565b0
