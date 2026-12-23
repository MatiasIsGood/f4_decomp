// src/f4staging/f4blk_141aa0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141aa5240
namespace f4m_141aa5240 {
struct MonitorStreamNode140aa5240 {
    char pad00[0x60];
    void* rebaseTarget;
    char pad68[8];
    double time;
    char pad78[0x18];
    uint16_t kind;
};

struct MonitorStreamNodeList140aa5240 {
    MonitorStreamNode140aa5240** nodes;
    int32_t count;
};

struct MonitorRebaseTarget140aa5240 {
    char pad00[0x60];
};

void FUN_141aa5240(MonitorRebaseTarget140aa5240* obj, double hdt, double dt);

// src: PC_PDB_2019 0x141aa5240
void _rebase(MonitorStreamNodeList140aa5240* rootNodes, double hdt, double dt)
{
    int32_t index = 0;
    if (rootNodes->count > 0) {
        int64_t byteOffset = 0;
        do {
            MonitorStreamNode140aa5240* node = *((MonitorStreamNode140aa5240**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            if (node->kind != 2) {
                double value = node->time;
                if (!(value >= hdt))
                    node->time = value + dt;
            }
            MonitorRebaseTarget140aa5240* target = (MonitorRebaseTarget140aa5240*)*((MonitorStreamNode140aa5240**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            FUN_141aa5240((MonitorRebaseTarget140aa5240*)((uint8_t*)target + 0x60), hdt, dt);
            ++index;
            byteOffset += 8;
        } while (index < rootNodes->count);
    }
}
}   // namespace f4m_141aa5240

// @f4 0x141aa52e0
namespace f4m_141aa52e0 {
inline int64_t item_at(int64_t *arr, int i) { return ((int64_t *)*arr)[i]; }

bool FUN_141aa52e0(int64_t *a1,double a2,double *a3)
{
    double v1;
    char v2;
    int v4;
    double v5;

    v4 = 0;
    if (0 < (int)a1[1]) {
        do {
            if (*(short *)(item_at(a1,v4) + 0x90) != 2) {
                v1 = *(double *)(item_at(a1,v4) + 0x70);
                if (!(v1 >= a2) && (a2 < *a3 - v1)) {
                    return true;
                }
                v5 = *a3;
                if (!(v1 < *a3)) {
                    v5 = v1;
                }
                *a3 = v5;
            }
            v2 = FUN_141aa52e0((int64_t *)(item_at(a1,v4) + 0x60),a2,a3);
            if (v2 != '\0') {
                return true;
            }
            v4 = v4 + 1;
        } while (v4 < (int)a1[1]);
    }
    return false;
}
}   // namespace f4m_141aa52e0

// @f4 0x141aa53d0
namespace f4m_141aa53d0 {
struct Allocator_141aa53d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141aa53d0(Allocator_141aa53d0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141aa53d0

// @f4 0x141aa5410
namespace f4m_141aa5410 {
struct Allocator_141aa5410 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141aa5410(Allocator_141aa5410* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141aa5410

// @f4 0x141aa5450
namespace f4m_141aa5450 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct TimerCollector
{
    uint8_t unknown000[0xb0];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

TimerCollector* FUN_141aa5450(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 0xb0;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 0xb0;
    return static_cast<TimerCollector*>(memory);
}
}   // namespace f4m_141aa5450

// @f4 0x141aa5580
namespace f4m_141aa5580 {
extern void FUN_141a9e490(uint64_t);

void FUN_141aa5580(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        FUN_141a9e490((uint64_t)(argument1));
      }
      argument1 = argument1 + 0x28;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141aa5580

// @f4 0x141aa57a0
namespace f4m_141aa57a0 {
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();

        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa57a0
template <>
void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>(
    hkMonitorStreamAnalyzer::Node* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~Node();
}
}   // namespace f4m_141aa57a0

// @f4 0x141aa57f0
namespace f4m_141aa57f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkMonitorStreamAnalyzer
{
    class Node
    {
    public:
        ~Node();
        uint8_t unknown000[0xb0];
    };
}

void FUN_141aa57f0(hkMonitorStreamAnalyzer::Node* nodes, uint32_t count)
{
    for (int index = (int)(count - 1); index >= 0; --index)
        nodes[index].~Node();
}
}   // namespace f4m_141aa57f0

// @f4 0x141aa5830
namespace f4m_141aa5830 {
class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    unsigned int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141aa5830
template <>
void hkArrayUtil::destruct<hkMonitorStreamFrameInfo>(
    hkMonitorStreamFrameInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkMonitorStreamFrameInfo();
}
}   // namespace f4m_141aa5830

// @f4 0x141aa5870
namespace f4m_141aa5870 {
// src: PC_PDB_2019 0x141aa5870
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141aa5870
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class FrameInfo_141aa5870
{
public:
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo_141aa5870() {}
};

class ArrFrame_141aa5870
{
public:
	FrameInfo_141aa5870* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrFrame_141aa5870() throw()
	{
		FrameInfo_141aa5870* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~FrameInfo_141aa5870();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(FrameInfo_141aa5870));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_141aa5870
{
	ArrFrame_141aa5870 m_items;
};

template void hkArrayUtil::destruct<Elem_141aa5870>(Elem_141aa5870* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141aa5870

// @f4 0x141aa5950
namespace f4m_141aa5950 {
// src: PC_PDB_2019 0x141aa5950

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};



template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template int* hkAllocate<int>(int numberOfObjects, int alignment);
}   // namespace f4m_141aa5950

// @f4 0x141aa5980
namespace f4m_141aa5980 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141aa5980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141aa5980 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141aa5980* self, int size);

void* FUN_141aa5980(int n, const char*) {
    StackAlloc_141aa5980* s = reinterpret_cast<StackAlloc_141aa5980*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141aa5980

// @f4 0x141aa59d0
namespace f4m_141aa59d0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414aea50(uint64_t, uint64_t);

void FUN_141aa59d0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414aea50((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141aa59d0

// @f4 0x141aa5a00
namespace f4m_141aa5a00 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141aa5a00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141aa5a00 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141aa5a00* self, void* ptr, int size);

void FUN_141aa5a00(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141aa5a00* s = reinterpret_cast<StackAlloc_141aa5a00*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141aa5a00

// @f4 0x141aa5a90
namespace f4m_141aa5a90 {
// src: PDB 1.10.155

void quickSortRecursive_141aa5a90(
    const void** pArr,
    int d,
    int h,
    bool (*cmpLess)(const void*, const void*))
{
    int i, j;
    __declspec(align(16)) const void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                const void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141aa5a90(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141aa5a90
