// src/f4staging/f4blk_142890000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14289a420
namespace f4m_14289a420 {
struct MemoryManager;
struct ImageSpaceEffectRadialBlur
{
    ImageSpaceEffectRadialBlur* FUN_14289a420(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_142899e00(ImageSpaceEffectRadialBlur* effect);

ImageSpaceEffectRadialBlur* ImageSpaceEffectRadialBlur::FUN_14289a420(uint32_t flags)
{
    FUN_142899e00(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14289a420

// @f4 0x14289a480
namespace f4m_14289a480 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
extern void* DAT_14309a698[];struct Clone;struct Node{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;bool flag140,flag141;unsigned short field142;float value144,value148;void FUN_141b98920(unsigned);void FUN_141b984c0(Node*,Clone*);Node* FUN_14289a480(Clone&);};
Node* Node::FUN_14289a480(Clone& clone){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Node* result=(Node*)DAT_1438cc980.FUN_141b0efd0(0x150,16,true);if(result){result->FUN_141b98920(0);result->vtable=DAT_14309a698;result->flag140=false;result->flag141=false;result->value148=100.0f;result->value144=283840.0f;}else result=0;FUN_141b984c0(result,&clone);return result;}
}   // namespace f4m_14289a480

// @f4 0x14289a540
namespace f4m_14289a540 {
// Layout stand-in for the NiNode base subobject; its real members are supplied by the engine headers.
class NiNode {
public:
    NiNode(unsigned int count);
    virtual ~NiNode();

    uint64_t base_008;
    uint64_t base_010;
    uint64_t base_018;
    uint64_t base_020;
    uint64_t base_028;
    uint64_t base_030;
    uint64_t base_038;
    uint64_t base_040;
    uint64_t base_048;
    uint64_t base_050;
    uint64_t base_058;
    uint64_t base_060;
    uint64_t base_068;
    uint64_t base_070;
    uint64_t base_078;
    uint64_t base_080;
    uint64_t base_088;
    uint64_t base_090;
    uint64_t base_098;
    uint64_t base_0a0;
    uint64_t base_0a8;
    uint64_t base_0b0;
    uint64_t base_0b8;
    uint64_t base_0c0;
    uint64_t base_0c8;
    uint64_t base_0d0;
    uint64_t base_0d8;
    uint64_t base_0e0;
    uint64_t base_0e8;
    uint64_t base_0f0;
    uint64_t base_0f8;
    uint64_t base_100;
    uint64_t base_108;
    uint64_t base_110;
    uint64_t base_118;
    uint64_t base_120;
    uint64_t base_128;
    uint64_t base_130;
    uint64_t base_138;
};

// BSClearZNode constructor.  // src: RTTI symbol ??_7BSClearZNode@@6B@ in the executable.
class BSClearZNode : public NiNode {
public:
    BSClearZNode();

    uint8_t clearFlag1;
    uint8_t clearFlag2;
    float clearZFar;
    float clearZNear;
};

BSClearZNode::BSClearZNode() : NiNode(0) {
    clearFlag1 = 0;
    clearFlag2 = 0;
    clearZNear = 100.0f;
    clearZFar = 283840.0f;
}
}   // namespace f4m_14289a540

// @f4 0x14289a5c0
namespace f4m_14289a5c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    uint8_t m140;
    uint8_t m140_hi; // +0x140
    uint8_t pad142[0x2];
    int m144; // +0x144
    int m148; // +0x148
};

extern int DAT_1438cce00;
extern unsigned char DAT_14309a698[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b989c0(Object*, int);

void* FUN_14289a5c0(Object* apArg1, int apArg2)
{
    apArg1->m140 = 0x0; apArg1->m140_hi = 0x0;
    apArg1->m148 = 0x42c80000;
    apArg1->m144 = 0x488a9800;
    apArg1->m0 = DAT_14309a698;
    FUN_141b989c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14289a5c0

// @f4 0x14289a640
namespace f4m_14289a640 {
class NiRTTI;
class BSClearZNode;
extern const NiRTTI DAT_146733080;

// src: RTTI identifies the receiver of FUN_14289a640. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSClearZNode_GetRTTI(const BSClearZNode*)
{
    return &DAT_146733080;
}
}   // namespace f4m_14289a640

// @f4 0x14289a650
namespace f4m_14289a650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_14289a650(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct Node_14289a650 { char b[0x88]; };
Node_14289a650* FUN_14289a6f0(Node_14289a650* self);

struct Owner_14289a650 {
    Node_14289a650* FUN_14289a650(void* arg);
};

void FUN_141bd1d80(Owner_14289a650* self, Node_14289a650* node, void* arg);

Node_14289a650* Owner_14289a650::FUN_14289a650(void* arg) {
    Node_14289a650* mem = (Node_14289a650*)Allocate_14289a650(0x88);
    Node_14289a650* node = mem ? FUN_14289a6f0(mem) : 0;
    FUN_141bd1d80(this, node, arg);
    return node;
}
}   // namespace f4m_14289a650

// @f4 0x14289a6f0
namespace f4m_14289a6f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x24];
    float m2c; // +0x2c
    uint8_t pad30[0x18];
    float m48; // +0x48
    int m4c; // +0x4c
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
};

extern unsigned char DAT_14309a8c8[];
void FUN_141baac60(void*);
void FUN_141bd21b0(void*);

void* FUN_14289a6f0(Object* apArg1)
{
    FUN_141bd21b0(apArg1);
    apArg1->m0 = DAT_14309a8c8;
    apArg1->m50 = 0;
    FUN_141baac60(&apArg1->m58);
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    float value = apArg1->m2c;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m4c = 0x48200000;
    apArg1->m7c = 0x3f800000;
    apArg1->m48 = (1.0f - (value * 0.83f)) * 1.6384e+05f;
    apArg1->m80 = 0x3f800000;
    return apArg1;
}
}   // namespace f4m_14289a6f0

// @f4 0x14289a7b0
namespace f4m_14289a7b0 {
struct Object;

struct Object
{
	char pad00[0x48];
	float f48;
	unsigned int u4c;
};



void FUN_14289a7b0(Object* apThis, float afArg1)
{
	apThis->u4c = 0x48200000;
	apThis->f48 = (1.0f - (afArg1 * 0.83f)) * 163840.0f;
}
}   // namespace f4m_14289a7b0

// @f4 0x14289a7e0
namespace f4m_14289a7e0 {
// Always false (a trivial override).
bool FUN_14289a7e0()
{
    return false;
}
}   // namespace f4m_14289a7e0

// @f4 0x14289a7f0
namespace f4m_14289a7f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b977b0(void* object);

// src: RTTI (BSFogProperty, vtable slot 0 is its scalar deleting destructor)
class BSFogProperty
{
public:
	virtual ~BSFogProperty() { FUN_141b977b0(this); }

	void* FUN_14289a7f0(unsigned int flags);
};

void* BSFogProperty::FUN_14289a7f0(unsigned int flags)
{
	this->BSFogProperty::~BSFogProperty();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14289a7f0

// @f4 0x14289a850
namespace f4m_14289a850 {
class NiRTTI;
class BSFogProperty;
extern const NiRTTI DAT_146733090;

// src: RTTI identifies the receiver of FUN_14289a850. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSFogProperty_GetRTTI(const BSFogProperty*)
{
    return &DAT_146733090;
}
}   // namespace f4m_14289a850

// @f4 0x14289a860
namespace f4m_14289a860 {
// src: PC_PDB_2019 0x14289a860 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145aa4708;
uint8_t* FUN_1428e0200(uint8_t*);

struct Q14289a860
{
    uint8_t pad0[0x28];
    uint64_t volatile q;
};

uint64_t FUN_14289a860(uint8_t* a0)
{
    DAT_145aa4708 = (uint64_t)a0;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    FUN_1428e0200((a0 + 0x18));
    FUN_1428e0200((a0 + 0x20));
    BSSpinLock* l = (BSSpinLock*)(a0 + 0x28);
    l->owningThread = 0;
    l->lockCount = 0;
    (void)((Q14289a860*)a0)->q;
    return (uint64_t)a0;
}
}   // namespace f4m_14289a860

// @f4 0x14289a8b0
namespace f4m_14289a8b0 {
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, PoolState*);
extern void* DAT_145aa4708;
struct ListA { void* p; void FUN_14289bc90(); };
struct ListB { void* p; void FUN_14289bc00(); };
struct Res { void* p; void FUN_1428e0330(); void FUN_1428e0220(); };
template <class T> inline void FreeField(T& f) {
    void* p = f.p;
    if (p) {
        if (DAT_1438cce00.state != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
        f.p = 0;
    }
}
struct Mgr {
    void* vt; ListA a; ListB b; Res r1; Res r2;
    void FUN_14289a8b0();
};
void Mgr::FUN_14289a8b0() {
    r1.FUN_1428e0330();
    r2.FUN_1428e0330();
    r2.FUN_1428e0220();
    r1.FUN_1428e0220();
    b.FUN_14289bc00();
    FreeField(b);
    a.FUN_14289bc90();
    FreeField(a);
    DAT_145aa4708 = 0;
}
}   // namespace f4m_14289a8b0

// @f4 0x14289a9b0
namespace f4m_14289a9b0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member20_Object k20;
};

void FUN_1428e0330(void*);

void FUN_14289a9b0(Object* apThis)
{
	FUN_1428e0330(&apThis->k18);
	FUN_1428e0330(&apThis->k20);
}
}   // namespace f4m_14289a9b0

// @f4 0x14289a9e0
namespace f4m_14289a9e0 {
// Does nothing (an empty override or callback).
void FUN_14289a9e0()
{
}
}   // namespace f4m_14289a9e0
