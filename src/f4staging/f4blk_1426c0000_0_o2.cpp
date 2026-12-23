// src/f4staging/f4blk_1426c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426c0000
namespace f4m_1426c0000 {
extern float DAT_142c48d60;
extern float DAT_142c5bf74;
class Base_1426c0000 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x54 capped at the limit at 0x142c5bf74.
float FUN_1426c0000(char* part)
{
    Base_1426c0000* owner = reinterpret_cast<Base_1426c0000*>(part - 0x120);
    if (owner->IsFull()) {
        return DAT_142c48d60;
    }
    float value = *reinterpret_cast<float*>(part + 0x54);
    if (value > DAT_142c5bf74) {
        value = DAT_142c5bf74;
    }
    return value;
}
}   // namespace f4m_1426c0000

// @f4 0x1426c0050
namespace f4m_1426c0050 {
// src: PDB 1.10.155 0x1426c0050
struct Src { char pad[0x930]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* FUN_1425f4790(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426c0050

// @f4 0x1426c00e0
namespace f4m_1426c00e0 {
// FUN_1426c00e0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1426c00e0 {
    Result_1426c00e0();
    Result_1426c00e0(const Result_1426c00e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1426c00e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1426c00e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1426c00e0 FUN_1426c00e0(void* a_arg1, void* a_arg2);
};

Result_1426c00e0 Object_1426c00e0::FUN_1426c00e0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1426c00e0

// @f4 0x1426c0100
namespace f4m_1426c0100 {
// FUN_1426c0100: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1426c0100 {
    Result_1426c0100();
    Result_1426c0100(const Result_1426c0100& a_other);

    uint64_t unk00;  // 00
};

class Object_1426c0100 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1426c0100 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1426c0100 FUN_1426c0100(void* a_arg1, void* a_arg2);
};

Result_1426c0100 Object_1426c0100::FUN_1426c0100(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1426c0100

// @f4 0x1426c0120
namespace f4m_1426c0120 {
class CallbackBind_1426c0120;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed50
{
public:
    ~FUN_1426bed50();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c0120Ptr
{
public:
    ~CallbackBind_1426c0120Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0120* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0120*);
};

CallbackBind_1426c0120Ptr FUN_1426bca50(CallbackBind_1426c0120& source);
FUN_1426bed50 FUN_1426bdc00(CallbackBind_1426c0120Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0120.
class CallbackBind_1426c0120
{
public:
    virtual FUN_1426bed50 MakePtr();
};

// src: PDB 1.10.155 0x1426c0120
FUN_1426bed50 CallbackBind_1426c0120::MakePtr()
{
    return FUN_1426bdc00(FUN_1426bca50(*this));
}
}   // namespace f4m_1426c0120

// @f4 0x1426c0180
namespace f4m_1426c0180 {
class CallbackBind_1426c0180;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c0180Ptr
{
public:
    ~CallbackBind_1426c0180Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0180* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0180*);
};

CallbackBind_1426c0180Ptr FUN_1426bcb60(CallbackBind_1426c0180& source);
FUN_1425bdce0 FUN_1426bdc60(CallbackBind_1426c0180Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0180.
class CallbackBind_1426c0180
{
public:
    virtual FUN_1425bdce0 MakePtr();
};

// src: PDB 1.10.155 0x1426c0180
FUN_1425bdce0 CallbackBind_1426c0180::MakePtr()
{
    return FUN_1426bdc60(FUN_1426bcb60(*this));
}
}   // namespace f4m_1426c0180

// @f4 0x1426c01e0
namespace f4m_1426c01e0 {
class CallbackBind_1426c01e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed90
{
public:
    ~FUN_1426bed90();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c01e0Ptr
{
public:
    ~CallbackBind_1426c01e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c01e0* m_ptr;
    void (*m_deleter)(CallbackBind_1426c01e0*);
};

CallbackBind_1426c01e0Ptr FUN_1426bcbf0(CallbackBind_1426c01e0& source);
FUN_1426bed90 FUN_1426bdcc0(CallbackBind_1426c01e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c01e0.
class CallbackBind_1426c01e0
{
public:
    virtual FUN_1426bed90 MakePtr();
};

// src: PDB 1.10.155 0x1426c01e0
FUN_1426bed90 CallbackBind_1426c01e0::MakePtr()
{
    return FUN_1426bdcc0(FUN_1426bcbf0(*this));
}
}   // namespace f4m_1426c01e0

// @f4 0x1426c0240
namespace f4m_1426c0240 {
class CallbackWrapper_1426c0240;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426c0240Ptr
{
public:
    ~CallbackWrapper_1426c0240Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426c0240* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426c0240*);
};

CallbackWrapper_1426c0240Ptr FUN_1426bccf0(CallbackWrapper_1426c0240& source);
FUN_142590ef0 FUN_1426bdba0(CallbackWrapper_1426c0240Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426c0240.
class CallbackWrapper_1426c0240
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x1426c0240
FUN_142590ef0 CallbackWrapper_1426c0240::MakePtr()
{
    return FUN_1426bdba0(FUN_1426bccf0(*this));
}
}   // namespace f4m_1426c0240

// @f4 0x1426c02a0
namespace f4m_1426c02a0 {
struct Object_1426c02a0;

void FUN_1426501b0(Object_1426c02a0* destination, const Object_1426c02a0* source, void* unk3, void* unk4, uint32_t flags); // base copy

struct Object_1426c02a0
{
    Object_1426c02a0* FUN_1426c02a0(Object_1426c02a0* destination, void* unk3, void* unk4) const;

    uint8_t  unk000[0x470];
    uint32_t unk470; // 0x470
};

// Copies this object into the destination: the base part, then the field at 0x470.
Object_1426c02a0* Object_1426c02a0::FUN_1426c02a0(Object_1426c02a0* destination, void* unk3, void* unk4) const
{
    FUN_1426501b0(destination, this, unk3, unk4, 0);
    destination->unk470 = unk470;
    return destination;
}
}   // namespace f4m_1426c02a0

// @f4 0x1426c02e0
namespace f4m_1426c02e0 {
struct DynBuffer {
    char* pFirst;
    char* pLast;
    char* pEnd;

    DynBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void Clear() { pLast = pFirst; }
    ~DynBuffer();
};

struct FixedString {
    DynBuffer kDynBuf;
    size_t ulLength;
    char cBuf[1];

    void FUN_1426bf740(const char* apText, size_t aulLen);

    void Clear() {
        ulLength = 0;
        cBuf[0] = 0;
        kDynBuf.Clear();
    }

    FixedString(const FixedString& arOther) : ulLength(0) {
        Clear();
        size_t ulCount = arOther.ulLength;
        if (arOther.kDynBuf.pEnd == arOther.kDynBuf.pFirst) {
            FUN_1426bf740(arOther.cBuf, ulCount);
        } else {
            FUN_1426bf740(arOther.kDynBuf.pFirst, ulCount);
        }
    }
};

struct BnetString {
    FixedString impl;

    BnetString(const BnetString& other) : impl(other.impl) {}
    BnetString FUN_1426c02e0() const;
};

BnetString BnetString::FUN_1426c02e0() const
{
    return *this;
}
}   // namespace f4m_1426c02e0

// @f4 0x1426c0340
namespace f4m_1426c0340 {
extern "C" {
    void FUN_1426bce70(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* FUN_1426c0340(TargetObject* self) {
    if (self->flag_10 == 0) {
        FUN_1426bce70(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace f4m_1426c0340

// @f4 0x1426c0370
namespace f4m_1426c0370 {
// src: placeholder name FUN_1426c0370 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1426c0370(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426c0370

// @f4 0x1426c03e0
namespace f4m_1426c03e0 {
struct Result
{
    void* unknown000;
    void* unknown008;

    ~Result();
};

struct Object
{
    uint8_t unknown000[0x10];
    Result unknown010;

    Result FUN_1426c03e0();
};

Result Object::FUN_1426c03e0()
{
    Result result;
    result.unknown000 = unknown010.unknown000;
    result.unknown008 = unknown010.unknown008;
    unknown010.unknown000 = 0;
    unknown010.unknown008 = 0;
    return result;
}
}   // namespace f4m_1426c03e0

// @f4 0x1426c0410
namespace f4m_1426c0410 {
struct Pair { void* a; void* b; };
struct Flag { volatile unsigned int value; unsigned long long pad; };
Pair* FUN_1426c0410(Pair* src, Pair* dst)
{
    Flag flag;
    dst->a = src->a;
    flag.value = 0;
    dst->b = src->b;
    src->a = nullptr;
    src->b = nullptr;
    return dst;
}
}   // namespace f4m_1426c0410

// @f4 0x1426c0440
namespace f4m_1426c0440 {
struct Object_1426c0440 {
    char pad00[0x478];
    char member[1];  // 478
};
void FUN_1426a90a0(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x478.
void* FUN_1426c0440(Object_1426c0440* object, void* result, void* a, void* b)
{
    FUN_1426a90a0(result, object->member, a, b, 0);
    return result;
}
}   // namespace f4m_1426c0440

// @f4 0x1426c0470
namespace f4m_1426c0470 {
struct Object_1426c0470 {
    char pad00[0x4c0];
    char member[1];  // 4C0
};
void FUN_14258dec0(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x4c0.
void* FUN_1426c0470(Object_1426c0470* object, void* result, void* a, void* b)
{
    FUN_14258dec0(result, object->member, a, b, 0);
    return result;
}
}   // namespace f4m_1426c0470
