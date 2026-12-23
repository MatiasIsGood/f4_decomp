// src/f4staging/f4blk_141c70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c78420
namespace f4m_141c78420 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiPSysRotationModifier {
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    void* initialAxis;
    void* randomAxis;
    float rotationSpeed;
    float rotationSpeedVariation;
    float rotationAngle;
    bool randomInitialAxis;
    bool hasInitialAxis;
};

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142e2c3c8;
extern float DAT_1438487a0;
extern float DAT_1438487a4;
extern float DAT_1438487a8;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, size_t alignment, bool aligned);
void FUN_141c65180(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() {
        DAT_146a8c9c0 = previous;
    }
};

// Allocates and constructs a particle-system rotation modifier under allocation tag 0x3e.
NiPSysRotationModifier* FUN_141c78420() {
    AllocationTagScope tag(0x3e);
    if (DAT_1438cce00 != 2u) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiPSysRotationModifier* modifier;
    modifier = static_cast<NiPSysRotationModifier*>(FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false));
    if (modifier) {
        FUN_141c65180(modifier);
        modifier->vtable = &DAT_142e2c3c8;
        modifier->initialAxis = 0;
        modifier->randomAxis = 0;
        modifier->rotationSpeed = DAT_1438487a0;
        (&modifier->rotationSpeedVariation)[0] = DAT_1438487a4;
        modifier->rotationAngle = DAT_1438487a8;
        (&modifier->randomInitialAxis)[0] = true;
        modifier->hasInitialAxis = false;
    }
    return modifier;
}




}   // namespace f4m_141c78420

// @f4 0x141c78500
namespace f4m_141c78500 {
struct Object;
struct Arg8;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	float f34;
	float f38;
	float f3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

struct Arg8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_142e2c3c8[];
void FUN_141c651d0(Object*, const BSFixedString&, unsigned int);

Object* FUN_141c78500(Object* apThis, const char* apArg1, float afArg2, float afArg3, unsigned char auiArg4, float afArg5, float afArg6, unsigned char auiArg7, Arg8* apArg8)
{
	FUN_141c651d0(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->f30 = afArg2;
	apThis->pVtable = DAT_142e2c3c8;
	apThis->f34 = afArg3;
	apThis->f38 = afArg5;
	apThis->f3c = afArg6;
	apThis->u40 = apArg8->u0;
	apThis->u44 = apArg8->u4;
	apThis->u48 = apArg8->u8;
	apThis->u4c = (unsigned char)((unsigned char)auiArg7);
	apThis->u4d = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}
}   // namespace f4m_141c78500

// @f4 0x141c78cd0
namespace f4m_141c78cd0 {
// src: checked FO4 clone template; target RTTI identifies NiPSysSpawnModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c65180{virtual ~Ctor_FUN_141c65180();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c65180();void FUN_141c64e00(Ctor_FUN_141c65180*,Clone*);};
struct NiPSysSpawnModifier:Ctor_FUN_141c65180{unsigned short field30,field32;float field34;unsigned short field38,field3a;unsigned field3c,field40,field44,field48;NiPSysSpawnModifier():field30(1),field34(1.f),field38(1),field3a(1),field3c(0),field40(0),field44(0),field48(0){}virtual ~NiPSysSpawnModifier();NiPSysSpawnModifier* FUN_141c78cd0(Clone&);};
NiPSysSpawnModifier* NiPSysSpawnModifier::FUN_141c78cd0(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiPSysSpawnModifier),0,false);NiPSysSpawnModifier* result=memory?new(memory)NiPSysSpawnModifier:0;FUN_141c64e00(result,&clone);result->field30=field30;result->field34=field34;result->field38=field38;result->field3a=field3a;result->field3c=field3c;result->field40=field40;result->field44=field44;result->field48=field48;return result;}
}   // namespace f4m_141c78cd0
