// src/f4staging/f4blk_141c70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141c7e000
namespace f4m_141c7e000 {
struct Element
{
    uint8_t unknown000[0xac];
    float value;
    uint8_t unknown0b0[0x8];
};

struct Object
{
    uint8_t unknown000[0xb0];
    Element** elementTable;
};

float FUN_141c7e000(Object* object, uint16_t firstIndex, uint16_t secondIndex)
{
    uint64_t groupIndex = firstIndex;
    groupIndex *= 5;
    Element* element = object->elementTable[groupIndex];
    return element[secondIndex].value;
}
}   // namespace f4m_141c7e000

// @f4 0x141c7e030
namespace f4m_141c7e030 {
struct Inner
{
    uint8_t unknown000[0xb0];
    float unknown0b0;
    uint8_t unknown0b4[4];
};

struct Outer
{
    uint8_t unknown000[0xb0];
    Inner** unknown0b0;
};

float FUN_141c7e030(const Outer* object, uint16_t firstIndex, uint16_t secondIndex)
{
    return object->unknown0b0[firstIndex * 5][secondIndex].unknown0b0;
}
}   // namespace f4m_141c7e030

// @f4 0x141c7e060
namespace f4m_141c7e060 {
struct Object;
struct Type1_b0;

struct Object
{
	char pad00[0xb0];
	Type1_b0* pb0;
};

struct Type1_b0
{
	unsigned __int64 a0[1];
};



unsigned __int64 FUN_141c7e060(Object* apThis, unsigned short auiArg1, unsigned short auiArg2)
{

	return apThis->pb0->a0[(unsigned __int64)((unsigned short)auiArg1) * 5] + (((unsigned __int64)((unsigned short)auiArg2) * 0xb8) + 0xc);
}
}   // namespace f4m_141c7e060

// @f4 0x141c7e090
namespace f4m_141c7e090 {
struct Element_141c7e090 {
    char unk00[0x78];
    char data[0x40];  // 78
};

struct Group_141c7e090 {
    Element_141c7e090* elements;  // 00
    char unk08[0x20];
};

struct Owner_141c7e090 {
    char unk00[0xb0];
    Group_141c7e090* groups;  // b0
};

// src: reasoned; the address of the +0x78 data of element `element` in group `group`. Name unknown.
void* FUN_141c7e090(Owner_141c7e090* owner, unsigned short group, unsigned short element)
{
    return owner->groups[group].elements[element].data;
}
}   // namespace f4m_141c7e090

// @f4 0x141c7e0c0
namespace f4m_141c7e0c0 {
extern "C" void FUN_141c645a0(void* self);
extern "C" void* DAT_142e2cd78;

struct BSStripPSysData_141c7e0c0 {
    void* vtable;
    uint8_t unk08[0xa8];
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint32_t unk0c0;
    uint16_t unk0c4;
    uint8_t unk0c6;
};

extern "C" BSStripPSysData_141c7e0c0* FUN_141c7e0c0(BSStripPSysData_141c7e0c0* self)
{
    FUN_141c645a0(self);
    self->vtable = &DAT_142e2cd78;
    self->unk0b0 = 0;
    self->unk0b8 = 0;
    self->unk0c0 = 0;
    self->unk0c4 = 0;
    self->unk0c6 = 0;
    return self;
}
}   // namespace f4m_141c7e0c0

// @f4 0x141c7e110
namespace f4m_141c7e110 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c7d530();

void FUN_141c7e110(void)
{
    FUN_141c7d530();
    return;
}
}   // namespace f4m_141c7e110

// @f4 0x141c7e8e0
namespace f4m_141c7e8e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c7d750(void*, int);

void* FUN_141c7e8e0(void* apArg1, int apArg2)
{
    FUN_141c7d750(apArg1, apArg2);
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
}   // namespace f4m_141c7e8e0

// @f4 0x141c7e940
namespace f4m_141c7e940 {
void* FUN_141b3d6c0(uint64_t bytes);

struct Block_141c7e940 {
    void* data;         // 0x00
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t stride;    // 0x10
    uint32_t unk14;
    uint32_t unk18;
    float unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Particles_141c7e940 {
    uint8_t unk00[0xb0];
    Block_141c7e940* blocks;    // 0xb0
    uint8_t unkb8[0xc];
    uint16_t stride;            // 0xc4
};

void FUN_141c7e940(Particles_141c7e940* self, uint16_t count)
{
    for (uint16_t i = 0; i < count; i++) {
        self->blocks[i].data = FUN_141b3d6c0((uint64_t)self->stride * 0xb8);
        self->blocks[i].unk08 = 0;
        self->blocks[i].unk0c = 0;
        self->blocks[i].stride = self->stride;
        self->blocks[i].unk1c = -FLT_MAX;
        self->blocks[i].unk14 = 0xffffffff;
        self->blocks[i].unk18 = 0;
        self->blocks[i].unk20 = 0;
    }
}
}   // namespace f4m_141c7e940

// @f4 0x141c7ea40
namespace f4m_141c7ea40 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c350;

class BSStripPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSStripPSysData::GetRTTI() const
{
    return &DAT_145c0c350;
}
}   // namespace f4m_141c7ea40

// @f4 0x141c7ea50
namespace f4m_141c7ea50 {
// Reasoned: a ring index (size at 0x10, index at 0x14); advances it.
struct FUN_141c7ea50_Ring
{
    void FUN_141c7ea50();

    uint8_t unk00[0x10];
    int32_t size;  // 0x10
    int32_t index; // 0x14
};

void FUN_141c7ea50_Ring::FUN_141c7ea50()
{
    int32_t next = (index + 1) % size;
    if (next < 0)
        next += size;
    index = next;
}
}   // namespace f4m_141c7ea50

// @f4 0x141c7ea70
namespace f4m_141c7ea70 {
struct Ring_141c7ea70 {
    char unk00[0x10];
    int count;    // 10
    int unk14;    // 14
    int current;  // 18
};

// src: reasoned; advances the ring position by one, wrapping at the count. Name unknown.
void FUN_141c7ea70(Ring_141c7ea70* ring)
{
    int next = (ring->current + 1) % ring->count;
    if (next < 0) {
        next += ring->count;
    }
    ring->current = next;
}
}   // namespace f4m_141c7ea70

// @f4 0x141c7ea90
namespace f4m_141c7ea90 {
struct Ring_141c7ea90 {
    char unk00[0x10];
    int count;  // 10
};

// src: reasoned; the ring position before the index, wrapping at the count. Name unknown.
int FUN_141c7ea90(const Ring_141c7ea90* ring, int index)
{
    int previous = (index - 1) % ring->count;
    if (previous < 0) {
        previous += ring->count;
    }
    return previous;
}
}   // namespace f4m_141c7ea90

// @f4 0x141c7eba0
namespace f4m_141c7eba0 {
extern "C" void FUN_141c64e00(void* self, void* other);

struct Obj_141c7eba0 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

extern "C" void FUN_141c7eba0(Obj_141c7eba0* self, Obj_141c7eba0* other)
{
    FUN_141c64e00(self, other);
    other->unk30 = self->unk30;
    other->unk34 = self->unk34;
    other->unk38 = self->unk38;
    other->unk3c = self->unk3c;
    other->unk40 = self->unk40;
    other->unk44 = self->unk44;
}
}   // namespace f4m_141c7eba0

// @f4 0x141c7ebf0
namespace f4m_141c7ebf0 {
struct Object;

struct Member30_Object
{
	char data[0xc];
};

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member3c_Object k3c;
};

void FUN_141c64e40();
void FUN_141b8f960(void*, unsigned __int64);
void FUN_141bb9fe0(unsigned __int64);

void FUN_141c7ebf0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c64e40();
	FUN_141b8f960(&apThis->k30, auiArg1);
	FUN_141b8f960(&apThis->k3c, auiArg1);
	FUN_141bb9fe0(auiArg1);
}
}   // namespace f4m_141c7ebf0

// @f4 0x141c7ec40
namespace f4m_141c7ec40 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement) {
                replacement->IncRefCount();
            }
            object = replacement;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// The stream objects are loaded from.
class NiStream {
public:
    NiRefObject* FUN_141bba1a0();
};

// The modifier base.  src: Gamebryo naming
class NiPSysModifier {
public:
    void FUN_141c64ee0(NiStream& stream);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// A particle modifier that recycles particles leaving a bound around a target object.  src: RTTI
class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    void FUN_141c7ec40(NiStream& stream);

    NiPointer<NiRefObject> target;
};

// Links the modifier after loading: the base's links, then the target object from the stream.
void BSPSysRecycleBoundModifier::FUN_141c7ec40(NiStream& stream)
{
    FUN_141c64ee0(stream);
    target = stream.FUN_141bba1a0();
}
}   // namespace f4m_141c7ec40

// @f4 0x141c7eca0
namespace f4m_141c7eca0 {
extern "C" bool FUN_141c64f10(void* self, void* arg);

struct Cls_141c7eca0 {
    uint8_t unk00[0x48];
    void* ptr48;
};

extern "C" bool FUN_141c7eca0(Cls_141c7eca0* self, void* arg)
{
    bool result = FUN_141c64f10(self, arg);
    if (result) {
        void* obj = self->ptr48;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x1d]);
            fn(obj, arg);
        }
    }
    return result;
}
}   // namespace f4m_141c7eca0

// @f4 0x141c7ecf0
namespace f4m_141c7ecf0 {
struct Object;
class Arg1;

struct Member30_Object
{
	char data[0xc];
};

struct Member3c_Object
{
	char data[0xc];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member3c_Object k3c;
	unsigned __int64 u48;
};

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
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

void FUN_141c64f60();
void FUN_141b8f9f0(void*, Arg1*);

void FUN_141c7ecf0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64f60();
	FUN_141b8f9f0(&apThis->k30, apArg1);
	FUN_141b8f9f0(&apThis->k3c, apArg1);
	apArg1->V11(apThis->u48);
}
}   // namespace f4m_141c7ecf0

// @f4 0x141c7edc0
namespace f4m_141c7edc0 {
// Allocates and constructs a 0x50-byte object with the TLS allocation context set to 62 for the duration
// (restored by an RAII guard).

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();
	void* FUN_141b0efd0(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Object141c7ee50
{
	Object141c7ee50* FUN_141c7ee50() throw();

};

struct AllocContextGuard
{
	AllocContextGuard(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	~AllocContextGuard() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

Object141c7ee50* FUN_141c7edc0()
{
	AllocContextGuard guard(62);
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	void* mem = DAT_1438cc980.FUN_141b0efd0(0x50, 0, false);
	return mem ? static_cast<Object141c7ee50*>(mem)->FUN_141c7ee50() : 0;
}
}   // namespace f4m_141c7edc0

// @f4 0x141c7ee50
namespace f4m_141c7ee50 {
// The particle-system modifier constructor this type chains to.  src: reasoned name
extern "C" void FUN_141c651d0(void* self, const void* pName, uint32_t uiSize);

// The vtable of BSPSysRecycleBoundModifier.  src: RTTI
extern "C" char DAT_142e2cf18[];

// The bounds of the two radius triples.  src: reasoned name
extern "C" const float DAT_145c08da0;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;

// The parameter block passed to the base constructor.  src: reasoned name
extern "C" char DAT_145c0c368[];

// A recycle-bound modifier: two radius triples and a trailing pointer.
// src: RTTI (BSPSysRecycleBoundModifier)
struct BSPSysRecycleBoundModifier
{
    void*  m_pVtable;      // +0x00
    char   m_auGap08[0x28];
    float  m_fBound0;      // +0x30
    float  m_fBound1;      // +0x34
    float  m_fBound2;      // +0x38
    float  m_fBound3;      // +0x3c
    float  m_fBound4;      // +0x40
    float  m_fBound5;      // +0x44
    void*  m_pOwner;       // +0x48
};

// Builds a recycle-bound modifier with both radius triples at their defaults.
// src: reasoned name
BSPSysRecycleBoundModifier* FUN_141c7ee50(BSPSysRecycleBoundModifier* self)
{
    FUN_141c651d0(self, DAT_145c0c368, 0x1964);
    self->m_pVtable = DAT_142e2cf18;

    self->m_fBound0 = DAT_145c08da0;
    self->m_fBound1 = DAT_145c08da4;
    self->m_fBound2 = DAT_145c08da8;
    self->m_fBound3 = DAT_145c08da0;
    self->m_fBound4 = DAT_145c08da4;
    self->m_fBound5 = DAT_145c08da8;

    self->m_pOwner = NULL;
    return self;
}
}   // namespace f4m_141c7ee50

// @f4 0x141c7eee0
namespace f4m_141c7eee0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e2cf18[];
void FUN_141c65250(Object* apThis);

void FUN_141c7eee0(Object* apThis)
{
	apThis->pVtable = DAT_142e2cf18;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141c65250(apThis);
}
}   // namespace f4m_141c7eee0
