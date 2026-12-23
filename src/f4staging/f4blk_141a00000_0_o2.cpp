// src/f4staging/f4blk_141a00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141a00150
namespace f4m_141a00150 {
namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setMulInverseMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00150
int hkbLuaBase::hkQsTransform_setMulInverseMul(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkQsTransform:setMulInverseMul");
    const hkQsTransformf& right = hkQsTransform_check(L, 3);
    const hkQsTransformf& left = hkQsTransform_check(L, 2);
    hkQsTransform_check(L, 1).setMulInverseMul(left, right);
    return 0;
}
}   // namespace f4m_141a00150

// @f4 0x141a00340
namespace f4m_141a00340 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hkQsTransform_setMulMulInverse@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
class hkbLuaBase;
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
class hkbLuaBase
{
public:
private:
	static int hkQsTransform_setMulMulInverse(hkbInternal::lua_State * L);
	static void checkNumArgs(hkbInternal::lua_State * L, int numArgsExpected, char const * name);
	static hkQsTransformf & hkQsTransform_check(hkbInternal::lua_State * L, int i);
public:
};
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
// Lua binding: a:setMulMulInverse(b, c).
int hkbLuaBase::hkQsTransform_setMulMulInverse(hkbInternal::lua_State * L)
{
    checkNumArgs(L, 3, "hkQsTransform:setMulMulInverse");
    hkQsTransform_check(L, 1).setMulMulInverse(hkQsTransform_check(L, 2), hkQsTransform_check(L, 3));
    return 0;
}
}   // namespace f4m_141a00340

// @f4 0x141a00520
#pragma push_macro("g_vectorfConstants")
namespace f4m_141a00520 {
#define g_vectorfConstants DAT_143828450

namespace hkbInternal
{
    struct lua_State;
}

void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkQsTransformf* FUN_141a00f60(hkbInternal::lua_State*, int);

class hkbLuaBase
{
public:
    static int hkQsTransform_setMulEq(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00520
int hkbLuaBase::hkQsTransform_setMulEq(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 2, "hkQsTransform:setMulEq");
    hkQsTransformf* src = FUN_141a00f60(L, 2);
    hkQsTransformf* dst = FUN_141a00f60(L, 1);
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(dst->m_rotation, src->m_translation);
    dst->m_translation.add(extraTrans);
    dst->m_rotation.setMul(dst->m_rotation, src->m_rotation);
    dst->m_scale.mul(src->m_scale);
    return 0;
}
}   // namespace f4m_141a00520
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141a00670
namespace f4m_141a00670 {
extern const float DAT_142c4b194;   // epsilon
class hkQsTransformf { public: bool isOk(float epsilon) const; };
namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool b);
    static int hkQsTransform_isOk(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00670
int hkbLuaBase::hkQsTransform_isOk(hkbInternal::lua_State* L) {
    checkNumArgs(L, 1, "hkQsTransform:isOk");
    bool_push(L, hkQsTransform_check(L, 1).isOk(DAT_142c4b194));
    return 1;
}
}   // namespace f4m_141a00670

// @f4 0x141a006d0
namespace f4m_141a006d0 {
void* FUN_1419fafb0(void*,uint32_t,const char*);
float FUN_1419fbe90(void* self, int count);
void* FUN_141a00f60(void*,uint32_t);
bool FUN_141871470(void* a, void* b, float tolerance);
void FUN_1419fbde0(void* self, bool value);

int FUN_141a006d0(void* self)
{
    FUN_1419fafb0(self, 3, "hkQsTransform:isApproximatelyEqual");
    float tolerance = FUN_1419fbe90(self, 3);
    void* b = FUN_141a00f60(self, 2);
    void* a = FUN_141a00f60(self, 1);
    bool equal = FUN_141871470(a, b, tolerance);
    FUN_1419fbde0(self, equal);
    return 1;
}
}   // namespace f4m_141a006d0

// @f4 0x141a00760
namespace f4m_141a00760 {
extern const char DAT_142df2e68[];

struct Transform_141a00760 {
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
};

void* FUN_1419fafb0(void* self, uint32_t type, const char* name);
void* FUN_141a00f60(void* self, uint32_t type);

int FUN_141a00760(void* self)
{
    FUN_1419fafb0(self, 1, DAT_142df2e68);
    Transform_141a00760* transform = (Transform_141a00760*)FUN_141a00f60(self, 1);
    __m128 zero = _mm_setzero_ps();
    transform->unk00 = zero;
    transform->unk10 = zero;
    transform->unk20 = zero;
    return 0;
}
}   // namespace f4m_141a00760

// @f4 0x141a007b0
namespace f4m_141a007b0 {
namespace hkbInternal
{
struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_blendAddMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a007b0
int hkbLuaBase::hkQsTransform_blendAddMul(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkQsTransform:blendAddMul");
    const hkSimdFloat32 weight(FUN_1419fbe90(L, 3));
    const hkQsTransformf& source = hkQsTransform_check(L, 2);
    hkQsTransformf& destination = hkQsTransform_check(L, 1);
    destination.m_translation.addMul(weight, source.m_translation);
    destination.m_scale.addMul(weight, source.m_scale);

    hkVector4f& orientation = destination.m_rotation.m_vec;
    const hkVector4f& sourceOrientation = source.m_rotation.m_vec;
    const hkVector4fComparison opposite = sourceOrientation.dot<4>(orientation).lessZero();
    hkVector4f alignedOrientation;
    alignedOrientation.setFlipSign(sourceOrientation, opposite);
    orientation.addMul(weight, alignedOrientation);
    return 0;
}
}   // namespace f4m_141a007b0

// @f4 0x141a00880
namespace f4m_141a00880 {
// src: PC_PDB_2019 0x141a00880 (function name, parameter name)
// src: PDB 1.10.155 (the class hkbLuaBase, its static members and the Lua state type); the behavior library is not
// in the Havok 2014.1.0 SDK we hold; hkQsTransformf::blendNormalize is the SDK's (the shared prelude)

namespace hkbInternal
{
    // src: PDB 1.10.155 (the Lua state, used only through a pointer here)
    struct lua_State;
}

// hkbLuaBase::hkReal_check (src: PDB 1.10.155): the number argument at a stack index
float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

// src: PDB 1.10.155 (class, static members checkNumArgs, hkQsTransform_check, hkQsTransform_blendNormalize)
class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_blendNormalize(hkbInternal::lua_State* L);
};

// the script binding of hkQsTransform:blendNormalize(totalWeight): the blended transform is normalized in place
int hkbLuaBase::hkQsTransform_blendNormalize(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:blendNormalize");
    hkQsTransform_check(L, 1).blendNormalize(FUN_1419fbe90(L, 2));
    return 0;
}
}   // namespace f4m_141a00880

// @f4 0x141a00a20
namespace f4m_141a00a20 {
// src: PC_PDB_2019 0x141a00a20 (function name, parameter name)
// src: PDB 1.10.155 (the class hkbLuaBase, its static members and the Lua state type); the behavior library is not
// in the Havok 2014.1.0 SDK we hold; hkQsTransformf::fastRenormalize is the SDK's (the shared prelude)

namespace hkbInternal
{
    // src: PDB 1.10.155 (the Lua state, used only through a pointer here)
    struct lua_State;
}

// hkbLuaBase::hkReal_check (src: PDB 1.10.155): the number argument at a stack index
float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

// src: PDB 1.10.155 (class, static members checkNumArgs, hkQsTransform_check, hkQsTransform_fastRenormalize)
class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_fastRenormalize(hkbInternal::lua_State* L);
};

// the script binding of hkQsTransform:fastRenormalize(totalWeight): the transform is renormalized in place
int hkbLuaBase::hkQsTransform_fastRenormalize(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:fastRenormalize");
    hkQsTransform_check(L, 1).fastRenormalize(FUN_1419fbe90(L, 2));
    return 0;
}
}   // namespace f4m_141a00a20

// @f4 0x141a00ae0
namespace f4m_141a00ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

namespace hkbInternal
{
    struct lua_State;
    void* lua_newuserdata(lua_State* L, size_t size);
    void luaL_getmetatable(lua_State* L, const char* name);
    int lua_setmetatable(lua_State* L, int objindex);
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQsTransformf
{
public:
    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    hkVector4f m_translation;           // 0x00
    hkVector4f m_rotation;              // 0x10
    hkVector4f m_scale;                 // 0x20
};

class hkbLuaBase
{
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& a);
};

// src: PC_PDB_2019 0x141a00ae0
hkQsTransformf& hkbLuaBase::hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& a)
{
    hkQsTransformf** userdata = (hkQsTransformf**)hkbInternal::lua_newuserdata(L, sizeof(hkQsTransformf*));
    hkQsTransformf* transform = new hkQsTransformf(a);
    *userdata = transform;
    hkbInternal::luaL_getmetatable(L, "Havok.hkQsTransform");
    hkbInternal::lua_setmetatable(L, -2);
    return **userdata;
}
}   // namespace f4m_141a00ae0

// @f4 0x141a00f60
namespace f4m_141a00f60 {
extern const char DAT_142df2ee0[];
extern const char DAT_142df3020[];

void** FUN_141a0f8d0(void* object, int typeIndex, const char* typeName);
void FUN_141a0f440(void* object, uint32_t found, int typeIndex, const char* expectedName);

struct QsTransform_1419fe5d0;
QsTransform_1419fe5d0* FUN_141a00f60(void* object, int typeIndex)
{
    void** slot = FUN_141a0f8d0(object, typeIndex, DAT_142df2ee0);
    FUN_141a0f440(object, slot != 0, typeIndex, DAT_142df3020);
    return *reinterpret_cast<QsTransform_1419fe5d0**>(slot);
}
}   // namespace f4m_141a00f60

// @f4 0x141a00fc0
namespace f4m_141a00fc0 {
void FUN_1419fb070(void*, void*, const char*);

void FUN_141a00fc0(void* apArg1, void* apArg2)
{
    FUN_1419fb070(apArg1, apArg2, "Havok.hkQsTransform");
}
}   // namespace f4m_141a00fc0

// @f4 0x141a00fe0
namespace f4m_141a00fe0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_141a00f60(uint64_t, uint64_t);

uint64_t FUN_141a00fe0(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = FUN_141a00f60((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x30));
  }
  return 0;
}
}   // namespace f4m_141a00fe0
