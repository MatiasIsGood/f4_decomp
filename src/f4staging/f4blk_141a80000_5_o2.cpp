// src/f4staging/f4blk_141a80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141a85b90
namespace f4m_141a85b90 {
struct CmpLess
{
    void* m_pContext;
};

void FUN_141a85bb0(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void FUN_141a85b90(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        FUN_141a85bb0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141a85b90

// @f4 0x141a85cd0
namespace f4m_141a85cd0 {
extern "C" void* FUN_141506f20(void* allocator, int numBytes);

struct Deque
{
    int64_t* data;
    int n;
    int pad;
    int head;
    int tail;
};

__forceinline void Help_1(Deque*& d, int& half)
{
    (&d->head)[0] = half;
}

int64_t* FUN_141a85cd0(int64_t* self, int n)
{
    Deque* d = (Deque*)self;

    void* router = TlsGetValue(DAT_145b02960);
    int64_t result = *(int64_t*)((uint8_t*)router + 0x18);
    int alignedSize = (n * 4 + 0x7fu) & 0xffffff80;
    int64_t next = (int64_t)alignedSize + result;

    if (alignedSize > *(int*)((uint8_t*)router + 0x10) ||
        (uint64_t)next > *(uint64_t*)((uint8_t*)router + 0x20))
    {
        result = (int64_t)FUN_141506f20(router, alignedSize);
    }
    else
    {
        *(uint64_t*)((uint8_t*)router + 0x18) = (uint64_t)next;
    }

    auto* fieldPtr2 = &d->data;
    (fieldPtr2)[0] = (int64_t*)(result);
    auto* fieldPtr1 = &d->n;
    (fieldPtr1)[0] = n;

    int half = (&d->n)[0] / 2 + 1;
    Help_1(d, half);
    (&d->tail)[0] = half;

    return (int64_t*)d;
}
}   // namespace f4m_141a85cd0

// @f4 0x141a85d50
namespace f4m_141a85d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* p = m_cur;
        void* nextPtr = static_cast<char*>(p) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline T* hkAllocateStack(int n, const char* what) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkVector2f { public: float x, y; };
template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
    T* m_storage;     // 00
    int m_capacity;   // 08
};

// src: PC_PDB_2019 0x141a85d50
template <>
hkLocalBuffer<hkVector2f>::hkLocalBuffer(int capacity, const char* what) : m_storage(hkAllocateStack<hkVector2f>(capacity, what)), m_capacity(capacity) {}
}   // namespace f4m_141a85d50

// @f4 0x141a85dd0
namespace f4m_141a85dd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141a85dd0 {
    char bytes[0x4];
};

struct Buffer_141a85dd0 {
    Element_141a85dd0* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141a85dd0 (hkVector2Util::`anonymous namespace'::Deque<int>::~Deque<int>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void FUN_141a85dd0(Buffer_141a85dd0* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141a85dd0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141a85dd0

// @f4 0x141a85e40
namespace f4m_141a85e40 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141a85e40
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141a85e40
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141a85e40>;
}   // namespace f4m_141a85e40

// @f4 0x141a85f30
namespace f4m_141a85f30 {
// src: placeholder name FUN_141a85f30 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141a85f30 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141a85f30(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141a85f30::FUN_141a85f30(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141a85f30
