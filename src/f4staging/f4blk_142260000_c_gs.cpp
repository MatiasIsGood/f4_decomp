// src/f4staging/f4blk_142260000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14226c070
namespace f4m_14226c070 {
// src: PC_PDB_2019 0x14226c070 (function name, class names)
// src: PDB 1.10.155 (local names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructor)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect(NoInitType) {}
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, operator=, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetMatrix(const Matrix2x4& matrix)
            {
                M[0][0] = matrix.M[0][0];
                M[0][1] = matrix.M[0][1];
                M[0][2] = matrix.M[0][2];
                M[0][3] = matrix.M[0][3];
                M[1][0] = matrix.M[1][0];
                M[1][1] = matrix.M[1][1];
                M[1][2] = matrix.M[1][2];
                M[1][3] = matrix.M[1][3];
            }

            const Matrix2x4& operator=(const Matrix2x4& matrix)
            {
                SetMatrix(matrix);
                return *this;
            }

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> result(Rect<float>::NoInit);
                EncloseTransform(&result, r);
                return result;
            }
        };
    }

    namespace GFx
    {
        class Sprite;

        // src: PDB 1.10.155 (slots)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (slots, GetFocusRect)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual Render::Rect<float> GetFocusRect() const { return GetBounds(Render::Matrix2x4<float>()); }
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual void unknown3b0();
            virtual void unknown3b8();
            virtual Sprite* GetHitArea() const;
            virtual void unknown3c8();
            virtual void unknown3d0();
            virtual void unknown3d8();
        };

        // src: PDB 1.10.155 (base, GetFocusRect)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual Render::Rect<float> GetFocusRect() const;
        };

        Render::Rect<float> Sprite::GetFocusRect() const
        {
            // the hit area installed on this sprite gives its focus rectangle, in this sprite's space
            Sprite* hitArea = GetHitArea();
            Render::Matrix2x4<float> thisToHitAreaTransform;

            if (hitArea)
            {
                thisToHitAreaTransform = hitArea->GetMatrix();

                Render::Rect<float> haRect = hitArea->GetFocusRect();
                return thisToHitAreaTransform.EncloseTransform(haRect);
            }
            return DisplayObjContainer::GetFocusRect();
        }
    }
}
}   // namespace f4m_14226c070

// @f4 0x14226c370
namespace f4m_14226c370 {
namespace Scaleform {
namespace Render {
template <class T> class RectData {
public:
    T x1, y1, x2, y2;
};

template <class T> class __declspec(align(16)) Rect : public RectData<T> {
public:
    Rect() { _mm_store_ps(&this->x1, _mm_setzero_ps()); }
    Rect(const Rect& other) {
        this->x1 = other.x1;
        this->y1 = other.y1;
        this->x2 = other.x2;
        this->y2 = other.y2;
    }
};
}

namespace GFx {
class Scale9Grid {
public:
    Render::Rect<float> Rect;
};

class SpriteDef {
public:
    unsigned char characterAndButtonRecords[80];
    Scale9Grid* pScale9Grid;
    Render::Rect<float> GetScale9Grid() const;
};

// src: PC_PDB_2019 0x14226c370
Render::Rect<float> SpriteDef::GetScale9Grid() const {
    return pScale9Grid ? pScale9Grid->Rect : Render::Rect<float>();
}
}
}
}   // namespace f4m_14226c370
