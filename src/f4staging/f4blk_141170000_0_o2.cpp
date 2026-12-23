// src/f4staging/f4blk_141170000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1411700f0
namespace f4m_1411700f0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_1411700f0_src {
    uint8_t unk00[8];
    float x;
    float y;
    float z;
    uint8_t unk14;
};

struct Cls_1411700f0_dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1411700f0(Cls_1411700f0_src* src, Cls_1411700f0_dst* dst)
{
    uint32_t edi = dst->size + 0xc;
    float x = src->x;
    float y = src->y;
    float z = src->z;
    if (edi > dst->capacity) {
        FUN_140d0a110(dst, edi);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = x;
    *reinterpret_cast<float*>(p + 4) = y;
    *reinterpret_cast<float*>(p + 8) = z;
    dst->size = edi;
    uint8_t b = src->unk14;
    ++edi;
    if (edi > dst->capacity) {
        FUN_140d0a110(dst, edi);
    }
    dst->data[dst->size] = b;
    dst->size = edi;
}
}   // namespace f4m_1411700f0

// @f4 0x1411701a0
namespace f4m_1411701a0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t FUN_1411701a0(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1 + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    return FUN_140d06e20(arg2, arg1 + 0x14, 1, 1);
}
}   // namespace f4m_1411701a0

// @f4 0x141170200
namespace f4m_141170200 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141170200(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141170200

// @f4 0x141170280
namespace f4m_141170280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141170280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141170280

// @f4 0x141170310
namespace f4m_141170310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141170310(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141170310

// @f4 0x141170330
namespace f4m_141170330 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_141170330(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141170330

// @f4 0x141170380
namespace f4m_141170380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141170380(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141170380

// @f4 0x1411703d0
namespace f4m_1411703d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411703d0(ManagedObject* const& object)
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
}   // namespace f4m_1411703d0

// @f4 0x141170440
namespace f4m_141170440 {
struct Object_141170440 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141170440 handleRef;
};

struct PathSource_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_141170440* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_141170440 {
    Params_141170440* params;
};

struct __declspec(align(16)) ReferenceHolder_141170440 {
    Reference_141170440* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_141170440** reference);
float FUN_1410b6b10(Reference_141170440* reference, const void* points);

static inline const void* PointsOrNull_141170440(const PathSource_141170440* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141170440(const Filter_141170440* self, Reference_141170440* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_141170440(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141170440
int FUN_141170440(Filter_141170440* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141170440 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_141170440* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141170440(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141170440

// @f4 0x141170510
namespace f4m_141170510 {
struct Reference_141170440;
struct Reference_140853bf0;

struct Object_141170510 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141170510 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141170510 handleRef;
};

struct PathSource_141170510 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141170510 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_141170510* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_141170510 {
    Params_141170510* params;
};

struct __declspec(align(16)) ReferenceHolder_141170510 {
    Reference_141170510* pointer;
};
void FUN_140023740(const uint32_t*,Reference_141170440**);
float FUN_1410b6b10(Reference_141170440*,const void*);

static inline const void* PointsOrNull_141170510(const PathSource_141170510* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141170510(const Filter_141170510* self, Reference_141170510* reference)
{
    float distance = FUN_1410b6b10((Reference_141170440*)((Reference_140853bf0*)reference), PointsOrNull_141170510(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141170510
int FUN_141170510(Filter_141170510* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141170510 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_141170440**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_141170510* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141170510(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141170510

// @f4 0x1411706e0
namespace f4m_1411706e0 {
void* FUN_1410c0b30(void* apArg1);

void FUN_1411706e0(void* apArg1)
{
    void* result = FUN_1410c0b30(apArg1);
    void* (*funcPtr)(void*) = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(apArg1));
    funcPtr(result);
}
}   // namespace f4m_1411706e0

// @f4 0x141170720
namespace f4m_141170720 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a value callback first and a limit at +8
struct LimitCallbackOwner {
    int32_t (*value)(CallbackInput* input);   // 00
    int32_t limit;                             // 08
};

CallbackInput* FUN_1410c0b30(LimitCallbackOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for FUN_1410c0b30(owner) exceeds the limit.
bool FUN_141170720(LimitCallbackOwner* owner)
{
    return owner->value(FUN_1410c0b30(owner)) > owner->limit;
}
}   // namespace f4m_141170720

// @f4 0x141170740
namespace f4m_141170740 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a value callback first and a limit at +8
struct LimitCallbackOwner {
    int32_t (*value)(CallbackInput* input);   // 00
    int32_t limit;                             // 08
};

CallbackInput* FUN_1410c0b30(LimitCallbackOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for FUN_1410c0b30(owner) exceeds the limit.
bool FUN_141170740(LimitCallbackOwner* owner)
{
    return owner->value(FUN_1410c0b30(owner)) > owner->limit;
}
}   // namespace f4m_141170740

// @f4 0x141170760
namespace f4m_141170760 {
// complete (single-inheritance) class so its member-function pointers are 8 bytes
class CombatState
{
};

struct OpGreaterThan {};

template <class OBJ, class FUNC>
class CombatBehaviorMemberFunc
{
public:
    FUNC pFunc;
};

template <class LHS, class RHS, class OP>
class CombatBehaviorBinaryExpression
{
public:
    CombatBehaviorBinaryExpression(const LHS& arLHS, const RHS& arRHS) : kLHS(arLHS), kRHS(arRHS) {}

    LHS kLHS;
    RHS kRHS;
};

template <class T>
class CombatBehaviorExpression : public T
{
public:
    CombatBehaviorExpression(const T& arExpr) : T(arExpr) {}

    template <class U>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpGreaterThan> > operator>(const U& arValue1)
    {
        return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, U, OpGreaterThan> >(
            CombatBehaviorBinaryExpression<T, U, OpGreaterThan>(*this, arValue1));
    }
};

typedef CombatBehaviorMemberFunc<CombatState, unsigned int (CombatState::*)() const> StateUIntFunc;

// src: PC_PDB_2019 0x141170760
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<StateUIntFunc, int, OpGreaterThan> >
    CombatBehaviorExpression<StateUIntFunc>::operator><int>(const int& arValue1);
}   // namespace f4m_141170760

// @f4 0x141170840
namespace f4m_141170840 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141173cd0(uint64_t);

uint64_t FUN_141170840(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_141173cd0((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 3;
    return arg2;
}
}   // namespace f4m_141170840

// @f4 0x1411708a0
namespace f4m_1411708a0 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141173dd0(uint64_t);
uint64_t FUN_141173d50(uint64_t);

extern unsigned char DAT_1437dff54[];

uint64_t FUN_1411708a0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x50));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_141173dd0((static_cast<uint64_t>(value3) + value7) + 0x1);
    FUN_141173d50((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x1c) = 0;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = reinterpret_cast<uintptr_t>(DAT_1437dff54);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x40) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x44) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x48) = 0;
    return arg2;
}
}   // namespace f4m_1411708a0

// @f4 0x141170930
namespace f4m_141170930 {
// Appends a zeroed 8-byte slot to the buffer and returns a handle (buffer, offset) to it.

struct SlotBuffer;

struct SlotHandle
{
	SlotBuffer* buffer;  // 00
	uint32_t offset;     // 08
};

struct SlotBuffer
{
	void FUN_14086c050(uint32_t a_size) throw();
	SlotHandle FUN_141170930();

	char* data;      // 00
	uint32_t unk08;  // 08
	uint32_t size;   // 0C
};

SlotHandle SlotBuffer::FUN_141170930()
{
	uint32_t newSize = size + 8;
	FUN_14086c050(newSize);
	uint32_t offset = size;
	SlotHandle handle;
	handle.buffer = this;
	handle.offset = offset;
	size = newSize;
	new (data + offset) void*(0);
	return handle;
}
}   // namespace f4m_141170930

// @f4 0x141170980
namespace f4m_141170980 {
struct BufferRef_140855d30_141170980;

struct Buffer_140855d30_141170980
{
    void FUN_14086c050(uint32_t a_size);
    BufferRef_140855d30_141170980 FUN_141170980();

    char* data;          // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

struct BufferRef_140855d30_141170980
{
    BufferRef_140855d30_141170980(Buffer_140855d30_141170980* a_buffer, uint32_t a_offset) : buffer(a_buffer), offset(a_offset) {}

    Buffer_140855d30_141170980* buffer;  // 00
    uint32_t offset;           // 08
};

BufferRef_140855d30_141170980 Buffer_140855d30_141170980::FUN_141170980()
{
    const uint32_t newSize = size + 8;
    FUN_14086c050(newSize);
    const uint32_t offset = size;
    BufferRef_140855d30_141170980 result(this, offset);
    size = newSize;
    new (data + offset) void*(0);
    return result;
}
}   // namespace f4m_141170980

// @f4 0x1411709d0
namespace f4m_1411709d0 {
struct BufferRef_140855d30_1411709d0;

struct Buffer_140855d30_1411709d0
{
    void FUN_14086c050(uint32_t a_size);
    BufferRef_140855d30_1411709d0 FUN_1411709d0();

    char* data;          // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

struct BufferRef_140855d30_1411709d0
{
    BufferRef_140855d30_1411709d0(Buffer_140855d30_1411709d0* a_buffer, uint32_t a_offset) : buffer(a_buffer), offset(a_offset) {}

    Buffer_140855d30_1411709d0* buffer;  // 00
    uint32_t offset;           // 08
};

BufferRef_140855d30_1411709d0 Buffer_140855d30_1411709d0::FUN_1411709d0()
{
    const uint32_t newSize = size + 8;
    FUN_14086c050(newSize);
    const uint32_t offset = size;
    BufferRef_140855d30_1411709d0 result(this, offset);
    size = newSize;
    new (data + offset) void*(0);
    return result;
}
}   // namespace f4m_1411709d0

// @f4 0x141170a20
namespace f4m_141170a20 {
struct ZeroBlock16_141170a20 { uint64_t a, b; };
struct ByteStack_141170a20;
void FUN_14086c050(ByteStack_141170a20* self, uint32_t size);
struct StackSlot_141170a20 { ByteStack_141170a20* owner; uint32_t offset; };
struct ByteStack_141170a20 { char* data; uint32_t capacity; uint32_t size; StackSlot_141170a20 Push16(); };
StackSlot_141170a20 ByteStack_141170a20::Push16() { uint32_t n = size + 0x10; FUN_14086c050(this, n); StackSlot_141170a20 r; r.owner = this; r.offset = size; size = n; ZeroBlock16_141170a20* p = (ZeroBlock16_141170a20*)(data + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace f4m_141170a20

// @f4 0x141170a80
namespace f4m_141170a80 {
// Returns the thread's current context object.  src: traced callee
extern "C" void* FUN_1410c0b30(void* self);

// The object with the comparison callback.  src: reasoned name
struct Self {
    int (*m_pGetValue)(void* pObject);   // +0x00
};

// Tells whether the callback's value exceeds the given value.
// src: reasoned name
bool FUN_141170a80(Self* self, int* pValue)
{
    void* pObject = FUN_1410c0b30(self);
    int iValue = self->m_pGetValue(pObject);
    return iValue > *pValue;
}
}   // namespace f4m_141170a80

// @f4 0x141170ab0
namespace f4m_141170ab0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_141170ab0(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141170ab0

// @f4 0x141170cc0
namespace f4m_141170cc0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_141170cc0(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141170cc0
