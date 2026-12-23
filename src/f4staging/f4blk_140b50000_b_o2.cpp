// src/f4staging/f4blk_140b50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140b5b000
namespace f4m_140b5b000 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5b000();
};

void ObjectStub::FUN_140b5b000()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5b000

// @f4 0x140b5b050
namespace f4m_140b5b050 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5b050();
};

void ObjectStub::FUN_140b5b050()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5b050

// @f4 0x140b5b0a0
namespace f4m_140b5b0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5b0a0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5b0a0

// @f4 0x140b5b0f0
namespace f4m_140b5b0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140b5b0f0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140b5b0f0

// @f4 0x140b5b150
namespace f4m_140b5b150 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct OwnedBuffer_140b5b150
{
    ~OwnedBuffer_140b5b150() throw()
    {
        void* block = memory;
        if (block)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            memory = 0;
        }
    }

    void* memory;
};

struct Array_140b5b150
{
    ~Array_140b5b150() throw()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Container_140b5b150
{
public:
    ~Container_140b5b150();

    OwnedBuffer_140b5b150 first;       // 0x00
    void* unknown08;                   // 0x08
    OwnedBuffer_140b5b150 second;      // 0x10
    char pad18[0x10];
    Array_140b5b150 items;             // 0x28
};

Container_140b5b150::~Container_140b5b150()
{
}
}   // namespace f4m_140b5b150

// @f4 0x140b5b210
namespace f4m_140b5b210 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

// Members released by their own functions.
struct UnkMemberA_140b5b210
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
    uint64_t unk18;                    // 18
};

struct UnkMemberB_140b5b210
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
};

// A heap block owned by its holder: freed and cleared when released.
struct UnkHeapBlock_140b5b210
{
    void* data;

    void Release()
    {
        void* block = data;
        if (block)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            data = 0;
        }
    }
};

void FUN_140b5a940(UnkMemberB_140b5b210* member);
void FUN_140b5a9f0(UnkMemberA_140b5b210* member);

// The object being torn down: its heap blocks and two members with their own release.
struct UnkOwner_140b5b210
{
    uint64_t unk00;                    // 00
    UnkHeapBlock_140b5b210 block08;    // 08
    uint64_t unk10;                    // 10
    UnkHeapBlock_140b5b210 block18;    // 18
    uint64_t unk20;                    // 20
    UnkHeapBlock_140b5b210 block28;    // 28
    uint64_t unk30;                    // 30
    UnkHeapBlock_140b5b210 block38;    // 38
    uint64_t unk40;                    // 40
    UnkHeapBlock_140b5b210 block48;    // 48
    uint64_t unk50;                    // 50
    uint64_t unk58;                    // 58
    UnkMemberA_140b5b210 member60;     // 60
    UnkMemberB_140b5b210 member80;     // 80
    UnkHeapBlock_140b5b210 block98;    // 98
    uint64_t unkA0;                    // A0
    uint64_t unkA8;                    // A8
    UnkHeapBlock_140b5b210 blockB0;    // B0
    uint64_t unkB8;                    // B8
    uint64_t unkC0;                    // C0
    UnkHeapBlock_140b5b210 blockC8;    // C8
};

void FUN_140b5b210(UnkOwner_140b5b210* owner)
{
    owner->blockC8.Release();
    owner->blockB0.Release();
    owner->block98.Release();
    FUN_140b5a940(&owner->member80);
    FUN_140b5a9f0(&owner->member60);
    owner->block48.Release();
    owner->block38.Release();
    owner->block28.Release();
    owner->block18.Release();
    owner->block08.Release();
}
}   // namespace f4m_140b5b210

// @f4 0x140b5b440
namespace f4m_140b5b440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b5b440(char* arg0)
{
    int value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x38));
    if (value1 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value2, false);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    }
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value11 != 0) {
        int value12 = DAT_1438cce00;
        if (value12 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value11, false);
        *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value17 != 0) {
        int value18 = DAT_1438cce00;
        if (value18 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value17, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    }
}
}   // namespace f4m_140b5b440

// @f4 0x140b5b550
namespace f4m_140b5b550 {
// The memory manager state and the allocator singleton used by the free path.
extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b5a940(void* obj);
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* ptr, unsigned char aligned);
}

// Layout of the object released by this destructor.
struct ReleaseTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* ptr10;
    uint64_t unk18;
    void* ptr20;
    uint64_t unk28;
    uint64_t sub30;
    uint64_t sub38;
};

void FUN_140b5b550(ReleaseTarget* self)
{
    FUN_140b5a940(&self->sub30);

    void* second = self->ptr20;
    if (second) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, second, 0);
        self->ptr20 = 0;
    }

    void* first = self->ptr10;
    if (first) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, first, 0);
        self->ptr10 = 0;
    }
}
}   // namespace f4m_140b5b550

// @f4 0x140b5b5f0
namespace f4m_140b5b5f0 {
struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member38 k38;
};
extern void* DAT_142d1f500[];
void FUN_140b5b210(void* apThis);
extern void* DAT_142d1f4f0[];
void FUN_140b5aaa0(void* apThis);
extern void* DAT_142d1f4e0[];

void FUN_140b5b5f0(Object* apThis)
{
	apThis->pVtable = DAT_142d1f500;
	FUN_140b5b210(&apThis->k38);
	apThis->pVtable = DAT_142d1f4f0;
	FUN_140b5aaa0(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b5f0

// @f4 0x140b5b630
namespace f4m_140b5b630 {
void FUN_140b5aaa0(void* member);
extern char DAT_142d1f4f0[];
extern char DAT_142d1f4e0[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d1f4f0, destroys the member at offset 0x20
// with FUN_140b5aaa0, then restores the base vtable DAT_142d1f4e0).
void FUN_140b5b630(void** object)
{
    object[0] = DAT_142d1f4f0;
    FUN_140b5aaa0(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b630

// @f4 0x140b5b670
namespace f4m_140b5b670 {
void FUN_140b5aaa0(void* member);
extern char DAT_142d1f4f0[];
extern char DAT_142d1f4e0[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d1f4f0, destroys the member at offset 0x20
// with FUN_140b5aaa0, then restores the base vtable DAT_142d1f4e0).
void FUN_140b5b670(void** object)
{
    object[0] = DAT_142d1f4f0;
    FUN_140b5aaa0(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b670

// @f4 0x140b5b6a0
namespace f4m_140b5b6a0 {
extern "C" void FUN_1420b9c80(void* ptr, void* self, void* arg);

struct FUN_140b09010_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void FUN_140b5b6a0(FUN_140b09010_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        FUN_1420b9c80(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace f4m_140b5b6a0

// @f4 0x140b5b6e0
namespace f4m_140b5b6e0 {
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, PoolState*);
struct Buffer {
    void* p;
    void Free() {
        void* q = p;
        if (q) {
            if (DAT_1438cce00.state != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(q, false);
            p = 0;
        }
    }
};
namespace CreationClub {
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}
};
class DownloadCreationRequest {
public:
    virtual ~DownloadCreationRequest() {}
    char pad[0x18]; Buffer buffer;
    void FUN_140b5b6e0();
};
}
using namespace CreationClub;
void DownloadCreationRequest::FUN_140b5b6e0() {
    this->DownloadCreationRequest::~DownloadCreationRequest();
    buffer.Free();
    reinterpret_cast<AsyncModRequest*>(this)->AsyncModRequest::~AsyncModRequest();
}
}   // namespace f4m_140b5b6e0

// @f4 0x140b5b760
namespace f4m_140b5b760 {
extern uint8_t DAT_142d1f4e0[];
extern uint8_t DAT_142d1f540[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140b5b760(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d1f540;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d1f4e0;
    return;
  }
  *argument1 = (uint64_t)DAT_142d1f4e0;
  return;
}
}   // namespace f4m_140b5b760

// @f4 0x140b5b7f0
namespace f4m_140b5b7f0 {
struct Object;

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
	char pad28[0x8];
	Member30_Object k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d1f520[];
extern void* DAT_142d1f4e0[];
void FUN_140b5b210(void*);
void FUN_141b0f450(void*, void*);

void FUN_140b5b7f0(Object* apThis)
{
	apThis->pVtable = DAT_142d1f520;
	FUN_140b5b210(&apThis->k30);
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u20 = 0;
	}
	apThis->pVtable = DAT_142d1f4e0;
}
}   // namespace f4m_140b5b7f0

// @f4 0x140b5b8e0
namespace f4m_140b5b8e0 {
extern uint8_t DAT_142d1f4e0[];
extern uint8_t DAT_142d1f550[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140b5b8e0(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d1f550;
  value1 = argument1[6];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[6] = 0;
  }
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
  }
  *argument1 = (uint64_t)DAT_142d1f4e0;
  return;
}
}   // namespace f4m_140b5b8e0

// @f4 0x140b5bbd0
namespace f4m_140b5bbd0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int FUN_140b5bbd0(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b5bbd0

// @f4 0x140b5bc00
namespace f4m_140b5bc00 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1420b9c80(unsigned __int64, Arg1*, unsigned __int64);
void FUN_141b0f450(void*, void*);

unsigned int FUN_140b5bc00(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u8 >> 6) & 1))
	{
	FUN_1420b9c80(apArg1->u0, apArg1, apArg1->u10);
	apArg1->u0 = 0;
	}
	apArg1->u8 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace f4m_140b5bc00

// @f4 0x140b5bc80
namespace f4m_140b5bc80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5bc80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5bc80

// @f4 0x140b5bcc0
namespace f4m_140b5bcc0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67600;

namespace LooksMenuUtils {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset  // src: modding community (Buffout 4 PDB)
void FUN_140b3bca0();
}

namespace CreationClub {
// Answers the question asked when the loaded content changed.  src: modding community (Buffout 4 PDB)
struct CreationChanged_ConfirmResetCallback {
    // CreationClub::CreationChanged_ConfirmResetCallback::operator()  // src: modding community (Buffout 4 PDB)
    void FUN_140b5bcc0(char choice);
};

// The first button closes the manager and resets the looks menu; the other keeps it open.
void CreationChanged_ConfirmResetCallback::FUN_140b5bcc0(char choice)
{
    if (choice == 0) {
        DAT_145a67600.Invoke("onConfirmCloseManager", 0, 0, 0);
        LooksMenuUtils::FUN_140b3bca0();
    } else {
        DAT_145a67600.Invoke("onDontCloseManager", 0, 0, 0);
    }
}
}
}   // namespace f4m_140b5bcc0

// @f4 0x140b5bd50
namespace f4m_140b5bd50 {
// FUN_140b5bd50: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void FUN_142114350(void* object);
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* FUN_140b5bd50(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            FUN_142114350(end);
        }
        if (flags & 1) {
            if (DAT_1438cce00.owningThread != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, base, false);
        }
        return base;
    }
    FUN_142114350(objects);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, objects, false);
    }
    return objects;
}
}   // namespace f4m_140b5bd50

// @f4 0x140b5be30
namespace f4m_140b5be30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fe88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5be30(void** self, uint32_t flags) {
    *self = DAT_142d1fe88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5be30

// @f4 0x140b5be80
namespace f4m_140b5be80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5be80(void** self, uint32_t flags) {
    *self = DAT_142d1ff48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5be80

// @f4 0x140b5bed0
namespace f4m_140b5bed0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d1ffc8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140b5bed0 {
    const void* const* vftable;

    EventSink140b5bed0* FUN_140b5bed0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140b5bed0* EventSink140b5bed0::FUN_140b5bed0(uint32_t flags)
{
    vftable = DAT_142d1ffc8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140b5bed0

// @f4 0x140b5bf20
namespace f4m_140b5bf20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5bf20(void** self, uint32_t flags) {
    *self = DAT_142d1ff88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bf20

// @f4 0x140b5bf70
namespace f4m_140b5bf70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fec8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5bf70(void** self, uint32_t flags) {
    *self = DAT_142d1fec8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bf70

// @f4 0x140b5bfc0
namespace f4m_140b5bfc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20008[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5bfc0(void** self, uint32_t flags) {
    *self = DAT_142d20008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5bfc0
