// src/f4staging/f4blk_141a90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a91020
namespace f4m_141a91020 {
class hkOArchive {
public:
    hkUint8 m_pad[0x20];
    void write8u(hkUint8 u);
    int writeRaw(const void* buf, int nbytes);
};

extern "C" void FUN_1417c5aa0(hkOArchive* ar, float f);
extern "C" void FUN_1417c59e0(hkOArchive* ar, int v);

struct hkGeometry {};

class hkDisplayGeometry : public hkReferencedObject {
public:
    hkGeometry* m_geometry;   // +0x10
    hkUint8 m_pad0[8];
    hkTransformf m_transform; // +0x20
    int m_type;               // +0x60
    hkUint8 m_pad1[0x0c];
};

class hkDisplaySphere : public hkDisplayGeometry {
public:
    hkVector4f m_sphere;      // +0x70
    int m_xRes;               // +0x80
};

class hkDisplayCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_radius;           // +0x90
    int m_numSides;           // +0x94
    int m_numHeightSegments;  // +0x98
};

class hkDisplayTaperedCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_bottomRadius;     // +0x90
    float m_topRadius;        // +0x94
    int m_numSides;           // +0x98
    int m_numHeightSegments;  // +0x9c
};

class hkDisplayBox : public hkDisplayGeometry {
public:
    hkVector4f m_halfExtents; // +0x70
};

class hkDisplayAABB : public hkDisplayGeometry {
public:
    const hkVector4f& getMinExtent();
    const hkVector4f& getMaxExtent();
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f getPosition();
    hkVector4f getAxis();
    int getNumSegments();
};

extern "C" float FUN_141aa9cd0(hkDisplayCone* c);
extern "C" float FUN_141aa9cc0(hkDisplayCone* c);

class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    hkVector4f getNormal();
    float getThetaMax();
    int getNumSegments();
};

extern "C" hkVector4f* FUN_141aaa3d0(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" hkVector4f* FUN_141aaa3f0(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" float FUN_141aaa430(hkDisplaySemiCircle* sc);
extern "C" float FUN_141aaa410(hkDisplaySemiCircle* sc);

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkVector4f& getCenter();
};

extern "C" const hkVector4f* FUN_141aaaa60(hkDisplayPlane* p);
extern "C" const hkVector4f* FUN_141aaaa80(hkDisplayPlane* p);
extern "C" const float* FUN_141aaaa90(hkDisplayPlane* p);

class hkDisplayMesh : public hkDisplayGeometry {
public:
    int getSeriaizedMeshDataSize() const;
    const char* getSeriaizedMeshData() const;
    void freeSerializedMeshData();
};

class hkDisplayWireframe : public hkDisplayGeometry {
public:
    hkArray<hkVector4f> m_lines; // +0x70
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(const hkTransformf& t);
    void writeGeometry(const hkGeometry& g);
    void writeQuadVector4(const hkVector4f& v);
    void writeVectorArray(const hkArrayBase<hkVector4f>& a);

    void writeDisplayGeometry(hkDisplayGeometry* dg);
};

void hkDisplaySerializeOStream::writeDisplayGeometry(hkDisplayGeometry* dg) {
    int type = dg->m_type;
    write8u((hkUint8)type);
    hkVector4f tmp1, tmp3;
    switch (type) {
    case 6:
        writeTransform(dg->m_transform);
        writeGeometry(*dg->m_geometry);
        break;
    case 1: {
        hkDisplaySphere* s = (hkDisplaySphere*)dg;
        writeTransform(s->m_transform);
        hkVector4f pos = s->m_sphere;
        FUN_1417c5aa0(this, s->m_sphere.getComponent<3>().getReal());
        writeQuadVector4(pos);
        FUN_1417c59e0(this, s->m_xRes);
        FUN_1417c59e0(this, 0);
        break;
    }
    case 8:
    case 9: {
        hkDisplayCapsule* c = (hkDisplayCapsule*)dg;
        writeTransform(c->m_transform);
        FUN_1417c5aa0(this, c->m_radius);
        writeQuadVector4(c->m_top);
        writeQuadVector4(c->m_bottom);
        FUN_1417c59e0(this, c->m_numSides);
        FUN_1417c59e0(this, c->m_numHeightSegments);
        break;
    }
    case 10: {
        hkDisplayTaperedCapsule* tc = (hkDisplayTaperedCapsule*)dg;
        writeTransform(tc->m_transform);
        FUN_1417c5aa0(this, tc->m_topRadius);
        FUN_1417c5aa0(this, tc->m_bottomRadius);
        writeQuadVector4(tc->m_top);
        writeQuadVector4(tc->m_bottom);
        FUN_1417c59e0(this, tc->m_numSides);
        FUN_1417c59e0(this, tc->m_numHeightSegments);
        break;
    }
    case 2: {
        hkDisplayBox* b = (hkDisplayBox*)dg;
        writeTransform(b->m_transform);
        writeQuadVector4(b->m_halfExtents);
        break;
    }
    case 3: {
        hkDisplayAABB* a = (hkDisplayAABB*)dg;
        writeQuadVector4(a->getMinExtent());
        writeQuadVector4(a->getMaxExtent());
        break;
    }
    case 4: {
        hkDisplayCone* cone = (hkDisplayCone*)dg;
        writeQuadVector4(cone->getPosition());
        writeQuadVector4(cone->getAxis());
        FUN_1417c5aa0(this, FUN_141aa9cd0(cone));
        FUN_1417c5aa0(this, FUN_141aa9cc0(cone));
        FUN_1417c59e0(this, cone->getNumSegments());
        break;
    }
    case 5: {
        hkDisplaySemiCircle* sc = (hkDisplaySemiCircle*)dg;
        writeQuadVector4(*FUN_141aaa3d0(sc, &tmp1));
        writeQuadVector4(sc->getNormal());
        writeQuadVector4(*FUN_141aaa3f0(sc, &tmp3));
        FUN_1417c5aa0(this, FUN_141aaa430(sc));
        FUN_1417c5aa0(this, FUN_141aaa410(sc));
        FUN_1417c5aa0(this, sc->getThetaMax());
        FUN_1417c59e0(this, sc->getNumSegments());
        break;
    }
    case 7: {
        hkDisplayPlane* p = (hkDisplayPlane*)dg;
        writeQuadVector4(p->getCenter());
        writeQuadVector4(*FUN_141aaaa60(p));
        writeQuadVector4(*FUN_141aaaa80(p));
        FUN_1417c5aa0(this, *FUN_141aaaa90(p));
        break;
    }
    case 11: {
        hkDisplayMesh* m = (hkDisplayMesh*)dg;
        FUN_1417c59e0(this, m->getSeriaizedMeshDataSize());
        int sz = m->getSeriaizedMeshDataSize();
        writeRaw(m->getSeriaizedMeshData(), sz);
        m->freeSerializedMeshData();
        break;
    }
    case 12: {
        hkDisplayWireframe* wf = (hkDisplayWireframe*)dg;
        writeTransform(wf->m_transform);
        writeVectorArray(wf->m_lines);
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_141a91020

// @f4 0x141a913d0
namespace f4m_141a913d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1417c5a70(void*, void*);

void FUN_141a913d0(void* apArg1, Object* apArg2)
{
    FUN_1417c5a70(apArg1, apArg2->m0);
}
}   // namespace f4m_141a913d0

// @f4 0x141a913e0
namespace f4m_141a913e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141a90e50(void*, void*);

void FUN_141a913e0(void* apArg1, Object* apArg2)
{
    FUN_141a90e50(apArg1, apArg2);
    FUN_141a90e50(apArg1, &apArg2->m10);
}
}   // namespace f4m_141a913e0

// @f4 0x141a91420
namespace f4m_141a91420 {
extern uint64_t FUN_141a91450(uint64_t);

int FUN_141a91420(int64_t argument1)
{
  int value1;

  value1 = (int)FUN_141a91450((uint64_t)(argument1 + 0x10));
  return value1 + *(int *)(argument1 + 0x28) * 0xc + 4;
}
}   // namespace f4m_141a91420

// @f4 0x141a91450
namespace f4m_141a91450 {
struct Container_141a91450
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;   
};

uint32_t FUN_141a91450(const Container_141a91450* container)
{
    return container->count * 12 + 4;
}
}   // namespace f4m_141a91450

// @f4 0x141a91470
namespace f4m_141a91470 {
// src: PC_PDB_2019 0x141a91470

class hkGeometry;

class __declspec(align(16)) hkVector4f
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkArray : public hkArrayBase<T>
{
};

class hkReferencedObject
{
public:
    void* m_vtable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

enum hkDisplayGeometryType
{
    HK_DISPLAY_INVALID = 0,
    HK_DISPLAY_POINT = 1,
    HK_DISPLAY_LINE = 2,
    HK_DISPLAY_TRIANGLE = 3,
    HK_DISPLAY_BOX = 4,
    HK_DISPLAY_NODE = 5,
    HK_DISPLAY_GEOMETRY = 6,
    HK_DISPLAY_SPHERE = 7,
    HK_DISPLAY_CAPSULE = 8,
    HK_DISPLAY_PLANE = 9,
    HK_DISPLAY_CYLINDER = 10,
    HK_DISPLAY_MESH = 11,
    HK_DISPLAY_SPLINE = 12
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};

class hkDisplayMesh : public hkDisplayGeometry
{
};

class hkDisplaySplineGeometry : public hkDisplayGeometry
{
public:
    hkArray<hkVector4f> m_points;
};

class hkDisplaySerializeOStream
{
public:
    static unsigned int computeBytesRequired(hkDisplayGeometry* dg);
};

unsigned int FUN_141a91420(const hkGeometry& geometry);
unsigned int FUN_141a91450(const hkArrayBase<hkVector4f>& array);
void FUN_141aaad10(hkDisplayGeometry* mesh);
int FUN_141aaaef0(const hkDisplayGeometry* mesh);

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkDisplayGeometry* dg)
{
    unsigned int bytesRequired = 1;
    switch (dg->m_type)
    {
    case HK_DISPLAY_GEOMETRY:
        bytesRequired = FUN_141a91420(*dg->m_geometry) + 0x1d;
        break;
    case HK_DISPLAY_POINT:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_PLANE:
        bytesRequired = 0x41;
        break;
    case HK_DISPLAY_CYLINDER:
        bytesRequired = 0x45;
        break;
    case HK_DISPLAY_LINE:
    case HK_DISPLAY_SPHERE:
        bytesRequired = 0x29;
        break;
    case HK_DISPLAY_TRIANGLE:
        bytesRequired = 0x19;
        break;
    case HK_DISPLAY_BOX:
        bytesRequired = 0x25;
        break;
    case HK_DISPLAY_NODE:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_MESH:
        FUN_141aaad10(dg);
        bytesRequired = FUN_141aaaef0(dg) + 5;
        break;
    case HK_DISPLAY_SPLINE:
        bytesRequired = FUN_141a91450(((hkDisplaySplineGeometry*)dg)->m_points) + 0x1d;
        break;
    }
    return bytesRequired;
}
}   // namespace f4m_141a91470

// @f4 0x141a91580
namespace f4m_141a91580 {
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

void FUN_141a91580(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a91580

// @f4 0x141a915d0
namespace f4m_141a915d0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_1417c58a0(hkReferencedObject* self);

void* FUN_141a915d0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417c58a0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141a915d0

// @f4 0x141a91760
namespace f4m_141a91760 {
struct Source_141a91760
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(void** data, uint32_t* count);
};

struct Target_141a91760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1419eae20(Target_141a91760* target, uint8_t value, Source_141a91760* source);

void FUN_141a91760(Target_141a91760* target, Source_141a91760* source)
{
    void* data = 0;
    uint32_t count = 0;
    source->unk18(&data, &count);

    int i = 0;
    if ((int)count > 0)
    {
        do
        {
            uint8_t value = ((uint8_t*)data)[i];
            FUN_1419eae20((Target_141a91760*)((char*)target + 0x10), value, source);
            ++i;
        } while (i < (int)count);
    }
}
}   // namespace f4m_141a91760

// @f4 0x141a917e0
namespace f4m_141a917e0 {
// src: PC_PDB_2019 0x141a917e0
// Real name: hkCommandRouter::unregisterProcess(hkProcess* handler)

struct hkResult {
    hkResult() : m_value(0) {}
    int m_value;
};

struct hkContainerHeapAllocator {};

template <class T>
struct hkMultiMapOperations {};

template <class K, class V, class OPS, class ALLOC>
struct hkMultiMap {
    hkResult remove(K key, V value);
    unsigned char m_storage[16];
};

class hkProcess {
public:
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void getCommands(const unsigned char*& commands, int& numCommands) = 0;
};

class hkReferencedObject {
    void* m_vfptr;
    uint32_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkCommandRouter : public hkReferencedObject {
public:
    hkMultiMap<unsigned __int64, unsigned __int64,
               hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_commandMap;
    bool m_haveClientVersion;
};

void FUN_141a917e0(hkCommandRouter* self, hkProcess* handler)
{
    const unsigned char* commands = 0;
    int numCommands = 0;
    handler->getCommands(commands, numCommands);
    for (int i = 0; i < numCommands; ++i) {
        self->m_commandMap.remove(commands[i], reinterpret_cast<unsigned __int64>(handler));
    }
}
}   // namespace f4m_141a917e0

// @f4 0x141a91c60
namespace f4m_141a91c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e02b88[];
extern unsigned char DAT_14382a4d0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141a91c60(Object* apArg1)
{
    apArg1->m0 = DAT_142e02b88;
    HkRemoveReference(apArg1->m10);
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, value & 0x3fffffff);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a91c60

// @f4 0x141a91d00
namespace f4m_141a91d00 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141a91d00(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a91d00

// @f4 0x141a91d30
namespace f4m_141a91d30 {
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

void FUN_141a91d30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a91d30

// @f4 0x141a91d80
namespace f4m_141a91d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a91c60(void* self);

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

hkObj* target_141a91d80(hkObj* self, uint32_t flags) {
    FUN_141a91c60(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a91d80

// @f4 0x141a91e20
namespace f4m_141a91e20 {
class Dummy;
class hkProcess;

template <class K, class V>
class hkPointerMultiMap
{
public:
    struct Pair
    {
        size_t key;                 // 0x00
        V value;                    // 0x08
    };

    Dummy* getNext(Dummy* i, K key) const;

    Pair* m_elem;                   // 0x00
    int m_numElems;                 // 0x08
    int m_hashMod;                  // 0x0c
};

// src: PC_PDB_2019 0x141a91e20
template <>
Dummy* hkPointerMultiMap<unsigned char, hkProcess*>::getNext(Dummy* i, unsigned char key) const
{
    int index = (int)(__int64)i + 1;
    for (;;)
    {
        for (; index <= m_hashMod; ++index)
        {
            size_t k = m_elem[index].key;
            if (k == (size_t)-1)
                return (Dummy*)(__int64)(m_hashMod + 1);
            if (k == key)
                return (Dummy*)(__int64)index;
        }
        index = 0;
    }
}
}   // namespace f4m_141a91e20

// @f4 0x141a91eb0
namespace f4m_141a91eb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int FUN_1419ea630(void*, int, unsigned char);

void* FUN_141a91eb0(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    apArg2->m0 = (FUN_1419ea630(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141a91eb0

// @f4 0x141a91ef0
namespace f4m_141a91ef0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_141a91ef0(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141a91ef0

// @f4 0x141a91f20
namespace f4m_141a91f20 {
// hkReplayStreamReader::read
// src: PC_PDB_2019 0x141a91f20

void FUN_1416550a0(void* dst, const void* src, int nbytes);

class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

class hkReplayStreamReader : public hkStreamReader {
public:
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

    hkStreamReader* m_stream;  // 10
    unsigned int m_current;    // 18
    hkArray<char> m_buf;       // 20
};

int hkReplayStreamReader::read(void* buf, int nbytes)
{
    int size = m_buf.getSize();
    int needed = m_current + nbytes - size;
    if (needed > 0) {
        char* dst = m_buf.expandBy(needed);
        int nread = m_stream->read(dst, needed);
        nbytes = nread - m_current + size;
        m_buf.setSize(m_current + nbytes);
    }
    FUN_1416550a0(buf, m_buf.begin() + m_current, nbytes);
    m_current += nbytes;
    return nbytes;
}
}   // namespace f4m_141a91f20
