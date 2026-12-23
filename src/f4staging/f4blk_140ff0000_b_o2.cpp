// src/f4staging/f4blk_140ff0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140ffb070
namespace f4m_140ffb070 {
class TESIdleForm;
class ScrapHeap;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x140ffb070
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace f4m_140ffb070

// @f4 0x140ffb0d0
namespace f4m_140ffb0d0 {
struct InitializedOwner140ffb0d0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140ffb0d0* FUN_140ffb0d0(InitializedOwner140ffb0d0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140ffb0d0

// @f4 0x140ffb100
namespace f4m_140ffb100 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140ffb100(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ffb100

// @f4 0x140ffb130
namespace f4m_140ffb130 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void FUN_1407ff850(void* a_elem, const void* a_src);

struct Functor_140ffb130 {
    void* vftable;
    void* m_allocator;
};

struct Array_140ffb130 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t FUN_140ffb130(Array_140ffb130* a_this, const void* a_src) {
    Functor_140ffb130 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = FUN_141b10d80(a_this->m_o18, &functor, a_this->m_o10, 0x20);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 5);
        if (elem) {
            FUN_1407ff850(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140ffb130

// @f4 0x140ffb1c0
namespace f4m_140ffb1c0 {
void FUN_141b41ed0(BSSpinLock* lock);
void FUN_1407ff8b0(void* element);

struct FUN_140ffb1c0_Object {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	BSSpinLock lock;	// 0x28
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint8_t* data;		// 0x68
	uint64_t unk70;
	uint32_t count;		// 0x78
	uint32_t unk7C;
	uint32_t capacity;	// 0x80
};

void FUN_140ffb1c0(FUN_140ffb1c0_Object* self)
{
	FUN_141b41ed0(&self->lock);

	uint8_t* element = self->data;
	if (element != NULL) {
		uint32_t count = self->count;
		if (count != 0) {
			uintptr_t remaining = count;
			do {
				FUN_1407ff8b0(element);
				element += 0x20;
				--remaining;
			} while (remaining != 0);
		}
		self->count = 0;
		self->capacity = 0;
	} else {
		self->capacity = 0;
	}
}
}   // namespace f4m_140ffb1c0

// @f4 0x140ffb2d0
namespace f4m_140ffb2d0 {
struct Object_140ffb2d0;

// Receives the forwarded events.
struct EventSource_140ffb2d0
{
    void FUN_14000eea0(Object_140ffb2d0* object, uint32_t value);
};

struct Manager_140ffb2d0
{
    uint8_t               unk000[0x200];
    EventSource_140ffb2d0 source; // 0x200
};

extern Manager_140ffb2d0* DAT_1458cd0a0;

struct Event_140ffb2d0
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool FUN_140ffb2d0(const Event_140ffb2d0* event, Object_140ffb2d0* const* object)
{
    if (*object)
    {
        DAT_1458cd0a0->source.FUN_14000eea0(*object, event->value);
    }
    return false;
}
}   // namespace f4m_140ffb2d0

// @f4 0x140ffb320
namespace f4m_140ffb320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ffb320(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ffb320

// @f4 0x140ffb3a0
namespace f4m_140ffb3a0 {
struct DispatchObject140ffb3a0 { const void* dispatch; };
extern const char DAT_142d0e418[];
void FUN_14108a530(DispatchObject140ffb3a0* self);

void FUN_140ffb3a0(DispatchObject140ffb3a0* self)
{
    self->dispatch = DAT_142d0e418;
    FUN_14108a530(self);
}
}   // namespace f4m_140ffb3a0

// @f4 0x140ffb3c0
namespace f4m_140ffb3c0 {
class CombatArea;

// src: RTTI (slot 12 of CombatArea's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ffb3c0(CombatArea* object)
{
}
}   // namespace f4m_140ffb3c0

// @f4 0x140ffb3d0
namespace f4m_140ffb3d0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaBaseSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(CombatAreaBaseSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaBaseWrite(CombatAreaBaseSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void FUN_140d09aa0(CombatAreaBaseSaveBuffer* buffer, void* form, int unk);  // writes a form reference
void FUN_140d09eb0(CombatAreaBaseSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes
void FUN_140e8f060(void* value, CombatAreaBaseSaveBuffer* buffer);  // saves the member at +0x20

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;        // 18
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void FUN_14108be50(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer);  // the base object's save

// src: RTTI (slot 3 of CombatArea's vtable); the function's name is not known. Saves the base object, the form at
// +0x18, the 4 bytes at +0x28, the bytes at +0x2C and +0x2D, then the member at +0x20.
void FUN_140ffb3d0(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer)
{
    FUN_14108be50(area, buffer);
    FUN_140d09aa0(buffer, area->unk18, 0);
    FUN_140d09eb0(buffer, &area->unk28, 4, 4, 0);
    CombatAreaBaseWrite(buffer, area->unk2C);
    CombatAreaBaseWrite(buffer, area->unk2D);
    FUN_140e8f060(area->unk20, buffer);
}
}   // namespace f4m_140ffb3d0

// @f4 0x140ffb490
namespace f4m_140ffb490 {
class AreaBaseLoadBuffer;
void FUN_140d06bc0(AreaBaseLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void FUN_140d06e20(AreaBaseLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void FUN_140e8f110(void* value, AreaBaseLoadBuffer* buffer);                                   // loads the member at +0x20
void* FUN_140152c90(uint32_t formID);                                                          // TESForm::GetFormByID

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaLoadView {
    void* vtable;
    void* unk08;
    void* unk10;        // 10 (cleared on load)
    void* unk18;        // 18 (a form)
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void FUN_14108b4c0(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatArea's vtable); the function's name is not known. Loads the base object, clears +0x10,
// then reads the form at +0x18 (as an ID), the value at +0x28, the bytes at +0x2C and +0x2D and the member at +0x20.
void FUN_140ffb490(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer)
{
    FUN_14108b4c0(area, buffer);
    area->unk10 = 0;
    {
        uint32_t formID = 0;
        FUN_140d06bc0(buffer, &formID);
        area->unk18 = FUN_140152c90(formID);
    }
    FUN_140d06e20(buffer, &area->unk28, 4, 4);
    FUN_140d06e20(buffer, &area->unk2C, 1, 1);
    FUN_140d06e20(buffer, &area->unk2D, 1, 1);
    FUN_140e8f110(area->unk20, buffer);
}
}   // namespace f4m_140ffb490

// @f4 0x140ffb530
namespace f4m_140ffb530 {
class CombatArea;

// src: RTTI (slot 14 of CombatArea's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ffb530(CombatArea* object)
{
}
}   // namespace f4m_140ffb530

// @f4 0x140ffb540
namespace f4m_140ffb540 {
// FUN_140ffb540: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short DAT_145ad7324;
unsigned short FUN_140ffb540(void* self) { return DAT_145ad7324; }
}   // namespace f4m_140ffb540

// @f4 0x140ffb550
namespace f4m_140ffb550 {
namespace CombatMathUtilities
{
    struct Shape;
    typedef bool (*OverlapFunc)(const Shape&, const Shape&);
}

extern CombatMathUtilities::OverlapFunc** DAT_145a5cf50;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfb4;

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned short usUnused;
        unsigned char ucType;
        unsigned char ucPad;

        Shape() {}
        Shape(unsigned char aucType)
            : usUnused(0)
            , ucType(aucType)
            , ucPad(0)
        {
        }

        bool CheckOverlap(const Shape& arOther) const
        {
            return DAT_145a5cf50[ucType][arOther.ucType](*this, arOther);
        }
    };

    struct Point : public Shape
    {
        NiPoint3 Location;

        Point() {}
        Point(const NiPoint3& arLocation)
            : Shape(static_cast<unsigned char>(DAT_145a5cfb0))
        {
            Location.x = arLocation.x;
            Location.y = arLocation.y;
            Location.z = arLocation.z;
        }
    };

    struct Sphere : public Shape
    {
        NiPoint3 Center;
        float fRadius;

        Sphere() {}
        Sphere(const NiPoint3& arCenter, float afRadius)
            : Shape(static_cast<unsigned char>(DAT_145a5cfb4))
            , Center(arCenter)
            , fRadius(afRadius)
        {
        }
    };

    struct GenericShape : public Shape
    {
        unsigned char aData[0x9C];
    };
}

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    unsigned char pad08[0x28];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb550
bool CombatAreaShape::CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const
{
    return (afBufferRadius > 0.0f)
        ? Shape.CheckOverlap(CombatMathUtilities::Sphere(arLocation, afBufferRadius))
        : Shape.CheckOverlap(CombatMathUtilities::Point(arLocation));
}
}   // namespace f4m_140ffb550

// @f4 0x140ffb610
namespace f4m_140ffb610 {
// CombatAreaShape::CheckLocation  // src: PDB 1.10.155
// Minimal declaration of the argument's layout; only the space pointer is read.
struct BGSWorldLocation {
    char m_pad0[0x10];
    void* pSpace;  // +0x10
};

// CombatAreaShape  // src: RTTI
struct CombatAreaShape {
    void** m_vtable;                    // +0x00
    char m_pad[0xd0 - sizeof(void**)];
    void* pSpace;                       // +0xd0
};

typedef bool (*CheckLocationFn)(CombatAreaShape*, const BGSWorldLocation*, float);

bool FUN_140ffb610(CombatAreaShape* pShape, const BGSWorldLocation* arWorldLoc, float afBufferRadius)
{
    if (arWorldLoc->pSpace == pShape->pSpace)
        return ((CheckLocationFn)pShape->m_vtable[7])(pShape, arWorldLoc, afBufferRadius);
    return false;
}
}   // namespace f4m_140ffb610

// @f4 0x140ffb630
namespace f4m_140ffb630 {
class TESForm;
class PathingCell
{
public:
    TESForm* GetParentSpace() const;
};

class BSPathingCell : public PathingCell
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
};

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;
    virtual void Slot6();
    virtual bool Slot7(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char pad08[0x30 - 0x08];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char Shape[0xd0 - 0x30];
    TESForm* pSpace;                // 0xd0
};

// src: PC_PDB_2019 0x140ffb630
bool CombatAreaShape::CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const
{
    bool result = false;
    if (arPathingLocation.GetCell().pObject && arPathingLocation.GetCell().pObject->GetParentSpace() == pSpace)
        result = Slot7(arPathingLocation, afBufferRadius);
    return result;
}
}   // namespace f4m_140ffb630

// @f4 0x140ffb6b0
namespace f4m_140ffb6b0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
    NiPoint3 operator*(float fScale) const { return NiPoint3(x * fScale, y * fScale, z * fScale); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

class NiPoint2
{
public:
    float x;
    float y;
};

class TESForm;
class CombatController;
class BSPathingLocation;
class BGSWorldLocation;
class BGSSaveGameBuffer;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

namespace CombatMathUtilities
{
    class LineSegment
    {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class GenericShape
    {
    public:
        unsigned char pBuffer[160];  // real pdb field: raw shape storage; byte 2 holds the shape type (guess)
    };
}

// Per shape type, a row of eight operation functions; only the ones used in this unit are named (guesses).
typedef void (*ShapeSetLocationFunc)(CombatMathUtilities::GenericShape&, const NiPoint3&);
typedef bool (*ShapeCalculateIntersectionFunc)(const CombatMathUtilities::LineSegment&,
                                               const CombatMathUtilities::GenericShape&, float&, float&);
struct GenericShapeFunctions
{
    void* pUnknown00;                                     // meaning unknown
    void* pUnknown08;                                     // meaning unknown
    ShapeSetLocationFunc pSetLocation;                    // +10
    void* pUnknown18;                                     // meaning unknown
    ShapeCalculateIntersectionFunc pCalculateIntersection; // +20
    void* pUnknown28;                                     // meaning unknown
    void* pUnknown30;                                     // meaning unknown
    void* pUnknown38;                                     // meaning unknown
};
extern GenericShapeFunctions* DAT_145a5cf48;

class CombatArea : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // placeholder: not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();  // placeholder: not used here
    // The overloads are declared in reverse of their vtable order (+0x38, +0x30, +0x28).
    virtual bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
    virtual bool CheckLocation(const BGSWorldLocation& arLocation, float afRadius) const;  // guess from 0x140ffb610
    virtual bool CheckLocation(const BSPathingLocation& arLocation, float afRadius) const;
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

protected:
    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb6b0
bool CombatAreaShape::CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const
{
    bool bInside = CheckLocation(arEnd, 0.0f);
    if (!bInside)
    {
        CombatMathUtilities::LineSegment lineSegment;
        lineSegment.Start = arStart;
        lineSegment.Vector = arEnd - arStart;
        lineSegment.fSquaredLength = lineSegment.Vector.SqrLength();

        NiPoint2 fintersection;  // x: where the line enters the shape, y: where it leaves (fractions of the line)
        if (DAT_145a5cf48[Shape.pBuffer[2]].pCalculateIntersection(lineSegment, Shape, fintersection.x, fintersection.y))
            arEnd = arStart + lineSegment.Vector * fintersection.y;
        else
            arEnd = arStart;
    }
    return bInside;
}
}   // namespace f4m_140ffb6b0

// @f4 0x140ffb7f0
namespace f4m_140ffb7f0 {
class TESForm;

struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm *pSpace;
};

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned __int8 pBuffer[160];
    };

    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        void (__fastcall *pGetLocationFunction)(const Shape *, NiPoint3 *);
        void (__fastcall *pSetLocationFunction)(Shape *, const NiPoint3 *);
        bool (__fastcall *pCalculateLineIntersectionFunction)(const void *, const Shape *, float *, float *);
        bool (__fastcall *pCalculateSegmentIntersectionFunction)(const void *, const Shape *, float *, float *);
        void (__fastcall *pSaveFunction)(void *, const Shape *);
        void (__fastcall *pLoadFunction)(void *, Shape *);
        void (__fastcall *pCreateDebugGeometryFunction)(void *, const Shape *, const void *, bool);
    };
}

// The shape dispatch table, indexed by the shape type stored in the buffer.
extern CombatMathUtilities::ShapeData *DAT_145a5cf48;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CombatAreaShape
{
public:
    void *__vftable;
    char basePadding[0x28];
    CombatMathUtilities::Shape Shape;
    TESForm *pSpace;

    BGSWorldLocation *GetWorldLocation(BGSWorldLocation *result);
};

// Returns the shape's world location in the caller's buffer.  // src: PDB 1.10.155
BGSWorldLocation *CombatAreaShape::GetWorldLocation(BGSWorldLocation *result)
{
    CombatMathUtilities::Shape *pShape = &Shape;
    unsigned __int8 shapeType = pShape->pBuffer[2];
    float x, y, z;

    if (shapeType < 0xFF)
    {
        NiPoint3 shapeLocation;

        DAT_145a5cf48[shapeType].pGetLocationFunction(pShape, &shapeLocation);
        z = shapeLocation.z;
        y = shapeLocation.y;
        x = shapeLocation.x;
    }
    else
    {
        x = DAT_145c08da0;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }

    TESForm *spaceForm = pSpace;
    result->Point.x = x;
    result->Point.y = y;
    result->pSpace = spaceForm;
    result->Point.z = z;
    return result;
}
}   // namespace f4m_140ffb7f0

// @f4 0x140ffb960
namespace f4m_140ffb960 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct MessageData
{
    uint16_t unknown000;
    uint8_t unknown002;
    uint8_t unknown003;
    float x;
    float y;
    float z;
};

struct DispatchSubobject
{
    uint8_t unknown000[2];
    uint8_t unknown002;
};

struct DispatchEntry
{
    uint8_t unknown000[0x30];
    DispatchSubobject unknown030;
};

typedef void (*Handler)(DispatchSubobject* self, MessageData* data);

extern uint32_t DAT_145a5cfb0;
extern Handler** DAT_145a5cf58;

void FUN_140ffb960(DispatchEntry* object, const Vector3* position)
{
    DispatchSubobject* sub = &object->unknown030;
    uint8_t index = sub->unknown002;

    MessageData message;
    message.unknown000 = 0;
    uint32_t slotValue = DAT_145a5cfb0;
    message.x = position->x;
    message.unknown002 = slotValue;
    message.y = position->y;
    message.z = position->z;
    message.unknown003 = 0;

    uint8_t slot = slotValue;
    Handler* table = DAT_145a5cf58[index];
    table[slot](sub, &message);
}
}   // namespace f4m_140ffb960

// @f4 0x140ffb9d0
namespace f4m_140ffb9d0 {
struct Object;

struct Member30_Object
{
	char data[0xa0];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	unsigned __int64 ud0;
};

void FUN_140ffb3d0();
void FUN_1408c9cb0(unsigned __int64, void*);
void FUN_140d09aa0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140ffb9d0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140ffb3d0();
	FUN_1408c9cb0(auiArg1, &apThis->k30);
	FUN_140d09aa0(auiArg1, apThis->ud0, 0);
}
}   // namespace f4m_140ffb9d0

// @f4 0x140ffba20
namespace f4m_140ffba20 {
extern "C" void FUN_140ffb490(void* self);
extern "C" void FUN_1408c9d80(void* self, void* src);
extern "C" void FUN_140d06bc0(void* self, uint32_t* out);
extern "C" void* FUN_140152c90(uint32_t id);

struct Cls_140ffba20 {
    uint8_t unk00[0x30];
    uint8_t field30[0xa0];
    void* fieldD0;
};

extern "C" void FUN_140ffba20(Cls_140ffba20* self, void* arg)
{
    FUN_140ffb490(self);
    FUN_1408c9d80(arg, self->field30);
    uint32_t local = 0;
    FUN_140d06bc0(arg, &local);
    self->fieldD0 = FUN_140152c90(local);
}
}   // namespace f4m_140ffba20

// @f4 0x140ffba80
namespace f4m_140ffba80 {
extern uint32_t DAT_145ad7384;
extern const char DAT_142d59c00[];
extern uint32_t DAT_145ad7380;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ffba80()
{
    if ((DAT_145ad7384 & 1) == 0) {
        DAT_145ad7384 |= 1;
        DAT_145ad7380 = FUN_14108a550(DAT_142d59c00);
    }
    return DAT_145ad7380;
}
}   // namespace f4m_140ffba80

// @f4 0x140ffbf50
namespace f4m_140ffbf50 {
struct BGSSaveGameBuffer;
struct TESObjectREFR;
struct AITimer;
struct CombatMathUtilitiesShape;

struct BSPointerHandle_TESObjectREFR
{
    unsigned int bits;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* object;
};

struct TESForm
{
    virtual void Dummy();
    char pad[0x18];
};

struct BSHandleRefObject
{
    virtual void Release();
    virtual void DeleteThis();
    long refCount;
};

struct TESObjectREFR : TESForm, BSHandleRefObject
{
};

class CombatArea
{
public:
    virtual void FUN_140ffb3d0(BGSSaveGameBuffer* buffer) const;
};

class CombatAreaReference : public CombatArea
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
};

// The resolver writes a distinct smart pointer; its outputs do not alias the handle.
void __declspec(noalias) FUN_14000ab60(BSPointerHandle_TESObjectREFR& handle, NiPointer_TESObjectREFR& outPointer);
void FUN_1408c9cb0(BGSSaveGameBuffer* buffer, const CombatMathUtilitiesShape* shape);
void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);
void FUN_140e8f060(const AITimer* timer, BGSSaveGameBuffer* buffer);

// src: PC_PDB_2019 0x140ffbf50
void CombatAreaReference::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatArea::FUN_140ffb3d0(apSaveGameBuffer);
    FUN_1408c9cb0(apSaveGameBuffer, (const CombatMathUtilitiesShape*)((const char*)this + 0x30));
    FUN_140d09aa0(apSaveGameBuffer, *(TESForm**)((const char*)this + 0xd0), 0);

    TESObjectREFR* object;
    {
        BSPointerHandle_TESObjectREFR handle;
        handle.bits = *(unsigned int*)((const char*)this + 0xd8);
        NiPointer_TESObjectREFR smartPointer;
        smartPointer.object = nullptr;
        FUN_14000ab60(handle, smartPointer);
        object = smartPointer.object;
    }

    FUN_140d09aa0(apSaveGameBuffer, object, 0);
    if (object != nullptr)
    {
        BSHandleRefObject* refObject = object;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
            refObject->DeleteThis();
    }

    FUN_140e8f060((const AITimer*)((const char*)this + 0xdc), apSaveGameBuffer);
}
}   // namespace f4m_140ffbf50
