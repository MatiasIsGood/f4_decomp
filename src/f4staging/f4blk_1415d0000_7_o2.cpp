// src/f4staging/f4blk_1415d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1415d7040
namespace f4m_1415d7040 {
namespace hkcdTreeQueriesStacks { template <int N, class T> struct Dynamic; }

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <int N, class T> friend struct hkcdTreeQueriesStacks::Dynamic;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    struct Tree
    {
        struct Slot
        {
            char data[0x30];
        };
    };
}

extern uint32_t DAT_145b02960;
extern hkMemoryAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

template <typename T>
class hkLocalArray
{
public:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

namespace hkcdTreeQueriesStacks
{
    template <int N, class T>
    struct Dynamic
    {
        ~Dynamic();

        hkLocalArray<T> m_stack;    // 0x00
    };

    // src: PC_PDB_2019 0x1415d7040
    template <>
    Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>::~Dynamic()
    {
        typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot Slot;
        Slot* local = m_stack.m_localMemory;
        if (local == m_stack.m_data)
            m_stack.m_size = 0;
        int bytes = (m_stack.m_initialCapacity * (int)sizeof(Slot) + 127) & 0xffffff80;
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int aligned = (bytes + 15) & 0xfffffff0;
        if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
            allocator->slowBlockFree(local, aligned);
        else
            allocator->current = (char*)local;
        int flags = m_stack.m_capacityAndFlags;
        m_stack.m_size = 0;
        if (flags >= 0)
        {
            hkMemoryAllocator& container = DAT_14382a4d0;
            container.bufFree(m_stack.m_data, (flags & 0x3fffffff) * (int)sizeof(Slot));
        }
        m_stack.m_data = 0;
        m_stack.m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_1415d7040

// @f4 0x1415d7100
namespace f4m_1415d7100 {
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
void FUN_1415d7100(ValueBuffer* buffer)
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
}   // namespace f4m_1415d7100

// @f4 0x1415d7160
namespace f4m_1415d7160 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 DAT_14382a4d0;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d7160(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d7160

// @f4 0x1415d71c0
namespace f4m_1415d71c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d71c0)

struct hkMemoryAllocator_1415d71c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d71c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d71c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d71c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d71c0<Elem_1415d71c0>;
}   // namespace f4m_1415d71c0

// @f4 0x1415d7220
namespace f4m_1415d7220 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 DAT_14382a4d0;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d7220(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d7220

// @f4 0x1415d7280
namespace f4m_1415d7280 {
// src: PC_PDB_2019 0x1415d7280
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

// src: PC_PDB_2019 0x1415d7280
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1415d7280
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<short, hkContainerTempAllocator>::~hkArray();
}   // namespace f4m_1415d7280

// @f4 0x1415d72e0
namespace f4m_1415d72e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d72e0)

struct hkMemoryAllocator_1415d72e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d72e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415d72e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d72e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d72e0<Elem_1415d72e0>;
}   // namespace f4m_1415d72e0

// @f4 0x1415d7340
namespace f4m_1415d7340 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7340)

struct hkMemoryAllocator_1415d7340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7340 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415d7340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7340*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7340<Elem_1415d7340>;
}   // namespace f4m_1415d7340

// @f4 0x1415d73a0
namespace f4m_1415d73a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d73a0)

struct hkMemoryAllocator_1415d73a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d73a0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_1415d73a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d73a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d73a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d73a0<Elem_1415d73a0>;
}   // namespace f4m_1415d73a0

// @f4 0x1415d7400
namespace f4m_1415d7400 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7400)

struct hkMemoryAllocator_1415d7400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7400 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415d7400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7400*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7400<Elem_1415d7400>;
}   // namespace f4m_1415d7400

// @f4 0x1415d7460
namespace f4m_1415d7460 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7460)

struct hkMemoryAllocator_1415d7460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7460 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d7460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7460*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7460<Elem_1415d7460>;
}   // namespace f4m_1415d7460

// @f4 0x1415d74c0
namespace f4m_1415d74c0 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 DAT_14382a4d0;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d74c0(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d74c0

// @f4 0x1415d7520
namespace f4m_1415d7520 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7520)

struct hkMemoryAllocator_1415d7520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7520 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415d7520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7520() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7520*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7520<Elem_1415d7520>;
}   // namespace f4m_1415d7520

// @f4 0x1415d7580
namespace f4m_1415d7580 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7580)

struct hkMemoryAllocator_1415d7580 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7580 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415d7580 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7580*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7580<Elem_1415d7580>;
}   // namespace f4m_1415d7580

// @f4 0x1415d75e0
namespace f4m_1415d75e0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d75e0)

struct hkMemoryAllocator_1415d75e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d75e0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415d75e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d75e0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d75e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d75e0<Elem_1415d75e0>;
}   // namespace f4m_1415d75e0

// @f4 0x1415d7640
namespace f4m_1415d7640 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 DAT_14382a4d0;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void FUN_1415d7640(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d7640

// @f4 0x1415d76a0
namespace f4m_1415d76a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d76a0)

struct hkMemoryAllocator_1415d76a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d76a0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415d76a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d76a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d76a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d76a0<Elem_1415d76a0>;
}   // namespace f4m_1415d76a0

// @f4 0x1415d7700
namespace f4m_1415d7700 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7700)

struct hkMemoryAllocator_1415d7700 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7700 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d7700 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7700*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7700<Elem_1415d7700>;
}   // namespace f4m_1415d7700

// @f4 0x1415d7760
namespace f4m_1415d7760 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7760)

struct hkMemoryAllocator_1415d7760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7760 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415d7760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7760() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7760*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7760<Elem_1415d7760>;
}   // namespace f4m_1415d7760

// @f4 0x1415d77c0
namespace f4m_1415d77c0 {
// src: PC_PDB_2019 0x1415d77c0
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

struct Elem_1415d77c0
{
	char m_pad[2096];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415d77c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_1415d77c0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1415d77c0

// @f4 0x1415d7830
namespace f4m_1415d7830 {
// src: PC_PDB_2019 0x1415d7830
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

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Inner_1415d7830
{
	char m_pad[4];
};

namespace hkcdStaticMeshTreeBase
{
	struct Section
	{
	public:
		hkArrayIn<Inner_1415d7830, hkContainerHeapAllocator> m_items;
		char m_pad[80];

		~Section() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415d7830
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1415d7830

// @f4 0x1415d78f0
namespace f4m_1415d78f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d78f0)

struct hkMemoryAllocator_1415d78f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d78f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415d78f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d78f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d78f0<Elem_1415d78f0>;
}   // namespace f4m_1415d78f0

// @f4 0x1415d7950
namespace f4m_1415d7950 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7950)

struct hkMemoryAllocator_1415d7950 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7950 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415d7950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7950() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7950*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7950<Elem_1415d7950>;
}   // namespace f4m_1415d7950

// @f4 0x1415d79b0
namespace f4m_1415d79b0 {
class Object_1415d79b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 DAT_14382a4d0;

struct RecordBuffer_1415d79b0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415d79b0(RecordBuffer_1415d79b0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Object_1415d79b0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d79b0

// @f4 0x1415d7a10
namespace f4m_1415d7a10 {
class Object_1415d79b0;

// The heap every array's block comes from: an object with a virtual free entry.
class Object_1415d7a10 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1415d7a10 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1415d7a10(PointerArray_1415d7a10* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1415d7a10* allocator = reinterpret_cast<Object_1415d7a10*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d7a10

// @f4 0x1415d7a70
namespace f4m_1415d7a70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpCompressedMeshShapeTreeDataRun { uint8_t m_value[4]; };

// src: PC_PDB_2019 0x1415d7a70
template <>
hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1415d7a70

// @f4 0x1415d7ad0
namespace f4m_1415d7ad0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x1415d7ad0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1415d7ad0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_1415d7ad0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_1415d7ad0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7ad0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_1415d7ad0 {
    InnerArr_1415d7ad0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7ad0();
};

hkArray_1415d7ad0::~hkArray_1415d7ad0() {
    InnerArr_1415d7ad0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_1415d7ad0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_1415d7ad0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_1415d7ad0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415d7ad0

// @f4 0x1415d7b90
namespace f4m_1415d7b90 {
// src: PC_PDB_2019 0x1415d7b90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	~hkMapBase();

	char m_pad[16];
};

template <typename K, typename V, typename OPS>
class hkPointerMap : public hkMapBase<K, V, OPS>
{
public:
	~hkPointerMap()
	{
		this->clearAndDeallocate(DAT_14382a4d0);
	}
};

template <typename T, typename A>
class hkArrayOut_1415d7b90
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1415d7b90();
};

// src: PC_PDB_2019 0x1415d7b90
template <typename T, typename A>
hkArrayOut_1415d7b90<T, A>::~hkArrayOut_1415d7b90()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_1415d7b90<hkPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >, hkContainerHeapAllocator>::~hkArrayOut_1415d7b90();
}   // namespace f4m_1415d7b90

// @f4 0x1415d7da0
namespace f4m_1415d7da0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7da0)

struct hkMemoryAllocator_1415d7da0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7da0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d7da0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7da0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7da0<Elem_1415d7da0>;
}   // namespace f4m_1415d7da0

// @f4 0x1415d7e00
namespace f4m_1415d7e00 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7e00)

struct hkMemoryAllocator_1415d7e00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415d7e00 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415d7e00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415d7e00() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7e00*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7e00<Elem_1415d7e00>;
}   // namespace f4m_1415d7e00

// @f4 0x1415d7e60
namespace f4m_1415d7e60 {
// src: PC_PDB_2019 0x1415d7e60
class Allocator_1415d7e60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};
struct Item_1415d7e60 { void* data; uint32_t size; uint32_t capacity; };
struct Object_1415d7e60 { Item_1415d7e60* data; uint32_t size; uint32_t capacity; Item_1415d7e60 embedded[64]; };
extern uint8_t DAT_14382a4d0[];
static inline Allocator_1415d7e60* GlobalAllocator_1415d7e60()
{ return reinterpret_cast<Allocator_1415d7e60*>(DAT_14382a4d0); }
void FUN_1415d7e60(Object_1415d7e60* object)
{
    int i = 63;
    uint32_t* cap = &object->embedded[64].capacity;
    for (; i >= 0; --i) {
        cap -= 4;
        uint32_t c = *cap;
        *(uint32_t*)((char*)cap - 4) = 0;
        if ((int)c >= 0)
            GlobalAllocator_1415d7e60()->Free(*(void**)((char*)cap - 12), (c & 0x3fffffff) * 12);
        *(void**)((char*)cap - 12) = 0;
        *cap = 0x80000000u;
    }
    Item_1415d7e60* items = object->data;
    for (int index = (int)object->size - 1; index >= 0; --index) {
        Item_1415d7e60& current = items[index];
        uint32_t cap = current.capacity;
        current.size = 0;
        if ((int)cap >= 0)
            GlobalAllocator_1415d7e60()->Free(current.data, (cap & 0x3fffffff) * 12);
        current.data = 0;
        current.capacity = 0x80000000u;
    }
    uint32_t cc = object->capacity;
    object->size = 0;
    if ((int)cc >= 0)
        GlobalAllocator_1415d7e60()->Free(object->data, (cc & 0x3fffffff) * 16);
    object->data = 0;
    object->capacity = 0x80000000u;
}
}   // namespace f4m_1415d7e60
