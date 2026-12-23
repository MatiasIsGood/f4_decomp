// src/f4staging/f4blk_141aa0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aa9030
namespace f4m_141aa9030 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141aa9030 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141aa9030 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9030
template <>
void hkArray<Elem_141aa9030, Alloc_141aa9030>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa9030::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa9030)));
    }
    m_size = n;
}
}   // namespace f4m_141aa9030

// @f4 0x141aa9090
namespace f4m_141aa9090 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141aa9090 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141aa9090 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9090
template <>
void hkArray<Elem_141aa9090, Alloc_141aa9090>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa9090::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa9090)));
    }
    m_size = n;
}
}   // namespace f4m_141aa9090

// @f4 0x141aa9190
namespace f4m_141aa9190 {
void FUN_1414b01b0(void* object);

void FUN_141aa9190(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141aa9190

// @f4 0x141aa91b0
namespace f4m_141aa91b0 {
void FUN_1414b01c0();

void FUN_141aa91b0(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141aa91b0

// @f4 0x141aa91c0
namespace f4m_141aa91c0 {
extern uint8_t DAT_142e06408;

void FUN_141aa91c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e06408;
    }
}
}   // namespace f4m_141aa91c0

// @f4 0x141aa91e0
namespace f4m_141aa91e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141aa91e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141aa91e0

// @f4 0x141aa91f0
namespace f4m_141aa91f0 {
extern unsigned char DAT_142e06408[];

void* FUN_141aa91f0()
{
    return DAT_142e06408;
}
}   // namespace f4m_141aa91f0

// @f4 0x141aa9200
namespace f4m_141aa9200 {
extern void FUN_1414b01b0(void* obj);

void FUN_141aa9200(void* obj) {
    if (obj) {
        FUN_1414b01b0(obj);
    }
}
}   // namespace f4m_141aa9200

// @f4 0x141aa9220
namespace f4m_141aa9220 {
void FUN_1414b01c0();

void FUN_141aa9220(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141aa9220

// @f4 0x141aa9230
namespace f4m_141aa9230 {
void FUN_141a9e460(void* object);

void FUN_141aa9230(void* object)
{
    if (object != 0)
        FUN_141a9e460(object);
}
}   // namespace f4m_141aa9230

// @f4 0x141aa9250
namespace f4m_141aa9250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141aa9250(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
}
}   // namespace f4m_141aa9250

// @f4 0x141aa9260
namespace f4m_141aa9260 {
void FUN_141a9e420(void* object);

void FUN_141aa9260(void* object)
{
    if (object != 0)
        FUN_141a9e420(object);
}
}   // namespace f4m_141aa9260

// @f4 0x141aa9280
namespace f4m_141aa9280 {
void FUN_141a90600();

void FUN_141aa9280(void)
{
    FUN_141a90600();
    return;
}
}   // namespace f4m_141aa9280

// @f4 0x141aa9290
namespace f4m_141aa9290 {
// src: PC_PDB_2019 0x141aa9290
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	class ColorPair
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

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

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~ColorPair();
}

template void hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141aa9290

// @f4 0x141aa9300
namespace f4m_141aa9300 {
void FUN_1414b01b0(void*);

void* FUN_141aa9300(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141aa9300

// @f4 0x141aa9330
namespace f4m_141aa9330 {
void FUN_1414b01b0(void*);

void* FUN_141aa9330(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141aa9330

// @f4 0x141aa94c0
namespace f4m_141aa94c0 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141aa94c0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa94c0

// @f4 0x141aa9500
namespace f4m_141aa9500 {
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

void FUN_141aa9500(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aa9500

// @f4 0x141aa9550
namespace f4m_141aa9550 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141aa9550(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa9550

// @f4 0x141aa9590
namespace f4m_141aa9590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa9590(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141aa9590

// @f4 0x141aa95e0
namespace f4m_141aa95e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141aa93e0(void* self);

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

hkObj* target_141aa95e0(hkObj* self, uint32_t flags) {
    FUN_141aa93e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aa95e0

// @f4 0x141aa9640
namespace f4m_141aa9640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a90600(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa9640(void* self, uint32_t flags) {
    FUN_141a90600(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141aa9640

// @f4 0x141aa9690
namespace f4m_141aa9690 {
// src: PC_PDB_2019 0x141aa9690
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	struct ColorPair
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void FUN_141d87e90(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamColorTable::ColorPair>;
}   // namespace f4m_141aa9690

// @f4 0x141aa9720
namespace f4m_141aa9720 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa9720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamColorTable
{
    struct ColorPair
    {
        hkStringPtr m_colorName;
        uint32_t    m_color;
    };
}

template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear();
}   // namespace f4m_141aa9720

// @f4 0x141aa98c0
namespace f4m_141aa98c0 {
// src: PC_PDB_2019 0x141aa98c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e065d8[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplayCone
{
public:
    hkDisplayCone();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_startPos;   // 70 hkVector4f
    struct { __m128 unk00; } m_coneAxis;   // 80 hkVector4f
    int m_numSegments;   // 90
    float m_coneAngle;   // 94
    float m_coneHeight;   // 98
};

hkDisplayCone::hkDisplayCone()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x4;
    unk10 = 0;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_startPos.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e065d8;
    m_numSegments = 0;
    m_coneAngle = 0.0f;
    m_coneHeight = 0.0f;
    m_coneAxis.unk00 = _mm_setzero_ps();
}
}   // namespace f4m_141aa98c0

// @f4 0x141aa9940
namespace f4m_141aa9940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 components;
};

struct hkDisplayCone
{
    uint8_t unknown000[0x70];
    hkVector4f unknown070;
    hkVector4f unknown080;
    int32_t unknown090;
    float unknown094;
    float unknown098;
};

void FUN_141aa9940(hkDisplayCone* object, float first, float second, int value,
                   const hkVector4f& firstVector, const hkVector4f& secondVector)
{
    object->unknown094 = first;
    object->unknown070.components = secondVector.components;
    object->unknown080.components = firstVector.components;
    object->unknown098 = second;
    object->unknown090 = value;
}
}   // namespace f4m_141aa9940

// @f4 0x141aa9980
namespace f4m_141aa9980 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x58];
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void buildGeometry();
};

void hkDisplayCone::buildGeometry() {
    m_geometry = new hkGeometry();
    generateConeVertices(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_position);
    m_geometry->m_triangles.setSize(m_numSegments);

    int i = 0;
    for (; i < m_numSegments - 1; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = m_numSegments;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }

    hkGeometry::Triangle& last = m_geometry->m_triangles[i];
    last.m_a = m_numSegments;
    last.m_b = 0;
    last.m_c = i;
    last.m_material = -1;
}
}   // namespace f4m_141aa9980

// @f4 0x141aa9c80
namespace f4m_141aa9c80 {
// src: PC_PDB_2019 0x141aa9c80
// hkDisplayCone::getPosition
// Returns the start position of the display cone as a four-float vector.

class hkVector4f
{
public:
    __m128 m_quad;   // 0x00
};

class hkDisplayCone
{
public:
    hkVector4f getPosition();

private:
    // The hkDisplayGeometry part of the object precedes the cone fields; this accessor
    // reads only the start position.
    unsigned char m_inheritedState[0x70];
    hkVector4f m_startPos;   // 0x70
};

hkVector4f hkDisplayCone::getPosition()
{
    return m_startPos;
}
}   // namespace f4m_141aa9c80

// @f4 0x141aa9ca0
namespace f4m_141aa9ca0 {
// src: PC_PDB_2019 0x141aa9ca0
//
// hkDisplayCone::getAxis: hands back the cone's axis vector. The display
// geometry the cone is built on is not modelled here, so the vector is read at
// the offset the layout gives it.

class hkVector4f
{
public:
	__m128 m_quad;   // +0
};

class hkDisplayCone
{
public:
	hkVector4f getAxis();
};

hkVector4f hkDisplayCone::getAxis()
{
	return *(const hkVector4f*)((char*)this + 0x80);
}
}   // namespace f4m_141aa9ca0

// @f4 0x141aa9cc0
namespace f4m_141aa9cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    float m98; // +0x98
};


float FUN_141aa9cc0(Object* apArg1)
{
    return apArg1->m98;
}
}   // namespace f4m_141aa9cc0

// @f4 0x141aa9cd0
namespace f4m_141aa9cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x94];
    float m94; // +0x94
};


float FUN_141aa9cd0(Object* apArg1)
{
    return apArg1->m94;
}
}   // namespace f4m_141aa9cd0

// @f4 0x141aa9ce0
namespace f4m_141aa9ce0 {
struct Record_141aa9ce0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    int value;
};
int FUN_141aa9ce0(const Record_141aa9ce0* record)
{
    return record->value;
}
}   // namespace f4m_141aa9ce0

// @f4 0x141aa9ef0
namespace f4m_141aa9ef0 {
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

void FUN_141aa9ef0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aa9ef0

// @f4 0x141aa9f40
namespace f4m_141aa9f40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_141aa9f40(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aa9f40
