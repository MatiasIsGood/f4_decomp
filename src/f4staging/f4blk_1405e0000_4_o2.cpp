// src/f4staging/f4blk_1405e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405e40d0
namespace f4m_1405e40d0 {
class TESForm;

// src: PC_PDB_2019 (BGSLocation, a form)
class BGSLocation;

// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The captures of the quest's lambda that saves each id and location pair: the save buffer.
struct SaveIDLocationClosure
{
    BGSSaveGameBuffer* pSaveGameBuffer;
};

// Saves one entry: its id, then the location's form id (the lambda's body; the closure is its first parameter).
// src: PC_PDB_2019 0x1405e40d0
BSContainer::ForEachResult FUN_1405e40d0(const SaveIDLocationClosure* apClosure, unsigned int auiID, BGSLocation* apLoc)
{
    apClosure->pSaveGameBuffer->SaveData(auiID);
    apClosure->pSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(apLoc), 0);
    return BSContainer::Continue;
}
}   // namespace f4m_1405e40d0

// @f4 0x1405e4150
namespace f4m_1405e4150 {
class DispatchInterface1405e4150_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1405f49d0(uint64_t, uint64_t);

uint32_t FUN_1405e4150(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405e4150_1e*>(arg2)->Invoke();
    if (callResult1 == 0) {
        return 1;
    }
    FUN_1405f49d0(arg2, callResult1);
    return 1;
}
}   // namespace f4m_1405e4150

// @f4 0x1405e41a0
namespace f4m_1405e41a0 {
class DispatchInterface1405e41a0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1405f49d0(uint64_t, uint64_t);

uint32_t FUN_1405e41a0(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405e41a0_1b*>(arg1)->Invoke();
    if (callResult1 == 0) {
        return 1;
    }
    FUN_1405f49d0(arg1, callResult1);
    return 1;
}
}   // namespace f4m_1405e41a0

// @f4 0x1405e41f0
namespace f4m_1405e41f0 {
uint64_t FUN_1405de630(uint64_t, uint32_t);
uint64_t FUN_1400d9f10(uint64_t);

extern uint64_t DAT_1458d0778;

uint32_t FUN_1405e41f0(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2 + 0xf4);
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value1)))) >> 15)) & 1) == 0) {
        return 1;
    }
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(value1)) >> 14)) & 1) != 0) {
        const uint64_t callResult1 = FUN_1405de630(arg2, 0);
        return 1;
    }
    const uint64_t value2 = DAT_1458d0778;
    const uint64_t callResult1 = FUN_1400d9f10(value2);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 1;
    }
    FUN_1405de630(arg2, 0);
    return 1;
}
}   // namespace f4m_1405e41f0

// @f4 0x1405e4240
namespace f4m_1405e4240 {
extern void* DAT_1458d0778;

bool FUN_1400d9f10(void* manager, void* object);
void FUN_1405de630(void* object, int flag);

struct FlaggedObject_1405e4240 {
    char unk00[0xf4];
    uint16_t flags;
};

int FUN_1405e4240(FlaggedObject_1405e4240* object)
{
    uint16_t flags = object->flags;

    if ((uint8_t)(flags >> 15) & 1) {
        if (!((uint8_t)(flags >> 14) & 1)) {
            if (FUN_1400d9f10(DAT_1458d0778, object))
                return 1;
        }
        FUN_1405de630(object, 0);
    }
    return 1;
}
}   // namespace f4m_1405e4240

// @f4 0x1405e42c0
namespace f4m_1405e42c0 {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;   // 0x1a
    uint8_t unk1b[0xf4 - 0x1b];
    uint16_t flagsF4;   // 0xf4, bit 15: excluded

    bool IsExcluded() const { return (flagsF4 >> 15) & 1; }
};

// BSScrapArray<TESForm*>.
struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    TESForm** items() const { return static_cast<TESForm**>(data); }
};

struct FormFilter;

extern FormFilter* DAT_1458d0778;

bool FUN_1400d9f10(FormFilter* filter, TESForm* form);

// Collector callback state.
struct FormCollector
{
    FormScrapArray* forms;

    uint32_t FUN_1405e42c0(TESForm* form);
};

// Collects forms of type 0x50 that pass the filter and are not excluded; always continues the walk.
uint32_t FormCollector::FUN_1405e42c0(TESForm* form)
{
    if (form && form->formType == 0x50 && FUN_1400d9f10(DAT_1458d0778, form) && !form->IsExcluded())
    {
        FormScrapArray* array = forms;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(TESForm*));
        if (index != (uint32_t)-1)
            new (&array->items()[index]) TESForm*(form);
    }
    return 1;
}
}   // namespace f4m_1405e42c0

// @f4 0x1405e4390
namespace f4m_1405e4390 {
// 120 B: flagged iteration over a header-indirect pointer array: the header and
// its count/items are re-read every iteration (the callee may modify them).
struct E {
    unsigned char pad[0xF4];
    unsigned short flagsF4;
};

struct H {
    unsigned char pad0[8];
    E** items;
    unsigned char pad10[8];
    unsigned int count18;
};

struct S {
    H* hdr;
    void* field8;
};

extern void FUN_1405de450(E* e, void* arg2, void* field8);

// src: reasoned name (flagged per-element dispatch)
int FUN_1405e4390(S* self, void* arg2)
{
    for (unsigned i = 0; i < self->hdr->count18; ++i) {
        E* e = self->hdr->items[i];
        FUN_1405de450(e, arg2, self->field8);
        e->flagsF4 |= 0x8000;
    }
    return 1;
}
}   // namespace f4m_1405e4390

// @f4 0x1405e4410
namespace f4m_1405e4410 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64);

unsigned int FUN_1405e4410(void*, Arg1* apArg1)
{
	FUN_140cdc660(DAT_145a73360);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4410

// @f4 0x1405e4440
namespace f4m_1405e4440 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64, Object*);

unsigned int FUN_1405e4440(Object* apThis)
{
	FUN_140cdc660(DAT_145a73360, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4440

// @f4 0x1405e4480
namespace f4m_1405e4480 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64);

unsigned int FUN_1405e4480(void*, Arg1* apArg1)
{
	FUN_140cdc660(DAT_145a73360);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4480

// @f4 0x1405e44b0
namespace f4m_1405e44b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64, Object*);

unsigned int FUN_1405e44b0(Object* apThis)
{
	FUN_140cdc660(DAT_145a73360, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e44b0

// @f4 0x1405e44f0
namespace f4m_1405e44f0 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64);

unsigned int FUN_1405e44f0(void*, Arg1* apArg1)
{
	FUN_140cdc660(DAT_145a73360);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e44f0

// @f4 0x1405e4520
namespace f4m_1405e4520 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64, Object*);

unsigned int FUN_1405e4520(Object* apThis)
{
	FUN_140cdc660(DAT_145a73360, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4520

// @f4 0x1405e4560
namespace f4m_1405e4560 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64);

unsigned int FUN_1405e4560(void*, Arg1* apArg1)
{
	FUN_140cdc660(DAT_145a73360);
	apArg1->u10 = apArg1->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4560

// @f4 0x1405e4590
namespace f4m_1405e4590 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a73360;
void FUN_140cdc660(unsigned __int64, Object*);

unsigned int FUN_1405e4590(Object* apThis)
{
	FUN_140cdc660(DAT_145a73360, apThis);
	apThis->u10 = apThis->u10 & 0xffdfffff;
	return 1;
}
}   // namespace f4m_1405e4590

// @f4 0x1405e45d0
namespace f4m_1405e45d0 {
extern void* DAT_145a73360;
void FUN_140cdc9d0(void*, void*, int);

int FUN_1405e45d0(void* apArg1, void* apArg2)
{
    FUN_140cdc9d0(DAT_145a73360, apArg2, 0);
    return 1;
}
}   // namespace f4m_1405e45d0

// @f4 0x1405e4600
namespace f4m_1405e4600 {
extern void* DAT_145a73360;
void FUN_140cdc9d0(void*, void*, int);

int FUN_1405e4600(void* apArg1)
{
    FUN_140cdc9d0(DAT_145a73360, apArg1, 0);
    return 1;
}
}   // namespace f4m_1405e4600

// @f4 0x1405e4640
namespace f4m_1405e4640 {
extern void* DAT_145a73360;
void FUN_140cdc9d0(void*, void*, int);

int FUN_1405e4640(void* apArg1, void* apArg2)
{
    FUN_140cdc9d0(DAT_145a73360, apArg2, 0);
    return 1;
}
}   // namespace f4m_1405e4640

// @f4 0x1405e4670
namespace f4m_1405e4670 {
extern void* DAT_145a73360;

void FUN_140cdc9d0(void*, void*, int);

uint32_t FUN_1405e4670(void* object)
{
    FUN_140cdc9d0(DAT_145a73360, object, 0);
    return 1;
}
}   // namespace f4m_1405e4670

// @f4 0x1405e46c0
namespace f4m_1405e46c0 {
extern "C" void FUN_14010ec30(void* self);
extern "C" void* DAT_1458cf080;
extern "C" void* DAT_145aa4388;

struct Cls_1405e46c0 {
    void** vtable;
    uint8_t unk08[0xa0];
    void* unk_a8;
    void* unk_b0;
};

extern "C" int FUN_1405e46c0(void* self, Cls_1405e46c0* obj, uint8_t* out)
{
    if (obj != nullptr && obj->unk_b0 != nullptr) {
        FUN_14010ec30(DAT_1458cf080);
        obj->unk_a8 = nullptr;
        void* rax = DAT_145aa4388;
        if (rax != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) == obj) {
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) = nullptr;
        }
        void** vtbl = obj->vtable;
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        *out = 1;
    }
    return 1;
}
}   // namespace f4m_1405e46c0

// @f4 0x1405e4780
namespace f4m_1405e4780 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void FUN_1405f49d0(Arg1*, unsigned __int64);
void FUN_1405f8580(Arg1*);

unsigned int FUN_1405e4780(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apArg1->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1405f49d0(apArg1, v0);
	}
	}
	FUN_1405f8580(apArg1);
	}
	return 1;
}
}   // namespace f4m_1405e4780

// @f4 0x1405e47d0
namespace f4m_1405e47d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void FUN_1405f49d0(Object*, unsigned __int64);
void FUN_1405f8580(Object*);

unsigned int FUN_1405e47d0(Object* apThis)
{
	if (apThis)
	{
	if (((unsigned char)(apThis->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apThis->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1405f49d0(apThis, v0);
	}
	}
	FUN_1405f8580(apThis);
	}
	return 1;
}
}   // namespace f4m_1405e47d0

// @f4 0x1405e4830
namespace f4m_1405e4830 {
uint64_t FUN_14058ce60(uint64_t);

extern uint64_t DAT_1458d0898;

uint32_t FUN_1405e4830(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0898;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = FUN_14058ce60(arg2);
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_14058ce60(arg2);
    return 1;
}
}   // namespace f4m_1405e4830

// @f4 0x1405e4880
namespace f4m_1405e4880 {
uint64_t FUN_14058ce60();

extern uint64_t DAT_1458d0898;

uint32_t FUN_1405e4880(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0898;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = FUN_14058ce60();
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_14058ce60();
    return 1;
}
}   // namespace f4m_1405e4880

// @f4 0x1405e48e0
namespace f4m_1405e48e0 {
// The manager pointer.  src: reasoned name
extern "C" void* DAT_1458cf080;

// The object handler.  src: traced callee
extern "C" void FUN_14010ec30(void* pManager, void* pObject);

// The object's vtable; slot 0 releases the object.  src: reasoned name
struct ObjectVtbl {
    void (*Delete)(void* pSelf, uint32_t uFlags);   // +0x00
};

// The object being released.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x38];
    void* m_pField40;        // +0x40
};

// Notifies the manager and releases the object.  src: reasoned name
uint32_t FUN_1405e48e0(void* self, Object* pObject)
{
    if (pObject) {
        FUN_14010ec30(DAT_1458cf080, pObject);

        void** pField40 = &pObject->m_pField40;
        *pField40 = 0;

        pObject->m_pVTable->Delete(pObject, 1);
    }

    return 1;
}
}   // namespace f4m_1405e48e0

// @f4 0x1405e4930
namespace f4m_1405e4930 {
struct TESForm
{
  virtual ~TESForm();

  uint8_t pad[0x38];
  uint64_t unk40;
};

extern uint64_t DAT_1458cf080;
extern void FUN_14010ec30(uint64_t, uint64_t);

uint64_t FUN_1405e4930(TESForm *form)
{
  if (form) {
    FUN_14010ec30(DAT_1458cf080, (uint64_t)(form));
    form->unk40 = 0;
    delete form;
  }
  return 1;
}
}   // namespace f4m_1405e4930

// @f4 0x1405e49a0
namespace f4m_1405e49a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405e49a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405e49a0

// @f4 0x1405e4a20
namespace f4m_1405e4a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405e4a20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405e4a20

// @f4 0x1405e4ab0
namespace f4m_1405e4ab0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405e4ab0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405e4ab0

// @f4 0x1405e4ad0
namespace f4m_1405e4ad0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405e4ad0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405e4ad0

// @f4 0x1405e4b20
namespace f4m_1405e4b20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1405e4b20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405e4b20

// @f4 0x1405e4b70
namespace f4m_1405e4b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405e4b70(ManagedObject* const& object)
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
}   // namespace f4m_1405e4b70

// @f4 0x1405e4c50
namespace f4m_1405e4c50 {
class TESForm;
class FormEntryArray;

struct FormEntry1405e4c50 {
    TESForm* form;
};

struct FormTypeCollector1405e4c50 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1405e4c50* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405e4c50(FormTypeCollector1405e4c50* collector, const FormEntry1405e4c50& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405e4c50

// @f4 0x1405e4c90
namespace f4m_1405e4c90 {
void FUN_1400115b0(void* apArg1);

int FUN_1405e4c90(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1405e4c90

// @f4 0x1405e4d50
namespace f4m_1405e4d50 {
uint64_t FUN_1405dbcf0(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t FUN_140389230(uint64_t, uint64_t);

uint32_t FUN_1405e4d50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value181) = value151;
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value301 + 0x8) = value271;
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value411);
    if (!(value481 != value441)) {
        const uint8_t value531 = *reinterpret_cast<const uint8_t*>(value371 + 0x1b);
        const uint8_t value571 = *reinterpret_cast<const uint8_t*>(value371 + 0x1a);
        const uint8_t value621 = *reinterpret_cast<const uint8_t*>(value371 + 0x19);
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value371 + 0x18);
        const uint64_t callResult781 = FUN_1405dbcf0(value411, static_cast<uint32_t>(value671), static_cast<uint32_t>(value621), static_cast<uint32_t>(value571), static_cast<uint8_t>(static_cast<uint32_t>(value531)));
        if (!(static_cast<uint8_t>(callResult781) == 0)) {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value371);
            FUN_140389230(value871, value411);
        }
    }
    const uint64_t value981 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value981) = 1;
    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value1221 = *reinterpret_cast<const uint32_t*>(value1131);
    return value1221;
}
}   // namespace f4m_1405e4d50

// @f4 0x1405e4e00
namespace f4m_1405e4e00 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void FUN_1405e77c0(void* visitor, Node* node);

uint32_t FUN_1405e4e00(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        FUN_1405e77c0(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e4e00

// @f4 0x1405e4e60
namespace f4m_1405e4e60 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* DAT_145a73360;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int FUN_1405e4e60(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::FUN_1405e4e60(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            DAT_145a73360->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e4e60

// @f4 0x1405e4f00
namespace f4m_1405e4f00 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void FUN_1405e7b40(void* visitor, Node* node);

uint32_t FUN_1405e4f00(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        FUN_1405e7b40(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e4f00

// @f4 0x1405e4f60
namespace f4m_1405e4f60 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* DAT_145a73360;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int FUN_1405e4f60(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::FUN_1405e4f60(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            DAT_145a73360->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e4f60
