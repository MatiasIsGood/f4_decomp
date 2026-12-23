// src/f4staging/f4blk_142270000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422734e0
namespace f4m_1422734e0 {
// GFx::Button vftables (DisplayObject part, second part)
extern const void* const DAT_142edfa80[];
extern const void* const DAT_142edfe30[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace Render
    {
        class TreeContainer;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };
    }

    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;
        class InteractiveObject;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class Scale9Grid : public Render::Rect<float>
        {
        };

        // stand-in: only the fields reached here
        class ButtonDef
        {
        public:
            Scale9Grid* GetScale9Grid() const { return pScale9Grid; }

            void* unk00[10];
            Scale9Grid* pScale9Grid;
            bool Menu;
        };

        // stand-in: the vftable at 0x18 is stored by hand
        class InteractiveObject
        {
        public:
            enum
            {
                Flag_TrackAsMenu = 0x4000
            };

            InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
            virtual void vf00();

            void SetTrackAsMenuFlag(bool v)
            {
                if (v)
                    Flags |= Flag_TrackAsMenu;
                else
                    Flags &= ~Flag_TrackAsMenu;
            }

            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[19];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        // The game's Button vftables (DAT_142edfa80 / DAT_142edfe30) have no symbol-map names,
        // so the ctor stores them by hand.
        class __declspec(novtable) Button : public InteractiveObject
        {
        public:
            struct CharToRec;
            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec> Characters;
            };

            Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id);

            virtual void SetScale9Grid(const Render::Rect<float>& gr);

            ButtonDef* pDef;
            StateCharacters States[4];
            int LastMouseFlags;
            int mMouseFlags;
            int MouseState;
        };

        // src: PC_PDB_2019 0x1422734e0
        Button::Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id)
            : InteractiveObject(pbindingDefImpl, pasRoot, parent, id), pDef((*reinterpret_cast<const void* const**>(this) = DAT_142edfa80, vfptr18 = DAT_142edfe30, def))
        {
            LastMouseFlags = 0;
            mMouseFlags = 0;
            MouseState = 0;
            Render::Rect<float> r = def->GetScale9Grid() ? *def->GetScale9Grid() : Render::Rect<float>();
            SetScale9Grid(r);
            SetTrackAsMenuFlag(pDef->Menu);
        }
    }
}
}   // namespace f4m_1422734e0

// @f4 0x142273bd0
namespace f4m_142273bd0 {
// src: PC_PDB_2019 0x142273bd0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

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

        // src: PDB 1.10.155 (base, constructors, SetRect, assignment)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            explicit Rect(T value) { SetRect(value, value); }
            Rect(const Rect& other) { SetRect(other); }

            void SetRect(T sizeX, T sizeY) { SetRect(0, 0, sizeX, sizeY); }
            void SetRect(T newX1, T newY1, T newX2, T newY2)
            {
                this->x1 = newX1;
                this->y1 = newY1;
                this->x2 = newX2;
                this->y2 = newY2;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, Prepend, operators)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1.0f;
                this->M[0][1] = 0.0f;
                this->M[0][2] = 0.0f;
                this->M[0][3] = 0.0f;
                this->M[1][0] = 0.0f;
                this->M[1][1] = 1.0f;
                this->M[1][2] = 0.0f;
                this->M[1][3] = 0.0f;
            }

            void SetMatrix(const Matrix2x4& other)
            {
                this->M[0][0] = other.M[0][0];
                this->M[0][1] = other.M[0][1];
                this->M[0][2] = other.M[0][2];
                this->M[0][3] = other.M[0][3];
                this->M[1][0] = other.M[1][0];
                this->M[1][1] = other.M[1][1];
                this->M[1][2] = other.M[1][2];
                this->M[1][3] = other.M[1][3];
            }

            // the other transform applies first, then this one
            Matrix2x4& Prepend(const Matrix2x4& other)
            {
                const Matrix2x4 old = *this;
                this->M[0][0] = old.M[0][0] * other.M[0][0] + old.M[0][1] * other.M[1][0];
                this->M[1][0] = old.M[1][0] * other.M[0][0] + old.M[1][1] * other.M[1][0];
                this->M[0][1] = old.M[0][0] * other.M[0][1] + old.M[0][1] * other.M[1][1];
                this->M[1][1] = old.M[1][0] * other.M[0][1] + old.M[1][1] * other.M[1][1];
                this->M[0][2] = this->M[1][2] = 0;
                this->M[0][3] = old.M[0][0] * other.M[0][3] + old.M[0][1] * other.M[1][3] + old.M[0][3];
                this->M[1][3] = old.M[1][0] * other.M[0][3] + old.M[1][1] * other.M[1][3] + old.M[1][3];
                return *this;
            }

            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }
            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }
            const Matrix2x4& operator*=(const Matrix2x4& other) { return Prepend(other); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots GetMatrix and GetBounds)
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
            virtual Render::RectF GetBounds(const Render::Matrix2x4<float>& transform) const;
        };

        // src: PDB 1.10.155 (GetBoundsOfRecord)
        class Button
        {
        public:
            Render::RectF GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const;
        };

        Render::RectF Button::GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const
        {
            // without a character the record has empty bounds
            Render::RectF result(0);
            Render::Matrix2x4<float> m;

            if (pch)
            {
                // the record's bounds in the given space: the character's own matrix comes first
                m = transform;
                m *= pch->GetMatrix();
                result = pch->GetBounds(m);
            }

            return result;
        }
    }
}
}   // namespace f4m_142273bd0

// @f4 0x142273f70
namespace f4m_142273f70 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Button.cpp, Button::GetFocusRect;
//      Src/Render/Render_Types2D.h (Rect), Src/Render/Render_Matrix2x4.h (Matrix2x4)
// src: PC_PDB_2019 0x142273f70

namespace Scaleform { namespace Render {

extern __declspec(align(16)) const float DAT_142c68f30[4];
extern __declspec(align(16)) const float DAT_142c4c7e0[4];

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator = (const Rect<T> &r) { SetRect(r); return *this; }
    inline bool IsNull() const { return (x2 == x1) && (y2 == y1); }
};
typedef Rect<float> RectF;

template<typename T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template<>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    float M[2][4];
};

template<typename T> class Matrix2x4;

template<>
class Matrix2x4<float> : public Matrix2x4Data<float>
{
public:
    inline Matrix2x4()
    {
        _mm_store_ps(&M[0][0], _mm_load_ps(DAT_142c68f30));
        _mm_store_ps(&M[1][0], _mm_load_ps(DAT_142c4c7e0));
    }
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

class Button
{
public:
    typedef Render::Matrix2F Matrix;
    typedef Render::RectF RectF;
    enum ButtonState
    {
        Up = 0,
        Over = 1,
        Down = 2,
        Hit = 3
    };
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual RectF GetBounds(const Matrix &transform) const;
    virtual RectF GetFocusRect() const;
    RectF GetBoundsOfState(const Matrix &transform, ButtonState state) const;
};

Button::RectF Button::GetFocusRect() const
{
    Matrix m;
    RectF tempRect;
    if (!(tempRect = GetBoundsOfState(m, Hit)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Down)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Over)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Up)).IsNull())
        return tempRect;
    return GetBounds(m);
}

}}
}   // namespace f4m_142273f70
