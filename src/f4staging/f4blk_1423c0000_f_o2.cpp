// src/f4staging/f4blk_1423c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <math.h>

// @f4 0x1423cf090
namespace f4m_1423cf090 {
struct RefObj {
    char pad[0x18];
    int refCount;
};

struct Status {
    int code;
    RefObj* obj;
};

struct Source {
    char pad[0x28];
    void* ptr;
};

struct Holder {
    char pad[0x80];
    void* obj;
};

Status* FUN_14205fb80(Status* out, int code, void* obj);
void FUN_1420d83f0(void* a, Status* b);
void FUN_1421aca00(RefObj* obj);

void FUN_1423cf090(Source* src) {
    Status st;
    void* o = ((Holder*)src->ptr)->obj;
    FUN_1420d83f0(o, FUN_14205fb80(&st, 1001, o));
    RefObj* obj = st.obj;
    if (--obj->refCount == 0)
        FUN_1421aca00(obj);
}
}   // namespace f4m_1423cf090

// @f4 0x1423cf0e0
namespace f4m_1423cf0e0 {
struct Vec3_1423cf0e0 {
    double x;
    double y;
    double z;
};

struct Obj_1423cf0e0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    Vec3_1423cf0e0 position;
};

struct Ref_1423cf0e0 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Holder_1423cf0e0 {
    uint8_t unk00[8];
    Ref_1423cf0e0* ref;
};

void* FUN_14205fb80(void* out, int type, void* arg);
void FUN_1420d8800(void* arg, void* result);
void FUN_1421aca00(Ref_1423cf0e0* ref);

void FUN_1423cf0e0(Obj_1423cf0e0* obj, void* unused, Obj_1423cf0e0* other)
{
    if (other == 0)
    {
        void* inner = *(void**)((uint8_t*)obj->unk28 + 0x80);
        Holder_1423cf0e0 holder;
        void* result = FUN_14205fb80(&holder, 0x3f1, inner);
        FUN_1420d8800(inner, result);
        Ref_1423cf0e0* ref = holder.ref;
        if (--ref->refCount == 0)
            FUN_1421aca00(ref);
    }
    else
    {
        obj->position.x -= other->position.x;
        obj->position.y -= other->position.y;
        obj->position.z -= other->position.z;
    }
}
}   // namespace f4m_1423cf0e0

// @f4 0x1423cf170
namespace f4m_1423cf170 {
void FUN_1423cf190(void* apThis, void** apOut);

void** FUN_1423cf170(void* apThis, void** apOut)
{
	*apOut = 0;
	FUN_1423cf190(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cf170

// @f4 0x1423cf2c0
namespace f4m_1423cf2c0 {
void FUN_1423cf2e0(void* apThis, void** apOut);

void** FUN_1423cf2c0(void* apThis, void** apOut)
{
	*apOut = 0;
	FUN_1423cf2e0(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cf2c0

// @f4 0x1423cf2e0
namespace f4m_1423cf2e0 {
extern const void* const DAT_142f0ae30[];

namespace Scaleform
{
namespace Render
{
// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Point3
{
public:
    Point3() {}
    template <class V> explicit Point3(const V& o) : x(o.x), y(o.y), z(o.z) {}
    Point3(T x, T y, T z) : x(x), y(y), z(z) {}
    T x, y, z;
};

// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Matrix4x4
{
public:

    Matrix4x4(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void SetTranslation(const Point3<T>& p) { M[0][3] = p.x; M[1][3] = p.y; M[2][3] = p.z; }
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }

    Point3<T> Transform(const Point3<T>& point) const
    {
        const T x = M[0][0] * point.x + M[0][1] * point.y + M[0][2] * point.z + M[0][3];
        const T y = M[1][0] * point.x + M[1][1] * point.y + M[1][2] * point.z + M[1][3];
        const T z = M[2][0] * point.x + M[2][1] * point.y + M[2][2] * point.z + M[2][3];
        return Point3<T>(x, y, z);
    }

    T M[4][4];
};
}

namespace GFx
{
class DisplayObject;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3
{
// src: PC_PDB_2019 0x1420d8800
class VM
{
public:
    enum ErrorID
    {
        NullPointerError = 1009
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID id;
        ASString message;
    };

    void ThrowUninitializedError(const Error& error) throw();
};

// src: PC_PDB_2019 0x142080150
class Traits
{
public:
    void* Alloc() const;

    const void* vftable;
    void* pMemoryHeap;
    void* pAllocator;
    void* pCollector;
    unsigned refCount;
    unsigned flags;
    void* pParent;
    void* pConstructor;
    void* pNamespace;
    void* pTypeInfo;
    void* pBindings;
    void* pSlots;
    void* pSlotNames;
    void* pVTable;
    void* pInterfaces;
    void* pDomain;
    void* pScope;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (refCount & 0x3fffff)
        {
            --refCount;
            ReleaseInternal();
        }
    }

protected:
    const void* vftable;
    void* pNext;
    void* pPrev;
    void* pCollector;
    mutable unsigned refCount;

private:
    void ReleaseInternal() const;
};

// src: PC_PDB_2019 0x1423cf2e0
template <class T>
class SPtr
{
public:
    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
                if (tagged & 1)
                    pObject = reinterpret_cast<T*>(tagged - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019 0x142166f40
class Object : public RefCountBaseGC<328>
{
protected:
    explicit Object(InstanceTraits::Traits& traits) throw();

public:
    InstanceTraits::Traits* pTraits;
    void* pPrototype;
    void* pDynamicSlots;
};
}

namespace fl_geom
{
// src: PC_PDB_2019 0x1423cf2e0
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) throw()
        : Object(traits)
    {
        vftable = DAT_142f0ae30;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

    double x;
    double y;
    double z;
    double w;
};

// src: PC_PDB_2019 0x1423cf2e0
class Matrix3D : public fl::Object
{
public:
    void deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v);

private:
    Render::Matrix4x4<double> mat4;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x1423cf2e0
void Matrix3D::deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v)
{
    if (!v)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::NullPointerError, vm));
        return;
    }

    Render::Point3<double> vp; vp.x = v->x; vp.y = v->y; vp.z = v->z;
    Render::Matrix4x4<double> mat4NoTrans = mat4;
    mat4NoTrans.Tx() = mat4NoTrans.Ty() = mat4NoTrans.Tz() = 0.0;
    const Render::Point3<double> point = mat4NoTrans.Transform(vp);

    InstanceTraits::Traits& traits = *v->pTraits;
    Vector3D* transformed = new (traits.Alloc()) Vector3D(traits);
    transformed->x = point.x;
    transformed->y = point.y;
    transformed->z = point.z;
    result.Pick(transformed);
}
}
}
}
}
}
}   // namespace f4m_1423cf2e0

// @f4 0x1423cf550
namespace f4m_1423cf550 {
struct FUN_1423cf550_Part
{
    uint8_t data[8];
};

double FUN_1423c9b00(FUN_1423cf550_Part* part);

// Reasoned: writes the value of the part at 0x40.
struct FUN_1423cf550_Owner
{
    void FUN_1423cf550(double* out);

    uint8_t            unk00[0x40];
    FUN_1423cf550_Part part; // 0x40
};

void FUN_1423cf550_Owner::FUN_1423cf550(double* out)
{
    *out = FUN_1423c9b00(&part);
}
}   // namespace f4m_1423cf550

// @f4 0x1423cf570
namespace f4m_1423cf570 {
struct Point_1423cf570
{
    uint8_t unk00[0x40];
    double  x; // 0x40
    double  y; // 0x48
};

struct Object_1423cf570
{
    void FUN_1423cf570(double* distance, const Point_1423cf570* a, const Point_1423cf570* b);
};

void Object_1423cf570::FUN_1423cf570(double* distance, const Point_1423cf570* a, const Point_1423cf570* b)
{
    double dy = a->y - b->y;
    double dx = a->x - b->x;
    *distance = sqrt(dx * dx + dy * dy);
}
}   // namespace f4m_1423cf570

// @f4 0x1423cf5b0
namespace f4m_1423cf5b0 {
// Writes the distance between the double-precision positions (+40) of two points to the result.

struct DoublePoint
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double x;        // 40
	double y;        // 48
	double z;        // 50
};

struct PointMath
{
	void FUN_1423cf5b0(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second);
};

void PointMath::FUN_1423cf5b0(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second)
{
	double dy = a_first->y - a_second->y;
	double dx = a_first->x - a_second->x;
	double dz = a_first->z - a_second->z;
	*a_result = sqrt(dx * dx + dy * dy + dz * dz);
}
}   // namespace f4m_1423cf5b0

// @f4 0x1423cf600
namespace f4m_1423cf600 {
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct  // src: PDB 1.10.155

struct ASStringNode_1423cf600
{
	char pad[0x18];
	int RefCount;
};

struct ErrorMessage_1423cf600
{
	ASStringNode_1423cf600* pNode;
};

struct VMError_1423cf600
{
	int ID;
	char pad[4];
	ErrorMessage_1423cf600 Message;
};

struct Traits_1423cf600
{
	char pad[0x80];
	void* pVM;
};

extern "C" {
VMError_1423cf600* FUN_14205fb80(VMError_1423cf600* error, int id, void* pVM);
void FUN_1420d8800(void* pVM, VMError_1423cf600* error);
void FUN_1421aca00(ASStringNode_1423cf600* pNode);
}

struct Vector3D_1423cf600
{
	char pad[0x28];
	Traits_1423cf600* pTraits;
	char pad2[0x10];
	double x;
	double y;
	double z;

	void dotProduct(double* result, Vector3D_1423cf600* a);
};

void Vector3D_1423cf600::dotProduct(double* result, Vector3D_1423cf600* a)
{
	if (!a)
	{
		void* pVM = pTraits->pVM;
		VMError_1423cf600 error;
		VMError_1423cf600* errorPtr = FUN_14205fb80(&error, 0x3f1, pVM);
		FUN_1420d8800(pVM, errorPtr);
		ASStringNode_1423cf600* pNode = error.Message.pNode;
		if (--pNode->RefCount == 0)
			FUN_1421aca00(pNode);
		return;
	}
	*result = a->y * y + a->x * x + a->z * z;
}
}   // namespace f4m_1423cf600

// @f4 0x1423cf690
namespace f4m_1423cf690 {
struct FUN_1423cf690_Shared {
    char unknown0[0x18];
    int32_t count;
};

struct FUN_1423cf690_Message {
    void* unknown0;
    FUN_1423cf690_Shared* data;
};

struct FUN_1423cf690_Machine;

struct FUN_1423cf690_Context {
    char unknown0[0x80];
    FUN_1423cf690_Machine* machine;
};

struct FUN_1423cf690_Value {
    char unknown0[0x28];
    FUN_1423cf690_Context* context;
    char unknown30[0x10];
    double first;
    double second;

    void FUN_1423cf690(bool* result, FUN_1423cf690_Value* other);
};

void* FUN_14205fb80(FUN_1423cf690_Message* message, uint32_t code, FUN_1423cf690_Machine* machine);
void FUN_1420d8800(FUN_1423cf690_Machine* machine, void* error);
void FUN_1421aca00(FUN_1423cf690_Shared* data);

// Compares the two values into the result flag; a missing other value raises the script error 0x3f1 instead.
void FUN_1423cf690_Value::FUN_1423cf690(bool* result, FUN_1423cf690_Value* other)
{
    if (!other) {
        FUN_1423cf690_Machine* machine = context->machine;
        FUN_1423cf690_Message message;
        FUN_1420d8800(machine, FUN_14205fb80(&message, 0x3f1, machine));
        FUN_1423cf690_Shared* data = message.data;
        if (--data->count == 0) {
            FUN_1421aca00(data);
        }
        return;
    }
    *result = first == other->first && second == other->second;
}
}   // namespace f4m_1423cf690

// @f4 0x1423cf720
namespace f4m_1423cf720 {
// src: PC_PDB_2019 0x1423cf720
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::equals(bool& result, Rectangle* toCompare)
{
    if (!toCompare)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    result = x == toCompare->x && y == toCompare->y && width == toCompare->width && height == toCompare->height;
}

} }

} } }
}   // namespace f4m_1423cf720

// @f4 0x1423cf870
namespace f4m_1423cf870 {
struct Record_1423cf870
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void FUN_1423cf870(const Record_1423cf870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf870

// @f4 0x1423cf960
namespace f4m_1423cf960 {
struct Record_1423cf960
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void FUN_1423cf960(const Record_1423cf960* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf960

// @f4 0x1423cfa30
namespace f4m_1423cfa30 {
void FUN_1423cfa50(void* apThis, void** apOut);

void** FUN_1423cfa30(void* apThis, void** apOut)
{
	*apOut = 0;
	FUN_1423cfa50(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cfa30

// @f4 0x1423cfed0
namespace f4m_1423cfed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Matrix
{
public:
    void identity(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;
};

// src: STRING "identity" (method of the ActionScript class flash.geom.Matrix)
void Matrix::identity(const Value&)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
}

}
}
}
}
}
}   // namespace f4m_1423cfed0

// @f4 0x1423cff90
namespace f4m_1423cff90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Rectangle
{
public:
    void inflate(const Value& result, double dx, double dy);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double height;
    double width;
    double x;
    double y;
};

// src: STRING "inflate" (method of the ActionScript class flash.geom.Rectangle)
void Rectangle::inflate(const Value&, double dx, double dy)
{
    x -= dx;
    width += dx * 2.0;
    y -= dy;
    height += dy * 2.0;
}

}
}
}
}
}
}   // namespace f4m_1423cff90

// @f4 0x1423cffe0
namespace f4m_1423cffe0 {
// src: reasoned name for the two incoming coordinate adjustments.
struct CoordinateUpdate {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double horizontal;
    double vertical;
};

struct UpdateReceiver;

// src: reasoned name for the object that provides the message receiver.
struct UpdateContext {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    UpdateReceiver* receiver;
};

// src: reasoned name for the state holding the coordinates and offsets.
struct CoordinateState {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    UpdateContext* context;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double verticalOffset;
    double horizontalOffset;
    double horizontalRemaining;
    double verticalRemaining;
};

// src: reasoned name for the reference-counted message data.
struct UpdateReference {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    int32_t refCount;
};

// src: reasoned name for the message passed to the receiver.
struct UpdateMessage {
    void* payload;
    UpdateReference* reference;
};

UpdateMessage* FUN_14205fb80(UpdateMessage* message, int32_t id, UpdateReceiver* receiver);
void FUN_1420d8800(UpdateReceiver* receiver, const UpdateMessage* message);
void FUN_1421aca00(UpdateReference* reference);

// src: reasoned name based on the paired coordinate adjustments.
void ApplyCoordinateUpdate(CoordinateState* state, void*, const CoordinateUpdate* update)
{
    if (!update)
    {
        UpdateReceiver* receiver = state->context->receiver;
        UpdateMessage message;
        FUN_1420d8800(receiver, FUN_14205fb80(&message, 1009, receiver));
        UpdateReference* reference = message.reference;
        if (--reference->refCount == 0)
        {
            FUN_1421aca00(reference);
        }
    }
    else
    {
        const double horizontal = update->horizontal;
        const double vertical = update->vertical;
        state->horizontalRemaining -= horizontal;
        state->horizontalOffset += horizontal * 2.0;
        state->verticalRemaining -= vertical;
        state->verticalOffset += vertical * 2.0;
    }
}
}   // namespace f4m_1423cffe0
