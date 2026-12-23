// src/f4staging/f4blk_142430000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424312f0
namespace f4m_1424312f0 {
namespace Scaleform {
template <class C> class Ptr { public: C* operator->() const { return pObject; } C* pObject; };
namespace Render {
struct VectorGlyphKey {
    bool operator==(const VectorGlyphKey& k) const {
        return pFont == k.pFont && GlyphIndex == k.GlyphIndex && HintedVector == k.HintedVector && HintedRaster == k.HintedRaster && Outline == k.Outline && Flags == k.Flags;
    }
    void* pFont;          // 00
    uint16_t GlyphIndex;  // 08
    uint8_t HintedVector; // 0a
    uint8_t HintedRaster; // 0b
    uint16_t Outline;     // 0c
    uint16_t Flags;       // 0e
};
struct VectorGlyphShape {
    struct PtrHashFunctor {};
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    VectorGlyphKey Key;   // 38
};
inline bool operator==(const Ptr<VectorGlyphShape>& p, const VectorGlyphKey& k) { return p->Key == k; }
}
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::Render;
typedef Ptr<VectorGlyphShape> VGPtr;
typedef HashsetCachedEntry<VGPtr, VectorGlyphShape::PtrHashFunctor> VGEntry;
typedef HashSetBase<VGPtr, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor, AllocatorLH<VGPtr, 2>, VGEntry> VGHash;

// src: PC_PDB_2019 0x1424312f0
template <>
template <>
intptr_t VGHash::findIndexCore<VectorGlyphKey>(const VectorGlyphKey& key, size_t hashValue) const {
    size_t index = hashValue;
    const VGEntry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
        return -1;
    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == (size_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_1424312f0

// @f4 0x142431380
namespace f4m_142431380 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142431380(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431380

// @f4 0x1424313a0
namespace f4m_1424313a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1424313a0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424313a0

// @f4 0x1424313c0
namespace f4m_1424313c0 {
// Clears a three-pointer record and returns it.

struct PointerTriple
{
	PointerTriple* FUN_1424313c0();

	void* first;   // 00
	void* second;  // 08
	void* third;   // 10
};

PointerTriple* PointerTriple::FUN_1424313c0()
{
	first = 0;
	second = 0;
	third = 0;
	return this;
}
}   // namespace f4m_1424313c0

// @f4 0x1424313e0
namespace f4m_1424313e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1424313e0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424313e0

// @f4 0x142431400
namespace f4m_142431400 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142431400(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431400

// @f4 0x142431420
namespace f4m_142431420 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142431420(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431420

// @f4 0x142431440
namespace f4m_142431440 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142431440(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431440

// @f4 0x142431460
namespace f4m_142431460 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_142431460(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_142431460

// @f4 0x142431480
namespace f4m_142431480 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* FUN_142431480(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace f4m_142431480

// @f4 0x1424314a0
namespace f4m_1424314a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* FUN_1424314a0(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace f4m_1424314a0

// @f4 0x1424314c0
namespace f4m_1424314c0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1424314c0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424314c0

// @f4 0x1424314e0
namespace f4m_1424314e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1424314e0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424314e0

// @f4 0x142431500
namespace f4m_142431500 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_142431500(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431500

// @f4 0x142431510
namespace f4m_142431510 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_142431510(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431510

// @f4 0x142431520
namespace f4m_142431520 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_142431520(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_142431520

// @f4 0x142431530
namespace f4m_142431530 {
struct Obj_142431530 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Obj_142431530* FUN_142431530(Obj_142431530* self, Obj_142431530* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* p = src->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_142431530

// @f4 0x142431580
namespace f4m_142431580 {
struct SharedReference
{
    virtual void Release();
    virtual void AddReference();
};

struct SharedValue
{
    void* dispatch;
    void* value;
    SharedReference reference;
};

struct ValueBinding
{
    void* owner;
    void* metadata;
    SharedValue* sharedValue;
};

ValueBinding* FUN_142431580(ValueBinding* binding, SharedValue* const& source, void* owner)
{
    binding->owner = owner;
    if (source)
    {
        source->reference.AddReference();
    }
    binding->sharedValue = source;
    return binding;
}
}   // namespace f4m_142431580

// @f4 0x142431630
namespace f4m_142431630 {
struct FUN_14205c920_Obj {
    void* unk00;
};

extern "C" void FUN_14205c920_Release(void* self);

extern "C" FUN_14205c920_Obj* FUN_142431630(FUN_14205c920_Obj* out, FUN_14205c920_Obj** src)
{
    FUN_14205c920_Obj* p = *src;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*ReleaseFn)(void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    out->unk00 = *src;
    return out;
}
}   // namespace f4m_142431630

// @f4 0x142431670
namespace f4m_142431670 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    Object object;
};

struct Slot
{
    ObjectHolder* object;
};

Slot* FUN_142431670(Slot* slot, ObjectHolder* object)
{
    if (object != NULL)
        object->object.unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142431670

// @f4 0x142431d50
namespace f4m_142431d50 {
namespace Scaleform {
namespace Render {
class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float centerWeight, float innerWeight, float outerWeight);

private:
    unsigned char Center[256];
    unsigned char Inner[256];
    unsigned char Outer[256];
};

// src: PC_PDB_2019 0x142431d50
GlyphScanlineFilter::GlyphScanlineFilter(float centerWeight, float innerWeight, float outerWeight)
{
    const float normalization = 1.0f / (2.0f * innerWeight + centerWeight + 2.0f * outerWeight);
    centerWeight *= normalization;
    innerWeight *= normalization;
    outerWeight *= normalization;
    for (unsigned intensity = 0; intensity < 256; ++intensity) {
        Center[intensity] = static_cast<unsigned char>(floorf(intensity * centerWeight));
        Inner[intensity] = static_cast<unsigned char>(floorf(intensity * innerWeight));
        Outer[intensity] = static_cast<unsigned char>(floorf(intensity * outerWeight));
    }
}
}
}
}   // namespace f4m_142431d50
