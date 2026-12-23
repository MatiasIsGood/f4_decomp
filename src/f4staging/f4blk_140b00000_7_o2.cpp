// src/f4staging/f4blk_140b00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140b07020
namespace f4m_140b07020 {
extern uint8_t DAT_142d1ae68[];
void FUN_1420f0490(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_140b07020(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x20;
  }
  FUN_1420f0490((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d1ae68;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140b07020

// @f4 0x140b07090
namespace f4m_140b07090 {
// Copy helpers for the two interned name handles the record carries.
// src: reasoned name
extern "C" void FUN_141b42770(void* destination, const void* source);
extern "C" void FUN_141b41d70(void* destination, const void* source);

// A cached pair of interned engine names, guarded by a validity flag.
// src: reasoned name
struct NameRecord
{
    uint8_t m_auFirst[8];   // 0x00
    uint8_t m_auSecond[8];  // 0x08
    bool m_bValid;          // 0x10
};

// src: reasoned name — copies the names of a valid record into an empty one.
NameRecord* FUN_140b07090(NameRecord* self, const NameRecord* other)
{
    self->m_bValid = false;

    if (other->m_bValid)
    {
        FUN_141b42770(self->m_auFirst, other->m_auFirst);
        FUN_141b41d70(self->m_auSecond, other->m_auSecond);
        self->m_bValid = true;
    }

    return self;
}
}   // namespace f4m_140b07090

// @f4 0x140b07140
namespace f4m_140b07140 {
// vtable of BSTValueEventSink<SaveLoadMessageStringEvent> (src: RTTI)
extern const void* const DAT_142d1abb0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140b07140 {
    const void* const* vtable;
    SinkVtableSlot140b07140() : vtable(DAT_142d1abb0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140b07140 {
    bool value;
    SinkFlag140b07140() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140b07140 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140b07140() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<SaveLoadMessageStringEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_SaveLoadMessageStringEvent {
public: // members
    BSTValueEventSink_SaveLoadMessageStringEvent();

    SinkVtableSlot140b07140 vtable;
    uint8_t value[16];
    SinkFlag140b07140 hasValue;
    uint8_t pad19[7];
    SinkFlag140b07140 pending;
    uint8_t pad21[7];
    SinkLock140b07140 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64380;
extern char* DAT_145a64360;
extern uint8_t DAT_145a64b70[];
extern uint8_t DAT_145a649b0[];
extern char* DAT_1458cec18;
char* FUN_140a577a0(void* storage, void* heap);
char* FUN_140a572d0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140b08dd0(void* source, BSTValueEventSink_SaveLoadMessageStringEvent* sink);
void FUN_140b08450(void* source, BSTValueEventSink_SaveLoadMessageStringEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<SaveLoadMessageStringEvent> (registers with the value event source)
BSTValueEventSink_SaveLoadMessageStringEvent::BSTValueEventSink_SaveLoadMessageStringEvent()
{
    char* source = DAT_145a64380;
    if (!source) {
        source = FUN_140a577a0(DAT_145a64b70, DAT_1458cec18 + 0x10);
        DAT_145a64380 = source;
    }
    FUN_140b08dd0(source + 0x10, this);
    BSTValueEventSink_SaveLoadMessageStringEvent* self = this;
    char* requests = DAT_145a64360;
    if (!requests) {
        requests = FUN_140a572d0(DAT_145a649b0, DAT_1458cec18 + 0x10);
        DAT_145a64360 = requests;
    }
    FUN_140b08450(requests + 0x10, &self);
}
}   // namespace f4m_140b07140

// @f4 0x140b072b0
namespace f4m_140b072b0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b08260(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ButtonBarMenu creator with the UI, creating the UI on first use.  src: STRING "ButtonBarMenu"
Registration* FUN_140b072b0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "ButtonBarMenu", FUN_140b08260, argument);
    return registration;
}
}   // namespace f4m_140b072b0

// @f4 0x140b07380
namespace f4m_140b07380 {
extern "C" void FUN_141b42770(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140b07380 {
    void* unk00;
};

struct Obj_140b07380 {
    uint8_t unk00[8];
    BSFixedString_140b07380 str;
    uint8_t hasStr;
    uint8_t unk11[7];
    uint8_t flag18;
};

extern "C" Obj_140b07380* FUN_140b07380(Obj_140b07380* self, Obj_140b07380* other)
{
    self->hasStr = 0;
    if (other->hasStr != 0) {
        FUN_141b42770(self);
        FUN_141b41d70(&self->str, &other->str);
        self->hasStr = 1;
    }
    self->flag18 = other->flag18;
    return self;
}
}   // namespace f4m_140b07380

// @f4 0x140b07400
namespace f4m_140b07400 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140b07400(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140b07400

// @f4 0x140b07440
namespace f4m_140b07440 {
void FUN_140b080b0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140b07440(void* apArg1)
{
    FUN_140b080b0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140b07440

// @f4 0x140b074c0
namespace f4m_140b074c0 {
// Object whose vtable is installed here (src: RTTI BSTEventSink<SaveLoadMessageStringEvent>).
struct BSTEventSink_SaveLoadMessageStringEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<SaveLoadMessageStringEvent> (src: RTTI .?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
extern const void* const DAT_142d1ab98[];

// src: RTTI (constructor of BSTEventSink<SaveLoadMessageStringEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_SaveLoadMessageStringEvent(BSTEventSink_SaveLoadMessageStringEvent* object)
{
    object->vtable = DAT_142d1ab98;
}
}   // namespace f4m_140b074c0

// @f4 0x140b074d0
namespace f4m_140b074d0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140b074d0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140b074d0

// @f4 0x140b07610
namespace f4m_140b07610 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a67030;

struct EventSource140b07610 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140b07610();
};
// BSTEventSource destructor.
void FUN_140b074d0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140b07610::FUN_140b07610()
{
    FUN_140b074d0(source);
    vftable = DAT_142c4b900;
    DAT_145a67030 = NULL;
}
}   // namespace f4m_140b07610

// @f4 0x140b07640
namespace f4m_140b07640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_140b07720(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140b07640(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        FUN_140b07720(arg1);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_140b07640

// @f4 0x140b07690
namespace f4m_140b07690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140a8ce50(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b07690(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        FUN_140a8ce50((value1 + 0x98));
        FUN_140a8ce50(value1);
        int value4 = DAT_1438cce00;
        if (value4 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
}
}   // namespace f4m_140b07690

// @f4 0x140b076f0
namespace f4m_140b076f0 {
class BSFixedString
{
public:
	~BSFixedString();
	void* pData;
};
void FUN_141b427e0(void* apThis);

void FUN_140b076f0(char* apThis)
{
	if (*reinterpret_cast<bool*>(apThis + 0x10))
	{
		reinterpret_cast<BSFixedString*>(apThis + 8)->~BSFixedString();
		FUN_141b427e0(apThis);
		*reinterpret_cast<bool*>(apThis + 0x10) = false;
	}
}
}   // namespace f4m_140b076f0

// @f4 0x140b07720
namespace f4m_140b07720 {
uint64_t FUN_140b080b0(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_140a41b80(uint64_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

void FUN_140b07720(uint64_t arg1)
{
    FUN_140b080b0((arg1 + 0x58), 1);
    FUN_141b10fc0(arg1 + 0x68);
    FUN_141b11250(arg1 + 0x58);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!((static_cast<uint8_t>((value471 >> 6)) & 1) == 0)) {
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        FUN_1420b9c80(value631, arg1 + 0x38, value591);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0;
    FUN_140a41b80(arg1 + 0x20);
    const uint32_t value921 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value921 >> 6)) & 1) == 0)) {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_1420b9c80(value1061, arg1, value1021);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
}
}   // namespace f4m_140b07720

// @f4 0x140b077b0
namespace f4m_140b077b0 {
// FUN_140b077b0: runs FUN_140a8ce50 on its part at +0x98, then FUN_140a8ce50 on itself.
// src: reasoned (name unknown)
struct Inner_140b077b0 {
    uint64_t unk00;  // 00

    void FUN_140a8ce50();
};

struct Object_140b077b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    Inner_140b077b0 part;  // 98

    void FUN_140a8ce50();
    void FUN_140b077b0();
};

void Object_140b077b0::FUN_140b077b0()
{
    part.FUN_140a8ce50();
    FUN_140a8ce50();
}
}   // namespace f4m_140b077b0

// @f4 0x140b077e0
namespace f4m_140b077e0 {
void FUN_141b41e60(char*);
void FUN_141b427e0(char*);
void FUN_141b42770();
void FUN_141b41d70(char*, char*);
void FUN_141b42850();
void FUN_141b41ed0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b077e0(char* arg0, char* arg1)
{
    if (arg1 != arg0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0x10));
        if (value1 != 0) {
            uint8_t value5 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
            if (value5 != 0) {
                FUN_141b42850();
                FUN_141b41ed0((arg0 + 0x8), (arg1 + 0x8));
                return arg0;
            }
            FUN_141b42770();
            FUN_141b41d70((arg0 + 0x8), (arg1 + 0x8));
            *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 1;
            return arg0;
        }
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
        if (value2 != 0) {
            FUN_141b41e60((arg0 + 0x8));
            FUN_141b427e0(arg0);
            *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
        }
        return arg0;
    }
    return arg0;
}
}   // namespace f4m_140b077e0

// @f4 0x140b07870
namespace f4m_140b07870 {
void FUN_140b09510(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b07870(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(arg1) = 0;
        FUN_140b09510(arg0, value1);
    }
    return arg0;
}
}   // namespace f4m_140b07870

// @f4 0x140b07ad0
namespace f4m_140b07ad0 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_140b07720(OwnedObject*);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140b07ad0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_140b07720((OwnedObject*)object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140b07ad0

// @f4 0x140b07b20
namespace f4m_140b07b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140a8ce50(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b07b20(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        FUN_140a8ce50((arg1 + 0x98));
        FUN_140a8ce50(arg1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg1, false);
    }
}
}   // namespace f4m_140b07b20

// @f4 0x140b07b90
namespace f4m_140b07b90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ButtonBarMenuUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VButtonBarMenuUpdateEvent@@@@)
template <>
class BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ButtonBarMenuUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ButtonBarMenuUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ButtonBarMenuUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b07b90

// @f4 0x140b07be0
namespace f4m_140b07be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SaveLoadMessageStringEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
template <>
class BSTEventSink<SaveLoadMessageStringEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SaveLoadMessageStringEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SaveLoadMessageStringEvent>* object, unsigned int flags)
{
    object->BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b07be0

// @f4 0x140b07c30
namespace f4m_140b07c30 {
extern const void* const DAT_142d1ae68[];
void FUN_1420f0560(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintDataWithClone; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintDataWithClone(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d1ae68;
    FUN_1420f0560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b07c30

// @f4 0x140b07d40
namespace f4m_140b07d40 {
extern void* DAT_145a67030;
extern const void* const DAT_142c4b900[];
void FUN_140b074d0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfButtonBarMenuUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfButtonBarMenuUpdateEvent(void* object, uint32_t flags) {
    FUN_140b074d0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a67030 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b07d40

// @f4 0x140b07db0
namespace f4m_140b07db0 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

struct PartList
{
	~PartList() { FUN_140a8ce50(); }

	void FUN_140a8ce50() throw();  // release

	uint8_t storage[0x98];
};

struct PartSet
{
	static void operator delete(void* a_block) { MemoryManager::GetSingleton().Deallocate(a_block, false); }

	PartList first;   // 00
	PartList second;  // 98
};

// src: reasoned - scalar deleting destructor: frees the owned part set, then itself when bit 0 of a_flags is set.
struct PartSetOwner
{
	~PartSetOwner() { delete parts; }

	PartSetOwner* FUN_140b07db0(uint32_t a_flags);

	PartSet* parts;  // 00
};

PartSetOwner* PartSetOwner::FUN_140b07db0(uint32_t a_flags)
{
	this->~PartSetOwner();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_140b07db0

// @f4 0x140b07e60
namespace f4m_140b07e60 {
extern "C" void FUN_140b05c90(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b07e60(unsigned int flag);
};

void *ObjectStub::FUN_140b07e60(unsigned int flag)
{
    FUN_140b05c90(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b07e60

// @f4 0x140b07ea0
namespace f4m_140b07ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b07720(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b07ea0(void* apArg1, int apArg2)
{
    FUN_140b07720(apArg1, apArg2);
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
}   // namespace f4m_140b07ea0

// @f4 0x140b07f00
namespace f4m_140b07f00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member98
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	Member98 k98;
};
void FUN_140a8ce50(void* apThis);

Object* FUN_140b07f00(Object* apThis, unsigned int auiFlags)
{
	FUN_140a8ce50(&apThis->k98);
	FUN_140a8ce50(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b07f00

// @f4 0x140b07f70
namespace f4m_140b07f70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b07f70(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b07f70

// @f4 0x140b07fd0
namespace f4m_140b07fd0 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkButtonBarMenuUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace f4m_140b07fd0
