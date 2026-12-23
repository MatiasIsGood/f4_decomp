// src/f4staging/f4blk_141260000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141265a80
namespace f4m_141265a80 {
struct HandleRefObject_141265a80
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Owner_141265a80;
struct Closure_141265a80;
struct Target_141265a80
{
    void FUN_1412685f0(const Closure_141265a80& closure) throw();
};

struct Reference_141265a80
{
    char pad000[0x20];
    HandleRefObject_141265a80 handleRef;   // 0x20
    char pad30[0x100 - 0x30];
    struct Target_141265a80* target;        // 0x100
};

struct RefPtr_141265a80
{
    Reference_141265a80* ptr;
    RefPtr_141265a80() : ptr(0) {}
    Reference_141265a80* operator->() const { return ptr; }
    operator Reference_141265a80*() const { return ptr; }
    ~RefPtr_141265a80() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner_141265a80;

struct Closure_141265a80
{
    RefPtr_141265a80* ref;
    Owner_141265a80* self;
    Closure_141265a80(RefPtr_141265a80* r, Owner_141265a80* s) : ref(r), self(s) {}
};

struct Owner_141265a80
{
    char pad[0x428];
    uint32_t handle;            // 0x428

    void FUN_141265a80();
};

void FUN_14000ac90(uint32_t* handle, RefPtr_141265a80* reference) throw();

void Owner_141265a80::FUN_141265a80()
{
    RefPtr_141265a80 reference;
    FUN_14000ac90(&handle, &reference);
    if (reference)
    {
        Target_141265a80* target = reference->target;
        target->FUN_1412685f0(Closure_141265a80(&reference, this));
    }
}
}   // namespace f4m_141265a80

// @f4 0x141265b00
namespace f4m_141265b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x428];
    unsigned char m428; // +0x428
    uint8_t pad429[0x14];
    unsigned char m43d; // +0x43d
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14000ac90(void*, void*);
void* FUN_140080750(void*);
void* FUN_1401a5db0(void*, void*, void*, int);
void* FUN_1401a5f50(void*);
void* FUN_1401e2cd0();
void* FUN_1403fb9f0(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void FUN_141265b00(Object* apArg1)
{
    void* tmp;
    unsigned char tmp2[16];
    tmp = 0;
    FUN_14000ac90(&apArg1->m428, &tmp);
    void* value15 = 0;
    void* value16 = tmp;
    if (tmp != 0)
    {
        Object2* value2 = (Object2*)tmp;
        void* result2 = FUN_1401e2cd0();
        void* value11 = 0;
        if (result2 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = FUN_140080750(result4);
                value7 = result5;
            }
            FUN_1401a5db0(tmp2, result2, value7, 1);
            FUN_1403fb9f0(value2, tmp2);
            apArg1->m43d = 1;
            FUN_1401a5f50(tmp2);
            value11 = value7;
        }
        Object3* sub = (Object3*)&value2->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result9 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value15 = value11;
        value16 = value2;
    }
}
}   // namespace f4m_141265b00

// @f4 0x141265c00
namespace f4m_141265c00 {
class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;  // 08 (low 10 bits)
};

class TESObjectREFR
{
public:
	void FUN_1403fc730();

	uint64_t          unk00;      // 00
	uint64_t          unk08;      // 08
	uint64_t          unk10;      // 10
	uint64_t          unk18;      // 18
	BSHandleRefObject handleRef;  // 20
};

struct ObjectRefHandle
{
	void FUN_14000ac90(TESObjectREFR** a_out);  // resolve (adds a reference)

	uint32_t handle;
};

// src: reasoned - runs the pending action on the stored reference once and clears the pending flag.
struct PendingRefAction
{
	void FUN_141265c00();

	uint8_t         unk000[0x428];
	ObjectRefHandle target;   // 428
	uint8_t         unk42C[0x11];
	bool            pending;  // 43D
};

void PendingRefAction::FUN_141265c00()
{
	if (pending) {
		TESObjectREFR* looked = 0;
		target.FUN_14000ac90(&looked);
		TESObjectREFR* ref = looked;
		if (ref)
			ref->FUN_1403fc730();
		pending = false;
		if (ref)
			ref->handleRef.DecRefCount();
	}
}
}   // namespace f4m_141265c00

// @f4 0x141265e70
namespace f4m_141265e70 {
struct ItemSlot_141265e70;
extern ItemSlot_141265e70 DAT_145a66bb0;
extern void* DAT_145aa4388;
void* FUN_140411410(void* source, void* scratch);
int FUN_140aec980(ItemSlot_141265e70* item, void* owner, uint8_t flag);

struct ItemSlot_141265e70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
struct ContainerMenu
{
    uint8_t pad008[0x1f8];
    ItemSlot_141265e70* playerItems;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t playerItemCount;
    uint32_t unk214;
    uint8_t playerLocked;
    uint8_t pad219[0x67];
    ItemSlot_141265e70* containerItems;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t containerItemCount;
    uint32_t unk294;
    uint8_t containerLocked;
    uint8_t pad299[0x187];
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;

    virtual bool FUN_141265e70(int index, bool fromContainer);
};

bool ContainerMenu::FUN_141265e70(int index, bool fromContainer)
{
    if (index > -1)
    {
        ItemSlot_141265e70* item;
        void* owner;
        uint32_t handle;
        uint64_t scratch;

        if (fromContainer)
        {
            if (!containerLocked && index >= 0 && (uint32_t)index < containerItemCount)
            {
                item = &containerItems[(uint32_t)index];
            }
            else
            {
                item = &DAT_145a66bb0;
            }
            handle = unk428;
            owner = &handle;
        }
        else
        {
            if (!playerLocked && index >= 0 && (uint32_t)index < playerItemCount)
            {
                item = &playerItems[(uint32_t)index];
            }
            else
            {
                item = &DAT_145a66bb0;
            }
            owner = FUN_140411410(DAT_145aa4388, &scratch);
        }

        int result = FUN_140aec980(item, owner, 1);
        if (result != 0 && result != 5)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141265e70
