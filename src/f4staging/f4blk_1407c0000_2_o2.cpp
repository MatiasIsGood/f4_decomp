// src/f4staging/f4blk_1407c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1407c2140
namespace f4m_1407c2140 {
// Opaque node type walked by the lookup helpers in this unit.
struct SearchNode;

// Lookup helpers bound to their addresses in the shared registry.
SearchNode* FUN_1407c6100(SearchNode* node, void* context, bool includeSecondary);
void* FUN_1407b98a0(SearchNode* node, bool alternate);

// Owner object whose primary node lives at offset 0x10.
struct SearchOwner {
    void* unk00;
    void* unk08;
    SearchNode* primaryNode;
};

// Resolves the owner's primary node through the lookup helper and reads its payload.
void* FUN_1407c2140(SearchOwner* owner, void* context) {
    SearchNode* node = owner->primaryNode;
    if (node) {
        SearchNode* found = FUN_1407c6100(node, context, false);
        if (found) {
            return FUN_1407b98a0(found, false);
        }
    }
    return nullptr;
}
}   // namespace f4m_1407c2140

// @f4 0x1407c2180
namespace f4m_1407c2180 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 FUN_1407c6100(unsigned __int64, unsigned __int64, unsigned int);
unsigned int FUN_1407b98a0(unsigned __int64, unsigned int);

unsigned int FUN_1407c2180(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 r0 = FUN_1407c6100(v0, auiArg1, 0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return FUN_1407b98a0(v1, 1);

	}
	}
	return 0;
}
}   // namespace f4m_1407c2180

// @f4 0x1407c21c0
namespace f4m_1407c21c0 {
extern void* FUN_1407c6100(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* FUN_1407c21c0(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return FUN_1407c6100(field);
    return nullptr;
}
}   // namespace f4m_1407c21c0

// @f4 0x1407c21e0
namespace f4m_1407c21e0 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg2
{
	unsigned int u0;
};

unsigned int FUN_1407c62c0(unsigned __int64, unsigned __int64, unsigned int);

unsigned int FUN_1407c21e0(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	return FUN_1407c62c0(v0, auiArg1, apArg2->u0);

	}
	return 0;
}
}   // namespace f4m_1407c21e0

// @f4 0x1407c2200
namespace f4m_1407c2200 {
extern void* FUN_1407c61e0(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* FUN_1407c2200(Object* object)
{
    void* field = object->unknown010;
    if (field)
        return FUN_1407c61e0(field);
    return nullptr;
}
}   // namespace f4m_1407c2200

// @f4 0x1407c2220
namespace f4m_1407c2220 {
struct Arg1;

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

void FUN_1407c2240(unsigned __int64, unsigned __int64);

void FUN_1407c2220(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1407c2240(auiArg0, apArg1->ub8);
}
}   // namespace f4m_1407c2220

// @f4 0x1407c2240
namespace f4m_1407c2240 {
struct Object_1407c2240 {
    uint8_t unk00[0x10];      
    void* unk10;              
    uint8_t unk18[0x14];      
    uint32_t unk2c;           
};

struct Object2_1407c2240 {
    float x;                  
    float y;                  
    float z;                  
};

struct Local_1407c2240 {
    uint32_t unk00;            
    Object2_1407c2240 point;     
};

struct Result_1407c2240 {
    uint8_t unk00[0x40];      
    uint32_t flags;           
};

extern float DAT_142c8692c;

void FUN_1403b10f0(void* source, float* outX, float* outY);
void* FUN_1407c62c0(void* manager, Object2_1407c2240* point, uint32_t flags);
void FUN_1403b1080(void* source, Local_1407c2240* local, uint32_t* b);
void FUN_1407c1fe0(void* obj, Local_1407c2240* local, uint32_t* b);

void FUN_1407c2240(Object_1407c2240* obj, void* source)
{
    if (!source)
        return;

    float x;
    float y;
    uint32_t b;
    Local_1407c2240 local;

    FUN_1403b10f0(source, &x, &y);

    void* manager = obj->unk10;

    x += DAT_142c8692c;
    y += DAT_142c8692c;

    local.point.x = x;
    local.point.y = y;
    local.point.z = 0.0f;

    if (!manager)
        return;

    Result_1407c2240* result = (Result_1407c2240*)FUN_1407c62c0(manager, &local.point, obj->unk2c);
    if (!result)
        return;

    result->flags |= 0x2000;

    FUN_1403b1080(source, &local, &b);
    FUN_1407c1fe0(obj, &local, &b);
}
}   // namespace f4m_1407c2240

// @f4 0x1407c2310
namespace f4m_1407c2310 {
struct Object;
struct Localm1a8;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm1a8
{
	char pad00[0x18];
	Arg1* p18;
	char pad20[0x180];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	Member160_Arg1 k160;
};

unsigned char FUN_142809e30();
void FUN_141ccde90(void*, unsigned int);
void FUN_141bc4b70(void*, void*);
void FUN_1407b9910(Arg1*, void*);
void FUN_1407a7c00(Arg1*, void*);
void FUN_141ccdf10(void*);

void FUN_1407c2310(Object* apThis, Arg1* apArg1)
{
	Localm1a8 kLocalm1a8;
	unsigned char r0 = FUN_142809e30();
	if (!(unsigned char)r0)
	{
	if (apThis->u10)
	{
	FUN_141ccde90(&kLocalm1a8, 0);
	kLocalm1a8.p18 = apArg1;
	FUN_141bc4b70(&kLocalm1a8, &apArg1->k160);
	FUN_1407b9910(apArg1, &kLocalm1a8);
	FUN_1407a7c00(apArg1, &kLocalm1a8);
	FUN_141ccdf10(&kLocalm1a8);
	}
	}
}
}   // namespace f4m_1407c2310

// @f4 0x1407c2690
namespace f4m_1407c2690 {
uint64_t FUN_1407b99e0(uint8_t);
uint64_t FUN_1401e09a0();
uint64_t FUN_1407c3a80(uint64_t);

extern uint64_t DAT_145a54488;
extern uint8_t DAT_145a54480;

uint64_t FUN_1407c2690()
{
    FUN_1407b99e0(1);
    const uint64_t callResult2 = FUN_1401e09a0();
    *reinterpret_cast<uint8_t*>(callResult2 + 0x70) = 1;
    const uint64_t value4 = DAT_145a54488;
    if (value4 == 0) {
        DAT_145a54480 = 1;
        return callResult2;
    }
    const uint64_t callResult3 = FUN_1407c3a80(value4);
    DAT_145a54480 = 1;
    return callResult3;
}
}   // namespace f4m_1407c2690

// @f4 0x1407c26d0
namespace f4m_1407c26d0 {
class Type_145a544d8;
class Type_145a544d0;
struct Result3;

class Type_145a544d8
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
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Type_145a544d0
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
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

struct Result3
{
	char pad00[0x70];
	unsigned char u70;
};

extern Type_145a544d8* DAT_145a544d8;
extern Type_145a544d0* DAT_145a544d0;
extern unsigned char DAT_145a54481;
void FUN_1407b99e0(unsigned int);
Result3* FUN_1401e09a0();

void FUN_1407c26d0()
{
	Type_145a544d8* v0 = DAT_145a544d8;
	if (v0)
	{
	v0->V45(1);
	}
	Type_145a544d0* v1 = DAT_145a544d0;
	if (v1)
	{
	v1->V45(1);
	}
	FUN_1407b99e0(0);
	Result3* r3 = FUN_1401e09a0();
	Result3* v2 = r3;
	r3->u70 = 0;
	DAT_145a54481 = 1;
}
}   // namespace f4m_1407c26d0

// @f4 0x1407c2750
namespace f4m_1407c2750 {
extern uint64_t DAT_145a54490;

bool FUN_1407c2750()
{
    const uint64_t value1 = DAT_145a54490;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return value2 > 0;
}
}   // namespace f4m_1407c2750

// @f4 0x1407c2770
namespace f4m_1407c2770 {
extern uint64_t DAT_145aa4288;
uint64_t FUN_1400f7a80(uint64_t);
uint64_t FUN_140493070(uint64_t, uint64_t);

uint8_t FUN_1407c2770(void)

{
  int64_t value1;
  int64_t value2;
  
  value2 = FUN_1400f7a80((uint64_t)(DAT_145aa4288));
  if (value2 != 0) {
    value1 = FUN_140493070((uint64_t)(value2),(uint64_t)(0));
    if (value1 != 0) {
      value2 = FUN_140493070((uint64_t)(value2),(uint64_t)(0));
      if (*(char *)(value2 + 0x3d) != '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace f4m_1407c2770

// @f4 0x1407c2970
namespace f4m_1407c2970 {
uint64_t FUN_1407c6ae0(uint64_t);
uint64_t FUN_1407c6900(uint64_t);

extern uint8_t DAT_14609a008;

void FUN_1407c2970(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(arg2);
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            DAT_14609a008 = 1;
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            FUN_1407c6900(value4);
            return;
        }
        DAT_14609a008 = 0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        FUN_1407c6ae0(value4);
        return;
    }
    return;
}
}   // namespace f4m_1407c2970

// @f4 0x1407c29b0
namespace f4m_1407c29b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_1407c7070();
unsigned __int64 FUN_1407b9cd0();
void FUN_1407c6c60(unsigned __int64);

void FUN_1407c29b0(Object* apThis)
{
	FUN_1407c7070();
	unsigned __int64 r1 = FUN_1407b9cd0();
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	FUN_1407c6c60(v0);
	return;
	}
}
}   // namespace f4m_1407c29b0

// @f4 0x1407c29f0
namespace f4m_1407c29f0 {
// The manager objects reset here.  src: reasoned name
struct Manager {
    virtual void s0();
    virtual void s1();
    virtual void Reset();   // +0x10
};

extern "C" Manager* DAT_145a40070;
extern "C" Manager* DAT_145a077c8;
extern "C" Manager* DAT_145a1cc18;

extern "C" void FUN_141b6d410(Manager* manager, int32_t value, int32_t count);

// Resets three managers and then flushes each one.  src: reasoned name
void FUN_1407c29f0(void)
{
    FUN_141b6d410(DAT_145a40070, 0, 7);
    FUN_141b6d410(DAT_145a077c8, 0, 7);
    FUN_141b6d410(DAT_145a1cc18, 0, 7);

    DAT_145a40070->Reset();
    DAT_145a1cc18->Reset();
    DAT_145a077c8->Reset();
}
}   // namespace f4m_1407c29f0

// @f4 0x1407c2a60
namespace f4m_1407c2a60 {
class BGSTerrainNode;

// The engine array of terrain nodes: block at 0x00, capacity at 0x08, the
// shared size bookkeeping at 0x10.
struct FadeNodeArray {
    BGSTerrainNode** data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t data0c;        // 0x0c
    BSTArrayBase base;      // 0x10
};

// The terrain manager: only the fade-node array at 0xE8 is used here.
struct BGSTerrainManager {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    FadeNodeArray FadeNodeA;  // 0x0e8

    void RemoveFadeNode(BGSTerrainNode* apNode);
};

// Removes the given node from the fade-node array, if present.
// src: PC_PDB_2019 0x1407c2a60
void BGSTerrainManager::RemoveFadeNode(BGSTerrainNode* apNode)
{
    uint32_t size = FadeNodeA.base.size;
    int found = -1;

    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (FadeNodeA.data[i] == apNode) {
            found = (int)i;
        }
    }
    if (found == -1) {
        return;
    }

    uint32_t space = size - (uint32_t)found - 1;
    uint32_t moved = 1;
    if (space < moved) {
        moved = space;
    }
    uint32_t newSize = size - moved;
    FadeNodeA.base.MoveItems(FadeNodeA.data, (uint32_t)found, newSize, moved, sizeof(BGSTerrainNode*));
    FadeNodeA.base.size--;
}
}   // namespace f4m_1407c2a60

// @f4 0x1407c2b00
namespace f4m_1407c2b00 {
extern "C" float tanf(float);
struct CameraSettings {
    char cameraState[0x15c];
    float fieldOfView;
};
extern float DAT_1437497f4;
extern CameraSettings* DAT_145aa4358;
struct Vector3 {
    float x, y, z;
};
struct Point {
    float x, y;
    explicit Point(const Vector3& v) : x(v.x), y(v.y) {}
    Point(float xValue, float yValue) : x(xValue), y(yValue) {}
    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Point& operator*=(float factor) {
        x *= factor;
        y *= factor;
        return *this;
    }
    Point operator+(const Point& right) const {
        Point result = *this;
        result += right;
        return result;
    }
    Point operator*(float factor) const {
        Point result = *this;
        result *= factor;
        return result;
    }
};
struct CameraRow {
    float x, y, z, w;
    Vector3 xyz() const {
        Vector3 v = {x, y, z};
        return v;
    }
};
struct NiCamera {
    char localTransform[0x70];
    CameraRow forward, up, right, position;
    char projection[0xc0];
    float nearDistance, farDistance;
};
struct FrustumFootprint {
    char bounds[0x40];
    Point nearRight, farLeft, nearLeft, farRight;
    void FUN_1407c2b00(const NiCamera* camera);
};
void FrustumFootprint::FUN_1407c2b00(const NiCamera* camera) {
    float nearPlane = camera->nearDistance;
    float farPlane = camera->farDistance;
    float slope = tanf(DAT_145aa4358->fieldOfView * DAT_1437497f4 * 0.5f);
    const Vector3 worldPosition = camera->position.xyz();
    const Vector3 worldDirection = camera->forward.xyz();
    float nearWidth = slope * nearPlane;
    float farWidth = slope * farPlane;
    Point position(worldPosition);
    Point right(camera->right.x, camera->right.y);
    Point forward(worldDirection);
    Point nearCenter = position + forward * nearPlane;
    Point farCenter = position + forward * farPlane;
    nearRight = nearCenter + right * nearWidth;
    nearLeft = nearCenter + right * -nearWidth;
    farRight = farCenter + right * farWidth;
    farLeft = farCenter + right * -farWidth;
}
}   // namespace f4m_1407c2b00

// @f4 0x1407c2d50
namespace f4m_1407c2d50 {
uint32_t FUN_1407c2d50(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3a);
    if (value1 != 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
        return static_cast<uint32_t>(value4);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x35);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x39);
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x35) = value6;
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3a) = 1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return static_cast<uint32_t>(value8);
}
}   // namespace f4m_1407c2d50

// @f4 0x1407c2d80
namespace f4m_1407c2d80 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned char u34;
	unsigned int u35;
	unsigned char u39;
	unsigned char u3a;
};
#pragma pack(pop)

unsigned __int64 FUN_1407c3a80();

void FUN_1407c2d80(Object* apThis)
{
	apThis->u35 = apThis->u30;
	apThis->u39 = (unsigned char)apThis->u34;
	unsigned char v0 = apThis->u34;
	unsigned __int64 r0 = FUN_1407c3a80();
	unsigned __int64 v1 = r0;
	apThis->u3a = 0;
}
}   // namespace f4m_1407c2d80

// @f4 0x1407c2db0
namespace f4m_1407c2db0 {
// src: reasoned name; allocator state preceding a bounded allocation cursor.
struct BlockAllocatorState {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    void* AllocateFixedBlock();

    uintptr_t cursor;
    uintptr_t limit;
};

// src: reasoned name; reserves one fixed-size block within the allocator bounds.
void* BlockAllocatorState::AllocateFixedBlock()
{
    void* result = 0;
    uintptr_t next = cursor + 320;
    if (next <= limit) {
        result = reinterpret_cast<void*>(cursor);
        cursor = next;
    }
    return result;
}
}   // namespace f4m_1407c2db0

// @f4 0x1407c2de0
namespace f4m_1407c2de0 {
struct Object
{
    uint8_t unknown000[0xb8];
    uint64_t lower;
    uint8_t unknown0c0[0x8];
    uint64_t upper;
};

bool FUN_1407c2de0(const Object* object, uint64_t value)
{
    if (value >= object->lower && value < object->upper)
        return true;
    return false;
}
}   // namespace f4m_1407c2de0

// @f4 0x1407c2e00
namespace f4m_1407c2e00 {
extern void* DAT_145aa4288;
extern void* FUN_1400f7a80(void* context);
extern void* FUN_14009b710(void* context);
extern void* FUN_1404935a0(void* object, unsigned int mode);
// src: reasoned name; selects an object's cached or fallback reference and follows its mode-1 reference.
void* ResolveEffectiveObjectReference(void* object)
{
    void* selected;
    if (!*reinterpret_cast<void**>(static_cast<char*>(DAT_145aa4288) + 0x58)) {
        selected = FUN_1400f7a80(DAT_145aa4288);
    } else if (object) {
        char* state = static_cast<char*>(object);
        selected = 0;
        if (!(state[0x40] & 1))
            selected = *reinterpret_cast<void**>(state + 0xc8);
        if (!selected)
            selected = FUN_14009b710(*reinterpret_cast<void**>(state + 0x48));
    } else {
        return 0;
    }
    if (selected && FUN_1404935a0(selected, 1))
        return FUN_1404935a0(selected, 1);
    return selected;
}
}   // namespace f4m_1407c2e00

// @f4 0x1407c2e90
namespace f4m_1407c2e90 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
    NiPoint4 &operator=(const NiPoint4 &o) {
        float d = o.v.w;
        float c = o.v.z;
        float b = o.v.y;
        float a = o.v.x;
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;
struct XMMATRIX {
    __m128 r[4];
};
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    FUN_14018a1b0(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DAT_142c5af30);
    M.r[2] = DAT_142c5aed0;
    M.r[3] = DAT_142c5aed0;
    return M;
}
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    void *pReserved;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer {
public:
    T *m_pObject;
    NiPointer &operator=(T *a) {
        if (m_pObject != a) {
            T *old = m_pObject;
            if (a)
                a->IncRefCount();
            m_pObject = a;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
};
class BSGeometry : public NiRefObject {
public:
    char pad[0x20];
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    char pad1[0x34];
    NiPoint3 worldTranslate;  // 0xa0
};
class NiAVObject;
class NiDirectionalLight;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class ExtraDataList;
class TES;
class BSDistantObjectInstanceRenderer;

class NiAVObject : public NiRefObject {
public:
    char pad0[0x18];
    NiAVObject *parent;       // 0x28
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    float localScale;
    char pad1[0x30];          // 0x70 world rotate
    NiPoint3 worldTranslate;  // 0xa0
};
class BSDistantObjectInstanceRenderer {
public:
    char pad[0x34];
    NiPoint3 offset;          // 0x34
    NiMatrix3 rotate;         // 0x40
};
class TESWorldSpace {
public:
    char pad[0x1c0];
    NiPoint3 lodOffset;       // 0x1c0
};
class TESObjectCELL {
public:
    char pad[0x48];
    ExtraDataList *extraList; // 0x48
};
class TES {
public:
    char pad[0x58];
    TESObjectCELL *interiorCell; // 0x58
};
class BGSPrimitive {
public:
    char pad[0xc];
    NiPoint3 vBounds;
};
class BGSTerrainManager {
public:
    char pad[0xd8];
    NiPoint3 InteriorAdjustedOffset;
    void SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter);
    static void UpdateLODLighting();
};

extern TES *DAT_145aa4288;
extern NiAVObject *DAT_145a544c8;
extern ShadowSceneNode *DAT_146721b70;
extern NiPoint3 DAT_146721d0c;
extern NiPoint3 DAT_146721d18;
extern NiPointer<BSGeometry> DAT_146721d28;
extern const NiPoint3 DAT_145c08da0;
extern const NiMatrix3 DAT_143848810;

extern TESObjectCELL *FUN_1400f5320(TES *self);
extern void FUN_1428201d0(NiAVObject *apRoot);
extern float FUN_1403c0960(TESObjectCELL *self);
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern void FUN_14009b830(ExtraDataList const *self, NiPoint3 &arkOffset);
extern TESWorldSpace *FUN_1400f7a80(TES const *self);
extern BSDistantObjectInstanceRenderer &FUN_1401e09a0();
extern BSGeometry *FUN_14281df50(NiPoint3 const &aRadius);
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);
extern void FUN_142811650(ShadowSceneNode *self, NiDirectionalLight *apLight);

// src: PC_PDB_2019 0x1407c2e90
void BGSTerrainManager::SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter) {
    if (apVolume) {
        TESObjectCELL *cell = FUN_1400f5320(DAT_145aa4288);
        FUN_1428201d0(DAT_145a544c8);
        NiMatrix3 rot;
        XMStoreFloat3x4A(&rot, XMMatrixRotationZ(FUN_1403c0960(cell)));
        NiPoint3 offset;
        TES *tes = DAT_145aa4288;
        if (tes->interiorCell) {
            FUN_14009b830(tes->interiorCell->extraList, offset);
        } else {
            TESWorldSpace *world = FUN_1400f7a80(tes);
            NiPoint3 w = world->lodOffset;
            offset = -w;
        }
        DAT_145a544c8->parent->localRotate = rot;
        DAT_145a544c8->parent->localTranslate = offset;
        BSDistantObjectInstanceRenderer &renderer = FUN_1401e09a0();
        renderer.offset = offset;
        renderer.rotate = rot;
        InteriorAdjustedOffset.x = rot.entry[0].v.x * offset.x + rot.entry[0].v.y * offset.y + rot.entry[0].v.z * offset.z;
        InteriorAdjustedOffset.y = rot.entry[1].v.x * offset.x + rot.entry[1].v.y * offset.y + rot.entry[1].v.z * offset.z;
        InteriorAdjustedOffset.z = rot.entry[2].v.x * offset.x + rot.entry[2].v.y * offset.y + rot.entry[2].v.z * offset.z;
        NiPoint3 radius = apVolume->vBounds;
        DAT_146721d0c = aCenter;
        DAT_146721d18 = radius;
        BSGeometry *geom = FUN_14281df50(radius);
        DAT_146721d28 = geom;
        DAT_146721d28->localTranslate = aCenter;
        DAT_146721d28->worldTranslate = aCenter;
        NiUpdateData upd;
        FUN_141ba3be0(DAT_145a544c8->parent, upd);
    } else {
        DAT_146721d0c = DAT_145c08da0;
        DAT_146721d18 = DAT_145c08da0;
        DAT_145a544c8->parent->localRotate = DAT_143848810;
        DAT_145a544c8->parent->localTranslate = DAT_145c08da0;
        BSDistantObjectInstanceRenderer &renderer = FUN_1401e09a0();
        renderer.offset = DAT_145c08da0;
        renderer.rotate = DAT_143848810;
        FUN_142811650(DAT_146721b70, 0);
        DAT_146721d28 = 0;
        FUN_1428201d0(DAT_145a544c8);
        NiUpdateData upd;
        FUN_141ba3be0(DAT_145a544c8->parent, upd);
        InteriorAdjustedOffset = DAT_145c08da0;
    }
    UpdateLODLighting();
}
}   // namespace f4m_1407c2e90
