// src/f4staging/f4blk_142560000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14256a1e0
namespace f4m_14256a1e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425345b0(void*);

void FUN_14256a1e0(Object* apArg1)
{
    FUN_1425345b0(&apArg1->m8);
}
}   // namespace f4m_14256a1e0

// @f4 0x14256a1f0
namespace f4m_14256a1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142534630(void*);

void FUN_14256a1f0(Object* apArg1)
{
    FUN_142534630(&apArg1->m8);
}
}   // namespace f4m_14256a1f0

// @f4 0x14256a200
namespace f4m_14256a200 {
// src: reasoned name

void FUN_142534630(void*, void*);

bool FUN_14256a200(char* rcx, char* rdx)
{
    FUN_142534630(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a200

// @f4 0x14256a220
namespace f4m_14256a220 {
// src: reasoned name

void FUN_1425345b0(void*, void*);

bool FUN_14256a220(char* rcx, char* rdx)
{
    FUN_1425345b0(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a220

// @f4 0x14256a240
namespace f4m_14256a240 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142567830(void* object);

// src: RTTI (PathFollowerStateTurnToAngle, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateTurnToAngle
{
public:
	virtual ~PathFollowerStateTurnToAngle() { FUN_142567830(this); }

	void* FUN_14256a240(unsigned int flags);
};

void* PathFollowerStateTurnToAngle::FUN_14256a240(unsigned int flags)
{
	this->PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a240

// @f4 0x14256a2a0
namespace f4m_14256a2a0 {
// src: reasoned name

void FUN_142534630(void*, void*);

bool FUN_14256a2a0(char* rcx, char* rdx)
{
    FUN_142534630(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a2a0

// @f4 0x14256a2c0
namespace f4m_14256a2c0 {
// src: reasoned name

void FUN_1425345b0(void*, void*);

bool FUN_14256a2c0(char* rcx, char* rdx)
{
    FUN_1425345b0(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a2c0

// @f4 0x14256a2e0
namespace f4m_14256a2e0 {
extern void* DAT_1430369f8[];

void** FUN_14256a2e0(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_1430369f8;
	return apThis;
}
}   // namespace f4m_14256a2e0

// @f4 0x14256a300
namespace f4m_14256a300 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430369e0[];
}

void FUN_14256a300(void* self)
{
    *(void**)self = DAT_1430369e0;
}
}   // namespace f4m_14256a300

// @f4 0x14256a520
namespace f4m_14256a520 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* FUN_14256a520(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::FUN_14256a520(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a520

// @f4 0x14256a570
namespace f4m_14256a570 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* FUN_14256a570(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::FUN_14256a570(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a570

// @f4 0x14256a5c0
namespace f4m_14256a5c0 {
extern NiPoint3 DAT_145c08da0;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z, w;
    NiPoint3A() {}
    NiPoint3A& operator=(const NiPoint3A& r) { _mm_store_ps(&x, _mm_load_ps(&r.x)); return *this; }
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
    MovementVector() : EulerAngles(DAT_145c08da0), fSpeed(0.0f) {}
    MovementVector& operator=(const MovementVector& r) { EulerAngles = r.EulerAngles; fSpeed = r.fSpeed; return *this; }
};

template <class T> class WeightedModifierVisitor {
public:
    struct Modifier {
        float fWeight;
        T Value;
        Modifier() : fWeight(0.0f) {}
    };
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(Modifier& arModifier) = 0;
    virtual bool GetNext(Modifier& arModifier) = 0;
};

template <class T> class MovementArbitrationScheme {
public:
    virtual ~MovementArbitrationScheme();
    char pad8[8];
};

template <class T> class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x14256a5c0
template <class T>
bool MovementArbitrationMaxWeight<T>::DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue)
{
    typename WeightedModifierVisitor<T>::Modifier modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Value;
        float fMax = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMax) {
                fMax = modifier.fWeight;
                arRetValue = modifier.Value;
            }
        }
        return (fMax > 0.0f) ? true : false;
    }
    return false;
}

template bool MovementArbitrationMaxWeight<MovementVector>::DoArbitrate(WeightedModifierVisitor<MovementVector>&, MovementVector&);
}   // namespace f4m_14256a5c0

// @f4 0x14256a6c0
namespace f4m_14256a6c0 {
struct Member10
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned char u34;
};
#pragma pack(pop)
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_14256a6c0(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0x40000000;
	apThis->u1c = 0x7f7fffff;
	apThis->u20 = 0x7f7fffff;
	apThis->u24 = 0x7f7fffff;
	apThis->u28 = 0x7f7fffff;
	apThis->u2c = 0x7f7fffff;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_14256a6c0

// @f4 0x14256a720
namespace f4m_14256a720 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14256a720();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14256a720()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14256a720

// @f4 0x14256aa60
namespace f4m_14256aa60 {
// src: PC_PDB_2019 0x14256aa60


__declspec(align(16)) struct NiPoint3A
{
	float x, y, z, w;
};

struct MovementFrame
{
	uint8_t pad0[0x0c];
	float locX;	// 0x0c
	float locY;	// 0x10
	float locZ;	// 0x14
	uint8_t pad1[0x34 - 0x18];
};

class MovementErrorTracker
{
public:
	const MovementFrame* movementFrames;	// 0x00
	uint8_t pad8[0x2c - 0x08];
	float actorDimensionsRadius;	// 0x2c
	unsigned short frameCount;	// 0x30
	unsigned short headIndex;	// 0x32
	bool hasWrapped;	// 0x34

	bool IsActorStuck() const;
};

extern const float DAT_142c5fdb0;

bool MovementErrorTracker::IsActorStuck() const
{
	if (hasWrapped)													// 106
	{
		unsigned short nextIndex = headIndex + 1;						// 108
		if (nextIndex >= frameCount)									// 109
			nextIndex = 0;											// 110

		NiPoint3A tailFrameLoc;
		NiPoint3A headFrameLoc;
		headFrameLoc.x = movementFrames[headIndex].locX;				// 112
		headFrameLoc.y = movementFrames[headIndex].locY;
		headFrameLoc.z = movementFrames[headIndex].locZ;
		tailFrameLoc.x = movementFrames[nextIndex].locX;				// 113
		tailFrameLoc.y = movementFrames[nextIndex].locY;
		tailFrameLoc.z = movementFrames[nextIndex].locZ;

		__m128 sum = _mm_load_ps(&tailFrameLoc.x);				// 114
		sum = _mm_sub_ps(sum, _mm_load_ps(&headFrameLoc.x));
		sum = _mm_mul_ps(sum, sum);
		__m128 shuf = _mm_shuffle_ps(sum, sum, 0x99);
		sum = _mm_add_ss(sum, shuf);
		shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
		sum = _mm_add_ss(sum, shuf);
		const float sqDist = _mm_cvtss_f32(sum);

		const float radius = actorDimensionsRadius;					// 117
		const bool bStuck = radius * radius * DAT_142c5fdb0 > sqDist;	// 117
		return bStuck;									// 121
	}
	return false;													// 120
}
}   // namespace f4m_14256aa60

// @f4 0x14256ab30
namespace f4m_14256ab30 {
class Stream_14256ab30
{
public:
    virtual void Dummy0();
    virtual void WriteFloat(float value);
};

class Object_14256ab30
{
public:
    void FUN_14256ae50(Stream_14256ab30* stream);
    void FUN_14256ab30(Stream_14256ab30* stream);

    char pad[0x18];
    float f18, f1c, f20, f24, f28, f2c;
};

void Object_14256ab30::FUN_14256ab30(Stream_14256ab30* stream)
{
    stream->WriteFloat(f18);
    FUN_14256ae50(stream);
    stream->WriteFloat(f1c);
    stream->WriteFloat(f20);
    stream->WriteFloat(f24);
    stream->WriteFloat(f28);
    stream->WriteFloat(f2c);
}
}   // namespace f4m_14256ab30

// @f4 0x14256abb0
namespace f4m_14256abb0 {
typedef uint64_t code_t(...);

void FUN_14256b040(uint64_t, uint64_t);
char FUN_14256baa0(int64_t *a1,uint32_t a2);

void FUN_14256abb0(int64_t *a1,int64_t *a2)
{
  uint32_t u1;
  bool b2;
  uint32_t h8 [2];

  (**(code_t **)(*a2 + 8))(a2,a1 + 3);
  (**(code_t **)(*a2 + 0x20))(a2,h8);
  FUN_14256baa0(a1,h8[0]);
  u1 = 0;
  for (; u1 < h8[0]; u1++)
  {
    FUN_14256b040((uint64_t)u1 * 0x34 + *a1,(uint64_t)(a2));
  }
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x1c);
  (**(code_t **)(*a2 + 8))(a2,a1 + 4);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x24);
  (**(code_t **)(*a2 + 8))(a2,a1 + 5);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x2c);
  *(short *)(a1 + 6) = (short)(int64_t)(*(float *)(a1 + 3) * 30.0f);
  b2 = ((uint32_t)(int64_t)(*(float *)(a1 + 3) * 30.0f) & 0xffff) == *(uint32_t *)(a1 + 2);
  *(bool *)((int64_t)a1 + 0x34) = b2;
  *(uint16_t *)((int64_t)a1 + 0x32) = b2 ? 0 : (uint16_t)(*(uint32_t *)(a1 + 2) - 1);
  return;
}
}   // namespace f4m_14256abb0

// @f4 0x14256ae30
namespace f4m_14256ae30 {
// Advances the 16-bit counter at +0x32; when it reaches the limit at +0x30 it wraps to 0 and sets the flag at +0x34.
void FUN_14256ae30(char* object)
{
    uint16_t& counter = *reinterpret_cast<uint16_t*>(object + 0x32);
    ++counter;
    if (counter >= *reinterpret_cast<uint16_t*>(object + 0x30)) {
        object[0x34] = 1;
        counter = 0;
    }
}
}   // namespace f4m_14256ae30

// @f4 0x14256ae50
namespace f4m_14256ae50 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

struct RingItem {
    uint8_t unk00[0x34];
};

void FUN_14256af60(RingItem* item, SaveStream* stream);

struct RingBuffer {
    void FUN_14256ae50(SaveStream* stream);

    RingItem* items;
    uint64_t unk08;
    uint32_t count;
    uint8_t unk14[0x1c];
    uint16_t capacity;
    uint16_t start;
    bool wrapped;
};

// Saves the items in order (from the ring start when wrapped).
void RingBuffer::FUN_14256ae50(SaveStream* stream) {
    if (wrapped) {
        stream->WriteCount(count);
        uint16_t first = start;
        uint16_t index = first;
        do {
            FUN_14256af60(&items[index], stream);
            if (++index >= capacity) {
                index = 0;
            }
        } while (index != first);
    } else {
        uint32_t total = count;
        stream->WriteCount(total);
        for (uint32_t i = 0; i < total; ++i) {
            FUN_14256af60(&items[i], stream);
        }
    }
}
}   // namespace f4m_14256ae50

// @f4 0x14256af60
namespace f4m_14256af60 {
class Stream_FUN_14256af60
{
public:
    virtual void v0();
    virtual void WriteFloat(float value);
};

struct Floats13_FUN_14256af60
{
    float v[13];

    void FUN_14256af60(Stream_FUN_14256af60* s);
};

void Floats13_FUN_14256af60::FUN_14256af60(Stream_FUN_14256af60* s)
{
    s->WriteFloat(v[0]);
    s->WriteFloat(v[1]);
    s->WriteFloat(v[2]);
    s->WriteFloat(v[3]);
    s->WriteFloat(v[4]);
    s->WriteFloat(v[5]);
    s->WriteFloat(v[6]);
    s->WriteFloat(v[7]);
    s->WriteFloat(v[8]);
    s->WriteFloat(v[9]);
    s->WriteFloat(v[10]);
    s->WriteFloat(v[11]);
    s->WriteFloat(v[12]);
}
}   // namespace f4m_14256af60
