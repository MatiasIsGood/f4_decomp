// src/f4staging/f4blk_140240000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x140242040
namespace f4m_140242040 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142c667c8[];

void FUN_141b0f450(char* buffer, unsigned int* fence);
void* FUN_141b0efd0(void* heap, int size, int align, int flags);
void* FUN_140224e50(void* map, void* ppFunc);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    void* arRefr;
    void* self;
    void* presult;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

void* FUN_140242040(void* self, void* arRefr)
{
    void* presult = 0;
    Capture capture;
    capture.arRefr = arRefr;
    capture.self = self;
    capture.presult = &presult;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    ((void**)impl)[0] = (void*)DAT_142c667c8;
    impl->capture = capture;

    FuncClass fn;
    fn.impl = (FuncVt*)impl;
    FuncClass* pfn = &fn;
    FUN_140224e50((uint8_t*)self + 8, &pfn);

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return presult;
}
}   // namespace f4m_140242040

// @f4 0x140242110
namespace f4m_140242110 {
uint64_t FUN_140224fd0(uint64_t, uint64_t);

void FUN_140242110(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    FUN_140224fd0((value1 + 8), reinterpret_cast<uintptr_t>(&outputValue2));
    return;
}
}   // namespace f4m_140242110

// @f4 0x140242140
namespace f4m_140242140 {
void FUN_140224e50(void* self, void** value);

void FUN_140242140(void* self, void* value)
{
    void* saved = value;
    FUN_140224e50((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140242140

// @f4 0x140242220
namespace f4m_140242220 {
struct Form_140242220;

struct IdArray_140242220
{
	uint32_t* data;         // 0x00
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;          // 0x10
	uint32_t* begin() { return size == 0 ? 0 : data; }
	uint32_t* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_140242220
{
	char pad00[0x50];
	IdArray_140242220 ids;      // 0x50
	void FUN_140242220(void* ctx);
};

Form_140242220* FUN_140152c90(uint32_t id);
void FUN_1400674e0(void* ctx, Form_140242220** a, Form_140242220** b);

void Owner_140242220::FUN_140242220(void* ctx)
{
	uint32_t* it = ids.begin();
	uint32_t* last = ids.end();
	for (; it != last; ++it)
	{
		Form_140242220* form = FUN_140152c90(*it);
		if (form)
			FUN_1400674e0(ctx, &form, &form);
	}
}
}   // namespace f4m_140242220

// @f4 0x140242290
namespace f4m_140242290 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int aData, unsigned int aInitial);
}

extern "C" {
void FUN_1402254e0(const void* apTable, const void* apFunctor);
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

namespace PowerUtils {

struct GridConnection {
    uint32_t Node;
    uint32_t Connection;
};

class GridConnectionSet {
public:
    uint64_t Pad00;
    uint64_t Table;
};

struct AdjacencyEntry {
    uint32_t Key;
    uint32_t Pad04;
    const GridConnectionSet* Value;
    const AdjacencyEntry* Next;
};

struct PadBase {
    uint64_t Pad00;
};

template <class TKey, class TValue>
class BSTScatterTableBase {
public:
    bool GetAt(TKey aKey, TValue& arValue) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey, 0);
        const AdjacencyEntry* pEntries = m_entries;
        const AdjacencyEntry* pFound = NULL;
        if (pEntries) {
            const AdjacencyEntry* pEntry = &pEntries[crc & (m_size - 1)];
            if (pEntry && pEntry->Next != NULL) {
                do {
                    if (pEntry->Key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->Next;
                } while (pEntry && pEntry != m_sentinel);
            }
        }
        bool bFound = (pFound != NULL);
        if (bFound) {
            arValue = pFound->Value;
        }
        return bFound;
    }

    uint32_t Pad00;
    uint32_t m_size;
    uint32_t m_freeCount;
    uint32_t m_freeOffset;
    const AdjacencyEntry* m_sentinel;
    uint64_t Pad18;
    const AdjacencyEntry* m_entries;
};

class AdjacencyHashMap : public PadBase, public BSTScatterTableBase<unsigned int, const GridConnectionSet*> {
public:

};

class PowerGrid {
public:
    bool GatherDirectlyConnected(
        unsigned int aNode,
        BSScrapArray<PowerUtils::GridConnection>& arAdjacentAndConnectionA) const;

    AdjacencyHashMap AdjacencyMap;
};

}  // namespace PowerUtils

// src: PC_PDB_2019 0x140242290
bool PowerUtils::PowerGrid::GatherDirectlyConnected(
    unsigned int aNode,
    BSScrapArray<PowerUtils::GridConnection>& arAdjacentAndConnectionA) const {
    bool bFound = false;
    const GridConnectionSet* pSet = NULL;
    if (AdjacencyMap.GetAt(aNode, pSet) && pSet) {
        struct LambdaCapture {
            BSScrapArray<GridConnection>* pArray;
        };
        struct SetForEachConstShimFunctor {
            const LambdaCapture* pFunctor;
        };
        LambdaCapture capture = { &arAdjacentAndConnectionA };
        SetForEachConstShimFunctor shim = { &capture };
        FUN_1402254e0(&pSet->Table, &shim);
        bFound = true;
    }
    return bFound && (arAdjacentAndConnectionA.size != 0);
}
}   // namespace f4m_140242290
