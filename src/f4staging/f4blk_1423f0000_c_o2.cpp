// src/f4staging/f4blk_1423f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423fcbb0
namespace f4m_1423fcbb0 {
// src: PC_PDB_2019 0x1423fcbb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        struct ImageSwizzlerContext;
        class ImageData;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor, ToColor32)
        class Color
        {
        public:
            Color() {}

            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T sizeX, T sizeY) : Width(sizeX), Height(sizeY) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructors, Intersects, IntersectRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = this->y1 = this->x2 = this->y2 = 0; }

            Rect(T minX, T minY, T maxX, T maxY)
            {
                this->x1 = minX;
                this->y1 = minY;
                this->x2 = maxX;
                this->y2 = maxY;
            }

            // true when the two rectangles overlap or touch
            bool Intersects(const Rect<T>& other) const
            {
                if (this->y2 >= other.y1 && other.y2 >= this->y1)
                {
                    if (other.x2 >= this->x1 && this->x2 >= other.x1)
                    {
                        return true;
                    }
                }
                return false;
            }

            // writes the common part of both rectangles; false when they are apart
            bool IntersectRect(Rect<T>* out, const Rect<T>& other) const
            {
                if (!Intersects(other))
                {
                    return false;
                }
                out->x1 = (this->x1 > other.x1) ? this->x1 : other.x1;
                out->x2 = (this->x2 > other.x2) ? other.x2 : this->x2;
                out->y1 = (this->y1 > other.y1) ? this->y1 : other.y1;
                out->y2 = (this->y2 > other.y2) ? other.y2 : this->y2;
                return true;
            }
        };

        // src: PDB 1.10.155 (members, GetSize)
        struct ImagePlane
        {
            Size<unsigned long> GetSize() const { return Size<unsigned long>(Width, Height); }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (member, GetSize)
        class ImageData
        {
        public:
            Size<unsigned long> GetSize() const { return pPlanes[0].GetSize(); }

            uint8_t unknown000[0x10];
            ImagePlane* pPlanes;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (slots 0-5)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& state, unsigned int row);
            // the compiler lays out overloads in reverse order: Color goes to slot 4, unsigned long to slot 3
            virtual void SetPixelInScanline(ImageSwizzlerContext& state, unsigned int column, Color value);
            virtual void SetPixelInScanline(ImageSwizzlerContext& state, unsigned int column, unsigned long value);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& state, unsigned int column);
        };

        struct ImagePlane;

        // src: PDB 1.10.155 (members, constructor, CacheScanline, SetPixelInScanline)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& converter, ImageData* image)
                : Swizzler(converter), pCurrentScanline(0), pImage(image), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            void CacheScanline(unsigned int row) { Swizzler.CacheScanline(*this, row); }
            void SetPixelInScanline(unsigned int column, unsigned long value) { Swizzler.SetPixelInScanline(*this, column, value); }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;
        };

        // src: PDB 1.10.155 (slot 15)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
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
            virtual ImageSwizzler& GetImageSwizzler() const;
        };

        // src: PDB 1.10.155 (slot 61)
        class HAL
        {
        public:
            virtual ~HAL();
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
            virtual TextureManager* GetTextureManager() const = 0;
        };

        // src: PDB 1.10.155 (members)
        struct DICommandContext
        {
            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (members, IsTransparent)
        class DrawableImage
        {
        public:
            bool IsTransparent() const { return Transparent; }

            uint8_t unknown000[0x48];
            bool Transparent;
        };

        // src: PDB 1.10.155 (member, operator->)
        template <class T>
        class Ptr
        {
        public:
            T* operator->() const { return pObject; }

            T* pObject;
        };

        // src: PDB 1.10.155 (slot 0, members)
        struct DICommand
        {
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        template <class Self, class Parent>
        struct DICommandImpl : public Parent
        {
        };

        // src: PDB 1.10.155 (base, members, ExecuteSW)
        struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect, DICommand>
        {
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const;

            Rect<long> ApplyRect;
            Color FillColor;
        };

        void DICommand_FillRect::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            ImageSwizzlerContext dstSwiz =
                ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            // clip the requested rectangle to the image; nothing to do when it lies outside
            Rect<long> bounds(0, 0, dest.GetSize().Width, dest.GetSize().Height);
            Rect<long> area;
            if (!bounds.IntersectRect(&area, ApplyRect))
            {
                return;
            }

            // an opaque image gets the colour with full alpha
            unsigned long color = FillColor.ToColor32();
            if (!pImage->IsTransparent())
            {
                color |= 0xFFu << 24;
            }

            for (int row = area.y1; row < area.y2; ++row)
            {
                dstSwiz.CacheScanline(row);
                for (int column = area.x1; column < area.x2; ++column)
                {
                    dstSwiz.SetPixelInScanline(column, color);
                }
            }
        }
    }
}
}   // namespace f4m_1423fcbb0
