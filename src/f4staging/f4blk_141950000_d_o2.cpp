// src/f4staging/f4blk_141950000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14195d0e0
namespace f4m_14195d0e0 {
extern float DAT_142c4b190;
extern uint8_t DAT_14382a4d0[];
extern void* DAT_142de0ed0[];

// src: RTTI
class hkMemoryAllocator;

void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Shape_14195d0e0
{
    uint8_t unk00[0x40];                      
    float direction[4];                       
};

struct ShapeInfo_14195d0e0
{
    uint8_t unk00[0x30];                      
    Shape_14195d0e0* shape;                   
};

struct Leaf_14195d0e0
{
    uint8_t unk00[0x20];                      
    ShapeInfo_14195d0e0* shapeInfo;           
};

struct ShapeArray_14195d0e0
{
    Shape_14195d0e0** data;                   
    int32_t count;                            
    uint32_t capacityAndFlags;                
};

struct ProjectionProvider_14195d0e0
{
    virtual void unk00() = 0;                 
    virtual void unk08() = 0;                 
    virtual void unk10(const float* axis, float* result) = 0;  
};

struct CollideHandler_14195d0e0
{
    virtual void unk00() = 0;                 
    virtual float unk08(void* context, const void* info, uint8_t flag) = 0;  
};

struct Collider_14195d0e0
{
    float aabbMin[4];                         
    CollideHandler_14195d0e0* handler;        
    ProjectionProvider_14195d0e0* provider;   
    ShapeArray_14195d0e0* shapes;             
    uint8_t flag28;                           
    uint8_t flag29;                           
};

struct Query_14195d0e0
{
    Collider_14195d0e0* collider;             
    int32_t status;                           
};

struct TriangleInfo_14195d0e0
{
    void** vtable;                            
    Shape_14195d0e0* shape;                   
};

static inline __m128 Dot4_14195d0e0(const float* direction, const __m128& result)
{
    __m128 dir = _mm_load_ps(direction);
    __m128 prod = _mm_mul_ps(dir, result);
    __m128 high = _mm_unpackhi_ps(prod, _mm_load_ps(direction));
    prod = _mm_shuffle_ps(prod, high, 0xc4);
    __m128 sum = _mm_shuffle_ps(prod, prod, 0x4e);
    sum = _mm_add_ps(sum, prod);
    __m128 paired = _mm_shuffle_ps(sum, sum, 0xb1);
    return _mm_add_ps(paired, sum);
}

// src: PC_PDB_2019 0x14195d0e0
void FUN_14195d0e0(void* tree, Query_14195d0e0* query, Leaf_14195d0e0* leaf)
{
    __m128 axisVec;
    __m128 negAxisVec;
    __m128 result;
    __m128 tolerance;
    __m128 negTolerance;
    TriangleInfo_14195d0e0 info;
    Collider_14195d0e0* collider;
    Shape_14195d0e0* shape;
    ProjectionProvider_14195d0e0* provider;

    if (query->status == 0)
        goto setZero;

    collider = query->collider;
    shape = leaf->shapeInfo->shape;
    provider = (&collider->provider)[0];

    {
        __m128 dir = _mm_load_ps(shape->direction);
        _mm_store_si128((__m128i*)&axisVec, _mm_castps_si128(dir));
        __m128i bits = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 sign = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
        _mm_store_ps((float*)&negAxisVec, _mm_xor_ps(_mm_load_ps(shape->direction), sign));
    }

    {
        float epsilon;
        (&epsilon)[0] = DAT_142c4b190;
        __m128 eps = _mm_load_ss(&epsilon);
        __m128 negAabb = _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(collider->aabbMin));
        tolerance = _mm_max_ps(_mm_shuffle_ps(eps, eps, 0), negAabb);
    }

    provider->unk10((float*)&axisVec, (float*)&result);
    if (_mm_ucomilt_ss(Dot4_14195d0e0(shape->direction, result), tolerance))
        goto setOne;

    collider->provider->unk10((float*)&negAxisVec, (float*)&result);
    negTolerance = _mm_sub_ps(_mm_setzero_ps(), tolerance);
    if (_mm_ucomigt_ss(Dot4_14195d0e0(shape->direction, result), negTolerance))
        goto setOne;

    {
        CollideHandler_14195d0e0* handler = collider->handler;
        uint8_t flag = collider->flag29;
        void* context = (&collider->provider)[0];
        void** vtable = &DAT_142de0ed0[0];
        info.vtable = vtable;
        info.shape = shape;
        float distance = handler->unk08(context, &info, flag);
        __m128 broadcast = _mm_load_ss(&distance);
        broadcast = _mm_shuffle_ps(broadcast, broadcast, 0);
        if (_mm_ucomigt_ss(broadcast, *(const __m128*)collider->aabbMin))
            goto setOne;
    }

    collider->flag28 = 1;
    {
        ShapeArray_14195d0e0* array = collider->shapes;
        if (array == 0)
            goto setZero;
        if ((uint32_t)array->count == (array->capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(*(hkMemoryAllocator*)DAT_14382a4d0, array, 8);
        array->data[array->count] = shape;
        ++array->count;
    }
setOne:
    query->status = 1;
    return;
setZero:
    query->status = 0;
}
}   // namespace f4m_14195d0e0

// @f4 0x14195d2a0
namespace f4m_14195d2a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    unsigned int m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mc; // +0xc
};

struct Object3
{
    char pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    char pad0[0x30];
    void* volatile m30; // +0x30
};

struct Object5
{
    void* m0; // +0x0
};

extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7200(void*, void*, int) throw();

void FUN_14195d2a0(void* apArg1, Object* apArg2, Object3* apArg3)
{
    if (apArg2->m8)
    {
        Object4* value5 = apArg3->m20;
        Object2* value4 = apArg2->m0;
        if (value4->m8 == (0x3fffffff & value4->mc))
        {
            FUN_1414d7200(DAT_14382a4d0, value4, 8);
        }
        Object5* slot = (Object5*)((uint8_t*)value4->m0 + (__int64)value4->m8 * 8);
        slot->m0 = value5->m30;
        ++value4->m8;
        apArg2->m8 = 1;
        return;
    }
    apArg2->m8 = 0;
}
}   // namespace f4m_14195d2a0

// @f4 0x14195d320
namespace f4m_14195d320 {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct TriangleOverlap
{
    unsigned int m_result;
    unsigned int pad;
    hkVector4f m_tri[3];
};

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

struct Wrapper
{
    TriangleOverlap* m_base;
    unsigned int m_continue;
};

struct Tree
{
    void processLeaf(Wrapper& q, const NodeContext& leaf) const;
};

// src: PC_PDB_2019 0x14195d320
void Tree::processLeaf(Wrapper& q, const NodeContext& leaf) const
{
    if (q.m_continue)
    {
        const Triangle* t = leaf.m_node->tri;
        hkVector4f tri[3];
        tri[0] = t->v0->pos;
        tri[1] = t->v1->pos;
        tri[2] = t->v2->pos;
        TriangleOverlap* base = q.m_base;
        base->m_result |= hkcdIntersectTriangleTriangle(base->m_tri, tri);
        if (!base->m_result)
        {
            q.m_continue = 1;
            return;
        }
    }
    q.m_continue = 0;
}
}   // namespace f4m_14195d320

// @f4 0x14195d620
namespace f4m_14195d620 {
// Copies one value into each of n slots.
template <typename T>
inline void construct_14195d620(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

extern uint8_t DAT_14382a4d0[];

void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

// Growable array of leaf keys.
struct LeafArray_14195d620
{
    hkUlong* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hkUlong& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF)) {
            FUN_1414d7200(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0), this, sizeof(hkUlong));
        }
        construct_14195d620(m_data + m_size, 1, t);
        m_size++;
    }
};

struct Collector_14195d620
{
    LeafArray_14195d620 m_leaves;

    bool processLeaf(const hkUlong& leaf)
    {
        m_leaves.pushBack(leaf);
        return true;
    }
};

struct Node_14195d620
{
    float m_aabb[8];
    hkUlong m_parent;
    hkUlong m_children[2];
};

struct Object_14195d620
{
    void* m_storage[3];
    unsigned int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};

struct Stack_14195d620;

struct Query_14195d620
{
    Collector_14195d620* m_collector;
    unsigned int m_continue;
    float m_aabb[8];
};

struct NodeContext_14195d620
{
    float m_aabb[8];
    const Node_14195d620* m_node;
    hkUlong m_index;
};

// Adds a leaf's key to the collector while the query has not been told to stop.
void FUN_14195d620(const Object_14195d620& tree, Stack_14195d620&, Query_14195d620& query,
                   const NodeContext_14195d620& context)
{
    query.m_continue = (query.m_continue && query.m_collector->processLeaf(context.m_node->m_children[1])) ? 1 : 0;
}
}   // namespace f4m_14195d620

// @f4 0x14195d6a0
namespace f4m_14195d6a0 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

// src: PDB 1.10.155
__declspec(align(16)) class TriangleOverlap
{
public:
	unsigned int m_found;
	char pad0[0xC];
	hkVector4f m_vertices[3];
};

// src: PDB 1.10.155
class AabbOverlapsWithEarlyExitWrapper
{
public:
	TriangleOverlap* m_query;
	unsigned int m_continue;
	char pad0[4];
	char m_aabb[0x20];
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,AabbOverlapsWithEarlyExitWrapper>
// src: PC_PDB_2019 0x14195d6a0
// Visits one leaf triangle and keeps searching while no triangle has been found yet.
void FUN_14195d6a0(const void* tree, void* stack, AabbOverlapsWithEarlyExitWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	if (query->m_continue != 0)
	{
		TriangleOverlap* overlap = query->m_query;
		hkgpMeshBase_Triangle* triangle = context->m_node->m_children[1];
		hkVector4f triangleB[3];
		hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
		triangleB[0] = vertex->m_position;
		vertex = triangle->m_vertices[1];
		triangleB[1] = vertex->m_position;
		vertex = triangle->m_vertices[2];
		triangleB[2] = vertex->m_position;

		unsigned int hit = hkcdIntersectTriangleTriangle(overlap->m_vertices, triangleB);
		overlap->m_found |= hit;
		if (overlap->m_found == 0)
		{
			query->m_continue = 1;
			return;
		}
	}

	query->m_continue = 0;
}
}   // namespace f4m_14195d6a0

// @f4 0x14195d720
namespace f4m_14195d720 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

__declspec(align(16)) class hkSimdFloat32
{
public:
	__m128 m_real;
};

__declspec(align(16)) class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

__declspec(align(16)) class NearestFeaturePolicy
{
public:
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase_Triangle* m_nearestTriangle;
};

__declspec(align(16)) class ClosestFromPointWrapper
{
public:
	NearestFeaturePolicy* m_query;
	char pad0[8];
	hkVector4f m_point;
	hkSimdFloat32 m_distanceSquared;
	int m_selectResult;
};

extern "C" void FUN_141804100(hkSimdFloat32& result, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2, const hkVector4f& p3, hkVector4f& p4, hkVector4f* p5);

__declspec(align(16)) struct LeafFrame
{
	hkVector4f normal;
	hkVector4f coordinates;
	hkVector4f a;
	hkVector4f b;
	hkVector4f c;
};

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,ClosestFromPointWrapper> // src: PC_PDB_2019 0x14195d720
// Visits one leaf triangle and keeps it when it is closer than the current best.
void FUN_14195d720(const void* tree, void* stack, ClosestFromPointWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	NearestFeaturePolicy* policy = query->m_query;
	hkgpMeshBase_Triangle* __restrict triangle = context->m_node->m_children[1];
	LeafFrame frame;
	hkSimdFloat32 distance;

	hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
	frame.a = vertex->m_position;
	vertex = triangle->m_vertices[1];
	frame.b = vertex->m_position;
	vertex = triangle->m_vertices[2];
	frame.c = vertex->m_position;

	FUN_141804100(distance, query->m_point, frame.a, frame.b, frame.c, frame.normal, &frame.coordinates);

	if (_mm_ucomilt_ss(distance.m_real, query->m_distanceSquared.m_real))
	{
		__m128 coordinates = frame.coordinates.m_quad;
		query->m_distanceSquared.m_real = distance.m_real;
		__m128 normal = frame.normal.m_quad;
		policy->m_nearestTriangle = triangle;
		policy->m_normal.m_quad = normal;
		policy->m_coordinates.m_quad = coordinates;
	}
}
}   // namespace f4m_14195d720

// @f4 0x14195d9a0
namespace f4m_14195d9a0 {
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
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        hkArrayUtilC::construct(m_data + m_size, 1, t);
        m_size++;
    }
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
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct Node { uint8_t m_aabb[0x20]; uint64_t m_parent; uint64_t m_child; void* m_data; };   // data 30
    struct NodeContext { uint8_t m_aabb[0x20]; const Node* m_node; unsigned m_index; };          // node 20
};
}
namespace hkcdTreeQueriesStacks { struct Dynamic {}; }
namespace hkgpMeshInternals {
struct SimpleCollector {
    template <class NODE> bool processLeaf(const NODE* node) { m_hits.pushBack(node->m_data); return true; }
    hkArray<void*, hkContainerHeapAllocator> m_hits;
};
}
template <class STACK, int SIZE, int FLAGS>
class hkcdTreeQueries {
public:
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        template <class NODE> void processLeaf(const NODE& leaf);
        QUERY* m_query;     // 00
        int m_continue;     // 08
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> Wrap;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DNodeCtx;

// src: PC_PDB_2019 0x14195d9a0
template <>
template <>
template <>
void Wrap::processLeaf<DNodeCtx>(const DNodeCtx& leaf) {
    m_continue = m_continue && m_query->processLeaf(leaf.m_node);
}
}   // namespace f4m_14195d9a0

// @f4 0x14195da20
namespace f4m_14195da20 {
// src: PC_PDB_2019 0x14195da20

class __declspec(align(16)) hkVector4f {
public:
    __m128 m_vec;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&triangleA)[3], const hkVector4f (&triangleB)[3]);

struct VertexHolder {
    unsigned char m_padding[0x20];
    hkVector4f m_vertex;
};

struct ShapeVertexRefs {
    unsigned char m_padding[0x10];
    const VertexHolder* m_vertex0;
    const VertexHolder* m_vertex1;
    const VertexHolder* m_vertex2;
};

struct TreeNode {
    unsigned char m_padding[0x30];
    ShapeVertexRefs* m_shape;
};

struct NodeContext {
    unsigned char m_aabb[0x20];
    TreeNode* m_node;
};

struct OverlapContext {
    unsigned int m_result;
    unsigned char m_padding[12];
    hkVector4f m_triangle[3];
};

struct QueryWrapper {
    OverlapContext* m_overlap;
    unsigned int m_continue;
};

void FUN_14195da20(QueryWrapper* self, const NodeContext& leaf)
{
    if (self->m_continue)
    {
        OverlapContext* overlap = self->m_overlap;
        ShapeVertexRefs* refs = leaf.m_node->m_shape;

        hkVector4f triangle[3];
        triangle[0] = refs->m_vertex0->m_vertex;
        triangle[1] = refs->m_vertex1->m_vertex;
        triangle[2] = refs->m_vertex2->m_vertex;

        const unsigned int result = hkcdIntersectTriangleTriangle(overlap->m_triangle, triangle);
        overlap->m_result |= result;
        if (overlap->m_result == 0)
        {
            self->m_continue = 1;
            return;
        }
    }
    self->m_continue = 0;
}
}   // namespace f4m_14195da20

// @f4 0x14195db60
namespace f4m_14195db60 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_14195db60(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t * argument5,int64_t argument6,int64_t argument7)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument5;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument6 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument7 + 0x20) + 0x30);
  return;
}
}   // namespace f4m_14195db60

// @f4 0x14195dbd0
namespace f4m_14195dbd0 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_14195dbd0(uint64_t *argument1,int64_t argument2,int64_t argument3)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument1;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);
  return;
}
}   // namespace f4m_14195dbd0

// @f4 0x14195dd90
namespace f4m_14195dd90 {
class hkgpMeshBase {
public:
    struct Triangle;
};

class hkgpMesh {
public:
    struct SortByArea {};
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSortRecursive(T* pArr, int lb, int ub, Compare cmpLess);

template <class T, class Compare>
void quickSort(T* pArr, int iSize, Compare cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x14195dd90
template void hkAlgorithm::quickSort<hkgpMeshBase::Triangle*, hkgpMesh::SortByArea>(
    hkgpMeshBase::Triangle** pArr, int iSize, hkgpMesh::SortByArea cmpLess);
}   // namespace f4m_14195dd90

// @f4 0x14195ddb0
namespace f4m_14195ddb0 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_14195e2c0(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14195ddb0
void FUN_14195ddb0(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_14195e2c0(apData, 0, count - 1, less);
}
}   // namespace f4m_14195ddb0

// @f4 0x14195ddd0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14195ddd0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_originalPosition;
    hkVector4f m_position;
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];

    __forceinline hkSimdFloat32 twiceArea() const
    {
        const Vertex* origin = m_vertices[0];
        const Vertex* second = m_vertices[1];
        const Vertex* third = m_vertices[2];
        hkVector4f edgeA;
        hkVector4f edgeB;
        edgeA.setSub(second->m_position, origin->m_position);
        edgeB.setSub(third->m_position, origin->m_position);
        hkVector4f normal;
        normal.setCross(edgeA, edgeB);
        return normal.length<3>();
    }
};

class hkgpMesh : public hkgpMeshBase
{
public:
    struct SortByArea
    {
        __forceinline bool operator()(const Triangle* left, const Triangle* right) const
        {
            const hkSimdFloat32 rightArea = right->twiceArea();
            const hkSimdFloat32 leftArea = left->twiceArea();
            return leftArea.isGreater(rightArea) != 0;
        }
    };
};

namespace hkAlgorithm
{
// src: PC_PDB_2019 0x14195ddd0
template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare)
{
sortPartition:
    {
        int right = last;
        const int middle = (first + last) >> 1;
        int left = first;
        const T pivot = values[middle];

        do
        {
            while (compare(values[left], pivot))
                ++left;
            while (compare(pivot, values[right]))
                --right;

            if (right < left)
                break;
            if (right != left)
                hkMath::swap(values[right], values[left]);
            --right;
            ++left;
        } while (left <= right);

        if (first < right)
            quickSortRecursive(values, first, right, compare);
        if (left >= last)
            return;
        first = left;
        goto sortPartition;
    }
}

template void quickSortRecursive(hkgpMeshBase::Triangle**, int, int, hkgpMesh::SortByArea);
}
}   // namespace f4m_14195ddd0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
