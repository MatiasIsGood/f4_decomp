// src/f4staging/f4blk_141ec0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ecd830
namespace f4m_141ecd830 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141ecd830()
{
    return false;
}
}   // namespace f4m_141ecd830

// @f4 0x141ecd840
namespace f4m_141ecd840 {
// addr: 0x141ecd840
// src: reasoned

struct Item_141ecd840
{
    uint8_t pad00[0x43];
    uint8_t kind;
    uint8_t pad44[0x34];
    void* result;
};

struct Context_141ecd840
{
    uint8_t pad00[0x98];
    Item_141ecd840* item;
};

extern "C" void* FUN_14173d880(void* graph, void* node);

void* FUN_141ecd840(Context_141ecd840* context, void* graph)
{
    Item_141ecd840* item = context->item;
    uint8_t d = item->kind - 0x30;
    return d <= 0xf ? item->result : ((Item_141ecd840*)FUN_14173d880(graph, item))->result;
}
}   // namespace f4m_141ecd840

// @f4 0x141ecd880
namespace f4m_141ecd880 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float FUN_141ecd880(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141ecd880

// @f4 0x141ecd890
namespace f4m_141ecd890 {
struct Object_141ecd890
{
    void* vtable;                            
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint8_t unk40;                           
    uint8_t unk41;                           
    uint8_t unk42;                           
    uint8_t flagByte;                        
    uint32_t unk44;                          
    uint64_t unk48;                          
    uint64_t partitionInfo;                  
    uint64_t unk58;                          
    uint64_t unk60;                          
    uint64_t unk68;                          
    uint64_t unk70;                          
    uint64_t unk78;                          
    uint64_t unk80;                          
    uint64_t unk88;                          
    uint64_t unk90;                          
    uint64_t unk98;                          
    uint64_t unka0;                          
    uint64_t unka8;                          
    uint64_t unkb0;                          
    uint64_t unkb8;                          
    uint64_t unkc0;                          
    uint64_t unkc8;                          
    uint64_t unkd0;                          
    uint64_t unkd8;                          
    uint64_t unke0;                          
    uint64_t unke8;                          
    uint64_t unkf0;                          
    uint64_t unkf8;                          
    uint64_t unk100;                         
    uint64_t unk108;                         
    uint64_t unk110;                         
    uint64_t unk118;                         
    uint64_t arrayData;                      
    uint32_t arraySize;                      
    uint32_t arrayCapacity;                  
    uint64_t unk130;                         
    uint64_t unk138;                         
};

struct FinishLoadedFlag_141ecd890
{
    uint32_t value;                          
};

extern uint8_t DAT_142dc2218[];
extern uint8_t DAT_142e9db18[];

extern "C" void FUN_1418bb890(void* object, uint32_t flag);
extern "C" void FUN_141872490(void* partitionInfo);

// src: PC_PDB_2019 0x141ecd890
Object_141ecd890* FUN_141ecd890(Object_141ecd890* self, FinishLoadedFlag_141ecd890 flag)
{
    FUN_1418bb890(self, flag.value);

    self->vtable = DAT_142dc2218;
    FUN_141872490(&self->partitionInfo);

    self->unk90 = 0;
    (&self->vtable)[0] = DAT_142e9db18;
    self->arrayData = 0;
    self->arraySize = 0;
    self->arrayCapacity = 0x80000000;

    if (flag.value != 0)
        self->flagByte = 0x30;

    return self;
}
}   // namespace f4m_141ecd890

// @f4 0x141ecd950
namespace f4m_141ecd950 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ecd950(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecd950

// @f4 0x141ecd980
namespace f4m_141ecd980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ecd980(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecd980

// @f4 0x141ecd9e0
namespace f4m_141ecd9e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141de3660(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ecd9e0(hkObj* self, uint32_t flags) {
    FUN_141de3660(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecd9e0

// @f4 0x141ecda60
namespace f4m_141ecda60 {
// src: PC_PDB_2019 0x141ecda60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142e9dc68[];

extern __m128 DAT_143828470;
void* FUN_1418bb520(void* self, hkbNodeType);

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    struct { uint32_t unk00; uint32_t unk04; uint32_t unk08; uint32_t unk0C; uint8_t pad10[0x8]; } m_controlData;   // 58 hkbCharacterControllerModifierControlData
    struct { __m128 unk00; } m_initialVelocity;   // 70 hkVector4f
    struct { uint8_t unk00; } m_initialVelocityCoordinates;   // 80 hkEnum<enum hkbCharacterControllerModifier::InitialVelocityCoordinates,signed char>
    struct { uint8_t unk00; } m_motionMode;   // 81 hkEnum<enum hkbCharacterControllerModifier::MotionMode,signed char>
    struct { uint8_t unk00; } m_forceDownwardMomentum;   // 82 hkBool
    struct { uint8_t unk00; } m_applyGravity;   // 83 hkBool
    struct { uint8_t unk00; } m_setInitialVelocity;   // 84 hkBool
    struct { uint8_t unk00; uint8_t pad01[0xa]; } m_isTouchingGround;   // 85 hkBool
    struct { __m128 unk00; } m_gravity;   // 90 hkVector4f
    struct { uint8_t unk00; uint8_t pad01[0xf]; } m_isInitialVelocityAdded;   // A0 hkBool
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier()
{
    FUN_1418bb520(this, (hkbNodeType)0x42);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)DAT_142e9dc68;
    m_controlData.unk00 = (uint32_t)0x3f800000;
    (&m_controlData.unk04)[0] = (uint32_t)0x3f800000;
    m_controlData.unk08 = 0;
    m_controlData.unk0C = 0;
    (&m_initialVelocity.unk00)[0] = DAT_143828470;
    m_initialVelocityCoordinates.unk00 = 0;
    m_motionMode.unk00 = 0;
    m_forceDownwardMomentum.unk00 = (uint8_t)0x1;
    m_applyGravity.unk00 = (uint8_t)0x1;
    m_setInitialVelocity.unk00 = 0;
    m_isTouchingGround.unk00 = (uint8_t)0x1;
    (&m_gravity.unk00)[0] = DAT_143828470;
    m_isInitialVelocityAdded.unk00 = 0;
}
}   // namespace f4m_141ecda60

// @f4 0x141ecdae0
namespace f4m_141ecdae0 {
class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual ~hkbNode_FUN_1418bb5a0();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_FUN_1418bb5a0(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

void FUN_1416550a0(void* dst, const void* src, int n) throw();
extern __m128 DAT_143828470;

struct hkbCharacterControllerModifierControlData
{
    hkbCharacterControllerModifierControlData() throw()
    {
        m_a = 1.0f;
        m_b = 1.0f;
        m_c = 0.0f;
        m_d = 0.0f;
    }
    float m_a;
    float m_b;
    float m_c;
    float m_d;
    char pad[8];
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod);
    virtual ~hkbCharacterControllerModifier();

    hkbCharacterControllerModifierControlData m_controlData;    // 0x58
    char data70[0x86 - 0x70];
    char pad86[0x90 - 0x86];
    __m128 m_gravity;                                           // 0x90
    uint8_t m_isInitialVelocityAdded;                           // 0xa0
    char pada1[0xb0 - 0xa1];
};

// src: PC_PDB_2019 0x141ecdae0
hkbCharacterControllerModifier::hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod)
    : hkbModifier(mod)
{
    m_gravity = DAT_143828470;
    m_isInitialVelocityAdded = 0;
    FUN_1416550a0(&m_controlData, &mod.m_controlData, 0x2e);
}
}   // namespace f4m_141ecdae0

// @f4 0x141ecdb60
namespace f4m_141ecdb60 {
typedef void (*Callback1V)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t FUN_141720620(uint64_t);

void FUN_141ecdb60(int64_t argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = (int64_t *)FUN_141720620((uint64_t)(argument2));
  if (value1 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(value1[2] + 0x20)))((uint64_t)(value1 + 2));
    ((Callback2V)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(argument1 + 0x90));
    ((Callback1V)(*(uint64_t *)(value1[2] + 0x28)))((uint64_t)(value1 + 2));
  }
  *(uint8_t *)(argument1 + 0xa0) = 0;
  return;
}
}   // namespace f4m_141ecdb60

// @f4 0x141ecdbd0
namespace f4m_141ecdbd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

unsigned char FUN_14198c4c0(void*, Object*);

void FUN_141ecdbd0(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0->m50 != 0)
    {
        apArg1->m85 = FUN_14198c4c0(apArg2->m0->m50, apArg2);
    }
}
}   // namespace f4m_141ecdbd0

// @f4 0x141ecdc00
namespace f4m_141ecdc00 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ecdae0(uint64_t, uint64_t);

void FUN_141ecdc00(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  FUN_141ecdae0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecdc00

// @f4 0x141ecdc50
namespace f4m_141ecdc50 {
// src: PC_PDB_2019 0x141ecdc50
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int DAT_145b02f18;  // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[];  // "Et" (end timer)

struct hkMonitorStream_141ecdc50
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* unk00;
    char* current; // +0x08
    void* unk10;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
    static hkMonitorStream_141ecdc50& getInstance() { return *(hkMonitorStream_141ecdc50*)TlsGetValue(DAT_145b02f18); }
};

class hkbContext;
class hkbGeneratorOutput;
class hkbCharacterControllerModifier;

class hkbCharacterControllerModifierUtils
{
public:
    static void characterControllersModifierModify(hkbCharacterControllerModifier& modifier, hkbGeneratorOutput& inOut);
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

void hkbCharacterControllerModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream_141ecdc50::getInstance().Marker("TtCharacterControllerModifier");
    hkbCharacterControllerModifierUtils::characterControllersModifierModify(*this, inOut);
    hkMonitorStream_141ecdc50::getInstance().Marker(DAT_142c630d0);
}
}   // namespace f4m_141ecdc50

// @f4 0x141ecdcf0
namespace f4m_141ecdcf0 {
// hkbCharacterControllerModifier's finish-loading constructor.
// src: symbol map (??0hkbCharacterControllerModifier@@QEAA@VhkFinishLoadedObjectFlag@@@Z)

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCharacterControllerModifier();
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_type = 0x42;
}
}   // namespace f4m_141ecdcf0

// @f4 0x141ecdd90
namespace f4m_141ecdd90 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ecdd90(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecdd90

// @f4 0x141ecddc0
namespace f4m_141ecddc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ecddc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecddc0

// @f4 0x141ecde10
namespace f4m_141ecde10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ecde10(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecde10

// @f4 0x141ecde70
namespace f4m_141ecde70 {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER = 0x43
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkVector4f
{
public:
	hkVector4f() {}
	hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
	void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

	__m128 m_quad;
};

class hkQuaternionf
{
public:
	hkQuaternionf() {}
	hkQuaternionf(const hkVector4f& v) : m_vec(v) {}

	hkVector4f m_vec;
};

// Havok's vector constants (g_vectorfConstants entries, no symbols yet): zero, and (0, 0, 0, 1).
extern const hkVector4f g_143828470;
extern const hkVector4f g_143828650;

class hkbCombineTransformsModifier : public hkbModifier
{
public:
	hkbCombineTransformsModifier();

	hkVector4f m_translationOut;
	hkQuaternionf m_rotationOut;
	hkVector4f m_leftTranslation;
	hkQuaternionf m_leftRotation;
	hkVector4f m_rightTranslation;
	hkQuaternionf m_rightRotation;
	hkBool m_invertLeftTransform;
	hkBool m_invertRightTransform;
	hkBool m_invertResult;
};

// src: PC_PDB_2019 0x141ecde70
hkbCombineTransformsModifier::hkbCombineTransformsModifier() :
	hkbModifier(HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER),
	m_translationOut(g_143828470),
	m_rotationOut(g_143828650),
	m_leftTranslation(g_143828470),
	m_leftRotation(g_143828650),
	m_rightTranslation(g_143828470),
	m_rightRotation(g_143828650),
	m_invertLeftTransform(false),
	m_invertRightTransform(false),
	m_invertResult(false)
{
}
}   // namespace f4m_141ecde70

// @f4 0x141ecdf00
namespace f4m_141ecdf00 {
struct hkbCombineTransformsModifier;
struct Object2;

struct hkbCombineTransformsModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    unsigned char mc1; // +0xc1
    unsigned char mc2; // +0xc2
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    unsigned char mc1; // +0xc1
    unsigned char mc2; // +0xc2
};


extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9dd68[];
void FUN_1418bb5a0(void*, void*);

void* FUN_141ecdf00(hkbCombineTransformsModifier* apThis, Object2* mod)
{
    FUN_1418bb5a0(apThis, mod);
    apThis->m0 = DAT_142def588;
    apThis->m50 = mod->m50;
    apThis->m0 = DAT_142e9dd68;
    apThis->m60 = mod->m60;
    apThis->m70 = mod->m70;
    apThis->m80 = mod->m80;
    apThis->m90 = mod->m90;
    apThis->ma0 = mod->ma0;
    apThis->mb0 = mod->mb0;
    apThis->mc0 = mod->mc0;
    apThis->mc1 = mod->mc1;
    apThis->mc2 = mod->mc2;
    return apThis;
}
}   // namespace f4m_141ecdf00

// @f4 0x141ecdfc0
namespace f4m_141ecdfc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

extern __m128 DAT_143828650;

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 unknown060;
    __m128 unknown070;
};

void FUN_141ecdfc0(hkbCombineTransformsModifier* object, const hkbContext& context)
{
    object->unknown060 = _mm_setzero_ps();
    object->unknown070 = DAT_143828650;
}
}   // namespace f4m_141ecdfc0

// @f4 0x141ecdfe0
namespace f4m_141ecdfe0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ecdf00(uint64_t, uint64_t);

void FUN_141ecdfe0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  FUN_141ecdf00((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecdfe0
