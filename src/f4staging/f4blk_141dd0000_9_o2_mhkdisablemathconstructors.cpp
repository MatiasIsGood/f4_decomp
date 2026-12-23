// src/f4staging/f4blk_141dd0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dd9060
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dd9060 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

// src: PC_PDB_2019
class hkClass
{
public:
    const char* getName() const;
    hkBool isSuperClass(const hkClass& klass) const;
};

extern const hkClass DAT_146572d50;
extern const hkClass DAT_1465745b0;

// src: PC_PDB_2019
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable) const;
    virtual const hkClass* getClassFromVirtualInstance(const void* object) const;
};

// src: PC_PDB_2019
class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(const void*& p, const hkClass*& k) = 0;
    };
};

class hknpShapeProperties;

// src: reasoned shape and composite members from the shape property and welding interfaces
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hknpShapeProperties> m_properties;
};

// src: PC_PDB_2019 type name and reasoned lookup members
template <typename T>
class hknpSparseCompactMap
{
    hkArray<hkUint32> m_primaryKeyOffsets;
    hkArray<T> m_values;
    int m_secondaryKeyBits;
};

class hknpCompositeShape : public hknpShape
{
protected:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

// src: PC_PDB_2019
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
};

class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry
{
public:
    explicit hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry* geometry) throw(); // Q14: no constructor unwind path in the caller

private:
    struct Triangle;
    hkArray<Triangle> m_triangles; // src: reasoned from the triangle query interface
};

struct hknpExternMeshShapeData;

// src: reasoned names for the geometry and bounding volume constructor arguments
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(const hknpExternMeshShapeGeometry* geometry, const hknpExternMeshShapeData* boundingVolumeData) throw(); // Q14: no constructor unwind path in the caller

    const hknpExternMeshShapeGeometry* m_geometry;
    hknpExternMeshShapeData* m_boundingVolumeData;
};

namespace
{

// src: PC_PDB_2019
struct ObjectConverter : hkPackfileWriter::AddObjectListener
{
    struct ReplacedGeometry
    {
        const hknpExternMeshShapeGeometry* m_originalGeometry;
        const hknpDefaultExternMeshShapeGeometry* m_replacementGeometry;

        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };

    // src: reasoned names for the geometry cache, owned replacements, and class registry
    hkArray<ReplacedGeometry> m_replacedGeometries;
    hkArray<const void*> m_replacedShapes;
    const hkVtableClassRegistry* m_vtableClassRegistry;

    virtual void addObjectCallback(const void*& p, const hkClass*& k);
};

// src: PC_PDB_2019 0x141dd9060
void ObjectConverter::addObjectCallback(const void*& p, const hkClass*& k)
{
    if (!DAT_146572d50.isSuperClass(*k))
    {
        return;
    }

    // Q14: Keep the original object and its bounding volume field available through conversion.
    const void* originalObject = p;
    const hknpExternMeshShape* shape = static_cast<const hknpExternMeshShape*>(originalObject);
    hknpExternMeshShapeData* const& boundingVolumeData = shape->m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* geometry = shape->m_geometry;
    const hkClass* geometryClass = m_vtableClassRegistry->getClassFromVirtualInstance(geometry);
    if (!geometryClass || hkString::strCmp(geometryClass->getName(), DAT_1465745b0.getName()) != 0)
    {
        const void* replacementShape = nullptr;
        const hknpDefaultExternMeshShapeGeometry* replacementGeometry = nullptr;
        const ptrdiff_t replacedCount = m_replacedGeometries.getSize();
        // Q14: Track the array index alongside the pointer-sized iteration count.
        int index = 0;
        for (ptrdiff_t offset = 0; offset < replacedCount; ++index, ++offset)
        {
            if (m_replacedGeometries.begin()[offset].m_originalGeometry == geometry)
            {
                replacementGeometry = m_replacedGeometries[index].m_replacementGeometry;
                break;
            }
        }

        if (!replacementGeometry)
        {
            replacementGeometry = new hknpDefaultExternMeshShapeGeometry(geometry);
            const ReplacedGeometry replacement = {geometry, replacementGeometry};
            m_replacedGeometries.pushBack(replacement);
        }

        replacementShape = new hknpExternMeshShape(replacementGeometry, boundingVolumeData);
        m_replacedShapes.pushBack(replacementShape);
        p = replacementShape;
    }
}

}
}   // namespace f4m_141dd9060
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
