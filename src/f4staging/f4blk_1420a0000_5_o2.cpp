// src/f4staging/f4blk_1420a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1420a5720
namespace f4m_1420a5720 {
namespace Scaleform
{
namespace Render
{
template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
    }

    Matrix2x4& operator=(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
        return *this;
    }

    T& Tx() { return this->M[0][3]; }
    T& Ty() { return this->M[1][3]; }
};
} // namespace Render

template <int Stat>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

namespace AS3
{
class Traits
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    void* pReserved68;
    unsigned __int64 Flags;
    unsigned int TraitsType;

    bool IsInstanceTraits() const { return ((~static_cast<unsigned char>(Flags >> 5)) & 1) != 0; }
    unsigned int GetTraitsType() const { return TraitsType; }
};

class DisplayObject
{
public:
    virtual ~DisplayObject();
    virtual void Slot1();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
};

class Object
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    Traits* pTraits;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    DisplayObject* pDispObj;
};
} // namespace AS3

class Value
{
public:
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface();
        bool GetDisplayMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const;

        MovieImpl* pMovieRoot;
    };
};

// src: PC_PDB_2019 0x1420a5720
bool Value::ObjectInterface::GetDisplayMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const
{
    AS3::Object* pobj = static_cast<AS3::Object*>(pdata);
    AS3::Traits* ptr = pobj->pTraits;
    if ((ptr->GetTraitsType() - 0x11) < 0xC && ptr->IsInstanceTraits())
    {
        AS3::DisplayObject* pdispObj = pobj->pDispObj;
        Render::Matrix2x4<float> m = pdispObj->GetMatrix();
        m.Tx() *= 0.05f;
        m.Ty() *= 0.05f;
        *pmat = m;
        return true;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a5720

// @f4 0x1420a5840
namespace f4m_1420a5840 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a5840();
};

int BGSActionData::FUN_1420a5840() {
    return 0;
}
}   // namespace f4m_1420a5840

// @f4 0x1420a5930
namespace f4m_1420a5930 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct DoubleClickInfo
{
    uint8_t unknown000[0xc];
};

struct MouseState
{
    uint8_t unknown000[0x20];
    DoubleClickInfo unknown020[5];
};

float FUN_142936e6a(float value);

extern uint32_t DAT_142eb3cd0[];

DoubleClickInfo& FUN_1420a5930(MouseState* object, uint32_t index)
{
    uint32_t result;
    if (index > 4)
        result = (uint32_t)(int64_t)FUN_142936e6a((float)index);
    else
        result = DAT_142eb3cd0[index];
    return object->unknown020[result];
}
}   // namespace f4m_1420a5930

// @f4 0x1420a59b0
namespace f4m_1420a59b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a59b0();
};

int BGSActionData::FUN_1420a59b0() {
    return 0;
}
}   // namespace f4m_1420a59b0

// @f4 0x1420a59c0
namespace f4m_1420a59c0 {
struct SubObject_1420a59c0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Created_1420a59c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Owner_1420a59c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SubObject_1420a59c0* unk20;
    uint8_t unk28[0xa8];
    Created_1420a59c0* unkd0;
};

struct Guard_1420a59c0 {
    void* unk00;
    uint32_t unk08;
};

struct Temp_1420a59c0;

Guard_1420a59c0* FUN_1421e5df0(Owner_1420a59c0* owner);
void FUN_1421e8e70(Owner_1420a59c0* owner, void* value);
Created_1420a59c0* FUN_1420ff060(void* source);
void FUN_14210ecb0(void* object);
Temp_1420a59c0* FUN_1421e4ca0(Owner_1420a59c0* owner);
void FUN_1421ceb60(Temp_1420a59c0* temp, int first, int second);
void FUN_14207ab70(Temp_1420a59c0* temp, void* callback);

Created_1420a59c0* FUN_1420a59c0(Owner_1420a59c0* owner)
{
    if (owner->unkd0 == 0) {
        Guard_1420a59c0* guard = FUN_1421e5df0(owner);
        if (guard) {
            ++guard->unk08;
            FUN_1421e8e70(owner, 0);
        }

        Created_1420a59c0* created = FUN_1420ff060(owner->unk20->unk10);

        Created_1420a59c0* previous = owner->unkd0;
        if (previous)
            FUN_14210ecb0(previous);
        owner->unkd0 = created;

        Temp_1420a59c0* temp = FUN_1421e4ca0(owner);
        FUN_1421ceb60(temp, 0, 1);
        FUN_14207ab70(temp, owner->unkd0->unk20);

        if (guard) {
            FUN_1421e8e70(owner, guard);
            FUN_14210ecb0(guard);
        }
    }
    return owner->unkd0;
}
}   // namespace f4m_1420a59c0

// @f4 0x1420a5aa0
namespace f4m_1420a5aa0 {
struct Tag {};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    char pad0[0x8];
    void* m8; // +0x8
    bool m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

void FUN_142080fd0(void*, void*, void*, Object2*);

static inline void Advance(Object4*& cursor, __int64& index)
{
    index = index + 1;
    cursor = (Object4*)((uint8_t*)cursor + 0x40);
}

void FUN_1420a5aa0(Object* apArg1, int apArg2, void* apArg3, Tag)
{
    void* out = apArg3;
    void* __restrict limit = apArg3;
    Object2* __restrict table;
    Object2* entry;
    void* node;
    __int64 index;
    Object4* cursor;
    entry = 0;
    table = (Object2*)&apArg1->m30;
    if ((&table->m0)[0])
    {
        node = &table->m0->m10;
        limit = (&table->m0->m8)[0];
        cursor = (Object4*)node;
        index = 0;
        do
        {
            if ((unsigned __int64)cursor->m0 != -2)
            {
                goto L_32;
            }
            {
                __int64& index_in1 = index;
                Object4*& cursor_in1 = cursor;
                cursor_in1 = (Object4*)((uint8_t*)cursor_in1 + 0x40);
                index_in1 = index_in1 + 1;
            }
        } while (((unsigned __int64)(index)) <= (unsigned __int64)limit);
        L_32: ;
        entry = table;
    }
    FUN_142080fd0(out, ((char*)entry->m0) + ((((unsigned __int64)(uint32_t)apArg2) << 6) + 0x30), limit, table);
}
}   // namespace f4m_1420a5aa0

// @f4 0x1420a5b50
namespace f4m_1420a5b50 {
// src: PC_PDB_2019 0x1420a5b50

namespace Scaleform
{
namespace GFx
{

class Value;
class ObjectInterface;

namespace AS3
{

class Value
{
};

namespace Impl
{

class SparseArray
{
public:
    const AS3::Value& At(unsigned __int64 aIndex) const;
};

}  // namespace Impl

class MovieRoot
{
public:
    void ASValue2GFxValue(const AS3::Value& arValue, GFx::Value* pval) const;
};

}  // namespace AS3

class Value
{
    friend class ObjectInterface;   // the interface releases a managed value before overwriting it

protected:
    void ReleaseManagedValue();

public:
    void* m_pObjectInterface;      // +0x00
    union
    {
        unsigned int m_kType;  // +0x08

        struct
        {
            unsigned int m_uiPadType : 6;
            unsigned int m_bManaged : 1;
            unsigned int m_uiTypeRest : 25;
        };
    };

    unsigned int m_uiTypePad;      // +0x0C
    char m_kValue[0x08];           // +0x10
    unsigned __int64 m_uiDataAux;  // +0x18
};

class MovieImpl
{
public:
    char m_kUnused00[0x18];         // +0x00
    AS3::MovieRoot* pASMovieRoot;   // +0x18
};

class ObjectInterface
{
public:
    bool GetElement(void* pdata, unsigned int idx, Value* pval) const;

private:
    char m_kUnused00[0x08];
    MovieImpl* m_pMovieRoot;  // +0x08
};

bool ObjectInterface::GetElement(void* pdata, unsigned int idx, Value* pval) const
{
    const bool bManaged = (pval->m_bManaged != 0);

    if (bManaged)
        pval->ReleaseManagedValue();

    pval->m_kType = 0;

    const char* pArray = (const char*)pdata + 0x40;

    if (idx >= *(const unsigned int*)pArray)
        return false;

    AS3::MovieRoot* const pRoot = m_pMovieRoot->pASMovieRoot;
    const AS3::Value& kValue = ((const AS3::Impl::SparseArray*)pArray)->At(idx);

    pRoot->ASValue2GFxValue(kValue, pval);

    return true;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420a5b50

// @f4 0x1420a5c10
namespace f4m_1420a5c10 {
namespace Scaleform { namespace Render {
template<class T> class Matrix3x4Data {
public:
    T M[3][4];
};
template<class T> class Matrix3x4 : public Matrix3x4Data<T> {
    void GetEulerAngles(T* eX, T* eY, T* eZ) const;
public:
    Matrix3x4(const Matrix3x4& other) { memcpy(M, other.M, sizeof(M)); }
    void NormalizeColumn(int col) {
        T x = M[0][col], y = M[1][col], z = M[2][col];
        T inv = T(1) / sqrtf(x*x + y*y + z*z);
        M[0][col] *= inv;
        M[1][col] *= inv;
        M[2][col] *= inv;
    }
};
template<>
// src: PC_PDB_2019 0x1420a5c10
void Matrix3x4<float>::GetEulerAngles(float* eX, float* eY, float* eZ) const {
    Matrix3x4 copy(*this);
    copy.NormalizeColumn(0);
    copy.NormalizeColumn(1);
    copy.NormalizeColumn(2);
    if (copy.M[1][0] > 0.998f) {
        if (eY) *eY = atan2f(copy.M[0][2],copy.M[2][2]);
        if (eZ) *eZ = 1.57079632679f;
        if (eX) *eX = 0;
    } else if (copy.M[1][0] < -0.998f) {
        if (eY) *eY = atan2f(copy.M[0][2],copy.M[2][2]);
        if (eZ) *eZ = -1.57079632679f;
        if (eX) *eX = 0;
    } else {
        if (eY) *eY = atan2f(-copy.M[2][0],copy.M[0][0]);
        if (eX) *eX = atan2f(-copy.M[1][2],copy.M[1][1]);
        if (eZ) *eZ = asinf(copy.M[1][0]);
    }
}
}}
}   // namespace f4m_1420a5c10

// @f4 0x1420a5ff0
namespace f4m_1420a5ff0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a5ff0();
};

int BGSActionData::FUN_1420a5ff0() {
    return 0;
}
}   // namespace f4m_1420a5ff0
