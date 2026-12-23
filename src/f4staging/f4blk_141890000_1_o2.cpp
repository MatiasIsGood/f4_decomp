// src/f4staging/f4blk_141890000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141891320
namespace f4m_141891320 {
class hkLineSegmentUtil
{
public:
    struct ClosestPointInfLineInfLineResult
    {
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_fractionA;
        hkPadSpu<float> m_fractionB;
        hkVector4f m_closestPointA;
        hkVector4f m_closestPointB;
    };

    static hkResult closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
        const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result);
};

// src: PC_PDB_2019 0x141891320
hkResult hkLineSegmentUtil::closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
    const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result)
{
    hkVector4f offset;
    offset.setSub(B, A);
    const hkSimdFloat32 ab = dA.dot<3>(dB);
    const hkSimdFloat32 alongB = dB.dot<3>(offset);
    const hkSimdFloat32 alongA = dA.dot<3>(offset);
    const hkSimdFloat32 aa = dA.lengthSquared<3>();
    const hkSimdFloat32 bb = dB.lengthSquared<3>();
    const hkSimdFloat32 crossSquared = ab * ab;
    const hkSimdFloat32 determinant = aa * bb - crossSquared;
    hkSimdFloat32 absProduct, absDeterminant;
    absProduct.setAbs(aa * bb);
    absDeterminant.setAbs(determinant);
    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
        hkSimdFloat32::getConstant<HK_QUADREAL_8>();
    hkResult status;
    hkSimdFloat32 fractionA;
    if (absDeterminant.isGreater(tolerance * (crossSquared + absProduct)))
    {
        status = HK_SUCCESS;
        fractionA.setDiv(alongA * bb - alongB * ab, determinant);
    }
    else
    {
        fractionA.setZero();
        status = HK_FAILURE;
    }
    const hkSimdFloat32 fractionB = (ab * fractionA - alongB) / bb;
    hkVector4f pointA, pointB;
    pointA.setAddMul(A, dA, fractionA);
    pointB.setAddMul(B, dB, fractionB);
    hkVector4f separation;
    separation.setSub(pointA, pointB);
    result.m_closestPointA = pointA;
    result.m_closestPointB = pointB;
    const hkSimdFloat32 distance = separation.lengthSquared<3>();
    distance.store<1>(&result.m_distanceSquared.ref());
    fractionA.store<1>(&result.m_fractionA.ref());
    fractionB.store<1>(&result.m_fractionB.ref());
    return status;
}
}   // namespace f4m_141891320

// @f4 0x141891520
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141891520 {
// hkLineSegmentUtil::intersectionInfLinePlane  // src: PC_PDB_2019 0x141891520
// Written after the Havok 2014.1.0 SDK (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h).
// Intersects the infinite line A + t * dA with a plane: the fraction t and the point on the plane; fails (with t = 0)
// when the line is parallel to the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h (the members this file
// uses); a private stand-in until include/ has the class
class hkLineSegmentUtil
{
	public:
		struct IntersectionInfLinePlaneResult
		{
			hkPadSpu<hkReal> m_fractionA;
			hkVector4 m_pointOnPlane;
		};

		static hkResult __cdecl intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result );
};

// src: Havok 2014.1.0 SDK, hkBase.lib (hkLineSegmentUtil.obj): the .cpp is not shipped; the body follows its debug
// build (statement order, calls and variable names)
hkResult __cdecl hkLineSegmentUtil::intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result )
{
	const hkSimdReal denom = dA.dot<3>( planeEquation );
	hkSimdReal denomAbs; denomAbs.setAbs( denom );

	hkResult returnVal;

	hkVector4Comparison denomBad = denomAbs.less( hkSimdReal::getConstant<HK_QUADREAL_EPS>() );
	hkSimdReal t;
	t = -planeEquation.dot4xyz1( A ) * denom.reciprocal();
	t.zeroIfTrue( denomBad );

	returnVal = denomBad.anyIsSet() ? HK_FAILURE : HK_SUCCESS;

	result.m_pointOnPlane.setAddMul( A, dA, t );
	t.store<1>( (hkReal*)&result.m_fractionA );

	return returnVal;
}
}   // namespace f4m_141891520
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418916b0
namespace f4m_1418916b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14165c610(void* apThis);

void FUN_1418916b0(void* apThis)
{
	if (apThis)
		FUN_14165c610(apThis);
}
}   // namespace f4m_1418916b0

// @f4 0x1418916d0
namespace f4m_1418916d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418916d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418916d0

// @f4 0x1418916e0
namespace f4m_1418916e0 {
// src: PC_PDB_2019 0x1418916e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpDynamicCompoundShape
{
public:
    hknpDynamicCompoundShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehknpDynamicCompoundShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpDynamicCompoundShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_1418916e0

// @f4 0x141891a10
namespace f4m_141891a10 {
// Windows system info types (the kit has no windows.h)
struct _SYSTEM_INFO
{
    unsigned long dwOemId;
    unsigned long dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned long dwNumberOfProcessors;
    unsigned long dwProcessorType;
    unsigned long dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};

enum _LOGICAL_PROCESSOR_RELATIONSHIP
{
    RelationProcessorCore,
    RelationNumaNode,
    RelationCache,
    RelationProcessorPackage,
    RelationGroup,
    RelationAll = 0xffff
};

enum _PROCESSOR_CACHE_TYPE
{
    CacheUnified,
    CacheInstruction,
    CacheData,
    CacheTrace
};

struct _CACHE_DESCRIPTOR
{
    unsigned char Level;
    unsigned char Associativity;
    unsigned short LineSize;
    unsigned long Size;
    _PROCESSOR_CACHE_TYPE Type;
};

struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION
{
    unsigned __int64 ProcessorMask;
    _LOGICAL_PROCESSOR_RELATIONSHIP Relationship;
    union
    {
        struct
        {
            unsigned char Flags;
        } ProcessorCore;
        struct
        {
            unsigned long NodeNumber;
        } NumaNode;
        _CACHE_DESCRIPTOR Cache;
        unsigned __int64 Reserved[2];
    };
};

struct HINSTANCE__;
typedef int (__stdcall* FARPROC)();
typedef int (__stdcall* GetLogicalProcessorInformationFunc)(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION* buffer, unsigned long* returnedLength);

extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(_SYSTEM_INFO* systemInfo);
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryA(const char* fileName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

// Havok 2014.1 hkHardwareInfo.h
class hkHardwareInfo
{
public:
    static int calcNumHardwareThreads();
};

// src: PC_PDB_2019 0x141891a10
int hkHardwareInfo::calcNumHardwareThreads()
{
    _SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    int numThreads = (int)sysInfo.dwNumberOfProcessors < 12 ? (int)sysInfo.dwNumberOfProcessors : 12;

    HINSTANCE__* kernel = LoadLibraryA("kernel32.dll");
    if (kernel)
    {
        GetLogicalProcessorInformationFunc getInfo = (GetLogicalProcessorInformationFunc)GetProcAddress(kernel, "GetLogicalProcessorInformation");
        if (getInfo)
        {
            _SYSTEM_LOGICAL_PROCESSOR_INFORMATION buffer[128];
            unsigned long length = 0;
            getInfo(0, &length);
            if (length <= sizeof(buffer))
            {
                getInfo(buffer, &length);
                numThreads = 0;
                _SYSTEM_LOGICAL_PROCESSOR_INFORMATION* info = buffer;
                for (unsigned long offset = 0; offset < length; offset += sizeof(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION))
                {
                    if (info->Relationship == RelationProcessorCore)
                    {
                        numThreads++;
                    }
                    info++;
                }
            }
        }
        FreeLibrary(kernel);
    }
    return numThreads;
}
}   // namespace f4m_141891a10

// @f4 0x141891b00
namespace f4m_141891b00 {
extern uint32_t DAT_145b02960;

struct Provider1b00_141891b00 {
    virtual void unk00();
    virtual void* unk08(uint32_t index);
};

struct ThreadData1b00_141891b00 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Provider1b00_141891b00* provider;
};

void* FUN_141891710(void* value);

void* FUN_141891b00()
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadData1b00_141891b00* threadData = (ThreadData1b00_141891b00*)((uint8_t*)tls + 0x58);
    Provider1b00_141891b00* provider = *(Provider1b00_141891b00**)threadData;
    void* result = provider->unk08(0x18);
    if (result != 0)
        return FUN_141891710(result);
    return 0;
}
}   // namespace f4m_141891b00

// @f4 0x141891b40
namespace f4m_141891b40 {
int FUN_141891b40(int leaf, unsigned int* eaxOut, unsigned int* ebxOut, unsigned int* ecxOut, unsigned int* edxOut)
{
    int cpuInfo[4];
    memset(cpuInfo, 0, sizeof(cpuInfo));
    __cpuid(cpuInfo, leaf);
    *eaxOut = cpuInfo[0];
    *ebxOut = cpuInfo[1];
    *ecxOut = cpuInfo[2];
    *edxOut = cpuInfo[3];
    return cpuInfo[0];
}
}   // namespace f4m_141891b40

// @f4 0x141891bb0
namespace f4m_141891bb0 {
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

void FUN_141891bb0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141891bb0

// @f4 0x141891be0
namespace f4m_141891be0 {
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

void FUN_141891be0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141891be0

// @f4 0x141891c30
namespace f4m_141891c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141891c30(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141891c30

// @f4 0x141891cc0
namespace f4m_141891cc0 {
extern float DAT_142dcb030;

float FUN_141891cc0(int64_t argument1)
{
  uint32_t value1;

  value1 = *(int *)(argument1 + 4) * 0x19660d + 0x3c6ef35f;
  *(uint32_t *)(argument1 + 4) = value1;
  return (float)value1 * DAT_142dcb030;
}
}   // namespace f4m_141891cc0

// @f4 0x141891df0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141891df0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkPseudoRandomGenerator {
public:
	float getRandReal01();
	void getRandomRotation(hkQuaternionf& rotOut);

	unsigned int m_seed;
	unsigned int m_current;
};

// src: PC_PDB_2019 0x141891df0
void hkPseudoRandomGenerator::getRandomRotation(hkQuaternionf& rotOut)
{
	hkVector4f v;
	v(0) = getRandReal01() * 2.0f - 1.0f;
	v(1) = getRandReal01() * 2.0f - 1.0f;
	v(2) = getRandReal01() * 2.0f - 1.0f;
	v(3) = getRandReal01() * 2.0f - 1.0f;
	v.normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	rotOut.m_vec = v;
}
}   // namespace f4m_141891df0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141891ee0
namespace f4m_141891ee0 {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891ee0
    void getRandomVector11(hkVector4f&);
};

// src: PC_PDB_2019 0x141891ee0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVector11(hkVector4f& out)
{
    float amount;

    amount = getRandReal01();
    out.unknown000 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown004 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown008 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown00c = amount * 2.0f - 1.0f;
}
}   // namespace f4m_141891ee0

// @f4 0x141891f80
namespace f4m_141891f80 {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891f80
    void getRandomVectorRange(float, hkVector4f&);
};

// src: PC_PDB_2019 0x141891f80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVectorRange(float value, hkVector4f& out)
{
    float scale;

    scale = getRandReal01();
    out.unknown000 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown004 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown008 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown00c = (scale * 2.0f - 1.0f) * value;
}
}   // namespace f4m_141891f80
