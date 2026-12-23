// src/f4staging/f4blk_141aa0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aaa230
namespace f4m_141aaa230 {
class hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a, int a2);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2, int a3);
    virtual ~hkDisplayGeometry();
    virtual void transform(const void* transform);

    uint8_t m_pad[0x70 - 8];
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a, int a2);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2, int a3);
    virtual ~hkDisplaySemiCircle();

protected:
    void generatePoints(hkArray<hkVector4f>& points);

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    hkFloat32 m_thetaMin;
    hkFloat32 m_thetaMax;
    hkFloat32 m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aaa230
void hkDisplaySemiCircle::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    hkArray<hkVector4f> points;
    generatePoints(points);

    lines._setSize(a, m_numSegments * 2);

    int di = 0;
    int si = 0;
    for (int i = 0; i < m_numSegments; ++i) {
        lines[di] = points[si];
        ++di;
        lines[di] = points[si + 1];
        ++di;
        ++si;
    }

    points.clearAndDeallocate();
}
}   // namespace f4m_141aaa230

// @f4 0x141aaa830
namespace f4m_141aaa830 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkGeometry() {}
};

class hkGeometryUtils {
public:
    static void createPlaneGeometry(const hkVector4f& normal, const hkVector4f& center, const hkVector4f& perpToNormal, const hkVector4f& extent, hkGeometry& geomOut);
};

class hkDisplayPlane : public hkReferencedObject {
public:
    char pad[0x60];
    hkVector4f m_normal;
    hkVector4f m_perpToNormal;
    hkVector4f m_center;
    hkVector4f m_extent;

    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

void hkDisplayPlane::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) {
    lines._setSize(a, 12);
    hkGeometry geom;
    hkGeometryUtils::createPlaneGeometry(m_normal, m_center, m_perpToNormal, m_extent, geom);
    lines[0] = geom.m_vertices[0];
    lines[1] = geom.m_vertices[1];
    lines[2] = geom.m_vertices[1];
    lines[3] = geom.m_vertices[2];
    lines[4] = geom.m_vertices[2];
    lines[5] = geom.m_vertices[3];
    lines[6] = geom.m_vertices[3];
    lines[7] = geom.m_vertices[0];
    lines[8] = geom.m_vertices[0];
    lines[9] = geom.m_vertices[2];
    lines[10] = geom.m_vertices[1];
    lines[11] = geom.m_vertices[3];
}
}   // namespace f4m_141aaa830

// @f4 0x141aaad10
namespace f4m_141aaad10 {
// Havok display mesh: serializes the mesh body into a binary tagfile kept in the mesh's own byte array.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clear() { m_size = 0; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;  // src: Havok
};

// src: Havok (class name)
struct hkResult {
    int m_enum;  // src: Havok
};

class hkClass;
class hkStreamWriter;

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    // src: reasoned name
    virtual void __first_virtual_table_function__();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}

    // src: reasoned name
    virtual const hkClass* getClassType() const;
    // src: PC_PDB_2019 0x1414ba340
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkVtableClassRegistry : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x1417fb1e0
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* unkVirtual05(const void* vtable) const;
    // src: PC_PDB_2019 0x1415060b0
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
};

// src: PC_PDB_2019 (class name)
class hkBuiltinTypeRegistry : public hkReferencedObject {
public:
    virtual void* unkVirtual04();
    virtual void* unkVirtual05();
    // src: PC_PDB_2019 (member name of the hkDefaultBuiltinTypeRegistry override)
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry> instance
extern hkBuiltinTypeRegistry* DAT_145b02b90;

// src: PC_PDB_2019 (class name)
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();

    // src: PC_PDB_2019 0x141504b20
    void removeReference() const
    {
        if (--m_count == 0) {
            delete this;
        }
    }

    // src: PC_PDB_2019 0x141504b00
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;  // src: reasoned name
    int16_t unk0A;
    mutable int m_count;              // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkDataObjectImpl : public hkDataRefCounted {
};

// src: PC_PDB_2019 (class name)
class hkDataObject {
public:
    ~hkDataObject()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkDataWorldNative : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x1417d8860
    hkDataWorldNative(hkBool accessible = false);
    // src: PC_PDB_2019 0x1417d8a60
    virtual ~hkDataWorldNative();

    // src: PC_PDB_2019 0x1417d8c20
    virtual hkDataObject getContents() const;

    // src: PC_PDB_2019 0x1417d9070
    void setContents(void* object, const hkClass& klass);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
};

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174cd20
    hkOstream(hkArray<char, hkContainerHeapAllocator>& buf);
    // src: PC_PDB_2019 0x14174ceb0
    virtual ~hkOstream();

    hkStreamWriter* getStreamWriter() { return m_writer; }

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkTagfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    class AddDataObjectListener;

    // src: PC_PDB_2019 (struct name)
    struct Options {
        Options() : unk00(false), unk01(true), unk02(false) {}

        hkBool unk00;
        hkBool unk01;
        hkBool unk02;
        hkArray<uint16_t, hkContainerHeapAllocator> unk08;
    };

    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options()) = 0;
};

// src: PC_PDB_2019 (class name)
class hkBinaryTagfileWriter : public hkTagfileWriter {
public:
    // src: PC_PDB_2019 0x1417e81b0
    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options());
};

class hkMeshBody;

// src: PC_PDB_2019 (class name)
class hkDisplayMesh : public hkReferencedObject {
public:
    void serializeMeshData();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    hkMeshBody* m_mesh;                                       // src: reasoned name
    hkArray<char, hkContainerHeapAllocator> m_meshAsTagfile;  // src: reasoned name
};

// src: PC_PDB_2019 0x141aaad10
void hkDisplayMesh::serializeMeshData()
{
    m_meshAsTagfile.clear();
    hkOstream stream(m_meshAsTagfile);
    const hkClass* klass = DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(m_mesh);
    hkDataWorldNative world;
    world.setContents(m_mesh, *klass);
    hkBinaryTagfileWriter().save(world.getContents(), stream.getStreamWriter(), 0);
}
}   // namespace f4m_141aaad10
