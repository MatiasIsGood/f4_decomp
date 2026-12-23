// src/f4staging/f4blk_1420c0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1420cf910
namespace f4m_1420cf910 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = static_cast<T>(1);
        this->M[0][1] = static_cast<T>(0);
        this->M[0][2] = static_cast<T>(0);
        this->M[0][3] = static_cast<T>(0);
        this->M[1][0] = static_cast<T>(0);
        this->M[1][1] = static_cast<T>(1);
        this->M[1][2] = static_cast<T>(0);
        this->M[1][3] = static_cast<T>(0);
    }

    Matrix2x4(const Matrix2x4<T>& m) {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
    }

    bool IsValid() const;
};

}

namespace GFx {

class MovieImpl;

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void SetMatrix(const Render::Matrix2x4<float>& m);

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
    void SetGeomData(const GeomDataType& geomData);
};

namespace AS3 {

struct Traits {
    uint8_t pad00[0x70];
    uint8_t Flags;
    uint8_t pad71[7];
    uint32_t TraitsType;

    bool IsInstanceTraits() const {
        return (Flags & 0x20) == 0;
    }
};

struct Object {
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectBase* pDispObj;
};

}

class Value {
public:
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        MovieImpl* pMovieRoot;

        bool SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat);
    };
};

// src: PC_PDB_2019 0x1420cf910
bool Value::ObjectInterface::SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat) {
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    AS3::Traits* tr = obj->pTraits;
    if (tr->TraitsType - 0x11 >= 0xC || !tr->IsInstanceTraits()) {
        return false;
    }
    DisplayObjectBase* pdispObj = obj->pDispObj;
    if (!mat.IsValid()) {
        return false;
    }

    Render::Matrix2x4<float> m(mat);
    m.M[0][3] *= 20.0f;
    m.M[1][3] *= 20.0f;
    pdispObj->SetMatrix(m);

    DisplayObjectBase::GeomDataType geomData;
    pdispObj->GetGeomData(geomData);
    geomData.X = static_cast<int>(mat.M[0][3]);
    geomData.Y = static_cast<int>(mat.M[1][3]);
    geomData.XScale = sqrt(static_cast<double>(mat.M[0][0]) * static_cast<double>(mat.M[0][0]) +
                           static_cast<double>(mat.M[1][0]) * static_cast<double>(mat.M[1][0])) * 100.0;
    geomData.YScale = sqrt(static_cast<double>(mat.M[0][1]) * static_cast<double>(mat.M[0][1]) +
                           static_cast<double>(mat.M[1][1]) * static_cast<double>(mat.M[1][1])) * 100.0;
    geomData.Rotation = atan2(static_cast<double>(mat.M[1][0]), static_cast<double>(mat.M[0][0])) * 180.0 / 3.14159265358979323846;
    pdispObj->SetGeomData(geomData);
    return true;
}

}
}
}   // namespace f4m_1420cf910
