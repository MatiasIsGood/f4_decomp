// src/f4staging/f4blk_1418c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1418cd540
namespace f4m_1418cd540 {
struct Node;
struct Binding;

// src: Havok hkFinishLoadedObjectFlag note
struct FinishFlag {
    int32_t finishing;
};

void FUN_1418bb890(Node* node, FinishFlag flag) throw();
void FUN_141872490(Binding* binding) throw();

// src: RTTI hkbGenerator
extern void* DAT_142dc2218[];
// src: RTTI hkbBlenderGenerator
extern void* DAT_142dd0378[];

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Node {
    void** vtable;
    char unknown008[0x3b];
    uint8_t type;
    char unknown044[0xc];
    Node(FinishFlag flag) { FUN_1418bb890(this, flag); }
};

// src: RTTI hkbGenerator
struct GeneratorHead : Node {
    GeneratorHead(FinishFlag flag) : Node(flag) { vtable = DAT_142dc2218; }
};

// src: reasoned name
struct Binding {
    char unknown000[0x60];
    Binding() { FUN_141872490(this); }
};

// src: RTTI hkbGenerator
struct Generator : GeneratorHead {
    Binding binding;
    Generator(FinishFlag flag) : GeneratorHead(flag) {}
};

// src: RTTI hkbBlenderGenerator
struct BlenderHead : Generator {
    BlenderHead(FinishFlag flag) : Generator(flag) { vtable = DAT_142dd0378; }
};

// src: RTTI hkbBlenderGenerator
struct BlenderGenerator : BlenderHead {
    HkArray children;
    HkArray weights;

    BlenderGenerator(FinishFlag flag);
};

BlenderGenerator::BlenderGenerator(FinishFlag flag)
    : BlenderHead(flag)
{
    if (flag.finishing)
        type = 3;
}
}   // namespace f4m_1418cd540

// @f4 0x1418cd620
namespace f4m_1418cd620 {
// src: PC_PDB_2019 0x1418cd620
// hkAlgorithm::bubbleSort<short, LessThan>  (Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)

struct hkbBlenderGeneratorChild {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    void* m_generator;
    void* m_boneWeights;
    float m_weight;
    float m_worldFromModelWeight;
};

struct LessThan {
    hkbBlenderGeneratorChild** m_children;
    bool operator()(short a, short b) const {
        return m_children[a]->m_weight < m_children[b]->m_weight;
    }
};

namespace hkAlgorithm {
template <typename T, typename L>
void bubbleSort(T* pArr, int iSize, L cmpLess)
{
    bool swapped = true;
    for (int i = 1; i < iSize && swapped; i++) {
        swapped = false;
        for (int j = 0; j < iSize - i; j++) {
            T a = pArr[j];
            T b = pArr[j + 1];
            if (cmpLess(b, a)) {
                pArr[j + 1] = a;
                swapped = true;
                pArr[j] = b;
            }
        }
    }
}
template void bubbleSort<short, LessThan>(short*, int, LessThan);
}
}   // namespace f4m_1418cd620

// @f4 0x1418cd8a0
namespace f4m_1418cd8a0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418cd8a0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418cd8a0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1418cd8a0* self, int size);

void* FUN_1418cd8a0(int n, const char*) {
    StackAlloc_1418cd8a0* s = reinterpret_cast<StackAlloc_1418cd8a0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1418cd8a0

// @f4 0x1418cd8f0
namespace f4m_1418cd8f0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418cd8f0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418cd8f0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1418cd8f0* self, int size);

void* FUN_1418cd8f0(int n, const char*) {
    StackAlloc_1418cd8f0* s = reinterpret_cast<StackAlloc_1418cd8f0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1418cd8f0

// @f4 0x1418cd940
namespace f4m_1418cd940 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418cd940)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418cd940 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418cd940* self, void* ptr, int size);

void FUN_1418cd940(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418cd940* s = reinterpret_cast<StackAlloc_1418cd940*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418cd940

// @f4 0x1418cd9b0
namespace f4m_1418cd9b0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418cd9b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418cd9b0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418cd9b0* self, void* ptr, int size);

void FUN_1418cd9b0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418cd9b0* s = reinterpret_cast<StackAlloc_1418cd9b0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418cd9b0

// @f4 0x1418cdd90
namespace f4m_1418cdd90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cdd90)

struct hkMemoryAllocator_1418cdd90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418cdd90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418cdd90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418cdd90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418cdd90<Elem_1418cdd90>;
}   // namespace f4m_1418cdd90

// @f4 0x1418cddf0
namespace f4m_1418cddf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cddf0)

struct hkMemoryAllocator_1418cddf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418cddf0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418cddf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418cddf0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418cddf0<Elem_1418cddf0>;
}   // namespace f4m_1418cddf0

// @f4 0x1418cde50
namespace f4m_1418cde50 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cde50)

struct hkMemoryAllocator_1418cde50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418cde50 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418cde50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418cde50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418cde50<Elem_1418cde50>;
}   // namespace f4m_1418cde50

// @f4 0x1418cdeb0
namespace f4m_1418cdeb0 {
// src: PC_PDB_2019 0x1418cdeb0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

namespace hkbBlenderGenerator
{
	class ChildInternalState;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418cdeb0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1418cdeb0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1418cdeb0
