// src/f4staging/f4blk_142580000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <new>

// @f4 0x142585370
namespace f4m_142585370 {
// src: PC_PDB_2019 0x142585370
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void FUN_14258aa10(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14258aa10(this, apFirst, apLast);
}
}   // namespace f4m_142585370

// @f4 0x142585860
namespace f4m_142585860 {
// src: PC_PDB_2019 0x142585860

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_14303bb38[];
    void FUN_141b0f450(void* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* FUN_142585860(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303bb38;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585860

// @f4 0x142585960
namespace f4m_142585960 {
// src: PC_PDB_2019 0x142585960

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern const void* DAT_14303baf8;
    void FUN_141b0f450(void* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* FUN_142585960(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303baf8;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585960

// @f4 0x142585d20
namespace f4m_142585d20 {
// src: PC_PDB_2019 0x142585d20

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern const void* DAT_14303b9f8;
    void FUN_141b0f450(void* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}

struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

FuncClass* FUN_142585d20(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303b9f8;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585d20

// @f4 0x142585e70
namespace f4m_142585e70 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* FUN_142585e70(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_142585e70

// @f4 0x142585f20
namespace f4m_142585f20 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_142585f20(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f20

// @f4 0x142585f50
namespace f4m_142585f50 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_142585f50(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f50

// @f4 0x142585f80
namespace f4m_142585f80 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_142585f80(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f80

// @f4 0x142585fb0
namespace f4m_142585fb0 {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void FUN_142585fb0(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown028, value, source, context, object->unknown008);
}
}   // namespace f4m_142585fb0

// @f4 0x142585fe0
namespace f4m_142585fe0 {
struct CallbackObject {
    void (*unknown000)(void* listener, uint32_t value, void* source, void* context, void* firstData, void* secondData);
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x18];
    void* unknown030;
};

void FUN_142585fe0(CallbackObject* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown030, value, source, context, object->unknown010, object->unknown008);
}
}   // namespace f4m_142585fe0
