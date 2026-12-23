// src/f4staging/f4blk_140280000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140280010
namespace f4m_140280010 {
class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const;

private:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x140280010
void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const int count = m_vertices.getSize();
    for (int i = 0; i < count; i += 4)
    {
        const hkVector4f col0 = transform.getRotation().getColumn<0>();
        const hkVector4f col1 = transform.getRotation().getColumn<1>();
        const hkVector4f col2 = transform.getRotation().getColumn<2>();
        const hkVector4f p0 = vertices[0];
        const hkVector4f p1 = vertices[1];
        const hkVector4f p2 = vertices[2];
        const hkVector4f p3 = vertices[3];
        vertices += 4;

        hkVector4f v0;
        v0.setMul(p0.getComponent<0>(), col0);
        v0.addMul(p0.getComponent<1>(), col1);
        v0.addMul(p0.getComponent<2>(), col2);
        hkVector4f v1;
        v1.setMul(p1.getComponent<0>(), col0);
        v1.addMul(p1.getComponent<1>(), col1);
        v1.addMul(p1.getComponent<2>(), col2);
        hkVector4f v2;
        v2.setMul(p2.getComponent<0>(), col0);
        v2.addMul(p2.getComponent<1>(), col1);
        v2.addMul(p2.getComponent<2>(), col2);
        hkVector4f v3;
        v3.setMul(p3.getComponent<0>(), col0);
        v3.addMul(p3.getComponent<1>(), col1);
        v3.addMul(p3.getComponent<2>(), col2);
        bounds.includePoint(v0);
        bounds.includePoint(v1);
        bounds.includePoint(v2);
        bounds.includePoint(v3);
    }
    const hkVector4f translation = transform.getTranslation();
    aabbOut.m_min.setAdd(bounds.m_min, translation);
    aabbOut.m_max.setAdd(bounds.m_max, translation);
}
}   // namespace f4m_140280010

// @f4 0x140280270
namespace f4m_140280270 {
extern "C" void* DAT_14382a4d0;

struct Cls_140280270 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void FUN_140280270(Cls_140280270* self)
{
    uint32_t cap = self->capacity;
    self->size = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&DAT_14382a4d0, data, cap & 0x3FFFFFFFU);
    }
    self->data = nullptr;
    self->capacity = 0x80000000U;
}
}   // namespace f4m_140280270

// @f4 0x1402802d0
namespace f4m_1402802d0 {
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
void FUN_1402802d0(ValueBuffer* buffer)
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
}   // namespace f4m_1402802d0

// @f4 0x140280330
namespace f4m_140280330 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator DAT_14382a4d0;

struct Plane
{
    float x;
    float y;
    float z;
    float distance;
};

struct PlaneArray
{
    Plane* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_140280330();
};

void PlaneArray::FUN_140280330()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &DAT_14382a4d0;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Plane)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140280330

// @f4 0x140280390
namespace f4m_140280390 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_140280390(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140280390

// @f4 0x140280620
namespace f4m_140280620 {
// Prepares the collector's triangle shape prototype from the indexed quad of vertices: sets the
// prototype's vertices and plane, copies the collector's radius, the triangle flag and the parent
// shape's user data onto it, and publishes it with its shape tag.

// src: PDB 1.10.155 (class, member and method names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return (T*)(hkUlong(this) + m_offset); }
    __forceinline const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (class, base, the assignment, assign and getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (class, bases, members m_flags..m_properties, the layout; the range after m_properties is a gap named by its offset); a private stand-in until include/ has the class
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and _setVertices); a private stand-in until include/ has the class
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // __forceinline: measured need; the function differs on both unit flag sets without it
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        // Restrict-qualified, as in this helper's own stand-alone copy; without it that copy differs.
        // __restrict on both pointers: the game's own stand-alone copy of this helper differs without it (measured)
        hkcdVertex* __restrict verts = m_vertices.begin();
        hkVector4f* __restrict planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);
        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(d);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

// src: PDB 1.10.155 (struct, members m_key and m_size, the layout); a private stand-in until include/ has the type
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140280620 (function name and parameter)
// src: PDB 1.10.155 (struct, members and layout; the shape tag path and the padding before the shape buffer are gaps named by their offsets)
struct hknpShapeCollector
{
    void prepareShape(int index);

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    unsigned char unknown080[0x110];
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown043c[4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

void hknpShapeCollector::prepareShape(int index)
{
    if ((m_flags & 0x10) != 0)
    {
        // The shipped SDK writes restrict on local pointers of this kind; without it the text differs (528 vs 556 bytes).
        hknpTriangleShape* __restrict prototype = m_triangleShapePrototype;
        int vertexIndex = index * 4; // Q14: first vertex of the indexed quad, kept for the bytes (556 B with it, 542 B without, writing the index times four at the call; the PDB lists no such local)
        unsigned short triangleFlags = m_trianglesFlags[index]; // Q14: the indexed triangle's flags, kept for the bytes (556 B with it, 553 B without, reading the flags again at each use; the PDB lists no such local)
        prototype->_setVertices(m_vertices[vertexIndex], m_vertices[vertexIndex + 1], m_vertices[vertexIndex + 2], m_vertices[vertexIndex + 3]);
        prototype->m_flags = triangleFlags;
        prototype->m_convexRadius = m_convexRadius;
        prototype->m_userData = m_parentShape->m_userData;
        if ((triangleFlags & 0x1000) == 0)
        {
            hkcdVertex* verts = prototype->m_vertices.begin();
            verts[3] = verts[0];
        }
        m_shapeOut = prototype;
        m_shapeTagOut = m_shapeTags[index];
    }
    else
    {
        m_shapeTagOut = m_shapeTags[0];
    }
}
}   // namespace f4m_140280620

// @f4 0x140280850
namespace f4m_140280850 {
// src: reasoned name unknown; kept as the placeholder.

class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
    template <class T>
    static void constructWithCopy(T* destination, int count, const T& value)
    {
        for (int i = 0; i < count; ++i)
            destination[i] = value;
    }
};

extern hkMemoryAllocator DAT_14382a4d0;

// A Havok array of ints: data, size, capacity with flag bits.
struct IntArray140280850 {
    int* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void FUN_140280850(const int& e);
};

// Appends one value, growing the storage when it is full.
void IntArray140280850::FUN_140280850(const int& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(int));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace f4m_140280850

// @f4 0x1402808b0
namespace f4m_1402808b0 {
struct Source_1402808b0 {
    __m128 unk00;                
    __m128 unk10;                
    __m128 unk20;                
    __m128 unk30;                
};

struct Local_1402808b0 {
    __m128 value;                
};

struct Object_1402808b0 {
    __m128 unk00;                
    __m128 unk10;                
    __m128 unk20;                
    __m128 unk30;                
    __m128 unk40;                
    uint32_t flags;              
    uint8_t unk54[4];            
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    int32_t unk78;               
    int32_t unk7C;               
    uint8_t unk80[0x100];        
    int32_t unk180;              
    uint8_t unk184[0x28c];       
    uint16_t entries[1];         
};

extern __m128 DAT_143828480;
extern __m128 DAT_143828470;
extern __m128 DAT_143828680;
extern uint8_t DAT_143828620;

bool FUN_14169c4c0(const Source_1402808b0* source, const uint8_t* param, Local_1402808b0* local);

void FUN_1402808b0(Object_1402808b0* object, const Source_1402808b0* source, int count)
{
    object->unk58 = 0;
    (&object->unk70)[0] = 0;
    object->unk78 = -1;
    object->unk7C = 0;

    Local_1402808b0 local;
    Local_1402808b0* localArg = &local;

    object->unk00 = source->unk00;
    object->unk10 = source->unk10;
    object->unk20 = source->unk20;
    __m128 last = source->unk30;
    const uint8_t* param = &DAT_143828620;
    object->unk30 = last;
    __m128 vec4 = DAT_143828480;
    object->unk180 = 0;
    object->flags = 8;
    object->unk40 = vec4;

    __m128 localValue = DAT_143828680;
    local.value = localValue;

    if (FUN_14169c4c0(source, param, localArg))
    {
        object->flags |= 4;
        __m128 diff = _mm_sub_ps(source->unk30, DAT_143828470);
        __m128 absdiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 mask = _mm_cmple_ps(absdiff, DAT_143828680);
        if ((_mm_movemask_ps(mask) & 7) == 7)
            object->flags |= 1;
    }

    uint16_t fill = 0xffff;
    for (int i = 0; i < count; ++i)
        object->entries[i] = fill;
}
}   // namespace f4m_1402808b0

// @f4 0x140280b80
namespace f4m_140280b80 {
struct Member20
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	Member20 k20;
	unsigned __int64 u58;
	unsigned int u60;
};
void FUN_1424e8480(Object* apThis);
extern void* DAT_142c68fa8[];
extern void* DAT_142c69020[];
void FUN_140281cb0(void* apThis);

Object* FUN_140280b80(Object* apThis)
{
	FUN_1424e8480(apThis);
	apThis->pVtable = DAT_142c68fa8;
	apThis->pVtable18 = DAT_142c69020;
	FUN_140281cb0(&apThis->k20);
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace f4m_140280b80

// @f4 0x140280c00
namespace f4m_140280c00 {
// addr: 0x140280c00
// src: reasoned (form lookup by id, reference handle with invalid-handle fallback)

struct Handle_140280c00
{
    uint32_t value;
};

struct RefHandle_140280c00 : Handle_140280c00
{
    RefHandle_140280c00();
};

struct Form_140280c00;

struct Ref_140280c00
{
    RefHandle_140280c00 FUN_140411410();
};

struct Form_140280c00
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual Form_140280c00* QueryInterface(void* type);
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void Notify(int flags);
    virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60();
    virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0();
    virtual void VA8(); virtual void VB0(); virtual void VB8(); virtual void VC0();
    virtual void VC8(); virtual void VD0(); virtual void VD8(); virtual void VE0();
    virtual void VE8(); virtual void VF0(); virtual void VF8(); virtual void V100();
    virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140();
    virtual void V148(); virtual void V150(); virtual void V158(); virtual void V160();
    virtual void V168(); virtual void V170(); virtual void V178(); virtual void V180();
    virtual void V188(); virtual void V190();
    virtual Ref_140280c00* AsReference();
};

struct Source_140280c00
{
    virtual void V00();
    virtual uint32_t GetFormID();
};

struct Holder_140280c00
{
    char pad00[0x10];
    Source_140280c00* source;       // 0x10
    char pad18[0x08];
    uint32_t state;                 // 0x20
    char pad24[0x34];
    Form_140280c00* provider;       // 0x58
    Handle_140280c00 handle;        // 0x60
};

extern char DAT_1465946b8;
extern Handle_140280c00 DAT_1438cce04;

Form_140280c00* FUN_140152c90(uint32_t id);

void FUN_140280c00(Holder_140280c00* holder)
{
    holder->state = 0;
    if (holder->provider)
    {
        Form_140280c00* found = holder->provider->QueryInterface(&DAT_1465946b8);
        if (found)
        {
            found->Notify(0);
            holder->state = 1;
        }
    }
    Form_140280c00* form = FUN_140152c90(holder->source->GetFormID());
    Ref_140280c00* ref = form ? form->AsReference() : 0;
    holder->handle = ref ? ref->FUN_140411410() : DAT_1438cce04;
}
}   // namespace f4m_140280c00

// @f4 0x140280cb0
namespace f4m_140280cb0 {
struct AnimationEventName;
extern AnimationEventName DAT_1465946b8;

class MovementAnimationControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SetActive(bool active);
};

class MovementAnimationGraph {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual MovementAnimationControl* FindControl(const AnimationEventName* name);
};

struct AnimationMovementHandler {
    char base[0x20];
    unsigned int mode;
    char reserved[0x34];
    MovementAnimationGraph* graph;
};

void FUN_140280cb0(AnimationMovementHandler* handler)
{
    if (handler->mode == 1) {
        if (handler->graph) {
            MovementAnimationControl* control = handler->graph->FindControl(&DAT_1465946b8);
            if (control)
                control->SetActive(true);
        }
    }
    handler->mode = 0;
}
}   // namespace f4m_140280cb0

// @f4 0x140280d10
namespace f4m_140280d10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void FUN_140280d10(UnkObject* self, void* value) {
    self->unk58 = value;
}
}   // namespace f4m_140280d10

// @f4 0x140280d20
namespace f4m_140280d20 {
struct Obj {
    char m_pad_0x0[0x58];
    void* m_value;
};

void FUN_140280d20(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_140280d20

// @f4 0x140280d40
namespace f4m_140280d40 {
extern int DAT_1458e1488;
extern unsigned char DAT_1458e1480[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b61800();

void* FUN_140280d40()
{
    if ((DAT_1458e1488 & 1) == 0)
    {
        DAT_1458e1488 = DAT_1458e1488 | 1;
        FUN_141b41d40(DAT_1458e1480, "Animation Driven Handler Agent");
        FUN_142936bcc(FUN_142b61800);
    }
    return DAT_1458e1480;
}
}   // namespace f4m_140280d40

// @f4 0x140280da0
namespace f4m_140280da0 {
extern int DAT_1458e1488;
extern unsigned char DAT_1458e1480[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b61800();

void* FUN_140280da0()
{
    if ((DAT_1458e1488 & 1) == 0)
    {
        DAT_1458e1488 = DAT_1458e1488 | 1;
        FUN_141b41d40(DAT_1458e1480, "Animation Driven Handler Agent");
        FUN_142936bcc(FUN_142b61800);
    }
    return DAT_1458e1480;
}
}   // namespace f4m_140280da0

// @f4 0x140280e00
namespace f4m_140280e00 {
// Returns a fixed byte-sized constant.
unsigned char FUN_140280e00() { return 0x82; }
}   // namespace f4m_140280e00

// @f4 0x140280e10
namespace f4m_140280e10 {
// Returns a fixed flag byte.
unsigned char FUN_140280e10()
{
    return 0x82;
}
}   // namespace f4m_140280e10
