// src/f4staging/f4blk_142420000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <setjmp.h>

// @f4 0x142421020
namespace f4m_142421020 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_142422fe0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* FUN_142421020(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142422fe0(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 8);
	return apThis;
}
}   // namespace f4m_142421020

// @f4 0x142421190
namespace f4m_142421190 {
extern const unsigned char DAT_142f1aac0[]; // Scaleform::Render::PNG::MemoryBufferImage vftable // src: PDB 1.10.155

struct ImageUpdateSync;
struct File;

// Scaleform::Render::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
extern "C" void FUN_142423230(void* pThis, int format, const void* size, unsigned int use,
                              ImageUpdateSync* sync, File* file, __int64 filePos,
                              unsigned __int64 length);

// Scaleform::Render::PNG::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
void* FUN_142421190(void* pThis, int format, const void* size, unsigned int use,
                   ImageUpdateSync* sync, File* file, __int64 filePos,
                   unsigned __int64 length)
{
    FUN_142423230(pThis, format, size, use, sync, file, filePos, length);
    *(const unsigned char**)pThis = DAT_142f1aac0;
    return pThis;
}
}   // namespace f4m_142421190

// @f4 0x1424211e0
namespace f4m_1424211e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[7u];
    void* __restrict m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    unsigned __int64 m0; // +0x0
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142eb9618[];
void FUN_142122aa0(void*, void*, void*, int);

void* FUN_1424211e0(Object* apArg1, Object2* apArg2, void* apArg3, int32_t apArg4)
{
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m0)[0] = DAT_142eb9618;
    (&apArg1->m8)[0] = 1;
    FUN_142122aa0(&apArg1->m10, apArg2, apArg3, apArg4);
    (&apArg1->m18)[0] = apArg3;
    (&apArg1->m20)[0] = apArg4;
    (&apArg1->m24)[0] = 0;
    apArg1->m28 = (((((Object3*)(0xfffffffffffffffc & ((unsigned __int64)(apArg2->m0))))->m0 & 0x7fffffffffffffff) != 0 && apArg3) && 0 < apArg4 ? 1 : 0);
    return apArg1;
}
}   // namespace f4m_1424211e0

// @f4 0x142421280
namespace f4m_142421280 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x30];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
};

extern char DAT_142f1ab90[];
void FUN_1424230c0(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* FUN_142421280(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1424230c0(apThis, auiArg1, auiArg2, 0);
	apThis->p0 = DAT_142f1ab90;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_142421280

// @f4 0x142421310
namespace f4m_142421310 {
extern "C" void* DAT_142f1aa90;
extern "C" void* DAT_142f1a988;
extern "C" void FUN_14245cfe0(void* self, void* ptr, bool flag);
extern "C" void FUN_14210ec90(void* ptr);

struct Cls_142421310 {
    void* vtable;
    uint8_t unk08[0x190];
    void* ptr198;
    uint8_t unk1a0;
};

extern "C" void FUN_142421310(Cls_142421310* self)
{
    self->vtable = &DAT_142f1aa90;
    if (self->unk1a0 != 0) {
        FUN_14245cfe0(&self->unk08[0], &self->unk08[8], false);
    }
    if (self->ptr198 != nullptr) {
        FUN_14210ec90(self->ptr198);
    }
    self->vtable = &DAT_142f1a988;
}
}   // namespace f4m_142421310

// @f4 0x142421360
namespace f4m_142421360 {
class DispatchInterface142421360_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_142137e00(uint64_t);
class DispatchInterface142421360_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_142421360(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue171 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value61 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue171 != 0)) {
        const uint64_t value231 = DAT_146577eb0;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface142421360_21*>(value231)->Invoke((value61 & 0xfffffffffffffffcULL));
    }
    const uint64_t value361 = DAT_146577eb0;
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface142421360_32*>(value361)->Invoke(value431);
    return FUN_142137e00(arg1);
}
}   // namespace f4m_142421360

// @f4 0x1424213b0
namespace f4m_1424213b0 {
struct Object;
class Type1_40;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0(unsigned int);
};

extern char DAT_142f1ab90[];
void FUN_142423400(Object*);

void FUN_1424213b0(Object* apThis)
{
	apThis->p0 = DAT_142f1ab90;
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	v0->V0(1);
	}
	FUN_142423400(apThis);
}
}   // namespace f4m_1424213b0

// @f4 0x142421400
namespace f4m_142421400 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142421400(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421400

// @f4 0x142421430
namespace f4m_142421430 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142421430(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421430

// @f4 0x142421460
namespace f4m_142421460 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142421460(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421460

// @f4 0x142421490
namespace f4m_142421490 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142421490(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421490

// @f4 0x1424214c0
namespace f4m_1424214c0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1424214c0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424214c0

// @f4 0x1424214f0
namespace f4m_1424214f0 {
extern "C" void* DAT_142f1a988;
extern "C" void* DAT_146577eb0;

extern "C" void* FUN_1424214f0(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_142f1a988;
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_1424214f0

// @f4 0x142421530
namespace f4m_142421530 {
struct Object;
class Type_146577eb0;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x188];
};

struct Object
{
	char* p0;
	Member8_Object k8;
	Member10_Object k10;
	unsigned __int64 u198;
	unsigned char u1a0;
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
	virtual void V12(Object*);
};

extern char DAT_142f1aa90[];
extern char DAT_142f1a988[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14245cfe0(void*, void*, unsigned int);
void FUN_14210ec90(unsigned __int64);

Object* FUN_142421530(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f1aa90;
	if (apThis->u1a0)
	{
	FUN_14245cfe0(&apThis->k8, &apThis->k10, 0);
	}
	unsigned __int64 v0 = apThis->u198;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p0 = DAT_142f1a988;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142421530

// @f4 0x1424215b0
namespace f4m_1424215b0 {
extern "C" void FUN_142137e00(void* self);
extern "C" void* DAT_146577eb0;

struct RefCounted_1424215b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1424215b0 {
    uint8_t unk00[0x38];
    void* unk38;
    uint8_t unk40[0x10];
    void* unk50;
};

extern "C" Cls_1424215b0* FUN_1424215b0(Cls_1424215b0* self, uint32_t flags)
{
    RefCounted_1424215b0* rdx = reinterpret_cast<RefCounted_1424215b0*>(
        reinterpret_cast<uintptr_t>(self->unk50) & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&rdx->refCount) == 0) {
        void* rcx = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
    }
    {
        void* rcx = DAT_146577eb0;
        void* rdx2 = self->unk38;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx2);
    }
    FUN_142137e00(self);
    if (flags & 1) {
        void* rcx = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, self);
    }
    return self;
}
}   // namespace f4m_1424215b0

// @f4 0x142421620
namespace f4m_142421620 {
// src: reasoned name unknown; kept as the placeholder.
// Scalar deleting destructor shape: resets the vtable, destroys the owned
// object at +0x40, runs the base teardown and optionally returns the memory
// to the allocator singleton.

struct Owned142421620 {
    virtual void Destroy(uint32_t flags);
};

struct Allocator142421620 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* p);
};

struct Obj142421620 {
    void* vtable;
    uint8_t unk08[0x40 - 0x08];
    Owned142421620* owned;

    Obj142421620* FUN_142421620(uint32_t flags);
};

extern void* DAT_142f1ab90;
extern Allocator142421620* DAT_146577eb0;
void FUN_142423400(Obj142421620* self);

Obj142421620* Obj142421620::FUN_142421620(uint32_t flags)
{
    vtable = &DAT_142f1ab90;
    if (owned) {
        owned->Destroy(1);
    }
    FUN_142423400(this);
    if (flags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_142421620

// @f4 0x1424217a0
namespace f4m_1424217a0 {
struct ArgType {
    virtual void vf00();
    virtual void vf01();
    virtual bool vf02();   // vtable[2] at offset 0x10
};

struct Allocator {
    virtual void* vf00();
    virtual void* vf01();
    virtual void* vf02();
    virtual void* vf03();
    virtual void* vf04();
    virtual void* vf05();
    virtual void* vf06();
    virtual void* vf07();
    virtual void* vf08();
    virtual void* vf09();
    virtual void* Allocate(size_t count, int flags);   // vtable[10] at offset 0x50
};
extern Allocator* DAT_146577eb0;

struct ResultVft {
    virtual void vf00(int);   // vtable[0]
};

void* FUN_1424210b0(void* ptr, void* arg2);

struct SomeClass {
    void* FUN_1424217a0(ArgType* arg2);
};

void* SomeClass::FUN_1424217a0(ArgType* arg2) {
    if (!arg2) return nullptr;
    if (!arg2->vf02()) return nullptr;
    void* ptr = DAT_146577eb0->Allocate(0x1a8, 0);
    if (!ptr) return nullptr;
    void* result = FUN_1424210b0(ptr, arg2);
    if (!result) return nullptr;
    if (*(uint8_t*)((char*)result + 0x1a0) != 0) return result;
    ((ResultVft*)result)->vf00(1);
    return nullptr;
}
}   // namespace f4m_1424217a0

// @f4 0x142421eb0
namespace f4m_142421eb0 {
struct Object;
class Type1_40;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2c];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual unsigned char V3(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64);
};



unsigned char FUN_142421eb0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	unsigned char r0 = v0->V3(apThis->u10, auiArg1, auiArg2, auiArg3);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace f4m_142421eb0

// @f4 0x142421ef0
namespace f4m_142421ef0 {
// Scaleform PNG image reader (Scaleform/Render/ImageFiles/PNG_ImageReader.cpp): reads the PNG header through libpng,
// sets up the transforms that turn every image into 8-bit RGB(A), applies the file gamma against a 2.2 screen gamma
// and records the final size, format and row pitch. Returns 0 when libpng reports an error. Real name unknown.

struct png_struct_def;
struct png_info_def;

// The CRT longjmp, through its import thunk (the address libpng is handed).
void FUN_14293783a(jmp_buf env, int value);

// libpng (statically linked into Scaleform): the functions this reader calls.
jmp_buf* FUN_14245f830(png_struct_def* png_ptr, void (*longjmp_fn)(jmp_buf, int), size_t jmp_buf_size); // png_set_longjmp_fn
void FUN_142458a20(png_struct_def* png_ptr, int num_bytes);                     // png_set_sig_bytes
void FUN_14245beb0(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_info
unsigned int FUN_142466490(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int* width,
                           unsigned int* height, int* bit_depth, int* color_type, int* interlace_method,
                           int* compression_method, int* filter_method);       // png_get_IHDR
void FUN_14245ffb0(png_struct_def* png_ptr);                                   // png_set_strip_16
void FUN_142460dd0(png_struct_def* png_ptr);                                   // png_set_palette_to_rgb
void FUN_142460df0(png_struct_def* png_ptr);                                   // png_set_expand_gray_1_2_4_to_8
unsigned int FUN_1424656c0(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int flag); // png_get_valid
void FUN_142460e10(png_struct_def* png_ptr);                                   // png_set_tRNS_to_alpha
void FUN_142460e60(png_struct_def* png_ptr);                                   // png_set_gray_to_rgb
unsigned int FUN_142466360(png_struct_def* png_ptr, png_info_def* info_ptr, double* file_gamma); // png_get_gAMA
void FUN_142460cb0(png_struct_def* png_ptr, double screen_gamma, double file_gamma);   // png_set_gamma
void FUN_14245c1a0(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_update_info
size_t FUN_1424656e0(png_struct_def* png_ptr, png_info_def* info_ptr);         // png_get_rowbytes

// The reader's libpng state.
struct PNGReadContext142421ef0 {
    int FUN_142421ef0();

    png_struct_def* pPng;       // 00
    png_info_def* pInfo;        // 08
    unsigned int Width;         // 10
    unsigned int Height;        // 14
    int BitDepth;               // 18
    int ColorType;              // 1c
    int InterlaceType;          // 20
    unsigned int RowBytes;      // 24
};

int PNGReadContext142421ef0::FUN_142421ef0()
{
    if (setjmp(*FUN_14245f830(pPng, FUN_14293783a, sizeof(jmp_buf))))
        return 0;

    FUN_142458a20(pPng, 8);
    FUN_14245beb0(pPng, pInfo);
    FUN_142466490(pPng, pInfo, &Width, &Height, &BitDepth, &ColorType, &InterlaceType, 0, 0);

    if (BitDepth == 16)
        FUN_14245ffb0(pPng);
    if (ColorType == 3)
        FUN_142460dd0(pPng);
    if (BitDepth < 8)
        FUN_142460df0(pPng);
    if (FUN_1424656c0(pPng, pInfo, 0x10))
        FUN_142460e10(pPng);
    if (ColorType == 0 || ColorType == 4)
        FUN_142460e60(pPng);

    double fileGamma;
    if (FUN_142466360(pPng, pInfo, &fileGamma))
        FUN_142460cb0(pPng, 2.2, fileGamma);

    FUN_14245c1a0(pPng, pInfo);
    FUN_142466490(pPng, pInfo, &Width, &Height, &BitDepth, &ColorType, &InterlaceType, 0, 0);
    RowBytes = (unsigned int)FUN_1424656e0(pPng, pInfo);
    return 1;
}
}   // namespace f4m_142421ef0
