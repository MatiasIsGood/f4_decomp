// src/f4staging/f4blk_142540000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548030
namespace f4m_142548030 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142548030() { return 4; }
}   // namespace f4m_142548030

// @f4 0x142548040
namespace f4m_142548040 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142548040() { return 4; }
}   // namespace f4m_142548040

// @f4 0x142548050
namespace f4m_142548050 {
// src: modding community (NiPoint3)
struct AnglePassPoint3 {
    float x;
    float y;
    float z;
};

// src: reasoned layout: the agent's owner (slot 4 fills a point: its current angles)
class AnglePassOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void GetAngles(AnglePassPoint3& angles);  // slot 4
};

// src: reasoned layout from this function: the movement parameters (limits at +0xA0, +0xA8, +0xC4)
struct AnglePassParameters {
    uint8_t unk00[0xa0];
    float limitX;    // A0
    float unkA4;
    float limitZ;    // A8
    uint8_t unkAC[0xc4 - 0xac];
    float unkC4;     // C4
};

// src: reasoned layout from this function: the output angles (+0x10 and +0x18)
struct AnglePassOutput {
    uint8_t unk00[0x10];
    float x;        // 10
    float unk14;
    float z;        // 18
};

// src: reasoned layout: what the handler is given (the parameters, then the output)
struct AnglePassContext {
    AnglePassParameters* parameters;  // 00
    AnglePassOutput* output;          // 08
};

float FUN_1424e9a20(float value, float limit, float rate);  // limits one angle

// src: RTTI (.?AVMovementHandlerAgentAnglePassThrough@@; the owner pointer sits just before this part)
struct AnglePassThroughView {
    AnglePassOwner* owner;  // -08
    void* vtable;           // 00 (this)
};

// src: RTTI (slot 2 of MovementHandlerAgentAnglePassThrough's vtable); the function's name is not known. Passes the
// owner's current angles through, each limited by the parameters, into the output.
void FUN_142548050(void* handler, AnglePassContext* context)
{
    AnglePassThroughView* view = reinterpret_cast<AnglePassThroughView*>(static_cast<char*>(handler) - 8);
    AnglePassPoint3 angles;
    view->owner->GetAngles(angles);
    context->output->z = FUN_1424e9a20(angles.z, context->parameters->limitZ, context->parameters->unkC4);
    context->output->x = FUN_1424e9a20(angles.x, context->parameters->limitX, context->parameters->unkC4);
}
}   // namespace f4m_142548050

// @f4 0x1425480d0
namespace f4m_1425480d0 {
class MovementHandlerAgentAnglePassThrough;

void FUN_1425480d0(MovementHandlerAgentAnglePassThrough*)
{
}
}   // namespace f4m_1425480d0

// @f4 0x1425480e0
namespace f4m_1425480e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAnglePassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_1425480e0

// @f4 0x142548130
namespace f4m_142548130 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAnglePassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_142548130

// @f4 0x142548180
namespace f4m_142548180 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* FUN_142548180(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char DAT_143034948[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_143034988[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* FUN_140282470();                                   // src: PDB 1.10.155 — QInstance
extern "C" void FUN_140282840(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void FUN_1424e6dc0(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::FUN_142548180(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &DAT_143034948;

    FactoryManager* instance = FUN_140282470();
    FUN_140282840(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &DAT_143034988;
    FUN_1424e6dc0(aucSaveType, arIdentifier);
    return this;
}
}   // namespace f4m_142548180

// @f4 0x142548260
namespace f4m_142548260 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

template <class Agent>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_142548260(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace f4m_142548260

// @f4 0x1425482b0
namespace f4m_1425482b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425482b0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425482b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425482b0

// @f4 0x142548300
namespace f4m_142548300 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142548300(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142548300(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142548300

// @f4 0x142548350
namespace f4m_142548350 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnglePassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142548350

// @f4 0x1425483a0
namespace f4m_1425483a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e84c0(void*, int);

void* FUN_1425483a0(void* apArg1, int apArg2)
{
    FUN_1424e84c0(apArg1, apArg2);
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
}   // namespace f4m_1425483a0

// @f4 0x142548400
namespace f4m_142548400 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6B@
extern const void* const DAT_143034888[];
// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034900[];

// MovementHandlerAgentAnglePassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAnglePassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentAnglePassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAnglePassThrough)
MovementHandlerAgentAnglePassThrough* CreateMovementHandlerAgentAnglePassThrough()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAnglePassThrough* object = static_cast<MovementHandlerAgentAnglePassThrough*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentAnglePassThrough), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_143034888;
        object->vtableIMovementHandlerAgent = DAT_143034900;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548400

// @f4 0x142548470
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142548470 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142548470(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142548470
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142548490
namespace f4m_142548490 {
// src: RTTI (vtable symbol ??_7MovementHandlerAgentDirectionPassThrough@@6B@ at 0x1430349d8)
// Constructor of MovementHandlerAgentDirectionPassThrough: runs the base constructor, installs the
// class vtable in the first slot and stores the address of a second static table at offset 0x18.

void FUN_1424e8480(void* self);

extern char DAT_1430349d8;
extern char DAT_143034a50;

void* MovementHandlerAgentDirectionPassThrough_ctor(void* self)
{
    FUN_1424e8480(self);
    *(void**)self = (void*)&DAT_1430349d8;
    *(void**)((char*)self + 0x18) = (void*)&DAT_143034a50;
    return self;
}
}   // namespace f4m_142548490

// @f4 0x1425484d0
namespace f4m_1425484d0 {
extern int DAT_146594e20;
extern unsigned char DAT_146594e18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03a30();

void* FUN_1425484d0()
{
    if ((DAT_146594e20 & 1) == 0)
    {
        DAT_146594e20 = DAT_146594e20 | 1;
        FUN_141b41d40(DAT_146594e18, "Direction Pass Through");
        FUN_142936bcc(FUN_142c03a30);
    }
    return DAT_146594e18;
}
}   // namespace f4m_1425484d0

// @f4 0x142548530
namespace f4m_142548530 {
extern int DAT_146594e20;
extern unsigned char DAT_146594e18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03a30();

void* FUN_142548530()
{
    if ((DAT_146594e20 & 1) == 0)
    {
        DAT_146594e20 = DAT_146594e20 | 1;
        FUN_141b41d40(DAT_146594e18, "Direction Pass Through");
        FUN_142936bcc(FUN_142c03a30);
    }
    return DAT_146594e18;
}
}   // namespace f4m_142548530

// @f4 0x142548590
namespace f4m_142548590 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142548590() { return 5; }
}   // namespace f4m_142548590

// @f4 0x1425485a0
namespace f4m_1425485a0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_1425485a0() { return 5; }
}   // namespace f4m_1425485a0

// @f4 0x1425485b0
namespace f4m_1425485b0 {
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
};

class ScrapHeap;
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

namespace VelocityObstacle {
    class ObstacleMovingSphere;
    class ObstaclePolygon;
}

class __declspec(align(16)) MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
};

struct MovementHandlerUpdateDataSmallDelta {
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> MovingSphereObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> PolygonObstacles;
    MovementVector Translation;
    NiPoint3 Angle;
};

class __declspec(align(16)) MovementData {
public:
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08;
    const IMovementState* pMovementState;
};

class BSFixedString;

struct IMovementHandlerAgent {
    virtual ~IMovementHandlerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

class MovementHandlerAgentDirectionPassThrough : public MovementHandlerAgent {
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

namespace MovementUtils {
    void ComputeRotationFromEulerAngles(float afZ, float afX, float afY, NiMatrix3& arResult);
}

// Q14: inline body of NiMatrix3::Transpose() (0x14013f260)
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[0]);
    __m128 r1 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[1]);
    __m128 r2 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[2]);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    *reinterpret_cast<__m128*>(&result.m_pEntry[0]) = r0;
    *reinterpret_cast<__m128*>(&result.m_pEntry[1]) = r1;
    *reinterpret_cast<__m128*>(&result.m_pEntry[2]) = r2;
    return result;
}

// Q14: inline body of NiMatrix3::operator*(const NiMatrix3&) (0x14013e380),
// shaped with row-load staging for register coloring and addps operand tie-breaking
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1),
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), _mm_load_ps(arLhs.m_pEntry[0].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    return result;
}

// src: PC_PDB_2019 0x1425485b0
void MovementHandlerAgentDirectionPassThrough::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiMatrix3 targetRot;
    NiMatrix3 currentRot;
    pMovementState->GetRotation(currentRot);
    const NiPoint3 angles = arUpdateData.rUpdateData.Translation.EulerAngles; // Q14: stages euler loads with transpose
    NiMatrix3 invCurrentRot = TransposeNiMatrix3(currentRot);

    MovementUtils::ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, targetRot);

    NiMatrix3 deltaRot = MultiplyNiMatrix3(invCurrentRot, targetRot);
    deltaRot.ToEulerAnglesZXY(
        arUpdateData.rOutputDataSoFar.MovementRotation.z,
        arUpdateData.rOutputDataSoFar.MovementRotation.x,
        arUpdateData.rOutputDataSoFar.MovementRotation.y);
}
}   // namespace f4m_1425485b0

// @f4 0x142548710
namespace f4m_142548710 {
class MovementHandlerAgentDirectionPassThrough;

void FUN_142548710(MovementHandlerAgentDirectionPassThrough*)
{
}
}   // namespace f4m_142548710

// @f4 0x142548720
namespace f4m_142548720 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142548720

// @f4 0x142548770
namespace f4m_142548770 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_142548770

// @f4 0x1425487c0
namespace f4m_1425487c0 {
// Vtables stored into the object during construction.
extern void* DAT_143034a98;
extern void* DAT_143034ad8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_1425487c0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143034a98;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034ad8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_1425487c0

// @f4 0x1425488a0
namespace f4m_1425488a0 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425488a0

// @f4 0x1425488f0
namespace f4m_1425488f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425488f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425488f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425488f0

// @f4 0x142548940
namespace f4m_142548940 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142548940(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142548940(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142548940

// @f4 0x142548990
namespace f4m_142548990 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142548990

// @f4 0x1425489e0
namespace f4m_1425489e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e84c0(void*, int);

void* FUN_1425489e0(void* apArg1, int apArg2)
{
    FUN_1424e84c0(apArg1, apArg2);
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
}   // namespace f4m_1425489e0

// @f4 0x142548a40
namespace f4m_142548a40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6B@
extern const void* const DAT_1430349d8[];
// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034a50[];

// MovementHandlerAgentDirectionPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentDirectionPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentDirectionPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentDirectionPassThrough)
MovementHandlerAgentDirectionPassThrough* CreateMovementHandlerAgentDirectionPassThrough()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentDirectionPassThrough* object = static_cast<MovementHandlerAgentDirectionPassThrough*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentDirectionPassThrough), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_1430349d8;
        object->vtableIMovementHandlerAgent = DAT_143034a50;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548a40

// @f4 0x142548ab0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142548ab0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142548ab0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142548ab0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142548ad0
namespace f4m_142548ad0 {
extern void* DAT_143034b18[];
extern void* DAT_143034b90[];
void FUN_1424e8480(void* apThis);

void** FUN_142548ad0(void** apThis)
{
	FUN_1424e8480(apThis);
	apThis[0] = DAT_143034b18;
	apThis[3] = DAT_143034b90;
	return apThis;
}
}   // namespace f4m_142548ad0

// @f4 0x142548b10
namespace f4m_142548b10 {
class BSFixedString;

void FUN_141b41d40(BSFixedString* string, const char* text); // constructor
void DAT_142c03a50();                                         // exit-time destructor of the name
int  FUN_142936bcc(void (*function)());                       // atexit

// The function's static name and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern BSFixedString DAT_146594e30;
extern uint32_t      DAT_146594e38;

// src: RTTI
class MovementHandlerAgentStrafing
{
public:
    const BSFixedString& FUN_142548b10();
};

// Returns the agent's name, "Strafing Controller".
const BSFixedString& MovementHandlerAgentStrafing::FUN_142548b10()
{
    if (!(DAT_146594e38 & 1))
    {
        DAT_146594e38 |= 1;
        FUN_141b41d40(&DAT_146594e30, "Strafing Controller");
        FUN_142936bcc(DAT_142c03a50);
    }
    return DAT_146594e30;
}
}   // namespace f4m_142548b10

// @f4 0x142548b70
namespace f4m_142548b70 {
extern int DAT_146594e38;
extern unsigned char DAT_146594e30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03a50();

void* FUN_142548b70()
{
    if ((DAT_146594e38 & 1) == 0)
    {
        DAT_146594e38 = DAT_146594e38 | 1;
        FUN_141b41d40(DAT_146594e30, "Strafing Controller");
        FUN_142936bcc(FUN_142c03a50);
    }
    return DAT_146594e30;
}
}   // namespace f4m_142548b70

// @f4 0x142548bd0
namespace f4m_142548bd0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142548bd0() { return 8; }
}   // namespace f4m_142548bd0

// @f4 0x142548be0
namespace f4m_142548be0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142548be0() { return 8; }
}   // namespace f4m_142548be0

// @f4 0x142548bf0
namespace f4m_142548bf0 {
class MovementHandlerAgentStrafing;

void FUN_142548bf0(MovementHandlerAgentStrafing*)
{
}
}   // namespace f4m_142548bf0

// @f4 0x142548c00
namespace f4m_142548c00 {
class MovementHandlerAgentStrafing;

void FUN_142548c00(MovementHandlerAgentStrafing*)
{
}
}   // namespace f4m_142548c00

// @f4 0x142548c10
namespace f4m_142548c10 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStrafing;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142548c10

// @f4 0x142548c60
namespace f4m_142548c60 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStrafing;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_142548c60

// @f4 0x142548cb0
namespace f4m_142548cb0 {
// Vtables stored into the object during construction.
extern void* DAT_143034bd8;
extern void* DAT_143034c18;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_142548cb0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143034bd8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034c18;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142548cb0

// @f4 0x142548d90
namespace f4m_142548d90 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStrafing_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142548d90

// @f4 0x142548de0
namespace f4m_142548de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142548de0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142548de0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142548de0

// @f4 0x142548e30
namespace f4m_142548e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142548e30(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142548e30(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142548e30

// @f4 0x142548e80
namespace f4m_142548e80 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStrafing_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142548e80

// @f4 0x142548ed0
namespace f4m_142548ed0 {
// Scalar deleting destructor: runs the destructor, then releases the object's storage.
// src: RTTI (virtual function slot 0 of MovementHandlerAgentStrafing)
void FUN_1424e84c0(void* object);
void FUN_141b0f450(void* heap, void* owner);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_142548ed0(void* object, uint32_t flags)
{
    FUN_1424e84c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142548ed0

// @f4 0x142548f30
namespace f4m_142548f30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6B@
extern const void* const DAT_143034b18[];
// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034b90[];

// MovementHandlerAgentStrafing (src: RTTI), 0x20 bytes
struct MovementHandlerAgentStrafing {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentStrafing* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentStrafing)
MovementHandlerAgentStrafing* CreateMovementHandlerAgentStrafing()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentStrafing* object = static_cast<MovementHandlerAgentStrafing*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentStrafing), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_143034b18;
        object->vtableIMovementHandlerAgent = DAT_143034b90;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548f30

// @f4 0x142548fa0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142548fa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142548fa0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142548fa0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142548fc0
namespace f4m_142548fc0 {
extern unsigned char DAT_143034c68[];
extern unsigned char DAT_143034ce0[];
extern unsigned char DAT_143034d08[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];

struct RefHandle {
    volatile long refCount;
};

struct LinkHead {
    volatile __int64 next;
};

struct Component {
    void* vtable;
    char pad08[0x10];
    void* vtable2;
    void* vtable3;
    int count;
    __int64 owner;
    char link[8];
    int index;
    int flags;
    float range;
    RefHandle* handle;
    int minValue;
    char pad5c[0x2a4];
    char list[8];
    __int64 extra;
    float scale;
};

__int64 FUN_141b0efd0(__int64 pool, int size, int alignment, int flags);
void FUN_141b0f450(__int64 pool, __int64 state);
LinkHead* FUN_141b10910(void* link);
void FUN_141b10d00(void* list);
void FUN_1424e6cc0();
void FUN_142532870(RefHandle* handle);
RefHandle* FUN_14254a660(__int64 memory);

Component* FUN_142548fc0(Component* self)
{
    FUN_1424e6cc0();
    self->vtable = DAT_143034c68;
    RefHandle* handle = 0;
    self->vtable2 = DAT_143034ce0;
    self->count = 0;
    self->owner = 0;
    self->vtable3 = DAT_143034d08;
    LinkHead* head = FUN_141b10910(self->link);
    char* list = self->list;
    head->next;
    self->index = -1;
    self->flags = 0;
    self->range = 3.402823466e+38F;
    self->handle = 0;
    self->minValue = (int)0x80000000;
    FUN_141b10d00(list);
    self->extra = 0;
    self->scale = 1.0f;
    if (*(int*)DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    __int64 memory = FUN_141b0efd0((__int64)DAT_1438cc980, 760, 0, 0);
    if (memory)
        handle = FUN_14254a660(memory);
    RefHandle* old = self->handle;
    if (handle != old) {
        if (handle)
            _InterlockedIncrement(&handle->refCount);
        self->handle = handle;
        FUN_142532870(old);
    }
    return self;
}
}   // namespace f4m_142548fc0
