// src/f4staging/f4blk_142140000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421480b0
namespace f4m_1421480b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_1421480b0(Object* apArg1)
{
    if (apArg1->m288 != 0)
    {
        FUN_14210ec90(apArg1->m288);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421480b0

// @f4 0x142148110
namespace f4m_142148110 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb990[];
void FUN_14210ead0(void*);

void FUN_142148110(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142148110

// @f4 0x142148150
namespace f4m_142148150 {
struct Interface_142147d80;

class RefCounted_142148150
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

extern void* DAT_142ebba58;
void FUN_14210ec90(Interface_142147d80*);
void FUN_142326900(void* object);

void FUN_142148150(unsigned char* self)
{
    RefCounted_142148150* a = *(RefCounted_142148150**)(self + 0xe8);
    if (a)
        a->unk10();

    RefCounted_142148150* b = *(RefCounted_142148150**)(self + 0xe0);
    if (b)
        b->unk10();

    void** vtableSlot = (void**)(self + 0xc0);
    *vtableSlot = &DAT_142ebba58;

    RefCounted_142148150* c = *(RefCounted_142148150**)(self + 0xb8);
    if (c)
        c->unk10();

    RefCounted_142148150* d = *(RefCounted_142148150**)(self + 0xb0);
    if (d)
        d->unk10();

    void* e = *(void**)(self + 0xa8);
    if (e)
        FUN_14210ec90((Interface_142147d80*)e);

    FUN_142326900(self);
}
}   // namespace f4m_142148150

// @f4 0x1421481d0
namespace f4m_1421481d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb990[];
void FUN_14210ead0(void*);

void FUN_1421481d0(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421481d0

// @f4 0x142148260
namespace f4m_142148260 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};

void FUN_142147d00(__int64);
void FUN_14233c810(__int64);
__int64 FUN_14233c840(__int64);

void FUN_142148260(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr5;
    __int64 ptr = *(__int64*)((char*)obj + 0x37160);
    if (ptr != 0) {
        ((VObject*)ptr)->Unk_02();
    }
    unsigned int count = 506;
    __int64 ptr2 = obj + 225640;
    do {
        ptr2 += -120;
        FUN_14233c840(ptr2 + -8);
        ptr3 = *(__int64*)ptr2;
        if (ptr3 != 0) {
            ((VObject2*)ptr3)->Unk_02();
        }
        --count;
    } while ((int)count >= 0);
    unsigned int count2 = 1286;
    __int64 ptr4 = obj + 164800;
    do {
        ptr4 += -128;
        FUN_14233c810(ptr4 + -8);
        ptr5 = *(__int64*)ptr4;
        if (ptr5 != 0) {
            ((VObject3*)ptr5)->Unk_02();
        }
        --count2;
    } while ((int)count2 >= 0);
    FUN_142147d00(obj);
}
}   // namespace f4m_142148260

// @f4 0x142148320
namespace f4m_142148320 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void FUN_14233c840();

struct ID3D11PixelShader
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct FragShaderDesc;

struct FragShader
{
    const FragShaderDesc* pDesc;
    ID3D11PixelShader* pProg;
};

void FUN_142148320(FragShader* const object)
{
    FUN_14233c840();
    ID3D11PixelShader* shader = object->pProg;
    if (shader != NULL)
        shader->unknown010();
}
}   // namespace f4m_142148320

// @f4 0x142148370
namespace f4m_142148370 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142148370(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148370

// @f4 0x1421483b0
namespace f4m_1421483b0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_1421483b0(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421483b0

// @f4 0x1421483f0
namespace f4m_1421483f0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_1421483f0(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421483f0

// @f4 0x142148430
namespace f4m_142148430 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142148430(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148430

// @f4 0x142148470
namespace f4m_142148470 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142148470(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148470

// @f4 0x1421484b0
namespace f4m_1421484b0 {
struct RefTarget_1421484b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_1421484b0 {
    RefTarget_1421484b0* target;
};

RefHolder_1421484b0* FUN_1421484b0(RefHolder_1421484b0* holder, RefTarget_1421484b0* value)
{
    RefTarget_1421484b0* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_1421484b0

// @f4 0x1421484f0
namespace f4m_1421484f0 {
struct RefCounted_1421484f0
{
    uint64_t unk00;
    uint16_t refCount;   
};

struct Holder_1421484f0
{
    RefCounted_1421484f0* ptr;   
};

void FUN_1423271e0(RefCounted_1421484f0* ptr);

Holder_1421484f0* FUN_1421484f0(Holder_1421484f0* holder, RefCounted_1421484f0* value)
{
    if (value != 0)
        ++value->refCount;

    RefCounted_1421484f0* current = holder->ptr;
    if (current != 0)
        FUN_1423271e0(current);

    holder->ptr = value;
    return holder;
}
}   // namespace f4m_1421484f0

// @f4 0x142148540
namespace f4m_142148540 {
// src: PC_PDB_2019 0x142148540
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class FenceWrapper;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::D3D1x::FenceWrapper>;
}
}   // namespace f4m_142148540

// @f4 0x142148580
namespace f4m_142148580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142148580(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142148580

// @f4 0x1421485c0
namespace f4m_1421485c0 {
// src: PC_PDB_2019 0x1421485c0
namespace Scaleform
{
	namespace Render
	{
		class RenderBufferManager;
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::RenderBufferManager>;
}
}   // namespace f4m_1421485c0

// @f4 0x142148600
namespace f4m_142148600 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142148600(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142148600

// @f4 0x142148640
namespace f4m_142148640 {
struct RefTarget_142148640 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_142148640 {
    RefTarget_142148640* target;
};

RefHolder_142148640* FUN_142148640(RefHolder_142148640* holder, RefTarget_142148640* value)
{
    RefTarget_142148640* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_142148640

// @f4 0x142148680
namespace f4m_142148680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void* FUN_142148680(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142148680

// @f4 0x1421486c0
namespace f4m_1421486c0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_1421486c0(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421486c0

// @f4 0x142148700
namespace f4m_142148700 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142148700(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142148700

// @f4 0x142148740
namespace f4m_142148740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142148740(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142148740

// @f4 0x142148780
namespace f4m_142148780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142148780(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142148780

// @f4 0x1421487c0
namespace f4m_1421487c0 {
// src: PC_PDB_2019 0x1421487c0
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class TextureManager;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::D3D1x::TextureManager>;
}
}   // namespace f4m_1421487c0

// @f4 0x142148800
namespace f4m_142148800 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142148800(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142148800

// @f4 0x142148860
namespace f4m_142148860 {
// src: PC_PDB_2019 0x142148860
struct Pair { volatile unsigned __int64 a, b; };
Pair* FUN_142148860(Pair* self, const Pair* other) {
    Pair tmp;
    tmp.a = self->a; tmp.b = self->b;
    tmp.a = self->a; tmp.b = self->b;
    return self;
}
}   // namespace f4m_142148860

// @f4 0x142148890
namespace f4m_142148890 {
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
// The ref-count base is not copied: RefCountImplCore declares an empty
// operator=, so the compiler-generated assignment of the derived class keeps
// the base's volatile RefCount and returns the destination.
// src: PC_PDB_2019 0x142148890

namespace Scaleform
{
    // RefCountImplCore holds the RefCount value shared by all ref-count
    // implementations. Its virtual destructor gives every ref-counted object
    // the vtable pointer that leads the copied block.
    class RefCountImplCore
    {
    protected:
        volatile int RefCount;

    public:
        // Reference counted objects start out with RefCount value of 1.
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(RefCountImplCore const&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        int GetRefCount() const { return RefCount; }

        // Direct delete calls on reference counted objects are not allowed
        // unless they come in internally from Release.
        static void checkInvalidDelete(RefCountImplCore*) {}

        // Base class ref-count content should not be copied.
        void operator=(RefCountImplCore const&) {}
    };

    // Thread-safe reference counting, the implementation used by default.
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // Adds the new/delete overrides with stat tracking to a ref-count
    // implementation; the base must be one of the RefCountImpl classes.
    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // The game links this instantiation, and with it the assignment operator
    // the compiler generates for it.
    typedef RefCountBaseStatImpl<RefCountImpl, 65>& (RefCountBaseStatImpl<RefCountImpl, 65>::*AssignRef)(
        RefCountBaseStatImpl<RefCountImpl, 65> const&);
    AssignRef s_assignRefCountBaseStat = &RefCountBaseStatImpl<RefCountImpl, 65>::operator=;
}
}   // namespace f4m_142148890

// @f4 0x1421488c0
namespace f4m_1421488c0 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl& operator=(const RefCountImpl&) { return *this; }
};

class RefCountVImpl : public RefCountImplCore {
public:
    void FUN_14210ebf0();
    void FUN_14210ec90();
};

template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {};

template <class Derived, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType> {};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr& operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->FUN_14210ebf0();
        }
        if (pObject) {
            pObject->FUN_14210ec90();
        }
        pObject = src.pObject;
        return *this;
    }
};

namespace Render {

class StereoImplBase : public RefCountVImpl {};

class HAL;

enum StereoDisplay {
    StereoCenter = 0
};

template <typename T>
struct __declspec(align(16)) Matrix2x4Data {
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4& operator=(const Matrix2x4& o) {
        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix3x4Data {
    T M[3][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> {
public:
    Matrix3x4& operator=(const Matrix3x4& o) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix4x4Data {
    T M[4][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4& operator=(const Matrix4x4& o) {
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct RectData {
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Rect : public RectData<T> {
public:
    void SetRect(T l, T t, T r, T b) {
        this->x1 = l;
        this->y1 = t;
        this->x2 = r;
        this->y2 = b;
    }

    Rect& operator=(const Rect& r) {
        SetRect(r.x1, r.y1, r.x2, r.y2);
        return *this;
    }
};

class MatrixState : public RefCountBase<MatrixState, 65> {
public:
    Matrix2x4<float> View2D;
    Matrix3x4<float> View3D;
    Matrix4x4<float> Proj3D;
    Matrix4x4<float> Proj3DLeft;
    Matrix4x4<float> Proj3DRight;
    Matrix2x4<float> User;
    Matrix2x4<float> User3D;
    Matrix2x4<float> Orient2D;
    Matrix4x4<float> Orient3D;
    Rect<int> ViewRectOriginal;
    Rect<int> ViewRect;
    Matrix2x4<float> UserView;
    Matrix4x4<float> UVPO;
    Matrix4x4<float> ViewRectCompensated3D;
    bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;
    Matrix2x4<float> FullViewportMVP;

    MatrixState& operator=(const MatrixState& __that);
};

// src: PC_PDB_2019 0x1421488c0
MatrixState& MatrixState::operator=(const MatrixState& __that) {
    RefCountBase<MatrixState, 65>::operator=(__that);
    View2D = __that.View2D;
    View3D = __that.View3D;
    Proj3D = __that.Proj3D;
    Proj3DLeft = __that.Proj3DLeft;
    Proj3DRight = __that.Proj3DRight;
    User = __that.User;
    User3D = __that.User3D;
    Orient2D = __that.Orient2D;
    Orient3D = __that.Orient3D;
    ViewRectOriginal = __that.ViewRectOriginal;
    ViewRect = __that.ViewRect;
    UserView = __that.UserView;
    UVPO = __that.UVPO;
    ViewRectCompensated3D = __that.ViewRectCompensated3D;
    UVPOChanged = __that.UVPOChanged;
    OrientationSet = __that.OrientationSet;
    S3DDisplay = __that.S3DDisplay;
    S3DImpl = __that.S3DImpl;
    pHAL = __that.pHAL;
    FullViewportMVP = __that.FullViewportMVP;
    return *this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421488c0
