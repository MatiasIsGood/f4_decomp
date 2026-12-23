// src/f4staging/f4blk_1420f0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420faf90
namespace f4m_1420faf90 {
// src: PC_PDB_2019 0x1420faf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Abs)
        template <typename Number>
        inline const Number Abs(const Number value)
        {
            return (value >= 0) ? value : -value;
        }
    }

    namespace Render
    {
        template <class T> struct RectData;
        template <class T> class Rect;
        template <class T> class Point;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Point<float>
        {
        public:
            Point(float xPos, float yPos) : x(xPos), y(yPos) {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members)
        template <>
        struct RectData<float>
        {
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, HCenter, VCenter, Center)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect() {}

            float HCenter() const { return (x2 + x1) / 2; }
            float VCenter() const { return (y2 + y1) / 2; }
            Point<float> Center() const { return Point<float>(HCenter(), VCenter()); }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, both EncloseTransform forms)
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

            void EncloseTransform(Rect<float>* bounds, const Rect<float>& area) const;

            Rect<float> EncloseTransform(const Rect<float>& area) const
            {
                Rect<float> bounds;
                EncloseTransform(&bounds, area);
                return bounds;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (the destructor in slot 0, the Matrix type, both GetLevelMatrix forms)
        class DisplayObjectBase
        {
        public:
            typedef Render::Matrix2x4<float> Matrix;

            virtual ~DisplayObjectBase();

            void GetLevelMatrix(Matrix* matrix) const;
            Matrix GetLevelMatrix() const
            {
                Matrix matrix;
                GetLevelMatrix(&matrix);
                return matrix;
            }
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, virtual slot 93); the slots this function does not call are named by their vtable
        // offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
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
            virtual void unknown1e8();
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
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual Render::Rect<float> GetFocusRect() const;
        };

        // src: PDB 1.10.155 (class, operator())
        class AutoTabSortFunctor
        {
        public:
            bool operator()(const InteractiveObject* a, const InteractiveObject* b) const;
        };

        // The order of tab stops when none are set: by rows from the top (bounds whose top edges, bottom edges or
        // centres lie within 20 of each other share a row), and within a row from the left.
        bool AutoTabSortFunctor::operator()(const InteractiveObject* a, const InteractiveObject* b) const
        {
            DisplayObjectBase::Matrix ma = a->GetLevelMatrix();
            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
            Render::Rect<float> aRect = ma.EncloseTransform(a->GetFocusRect());
            Render::Rect<float> bRect = mb.EncloseTransform(b->GetFocusRect());

            Render::Point<float> midpointA = aRect.Center();
            Render::Point<float> midpointB = bRect.Center();

            if (Alg::Abs(aRect.y1 - bRect.y1) <= 20.0f || Alg::Abs(aRect.y2 - bRect.y2) <= 20.0f ||
                Alg::Abs(midpointA.y - midpointB.y) <= 20.0f)
            {
                return midpointA.x < midpointB.x;
            }
            return midpointA.y < midpointB.y;
        }
    }
}
}   // namespace f4m_1420faf90
