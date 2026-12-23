// src/f4staging/f4blk_140680000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1406833e0
namespace f4m_1406833e0 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;


// Sets the thread's memory context for a scope.
struct Unknown1406833e0ContextScope {
    Unknown1406833e0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1406833e0ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// NiRefObject, BSFaceGenMorphDataHead, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > and
// BSTArrayBase::IAllocatorFunctor vtables.  src: f4decomp_symbols.json
extern const void* DAT_142c4cc38[];
extern const void* DAT_142ceafc8[];
extern const void* DAT_142cbbb98[];
extern const void* DAT_142c496c8[];

// NiRefObject::ms_uiObjects, the count of live reference-counted objects.
extern long DAT_145c08e70;

// The block of a BSTSmallArray: up to 4 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<4>)
class Unknown1406833e0Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> >, its vtable set by hand.
struct Unknown1406833e0Functor {
    const void* const* vtable;
    Unknown1406833e0Allocator* allocator;
};

// BSTArrayBase constructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();

// A BSTSmallArray of bytes.  src: PC_PDB_2019 (BSTSmallArray<unsigned char,4>)
class Unknown1406833e0Array {
public:
    void Init()
    {
        allocator.capacity = 0x80000000;
        FUN_141b10d00(&base);
    }

    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    uint8_t* GetData() { return static_cast<uint8_t*>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    uint32_t Add(uint8_t item)
    {
        Unknown1406833e0Functor functor;
        functor.vtable = DAT_142cbbb98;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(uint8_t));
        functor.vtable = DAT_142c496c8;
        uint8_t* data = GetData();
        if (data + index) {
            data[index] = item;
        }
        return index;
    }

    Unknown1406833e0Allocator allocator;
    BSTArrayBase base;
};

// The pooled string handle.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A counted array of the tri file.  src: PC_PDB_2019 CSArray
struct Unknown1406833e0CSArray {
    void* unk00;
    void* unk08;
    uint32_t uiSize;
};

// A morph of a tri file.  src: PC_PDB_2019 FffTriMorphS / FffTriDiffMorphS
struct FffTriDiffMorphS {
    BSFixedString label;
    uint8_t cType;
    Unknown1406833e0CSArray vtxDelta;
    float fScale;
    uint32_t uiVertCount;
    uint32_t uiDestVertCount;
    uint32_t uiRunCount;
};

// Reads compacted data while it is held.  src: f4decomp_symbols.json (CompactingStore::Accessor)
namespace CompactingStore {
class Accessor {
public:
    Accessor();
    ~Accessor();

    void* unk00;
    void* unk08;
};
}


// The data of a tri file.  src: PC_PDB_2019 FffTriFileDataS
struct FffTriFileDataS {
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& accessor, uint32_t index) const;

    Unknown1406833e0CSArray diffMorphList;
};

// The name of a known morph and how it blends.  src: PC_PDB_2019 BSFaceGenMorphData::BS_MORPH_DATA
struct Unknown1406833e0MorphData {
    BSFixedString pName;
    bool bBlendIn;
};

// BSFaceGenMorphData::Morphs, the 54 known morphs.
extern Unknown1406833e0MorphData DAT_145a00f00[54];

class WrinkleWeightData;

// The morphs of a head: for each known morph the tri file's morph that drives it, and the other morphs.
// src: PC_PDB_2019 BSFaceGenMorphDataHead
class BSFaceGenMorphDataHead {
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS& arFaceGenTri);

    const void* const* vtable;
    uint32_t refCount;
    const FffTriFileDataS* rTri;
    uint8_t MorphMapping[108];
    WrinkleWeightData** pWrinkleWeightData;
    Unknown1406833e0Array DynamicMorphA;
};

// Maps every morph of the tri file to the known morph of the same name; the unknown ones that move vertices are kept
// as dynamic morphs.
// src: PC_PDB_2019 0x1406833e0
BSFaceGenMorphDataHead::BSFaceGenMorphDataHead(const FffTriFileDataS& arFaceGenTri)
{
    uint32_t mapped = 0;
    vtable = DAT_142c4cc38;
    refCount = mapped;
    _InterlockedIncrement(&DAT_145c08e70);
    rTri = &arFaceGenTri;
    pWrinkleWeightData = nullptr;
    vtable = DAT_142ceafc8;
    DynamicMorphA.Init();
    Unknown1406833e0ContextScope context(0x50);
    memset(MorphMapping, 0xff, sizeof(MorphMapping));
    uint32_t count = arFaceGenTri.diffMorphList.uiSize;
    if (count > 0xb0) {
        count = 0xb0;
    }
    for (uint32_t i = 0; i < count; ++i) {
        CompactingStore::Accessor accessor;

        const FffTriDiffMorphS* morph = arFaceGenTri.GetDiffMorph(accessor, i);
        uint32_t vertCount = morph->uiVertCount;
        uint8_t index = 0xff;
        for (uint8_t j = 0; j < 54 && index == 0xff; ++j) {
            if (DAT_145a00f00[j].pName == morph->label) {
                index = j;
            }
        }
        if (index != 0xff) {
            MorphMapping[mapped++] = index;
            MorphMapping[mapped++] = static_cast<uint8_t>(i);
        } else if (vertCount) {
            DynamicMorphA.Add(static_cast<uint8_t>(i));
        }

    }
}
}   // namespace f4m_1406833e0
