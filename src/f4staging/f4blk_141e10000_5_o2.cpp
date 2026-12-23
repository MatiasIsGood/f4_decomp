// src/f4staging/f4blk_141e10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e15420
namespace f4m_141e15420 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateInAir; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateInAir(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e15420

// @f4 0x141e15580
namespace f4m_141e15580 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e9a408[];

Object* FUN_141e15580(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e9a408;
	return apThis;
}
}   // namespace f4m_141e15580

// @f4 0x141e155a0
namespace f4m_141e155a0 {
class bhkCharacterStateJumping;

unsigned int FUN_141e155a0(const bhkCharacterStateJumping*)
{
    return 0x1u;
}
}   // namespace f4m_141e155a0

// @f4 0x141e157b0
namespace f4m_141e157b0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateJumping; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateJumping(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e157b0

// @f4 0x141e15860
namespace f4m_141e15860 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};
extern void* DAT_142e9a578[];

Object* FUN_141e15860(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 1;
	apThis->pVtable = DAT_142e9a578;
	return apThis;
}
}   // namespace f4m_141e15860

// @f4 0x141e15880
namespace f4m_141e15880 {
class bhkCharacterStateOnGround;

int FUN_141e15880(const bhkCharacterStateOnGround*)
{
    return 0;
}
}   // namespace f4m_141e15880
