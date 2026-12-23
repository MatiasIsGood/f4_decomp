// src/f4staging/f4blk_142840000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14284b650
namespace f4m_14284b650 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

template<class T>
struct NiPointer {
    T* pointer;
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            object->IncRefCount();
        pointer = object;
    }
    ~NiPointer() {
        T* object = pointer;
        if (object)
            object->DecRefCount();
    }
};

class BSFlattenedBoneRef {
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
    BSFlattenedBoneRef(const BSFlattenedBoneRef& other)
        : spBaseObj(other.spBaseObj), iBone(other.iBone)
    {
        if (spBaseObj.pointer)
            spBaseObj.pointer->IncRefCount();
    }
};

class BSParticleShaderGeometryEmitter {
public:
    struct BonePair {
        BSFlattenedBoneRef first, second;
        BonePair(const BSFlattenedBoneRef& a, const BSFlattenedBoneRef& b)
            : first(a), second(b) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

typedef BSParticleShaderGeometryEmitter::BonePair BonePair;
template<>
template<>
// src: PC_PDB_2019 0x14284b650
void BSTArray<BonePair, BSTArrayHeapAllocator>::ConstructItems<BSFlattenedBoneRef, BSFlattenedBoneRef>(
    unsigned aiStartIndex, unsigned aiCount, BSFlattenedBoneRef aP0, BSFlattenedBoneRef aP1)
{
    BonePair* next = static_cast<BonePair*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BonePair(aP0, aP1);
}
}   // namespace f4m_14284b650

// @f4 0x14284bd60
namespace f4m_14284bd60 {
struct ArrayAllocatorStorage
{
	void FUN_141b10fd0();  // construct

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
};

struct ArraySizeStorage
{
	void FUN_141b10d00();  // construct

	uint32_t size;   // 00
	uint32_t pad04;  // 04
};

struct ListEntry
{
	ListEntry() : owner(0)
	{
		items.FUN_141b10fd0();
		itemCount.FUN_141b10d00();
	}

	void*                 owner;      // 00
	ArrayAllocatorStorage items;      // 08
	ArraySizeStorage      itemCount;  // 18
};

struct EntryArray
{
	void FUN_14284bd60(uint32_t a_start, uint32_t a_count);

	ListEntry* data;  // 00
};

void EntryArray::FUN_14284bd60(uint32_t a_start, uint32_t a_count)
{
	ListEntry* entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i, ++entry)
		new (entry) ListEntry();
}
}   // namespace f4m_14284bd60
