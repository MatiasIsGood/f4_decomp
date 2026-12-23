// src/f4staging/f4blk_142330000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142336010
namespace f4m_142336010 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x21c];
	unsigned int u230;
};



void FUN_142336010(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xffffffbf;
	apThis->u230 = 0;
}
}   // namespace f4m_142336010

// @f4 0x142336020
namespace f4m_142336020 {
// Does nothing (an empty override or callback).
void FUN_142336020()
{
}
}   // namespace f4m_142336020

// @f4 0x142336030
namespace f4m_142336030 {
void FUN_14214f6e0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_142336030(unsigned __int64 auiArg0)
{
	FUN_14214f6e0(auiArg0 + 0x278, auiArg0 + 0x278, 0);
}
}   // namespace f4m_142336030

// @f4 0x142336050
namespace f4m_142336050 {
// Does nothing (an empty override or callback).
void FUN_142336050()
{
}
}   // namespace f4m_142336050

// @f4 0x1423361b0
namespace f4m_1423361b0 {
// Does nothing (an empty override or callback).
void FUN_1423361b0()
{
}
}   // namespace f4m_1423361b0

// @f4 0x142336260
namespace f4m_142336260 {
struct Object;

struct Member258_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x258];
	Member258_Object k258;
	unsigned int u270;
};

void FUN_1423351c0(void*, void*, unsigned int);

void FUN_142336260(Object* apThis)
{
	apThis->u270 = 0;
	FUN_1423351c0(&apThis->k258, &apThis->k258, 0);
}
}   // namespace f4m_142336260

// @f4 0x142336280
namespace f4m_142336280 {
struct Target_142336280
{
    uint8_t unk00[0x50];        
    uint32_t value;             
};

struct Object_142336280
{
    Target_142336280* object;   
    uint8_t unk08[0x18];        
};

struct Owner_142336280
{
    uint8_t unk00[0x240];       
    Object_142336280* entries;   
    uint64_t count;             
};

uint32_t FUN_142336280(Owner_142336280* owner)
{
    const uint64_t* __restrict countPtr = &owner->count;
    if (*countPtr >= 1)
        return ((Object_142336280*)((uint8_t*)(owner->count << 5) + (uintptr_t)owner->entries - 0x20))->object->value;
    return 1;
}
}   // namespace f4m_142336280

// @f4 0x1423362b0
namespace f4m_1423362b0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423362b0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eeb180[];
bool FUN_14232f9c0(uint8_t*, uint64_t);
uint8_t* FUN_14203f8d0();
void FUN_14210ec90(uint8_t*);

struct Vol1423362b0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol1423362b0_0_uint64_t
{
    uint64_t volatile f;
};

bool FUN_1423362b0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    uint32_t t7;
    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))();
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x28, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142d274a0;
        ((Vol1423362b0_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol1423362b0_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142eeb180;
        ((uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = 0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x14) = 0x3f400000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0x42500000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x1c) = 0x3f100000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x20) = 0x40cccccd;
        v0 = DAT_142eeb180;
        v1 = r2;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)(self + 0x28);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288));
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) = v1;
    *(uint32_t*)(self + 0x60) = *(uint32_t*)(a1 + 0x8);
    t5 = *(uint64_t*)(a1 + 0x10);
    *(uint64_t*)(self + 0x68) = t5;
    if ((t5 == (uint64_t)0)) {
        r6 = FUN_14203f8d0();
        *(uint64_t*)(self + 0x68) = (uint64_t)r6;
        v2 = r6;
    } else {
        v2 = (uint8_t*)t5;
    }
    t7 = *(uint32_t*)(a1 + 0x28);
    return FUN_14232f9c0((self + 0x80), (uint64_t)t7);
}
}   // namespace f4m_1423362b0

// @f4 0x142336390
namespace f4m_142336390 {
struct Local8;
class Type_146577eb0;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class Type_146577eb0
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

extern Type_146577eb0* DAT_146577eb0;
unsigned __int64 FUN_1423306f0(unsigned __int64, Object*);
void FUN_14210ec90(unsigned __int64);

void FUN_142336390(Object* apThis)
{
	Local8 kLocal8;
	Type_146577eb0* v0 = DAT_146577eb0;
	kLocal8.u0 = 0x41;
	unsigned __int64 r0 = v0->V14(apThis, 0x2c0, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 r1 = FUN_1423306f0(r0, apThis);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->u28;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	apThis->u28 = v1;
}
}   // namespace f4m_142336390

// @f4 0x142336400
namespace f4m_142336400 {
// Does nothing (an empty override or callback).
void FUN_142336400()
{
}
}   // namespace f4m_142336400

// @f4 0x142336410
namespace f4m_142336410 {
// Does nothing (an empty override or callback).
void FUN_142336410()
{
}
}   // namespace f4m_142336410

// @f4 0x142336850
namespace f4m_142336850 {
struct ListLink {
    ListLink* prev;
    struct ListNode* next;
};

class ListNodeBase {
public:
    virtual void Unk00();
    virtual ~ListNodeBase();
};

struct ListNode : public ListNodeBase, public ListLink {
};

struct Cleanup;
void FUN_14232fbc0(Cleanup* cleanup);

struct NodeOwner {
    bool FUN_142336850();

    uint8_t unk00[0x10];
    uint32_t flags;
    uint32_t unk14;
    ListLink nodes;
    uint8_t unk28[0x58];
    uint8_t cleanup[8];
};

// Deletes every node and resets the owner.
bool NodeOwner::FUN_142336850() {
    if (flags & 1) {
        ListNode* node = nodes.next;
        ListLink* sentinel = &nodes;
        while (node != static_cast<ListNode*>(sentinel)) {
            ListNode* next = node->next;
            delete node;
            node = next;
        }
        FUN_14232fbc0(reinterpret_cast<Cleanup*>(cleanup));
        flags = 0;
    }
    return true;
}
}   // namespace f4m_142336850

// @f4 0x1423368c0
namespace f4m_1423368c0 {
struct Transform
{
    float elements[4][4];
};

struct TransformEvaluator;
struct TransformEvaluatorMethods
{
    void (*precedingMethods[3])(TransformEvaluator*);
    void (*Evaluate)(TransformEvaluator*, const Transform*, float, Transform*, Transform*, float);
};

struct TransformEvaluator
{
    TransformEvaluatorMethods* methods;
};

struct AnimatedTransform
{
    uint8_t animationState[0x5c];
    float timeOffset;
    Transform base;
    Transform forward;
    Transform inverse;
    uint8_t interpolationState[0x164];
    uint32_t mode;
    TransformEvaluator* evaluator;
};

Transform* FUN_1423368c0(AnimatedTransform* animation, float time)
{
    if (animation->mode && animation->evaluator)
    {
        TransformEvaluator* evaluator = animation->evaluator;
        float offset = -animation->timeOffset;
        if (animation->mode == 1)
        {
            Transform* output = &animation->forward;
            evaluator->methods->Evaluate(evaluator, &animation->base, offset, output, 0, time);
            return output;
        }
        if (animation->mode == 2)
        {
            Transform* output = &animation->inverse;
            evaluator->methods->Evaluate(evaluator, &animation->base, offset, 0, output, time);
            return output;
        }
    }
    return &animation->base;
}
}   // namespace f4m_1423368c0

// @f4 0x142336960
namespace f4m_142336960 {
namespace Scaleform { namespace Render {

struct VertexXY16fAlpha
{
    float x, y;
    unsigned char Alpha[4];
};

class MeshCache
{
protected:
    template <class VertexType>
    static void fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count);
};

// src: PC_PDB_2019 0x142336960
template <class VertexType>
void MeshCache::fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++)
    {
        for (unsigned char j = 0; j < 6; j++)
        {
            VertexType& v = pbuffer[i * 6 + j];
            v.Alpha[0] = (unsigned char)i;
            v.Alpha[1] = (unsigned char)i;
            v.Alpha[2] = (unsigned char)i;
            v.Alpha[3] = (unsigned char)i;
        }
        unsigned int base = i * 6;
        pbuffer[base].x = 0; pbuffer[base].y = 1;
        pbuffer[base + 1].x = 0; pbuffer[base + 1].y = 0;
        pbuffer[base + 2].x = 1; pbuffer[base + 2].y = 0;
        pbuffer[base + 3].x = 0; pbuffer[base + 3].y = 1;
        pbuffer[base + 4].x = 1; pbuffer[base + 4].y = 0;
        pbuffer[base + 5].x = 1; pbuffer[base + 5].y = 1;
    }
}

template void MeshCache::fillMaskEraseVertexBuffer<VertexXY16fAlpha>(VertexXY16fAlpha*, unsigned int);

}}
}   // namespace f4m_142336960

// @f4 0x142336b20
namespace f4m_142336b20 {
struct StreamState
{
    void* source;
    uint64_t offset;
    uint64_t limit;
};

StreamState* FUN_14243e460(StreamState* state, void* source);
extern const void* DAT_142eeb5d0[];
extern const void* DAT_142eeb690[];

struct BufferedStream
{
    const void* const* vtable;
    void* buffer;
    uint64_t position;
    uint64_t size;
    StreamState stream;
    void* owner;
    void* pendingBuffer;

    BufferedStream* FUN_142336b20(void* source, void* streamOwner);
};

BufferedStream* BufferedStream::FUN_142336b20(void* source, void* streamOwner)
{
    vtable = DAT_142eeb5d0;
    buffer = 0;
    position = 0;
    size = 0;
    FUN_14243e460(&stream, source);
    owner = streamOwner;
    vtable = DAT_142eeb690;
    pendingBuffer = 0;
    return this;
}
}   // namespace f4m_142336b20

// @f4 0x142336b80
namespace f4m_142336b80 {
struct Object;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char DAT_142eeb5d0[];
extern char DAT_142eeb680[];
void FUN_14243e460(void*);

Object* FUN_142336b80(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->p0 = DAT_142eeb5d0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_14243e460(&apThis->k20);
	apThis->u38 = auiArg2;
	apThis->p0 = DAT_142eeb680;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_142336b80

// @f4 0x142336cb0
namespace f4m_142336cb0 {
struct Object;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char DAT_142eeb5d0[];
void FUN_14243e460(void*);

Object* FUN_142336cb0(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->p0 = DAT_142eeb5d0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_14243e460(&apThis->k20);
	apThis->u38 = auiArg2;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_142336cb0
