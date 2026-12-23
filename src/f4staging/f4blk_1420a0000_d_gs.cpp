// src/f4staging/f4blk_1420a0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420adc50
namespace f4m_1420adc50 {
// src: PC_PDB_2019 0x1420adc50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Point;
        template <class T> class Size;
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline float PixelsToTwips<float>(float value)
        {
            return value * 20;
        }

        // src: PDB 1.10.155 (members, default constructor)
        template <>
        class Point<float>
        {
        public:
            Point() {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Size<float>
        {
        public:
            Size(float width, float height) : Width(width), Height(height) {}

            float Width;
            float Height;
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

        // src: PDB 1.10.155 (base, constructor, SetRect, Contains)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect(float left, float top, const Size<float>& size) { SetRect(left, top, size); }
            Rect(const Rect& rect) { SetRect(rect); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }
            void SetRect(float left, float top, const Size<float>& size)
            {
                SetRect(left, top, left + size.Width, top + size.Height);
            }

            bool Contains(const Point<float>& pt) const
            {
                return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
            }
        };

        // src: PDB 1.10.155 (members)
        template <>
        class RectData<unsigned long>
        {
        public:
            unsigned long x1;
            unsigned long y1;
            unsigned long x2;
            unsigned long y2;
        };

        // src: PDB 1.10.155 (base, Width, Height)
        template <>
        class Rect<unsigned long> : public RectData<unsigned long>
        {
        public:
            unsigned long Width() const { return x2 - x1; }
            unsigned long Height() const { return y2 - y1; }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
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

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* mat) const;
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };
    }

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <>
    class Ptr<GFx::ImageResource>
    {
    public:
        GFx::ImageResource* operator->() const { return pObject; }
        operator GFx::ImageResource*() const { return pObject; }

        GFx::ImageResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, member, TopMostResult, TopMostDescr, GetParent, TransformPointToLocal)
        class DisplayObjectBase
        {
        public:
            enum TopMostResult
            {
                TopMost_Found = 1,
                TopMost_FoundNothing = 2,
                TopMost_Continue = 3
            };

            struct TopMostDescr
            {
                InteractiveObject* pResult;
                uint8_t unknown008[0x20];
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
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
            virtual bool GetVisible() const;
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

            InteractiveObject* GetParent() const { return pParent; }

            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt, bool applyPersp = true,
                                       const Render::Matrix2x4<float>* mat = 0) const;

            uint8_t unknown008[0x30];
            InteractiveObject* pParent;
            uint8_t unknown040[0x50];
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x38];
            };

            // src: PDB 1.10.155 (bases, member)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

                Ptr<ImageResource> pImage;
            };

            DisplayObjectBase::TopMostResult AvmBitmap::GetTopMostMouseEntity(const Render::Point<float>& pt,
                                                                            TopMostDescr* pdescr)
            {
                if (!GetVisible())
                {
                    return TopMost_FoundNothing;
                }

                if (pImage)
                {
                    Render::Point<float> p;
                    TransformPointToLocal(&p, pt);

                    Render::Rect<unsigned long> rect = pImage->GetImage()->GetRect();
                    Render::Rect<float> r(0, 0, Render::Size<float>(Render::PixelsToTwips(float(rect.Width())),
                                                                    Render::PixelsToTwips(float(rect.Height()))));
                    Render::Image* img = pImage->GetImage()->GetAsImage();
                    if (img)
                    {
                        Render::Matrix2x4<float> m;
                        img->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(r));
                    }
                    if (r.Contains(p))
                    {
                        pdescr->pResult = GetParent();
                        return TopMost_Found;
                    }
                }

                return TopMost_FoundNothing;
            }
        }
    }
}
}   // namespace f4m_1420adc50
