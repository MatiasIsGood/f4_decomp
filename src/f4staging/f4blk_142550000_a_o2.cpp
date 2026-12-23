// src/f4staging/f4blk_142550000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14255a170
namespace f4m_14255a170 {
// src: PC_PDB_2019 0x14255a170
enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

struct AngleSinCos
{
    float cosAngle;
    float sinAngle;

    AngleSinCos(float cosine, float sine) : cosAngle(cosine), sinAngle(sine) {}

    AngleSinCos(const AngleSinCos& other) : cosAngle(other.cosAngle), sinAngle(other.sinAngle) {}

    AngleSinCos& operator=(const AngleSinCos& other)
    {
        cosAngle = other.cosAngle;
        sinAngle = other.sinAngle;
        return *this;
    }

    AngleSinCos() {}

    AngleSinCos operator+(const AngleSinCos& step) const
    {
        AngleSinCos result;
        result.cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        result.sinAngle = cosAngle * step.sinAngle + sinAngle * step.cosAngle;
        return result;
    }

    void Advance(const AngleSinCos& step)
    {
        const float oldCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle = oldCosine * step.sinAngle + sinAngle * step.cosAngle;
    }

    void Rotate(const AngleSinCos& step)
    {
        const float originalCosine = cosAngle;
        cosAngle = cosAngle * step.cosAngle - sinAngle * step.sinAngle;
        sinAngle *= step.cosAngle;
        sinAngle += originalCosine * step.sinAngle;
    }
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;


    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION direction)
        : Start(start), End(end), Dir(direction)
    {
    }

    float GetAngleLength() const;
};

// src: reasoned names for the edge handle and its position
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle
{
    const void* navmesh;
    unsigned short triangleIndex;
    __declspec(align(8)) unsigned int edgeIndex;

    BSFastNavmeshEdgeHandle() {}

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other)
        : navmesh(other.navmesh), triangleIndex(other.triangleIndex), edgeIndex(other.edgeIndex)
    {
    }

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        navmesh = other.navmesh;
        triangleIndex = other.triangleIndex;
        edgeIndex = other.edgeIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

struct Sphere
{
    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x14255a170
struct BSPathSmootherPOV
{
    enum POV_TYPE : int;

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

namespace BSPathSmootherRayCast
{
bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation& location,
                                 const Sphere& sphere, const AngleSinCosArc& arc,
                                 BSFastNavmeshEdgeLocation& result);
}

namespace
{
struct WaterNodeAndTangentModifyFunctor;

template <class ModifyFunctor>
struct NodeAndTangentFunctor;
}

typedef NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> WaterNodeAndTangentFunctor;
void FUN_14255a570(WaterNodeAndTangentFunctor& functor, const AngleSinCos& angle,
                   ANGLE_DIRECTION direction, const BSPathSmootherPOV& pov,
                   const BSFastNavmeshEdgeLocation& location);

namespace
{
// src: PC_PDB_2019 0x14255a170
template <class Functor>
bool IterateOverArc(Functor& arFunctor, const BSPathSmootherPOV& arPOV,
                    const AngleSinCosArc& arArc,
                    const BSFastNavmeshEdgeLocation& arEntryLocation,
                    const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle)
{
    bool success = true;
    FUN_14255a570(arFunctor, arArc.Start, arArc.Dir, arPOV, arEntryLocation);
    float angleLength = arArc.GetAngleLength();
    if (angleLength > afStepAngle)
    {
        unsigned int stepCount = static_cast<unsigned int>(angleLength / afStepAngle);
        float stepAngle = arArc.Dir == COUNTERCLOCKWISE
                              ? angleLength / static_cast<float>(stepCount + 1)
                              : -(angleLength / static_cast<float>(stepCount + 1));
        float cosine = cosf(stepAngle);
        AngleSinCos step(cosine, sinf(stepAngle));
        BSFastNavmeshEdgeLocation currentLocation = arEntryLocation;
        AngleSinCosArc currentArc(arArc.Start, arArc.Start + step, arArc.Dir);
        for (unsigned int index = 0; index < stepCount && success; ++index)
        {
            BSFastNavmeshEdgeLocation newNodeLocation;
            success = BSPathSmootherRayCast::SimpleCheckArcAgainstNavMesh(
                currentLocation, arPOV.SphereData, currentArc, newNodeLocation);
            if (success)
            {
                FUN_14255a570(arFunctor, currentArc.End, arArc.Dir, arPOV, newNodeLocation);
                currentArc.Start.Rotate(step);
                currentLocation = newNodeLocation;
            }
            currentArc.End.Advance(step);
        }
    }
    if (success)
        FUN_14255a570(arFunctor, arArc.End, arArc.Dir, arPOV, arExitLocation);
    return success;
}

template bool IterateOverArc(WaterNodeAndTangentFunctor&, const BSPathSmootherPOV&,
                             const AngleSinCosArc&, const BSFastNavmeshEdgeLocation&,
                             const BSFastNavmeshEdgeLocation&, float);
}
}   // namespace f4m_14255a170

// @f4 0x14255a450
namespace f4m_14255a450 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14255a450();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14255a450()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14255a450

// @f4 0x14255a570
namespace f4m_14255a570 {
extern "C" const float DAT_145c08da8;

struct BSFastNavmeshEdgeHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
    __declspec(align(8)) uint32_t uiEdgeIndex;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arHandle)
        : pNavmesh(arHandle.pNavmesh), usTriangleIndex(arHandle.usTriangleIndex),
          uiEdgeIndex(arHandle.uiEdgeIndex)
    {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshEdgeHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }
};

struct BSPathSmootherPOV
{
    enum POV_TYPE { SpherePOV };

    POV_TYPE eType;
    struct Sphere
    {
        NiPoint3 Center;
        float fRadius;
    } SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

struct AngleSinCos
{
    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& arLocation);

private:
    uint64_t storage[6];
};

class BSPathingNode
{
public:
    ~BSPathingNode();

private:
    uint64_t storage[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);

    unsigned int GetSize() const { return this->size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }

    T& Last()
    {
        const unsigned int count = this->size;
        T* pItems = static_cast<T*>(this->data);
        return pItems[count - 1];
    }

    void RemoveLast()
    {
        (*this)[GetSize() - 1].~T();
        --this->size;
    }
};

namespace
{
    struct WaterNodeAndTangentModifyFunctor
    {
        bool operator()(BSPathingNode& arNode) const;
    };

    template <class T>
    struct NodeAndTangentFunctor
    {
        bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                        const BSPathSmootherPOV& arPOV,
                        const BSFastNavmeshEdgeLocation& arLocation) const;

        BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
        const T* pModify;
    };

    struct Tangent
    {
        const NiPoint3& vector;

        operator NiPoint3() const
        {
            NiPoint3 point = { vector.x, vector.y, vector.z };
            return point;
        }
    };

    // src: PC_PDB_2019 0x14255a570
    template <>
    bool NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>::operator()(
        const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
        const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation = arLocation;
        NiPoint3 tangent;
        tangent.z = DAT_145c08da8;
        tangent.x = arAngle.fSin;
        tangent.y = arAngle.fCos;
        if (aeDir == COUNTERCLOCKWISE)
            tangent.x = -tangent.x;
        else
            tangent.y = -tangent.y;

        const float scale = arPOV.SphereData.fRadius * 3.0f;
        tangent.x *= scale;
        tangent.y *= scale;
        tangent.z *= scale;

        const Tangent scaled = { tangent };
        pNodes->Add<BSPathingLocation, NiPoint3>(BSPathingLocation(newNodeLocation), scaled);
        const bool result = (*pModify)(pNodes->Last());
        if (!result)
            pNodes->RemoveLast();
        return result;
    }
}
}   // namespace f4m_14255a570

// @f4 0x14255a7c0
namespace f4m_14255a7c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* FUN_14255a7c0(unsigned int flags);
};

void* IPathingNodeGenerator::FUN_14255a7c0(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a7c0

// @f4 0x14255a810
namespace f4m_14255a810 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* FUN_14255a810(unsigned int flags);
};

void* ISmoothingRayValidator::FUN_14255a810(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a810

// @f4 0x14255a860
namespace f4m_14255a860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* FUN_14255a860(unsigned int flags);
};

void* IPathingNodeGenerator::FUN_14255a860(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a860

// @f4 0x14255a8b0
namespace f4m_14255a8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* FUN_14255a8b0(unsigned int flags);
};

void* ISmoothingRayValidator::FUN_14255a8b0(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a8b0

// @f4 0x14255a900
namespace f4m_14255a900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathingNodeGenerator, vtable slot 0 is its scalar deleting destructor)
class IPathingNodeGenerator
{
public:
	virtual ~IPathingNodeGenerator() {}

	void* FUN_14255a900(unsigned int flags);
};

void* IPathingNodeGenerator::FUN_14255a900(unsigned int flags)
{
	this->IPathingNodeGenerator::~IPathingNodeGenerator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a900

// @f4 0x14255a950
namespace f4m_14255a950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISmoothingRayValidator, vtable slot 0 is its scalar deleting destructor)
class ISmoothingRayValidator
{
public:
	virtual ~ISmoothingRayValidator() {}

	void* FUN_14255a950(unsigned int flags);
};

void* ISmoothingRayValidator::FUN_14255a950(unsigned int flags)
{
	this->ISmoothingRayValidator::~ISmoothingRayValidator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14255a950

// @f4 0x14255a9a0
namespace f4m_14255a9a0 {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& other) : BSFastNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x14255a9a0
template <>
unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(const BSFastNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSFastNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSFastNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace f4m_14255a9a0

// @f4 0x14255aa30
namespace f4m_14255aa30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
unsigned char FUN_141b10e10(void*, void*, void*, int, int, int);

int FUN_14255aa30(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned char result = FUN_141b10e10(&apArg1->m18, &tmp, value2, value, apArg2, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
        sub->m20 = apArg3->m20;
    }
    return result;
}
}   // namespace f4m_14255aa30

// @f4 0x14255aae0
namespace f4m_14255aae0 {
void FUN_1424cae30(void* item);  // destroys one 0x48-byte item

struct Item_14255aae0 {
    char bytes[0x48];
};

struct Array_14255aae0 {
    void* unused0;
    Item_14255aae0* data;
    void* unused10;
    uint32_t count;
};

// Removes the last 0x48-byte item of the array: destroys it with FUN_1424cae30, then lowers the count.
void FUN_14255aae0(Array_14255aae0* array)
{
    FUN_1424cae30(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_14255aae0

// @f4 0x14255ab20
namespace f4m_14255ab20 {
class FloatSink_14255ab20 {
public:
    virtual void unk00();
    virtual void unk08(float value);
};

void FUN_14255ab20(const float* values, FloatSink_14255ab20* sink)
{
    for (uint64_t outer = 7; outer != 0; --outer) {
        for (uint64_t inner = 4; inner != 0; --inner) {
            sink->unk08(*values);
            values += 1;
        }
    }
}
}   // namespace f4m_14255ab20

// @f4 0x14255ab90
namespace f4m_14255ab90 {
class Source_14255ab90;

class Source_14255ab90
{
public:
    virtual void unk00();
    virtual void unk08(void* dest);
};

void FUN_14255ab90(void* dest, Source_14255ab90* source)
{
    uint32_t* out = (uint32_t*)dest;
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 4; ++j)
            source->unk08(&out[j]);
        out += 4;
    }
}
}   // namespace f4m_14255ab90

// @f4 0x14255ac00
namespace f4m_14255ac00 {
struct Cls_14255ac00 {
    uint8_t unk00[8];
    float unk08[28];
    float unk78;
    float unk7c;
};

struct Vtbl_14255ac00 {
    void (*unk00)(void* self, void* arg);
    void (*unk08)(void* self, float value);
};

extern "C" void FUN_14255ac00(Cls_14255ac00* self, Vtbl_14255ac00** obj)
{
    Vtbl_14255ac00* v = *obj;
    v->unk00(obj, self);
    float* p = self->unk08;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vtbl_14255ac00* v2 = *obj;
            v2->unk08(obj, *p);
            ++p;
        }
    }
    Vtbl_14255ac00* v3 = *obj;
    v3->unk08(obj, self->unk78);
    Vtbl_14255ac00* v4 = *obj;
    v4->unk08(obj, self->unk7c);
}
}   // namespace f4m_14255ac00

// @f4 0x14255acb0
namespace f4m_14255acb0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void FUN_14255acb0(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  

  (*reinterpret_cast<const StoredCallback1*>(*argument2))((uint64_t)(argument2), (uint64_t)(argument1));

  value1 = argument1 + 8;

  value2 = 7;

  do {

    value3 = 4;

    do {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(value1));

      value1 = value1 + 4;

      value3 = value3 + -1;

    } while (value3 != 0);

    value2 = value2 + -1;

  } while (value2 != 0);

  (*reinterpret_cast<const StoredCallback3*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));

                    

                    

  (*reinterpret_cast<const StoredCallback4*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x7c));

  return;

}
}   // namespace f4m_14255acb0

// @f4 0x14255ad60
namespace f4m_14255ad60 {
struct FUN_14255ad60_Struct {
    float unk00;
    float unk04;
    float unk08;
};

struct FUN_14255ad60_VTable {
    void* unk00;
    void (*unk08)(void* self, float value);
};

struct FUN_14255ad60_Target {
    FUN_14255ad60_VTable* vtable;
};

extern "C" void FUN_14255ad60(FUN_14255ad60_Struct* self, FUN_14255ad60_Target* target)
{
    FUN_14255ad60_VTable* vtable = target->vtable;
    vtable->unk08(target, self->unk00);
    vtable = target->vtable;
    vtable->unk08(target, self->unk04);
    vtable = target->vtable;
    vtable->unk08(target, self->unk08);
}
}   // namespace f4m_14255ad60

// @f4 0x14255adb0
namespace f4m_14255adb0 {
struct Stream_14255adb0 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the record's three 32-bit values through the stream's second virtual function, one after the other.
void FUN_14255adb0(uint32_t* values, Stream_14255adb0* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace f4m_14255adb0

// @f4 0x14255ae00
namespace f4m_14255ae00 {
// Virtual-slot interface used by the walk below. The call site reads the
// vfptr at +0 and dispatches through slot 1 (offset +8) with the element
// pointer in the second argument.
class ElementVisitor {
public:
    virtual void v00();
    virtual void v01(int* element);
};

// Walks seven groups of four consecutive 32-bit elements and offers each
// element to the visitor. Always reports success.
bool FUN_14255ae00(ElementVisitor* self, int* p) {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            self->v01(p);
            ++p;
        }
    }
    return true;
}
}   // namespace f4m_14255ae00

// @f4 0x14255ae70
namespace f4m_14255ae70 {
struct Cls_14255ae70 {
    void** vtable;
};

extern "C" bool FUN_14255ae70(Cls_14255ae70* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls_14255ae70*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace f4m_14255ae70

// @f4 0x14255aee0
namespace f4m_14255aee0 {
struct Cls_14255aee0 {
    virtual bool FUN_0000(uint32_t* value);
};

extern "C" bool FUN_14255aee0(Cls_14255aee0* self, uint32_t* data)
{
    uint32_t* rbx = data;
    uint64_t ebp = 7;
    do {
        uint64_t edi = 4;
        do {
            void** vtable = *reinterpret_cast<void***>(self);
            typedef bool (*Fn)(Cls_14255aee0*, uint32_t*);
            Fn fn = reinterpret_cast<Fn>(vtable[1]);
            fn(self, rbx);
            rbx += 1;
            --edi;
        } while (edi != 0);
        --ebp;
    } while (ebp != 0);
    return true;
}
}   // namespace f4m_14255aee0

// @f4 0x14255af50
namespace f4m_14255af50 {
struct Cls_14255ae70 {
    void** vtable;
};

extern "C" bool FUN_14255af50(Cls_14255ae70* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls_14255ae70*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace f4m_14255af50

// @f4 0x14255afc0
namespace f4m_14255afc0 {
struct FloatWriter {
    virtual void Finish();
    virtual void WriteFloat(float value);
};

struct Vector3 {
    float x;
    float y;
    float z;
    void FUN_14255afc0(FloatWriter* writer) const;
};

void Vector3::FUN_14255afc0(FloatWriter* writer) const
{
    writer->WriteFloat(x);
    writer->WriteFloat(y);
    return writer->WriteFloat(z);
}
}   // namespace f4m_14255afc0
