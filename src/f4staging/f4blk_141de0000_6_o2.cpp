// src/f4staging/f4blk_141de0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6040
namespace f4m_141de6040 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6040() {
}
}   // namespace f4m_141de6040

// @f4 0x141de6050
namespace f4m_141de6050 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6050() {
}
}   // namespace f4m_141de6050

// @f4 0x141de6060
namespace f4m_141de6060 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6060() {
}
}   // namespace f4m_141de6060

// @f4 0x141de6070
namespace f4m_141de6070 {
void FUN_1418bbad0(void* object);

void FUN_141de6070(void* object)
{
    if (object != 0)
        FUN_1418bbad0(object);
}
}   // namespace f4m_141de6070

// @f4 0x141de6090
namespace f4m_141de6090 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6090() {
}
}   // namespace f4m_141de6090

// @f4 0x141de60a0
namespace f4m_141de60a0 {
void FUN_1418bc550(void* object);

void FUN_141de60a0(void* object)
{
    if (object != 0)
        FUN_1418bc550(object);
}
}   // namespace f4m_141de60a0

// @f4 0x141de60c0
namespace f4m_141de60c0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de60c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de60c0

// @f4 0x141de60d0
namespace f4m_141de60d0 {
// src: REASONED 0x141de60d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencedGeneratorSyncInfo
{
public:
	hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbReferencedGeneratorSyncInfo()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencedGeneratorSyncInfo obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de60d0

// @f4 0x141de6130
namespace f4m_141de6130 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef24d0(void* apThis);

void FUN_141de6130(void* apThis)
{
	if (apThis)
		FUN_141ef24d0(apThis);
}
}   // namespace f4m_141de6130

// @f4 0x141de6150
namespace f4m_141de6150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de6150(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6150

// @f4 0x141de6160
namespace f4m_141de6160 {
// src: PC_PDB_2019 0x141de6160
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbRigidBodyRagdollControlsModifier
{
public:
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* FUN_141de0a20()
{
    hkbRigidBodyRagdollControlsModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}
}   // namespace f4m_141de6160

// @f4 0x141de61a0
namespace f4m_141de61a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef2890(void* apThis);

void FUN_141de61a0(void* apThis)
{
	if (apThis)
		FUN_141ef2890(apThis);
}
}   // namespace f4m_141de61a0

// @f4 0x141de61c0
namespace f4m_141de61c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de61c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de61c0

// @f4 0x141de61d0
namespace f4m_141de61d0 {
// src: REASONED 0x141de61d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRotateCharacterModifier
{
public:
	hkbRotateCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbRotateCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRotateCharacterModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de61d0

// @f4 0x141de6210
namespace f4m_141de6210 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5a970;

void FUN_141de6210(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5a970;
    }
}
}   // namespace f4m_141de6210

// @f4 0x141de6230
namespace f4m_141de6230 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de6230(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6230

// @f4 0x141de6240
namespace f4m_141de6240 {
extern unsigned char DAT_142e5a970[];

void* FUN_141de6240()
{
    return DAT_142e5a970;
}
}   // namespace f4m_141de6240

// @f4 0x141de6250
namespace f4m_141de6250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e5a970[];

Object* FUN_141de6250(Object* apArg1)
{
    apArg1->m0 = DAT_142e5a970;
    return apArg1;
}
}   // namespace f4m_141de6250

// @f4 0x141de6260
namespace f4m_141de6260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de6260(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de6260

// @f4 0x141de6270
namespace f4m_141de6270 {
class hkbRotateCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRotateCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de6270

// @f4 0x141de6280
namespace f4m_141de6280 {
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

void FUN_141de6280(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de6280

// @f4 0x141de62d0
namespace f4m_141de62d0 {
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

hkObj* target_141de62d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de62d0

// @f4 0x141de6340
namespace f4m_141de6340 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e5aaa8[];

void FUN_141de6340(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e5aaa8);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141de6340

// @f4 0x141de6370
namespace f4m_141de6370 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de6370(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6370

// @f4 0x141de6380
namespace f4m_141de6380 {
// src: PC_PDB_2019 0x141de6380

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbScriptCondition
{
public:
    hkbScriptCondition(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x8];
    hkStringPtr m_name;

};

const void* getVtablehkbScriptCondition()
{
    hkbScriptCondition u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de6380

// @f4 0x141de63b0
namespace f4m_141de63b0 {
// src: PC_PDB_2019 0x141de63b0
// hkbScriptCondition constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbScriptCondition
{
public:
	hkbScriptCondition(hkFinishLoadedObjectFlag flag);

	virtual ~hkbScriptCondition();

	hkStringPtr m_string;   // 0x10
};

hkbScriptCondition::hkbScriptCondition(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace f4m_141de63b0

// @f4 0x141de63e0
namespace f4m_141de63e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141de63e0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de63e0

// @f4 0x141de6420
namespace f4m_141de6420 {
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

void FUN_141de6420(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de6420

// @f4 0x141de64e0
namespace f4m_141de64e0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141de64e0()
{
    return true;
}
}   // namespace f4m_141de64e0

// @f4 0x141de64f0
namespace f4m_141de64f0 {
extern unsigned char DAT_146568d60[];

void* FUN_141de64f0()
{
    return DAT_146568d60;
}
}   // namespace f4m_141de64f0

// @f4 0x141de6500
namespace f4m_141de6500 {
extern unsigned char DAT_146568ea0[];

void* FUN_141de6500()
{
    return DAT_146568ea0;
}
}   // namespace f4m_141de6500

// @f4 0x141de6510
namespace f4m_141de6510 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6510() {
}
}   // namespace f4m_141de6510

// @f4 0x141de6520
namespace f4m_141de6520 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141de6520(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141de6520

// @f4 0x141de6590
namespace f4m_141de6590 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6590() {
}
}   // namespace f4m_141de6590

// @f4 0x141de65a0
namespace f4m_141de65a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de65a0)

struct hkMemoryAllocator_141de65a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de65a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de65a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de65a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de65a0<Elem_141de65a0>;
}   // namespace f4m_141de65a0

// @f4 0x141de6610
namespace f4m_141de6610 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6610() {
}
}   // namespace f4m_141de6610

// @f4 0x141de6620
namespace f4m_141de6620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6620)

struct hkMemoryAllocator_141de6620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de6620 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6620*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6620<Elem_141de6620>;
}   // namespace f4m_141de6620

// @f4 0x141de6690
namespace f4m_141de6690 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6690() {
}
}   // namespace f4m_141de6690

// @f4 0x141de66a0
namespace f4m_141de66a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de66a0)

struct hkMemoryAllocator_141de66a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de66a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de66a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de66a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de66a0<Elem_141de66a0>;
}   // namespace f4m_141de66a0

// @f4 0x141de6710
namespace f4m_141de6710 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6710() {
}
}   // namespace f4m_141de6710

// @f4 0x141de6720
namespace f4m_141de6720 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6720)

struct hkMemoryAllocator_141de6720 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de6720 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6720 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6720*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6720<Elem_141de6720>;
}   // namespace f4m_141de6720

// @f4 0x141de6790
namespace f4m_141de6790 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6790() {
}
}   // namespace f4m_141de6790

// @f4 0x141de67a0
namespace f4m_141de67a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de67a0)

struct hkMemoryAllocator_141de67a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de67a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de67a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de67a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de67a0<Elem_141de67a0>;
}   // namespace f4m_141de67a0

// @f4 0x141de6860
namespace f4m_141de6860 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6860)

struct hkMemoryAllocator_141de6860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de6860 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6860*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6860<Elem_141de6860>;
}   // namespace f4m_141de6860

// @f4 0x141de68c0
namespace f4m_141de68c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de68c0)

struct hkMemoryAllocator_141de68c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de68c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de68c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de68c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de68c0<Elem_141de68c0>;
}   // namespace f4m_141de68c0

// @f4 0x141de6920
namespace f4m_141de6920 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6920)

struct hkMemoryAllocator_141de6920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141de6920 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6920*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6920<Elem_141de6920>;
}   // namespace f4m_141de6920

// @f4 0x141de69d0
namespace f4m_141de69d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141de69d0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de69d0

// @f4 0x141de6a10
namespace f4m_141de6a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141de6a10(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6a10

// @f4 0x141de6a70
namespace f4m_141de6a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141de6a70(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6a70

// @f4 0x141de6ab0
namespace f4m_141de6ab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141de6ab0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6ab0

// @f4 0x141de6af0
namespace f4m_141de6af0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6af0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6af0

// @f4 0x141de6b70
namespace f4m_141de6b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6b70(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6b70

// @f4 0x141de6bf0
namespace f4m_141de6bf0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class Storage>
class hkBitFieldStorage {
public:
    static void operator delete(void*) {}
    void* FUN_141de6bf0(unsigned int flags);   // scalar deleting destructor
    Storage m_words;   // 00
    int m_numBits;     // 10
};
typedef hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > hkBitFieldStorageArr;

// src: PC_PDB_2019 0x141de6bf0 (scalar deleting destructor)
template <>
void* hkBitFieldStorageArr::FUN_141de6bf0(unsigned int flags) {
    this->~hkBitFieldStorage();
    if (flags & 1)
        hkBitFieldStorageArr::operator delete(this);
    return this;
}
}   // namespace f4m_141de6bf0

// @f4 0x141de6c40
namespace f4m_141de6c40 {
extern void* DAT_14382a4d0;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BitFieldStorage {
    hkArray m_words;
};

// src: PC_PDB_2019 0x141de6c40
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* FUN_141de6c40(BitFieldStorage* self, unsigned int flags) {
    unsigned int n = self->m_words.m_capacityAndFlags;
    self->m_words.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_words.m_data;
        void** vt = (void**)DAT_14382a4d0;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&DAT_14382a4d0, data, count);
    }
    self->m_words.m_data = 0;
    self->m_words.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace f4m_141de6c40

// @f4 0x141de6c90
namespace f4m_141de6c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6c90(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6c90

// @f4 0x141de6d10
namespace f4m_141de6d10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6d10(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6d10

// @f4 0x141de6da0
namespace f4m_141de6da0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef2ca0(void* apThis);

void FUN_141de6da0(void* apThis)
{
	if (apThis)
		FUN_141ef2ca0(apThis);
}
}   // namespace f4m_141de6da0

// @f4 0x141de6dc0
namespace f4m_141de6dc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de6dc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6dc0

// @f4 0x141de6dd0
namespace f4m_141de6dd0 {
// src: REASONED 0x141de6dd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbScriptGenerator
{
public:
	hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbScriptGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbScriptGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de6dd0

// @f4 0x141de6e20
namespace f4m_141de6e20 {
// Empty stub: returns immediately without touching any state.
void FUN_141de6e20() {
}
}   // namespace f4m_141de6e20

// @f4 0x141de6e30
namespace f4m_141de6e30 {
// src: PC_PDB_2019 0x141de6e30

struct hkRefObj_141de6e30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141de6e30 {
    uint8_t unk00[0x8];
    hkRefObj_141de6e30* m_pntr;
};

void target_141de6e30(hkbClipTrigger_141de6e30* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de6e30

// @f4 0x141de6ea0
namespace f4m_141de6ea0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ef5020(void* apThis);

void FUN_141de6ea0(void* apThis)
{
	if (apThis)
		FUN_141ef5020(apThis);
}
}   // namespace f4m_141de6ea0

// @f4 0x141de6ec0
namespace f4m_141de6ec0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de6ec0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6ec0

// @f4 0x141de6ed0
namespace f4m_141de6ed0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbSenseHandleModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;
    __int64 m_field19;
    __int64 m_field20;
    __int64 m_field21;
    __int64 m_field22;
    __int64 m_field23;
    __int64 m_field24;
    __int64 m_field25;
    __int64 m_field26;
    __int64 m_field27;
    __int64 m_field28;

    hkbSenseHandleModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de6ed0
void* FUN_141de6ed0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbSenseHandleModifier u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de6ed0

// @f4 0x141de6f00
namespace f4m_141de6f00 {
// src: PC_PDB_2019 0x141de6f00

struct hkRefObj_141de6f00 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141de6f00 {
    uint8_t unk00[0x8];
    hkRefObj_141de6f00* m_pntr;
};

void target_141de6f00(hkbClipTrigger_141de6f00* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de6f00

// @f4 0x141de6f90
namespace f4m_141de6f90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141de6f90(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141de6f90

// @f4 0x141de6fd0
namespace f4m_141de6fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase / hkbEventProperty)
class hkbEventBase
{
public:
    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

class hkbEventProperty : public hkbEventBase
{
};

typedef bool hkBool;

// src: PC_PDB_2019 (hkbSenseHandleModifier)
class hkbSenseHandleModifier
{
public:
    // src: PC_PDB_2019 (hkbSenseHandleModifier::Range)
    struct Range
    {
        static void operator delete(void* p, size_t numBytes)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
        }

        Range* ScalarDeletingDestructor(unsigned int flags);

        hkbEventProperty m_event;   // 00
        float m_minDistance;        // 10
        float m_maxDistance;        // 14
        hkBool m_ignoreHandle;      // 18
    };
};

// src: PC_PDB_2019 0x141de6fd0 (scalar deleting destructor)
hkbSenseHandleModifier::Range* hkbSenseHandleModifier::Range::ScalarDeletingDestructor(unsigned int flags)
{
    this->Range::~Range();
    if (flags & 1)
        operator delete(this, sizeof(Range));
    return this;
}
}   // namespace f4m_141de6fd0
