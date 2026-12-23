// src/f4staging/f4blk_141cf0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x141cf3170
namespace f4m_141cf3170 {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCompoundFrustum_FunctionOpArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf3170

// @f4 0x141cf31a0
namespace f4m_141cf31a0 {
struct NiFrustumPlanes;  // NiFrustumPlanes

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiFrustumPlanesArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf31a0

// @f4 0x141cf31e0
namespace f4m_141cf31e0 {
class NiPlane;
extern NiPlane* FUN_141baac60(NiPlane*) throw();

class NiPlane {
    float normal[3];
    float constant;
public:
    NiPlane() { FUN_141baac60(this); }
};

class __declspec(align(16)) NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
    unsigned m_uiBaseActivePlanes;
public:
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBaseActivePlanes(63) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141cf31e0
void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    NiFrustumPlanes* next = static_cast<NiFrustumPlanes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiFrustumPlanes;
}
}   // namespace f4m_141cf31e0

// @f4 0x141cf3250
namespace f4m_141cf3250 {
// Does nothing (an empty override or callback).
void FUN_141cf3250()
{
}
}   // namespace f4m_141cf3250

// @f4 0x141cf3260
namespace f4m_141cf3260 {
// Does nothing (an empty override or callback).
void FUN_141cf3260()
{
}
}   // namespace f4m_141cf3260

// @f4 0x141cf3270
namespace f4m_141cf3270 {
struct FUN_141cf3270_Struct
{
    uint8_t unk00[0x118];
    uint64_t unk118;
};

extern "C" uint32_t FUN_141cf3270(FUN_141cf3270_Struct* self)
{
    uint32_t result = 3;
    if (self->unk118 != 0)
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141cf3270

// @f4 0x141cf3290
namespace f4m_141cf3290 {
struct Object_141cf3290
{
    void* FUN_141cf3290(int32_t index) const;

    uint8_t unk00[0x110];
    void* items[1]; // 0x110
};

// Returns the item at the index.
void* Object_141cf3290::FUN_141cf3290(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_141cf3290

// @f4 0x141cf32a0
namespace f4m_141cf32a0 {
// Reasoned: 2 while the object at 0x110 is missing, else 0.
struct FUN_141cf32a0_Object
{
    uint32_t FUN_141cf32a0() const;

    uint8_t unk000[0x110];
    void*   object; // 0x110
};

uint32_t FUN_141cf32a0_Object::FUN_141cf32a0() const
{
    return object ? 0 : 2;
}
}   // namespace f4m_141cf32a0

// @f4 0x141cf32c0
namespace f4m_141cf32c0 {
struct FlagsObject {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100;
    uint8_t f108;
    uint8_t f109;
    uint8_t f10a;
    uint8_t f10b;

    int GetMask() const;
};

// src: reasoned name - packs four zero-tests into a four-bit mask
int FlagsObject::GetMask() const {
    int mask = (f10b == 0);
    mask = (mask << 1) | (f10a == 0);
    mask = (mask << 1) | (f109 == 0);
    mask = (mask << 1) | (f108 == 0);
    return mask;
}
}   // namespace f4m_141cf32c0

// @f4 0x141cf3310
namespace f4m_141cf3310 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* FUN_141cf3310(Obj* self) { return self->m_value; }
}   // namespace f4m_141cf3310

// @f4 0x141cf3320
namespace f4m_141cf3320 {
struct Obj {
    char m_pad[0xc4];
    int m_value;
};

int FUN_141cf3320(Obj* self) { return self->m_value; }
}   // namespace f4m_141cf3320

// @f4 0x141cf3330
namespace f4m_141cf3330 {
struct BSCompoundFrustum_FunctionOp;  // BSCompoundFrustum::FunctionOp
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>
struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSCompoundFrustum_FunctionOpArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(BSCompoundFrustum::FunctionOp) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf3330

// @f4 0x141cf33c0
namespace f4m_141cf33c0 {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_141cf31e0(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NiFrustumPlanesArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 112  /* sizeof(NiFrustumPlanes) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 112  /* sizeof(NiFrustumPlanes) */);
        }
        if (result) {
            FUN_141cf31e0(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_141cf31e0(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf33c0

// @f4 0x141cf37d0
namespace f4m_141cf37d0 {
extern void (*DAT_142c17c30)(void);

void FUN_141cf37d0(void)
{
    DAT_142c17c30();
    return;
}
}   // namespace f4m_141cf37d0

// @f4 0x141cf37e0
namespace f4m_141cf37e0 {
extern void (*DAT_142c17a10)(void);

void FUN_141cf37e0(void)
{
    DAT_142c17a10();
    return;
}
}   // namespace f4m_141cf37e0

// @f4 0x141cf38f0
namespace f4m_141cf38f0 {
struct BSFixedString { void* data; ~BSFixedString(); };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, PoolState*);
struct Stream { unsigned int state; void* data; void FUN_141b46fa0(); };
struct Registry { void FUN_141cf46c0(void*); };
Registry* FUN_141cf4ff0();
extern char DAT_142e33718;
struct ScriptObj {
    BSFixedString name;
    BSFixedString type;
    char pad[0x10];
    void* buffer;
    char pad2[8];
    void* a;
    void* b;
    char pad3[8];
    Stream stream;
    void FUN_141cf3d20(const char*, bool);
    void FUN_141cf38f0();
};
void ScriptObj::FUN_141cf38f0() {
    if (buffer) FUN_141cf4ff0()->FUN_141cf46c0(this);
    FUN_141cf3d20(&DAT_142e33718, true);
    void* p = buffer;
    if (DAT_1438cce00.state != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
    buffer = 0;
    a = 0;
    b = 0;
    stream.FUN_141b46fa0();
    type.~BSFixedString();
    name.~BSFixedString();
}
}   // namespace f4m_141cf38f0

// @f4 0x141cf3fc0
namespace f4m_141cf3fc0 {
struct FixedString;
extern char DAT_145edb640[];

void FUN_141cf49c0(char* path, uint32_t capacity, const char* suffix);
void FUN_141b41e70(FixedString* output, const char* path);

void FUN_141cf3fc0(const char* suffix, FixedString* output)
{
    char path[260];
    strcpy_s(path, sizeof(path), DAT_145edb640);
    FUN_141cf49c0(path, sizeof(path), suffix ? suffix : "");
    for (char* cursor = path; cursor != path + sizeof(path); ++cursor)
    {
        const char current = *cursor;
        if (!current)
            break;
        if (current == '/')
            *cursor = '\\';
    }
    FUN_141b41e70(output, path);
}
}   // namespace f4m_141cf3fc0
