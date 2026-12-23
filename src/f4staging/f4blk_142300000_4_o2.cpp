// src/f4staging/f4blk_142300000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142304090
namespace f4m_142304090 {
namespace Scaleform
{
    template <class T, int N>
    class ArrayUnsafeLH_POD
    {
        T* Data;
        unsigned __int64 Size;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T w, T h)
            {
                x1 = 0;
                y1 = 0;
                x2 = w;
                y2 = h;
            }
        };
    }

    namespace GFx
    {
        template <class A>
        class CompactedFont
        {
        public:
            Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;

            char data[0x18];
            unsigned int NumGlyphs;
        };

        class FontDataCompactedGfx
        {
        public:
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
            virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
            virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
            virtual void v20();
            virtual float GetGlyphWidth() const;
            virtual float GetGlyphHeight() const;

            char pad[0x50 - 8];
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > Font;
            char pad2[0x94 - 0x6c];
            unsigned int NominalSize;
        };

        template <class FontType>
        Render::Rect<float>& GetGlyphBounds(const FontType& font, unsigned int glyphIndex, Render::Rect<float>& prect);

        // src: PC_PDB_2019 0x142304090
        template <>
        Render::Rect<float>& GetGlyphBounds<FontDataCompactedGfx>(const FontDataCompactedGfx& font, unsigned int glyphIndex, Render::Rect<float>& prect)
        {
            // Q14: mask compare and the repeated fallback block are chosen for the code shape
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }
            else if (glyphIndex < font.Font.NumGlyphs)
            {
                font.Font.GetGlyphBounds(glyphIndex, &prect);
            }
            else
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }

            float size = (float)font.NominalSize;
            // Q14: x1, y1, x2, y2 statement order
            prect.x1 = prect.x1 * 1024.0f / size;
            prect.y1 = prect.y1 * 1024.0f / size;
            prect.x2 = prect.x2 * 1024.0f / size;
            prect.y2 = prect.y2 * 1024.0f / size;
            return prect;
        }
    }
}
}   // namespace f4m_142304090

// @f4 0x142304160
namespace f4m_142304160 {
namespace Scaleform
{
    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD;

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T x1_, T y1_, T x2_, T y2_)
            {
                x1 = x1_;
                y1 = y1_;
                x2 = x2_;
                y2 = y2_;
            }
        };

        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        // 0x18 bytes: the game's constructor stores a vtable pointer in the first word (its base is abstract),
        // 1 in the second and the address of the owner's base at +0x38 in the third.
        template <class ContainerType>
        class CompactedFont
        {
        public:
            virtual ~CompactedFont();

            uint32_t unk08;
            uint32_t unk0C;
            void* unk10;

            Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;
        };

        class FontDataCompactedSwf
        {
        public:
            virtual ~FontDataCompactedSwf();
            virtual void unresolved_vfunc_08();
            virtual void unresolved_vfunc_10();
            virtual float GetAdvance(unsigned glyphIndex) const;                            // 0x18
            virtual void unresolved_vfunc_20();
            virtual void unresolved_vfunc_28();
            virtual void unresolved_vfunc_30();
            virtual Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;   // 0x38: jumps to GetGlyphBounds<FontDataCompactedSwf> below
            virtual void unresolved_vfunc_40();
            virtual void unresolved_vfunc_48();
            virtual void unresolved_vfunc_50();
            virtual void unresolved_vfunc_58();
            virtual void unresolved_vfunc_60();
            virtual void unresolved_vfunc_68();
            virtual void unresolved_vfunc_70();
            virtual void unresolved_vfunc_78();
            virtual void unresolved_vfunc_80();
            virtual unsigned GetCharValue() const;                                          // 0x88
            virtual void unresolved_vfunc_90();
            virtual void unresolved_vfunc_98();
            virtual void unresolved_vfunc_A0();
            virtual float GetNominalGlyphWidth() const;                                     // 0xA8
            virtual float GetNominalGlyphHeight() const;                                    // 0xB0

            uint32_t RefCount;                                                              // 0x08
            uint32_t unk0C;
            uint64_t unk10;
            uint64_t unk18;
            uint32_t unk20;
            uint32_t unk24;
            uint64_t unk28;
            uint32_t unk30;
            uint32_t unk34;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;   // 0x60
            unsigned NumGlyphs;                                                             // 0x78
            uint32_t unk7C;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint32_t unkA0;
            unsigned UnitsPerEm;                                                            // 0xA4
        };

        template <class FontDataType>
        Render::RectF& GetGlyphBounds(const FontDataType* font, unsigned glyphIndex, Render::RectF* prect);

        // src: PC_PDB_2019 0x142304160
        template <>
        Render::RectF& GetGlyphBounds<FontDataCompactedSwf>(const FontDataCompactedSwf* font, unsigned glyphIndex, Render::RectF* prect)
        {
            // Q14: the nominal bounds stand in the first and in the last arm, not in one merged else: only with the
            // block spelled out twice does the compiler save rsi and xmm6 in the prologue, as the game's code does.
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }
            else if (glyphIndex < font->NumGlyphs)
            {
                font->CompactedFontValue.GetGlyphBounds(glyphIndex, prect);
            }
            else
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }

            float unitsPerEm = float(font->UnitsPerEm);
            prect->x1 = prect->x1 * 1024.0f / unitsPerEm;
            prect->y1 = prect->y1 * 1024.0f / unitsPerEm;
            prect->x2 = prect->x2 * 1024.0f / unitsPerEm;
            prect->y2 = prect->y2 * 1024.0f / unitsPerEm;
            return *prect;
        }
    }
}
}   // namespace f4m_142304160

// @f4 0x142304230
namespace f4m_142304230 {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        const T& ValueAt(unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            const ArrayUnsafeLH_POD<unsigned char, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >& GetCompactedFont() const { return CompactedFontValue; }

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedGfx> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool FUN_142304230(const FontDataCompactedGfx& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace f4m_142304230

// @f4 0x1423047f0
namespace f4m_1423047f0 {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt): pages of 1 << PageShift elements
    template <class T, int PageShift, int PtrPoolIncrement, int Id>
    class ArrayPagedLH_POD
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> PageShift][index & ((1 << PageShift) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedSwf : public Render::Font
        {
        public:
            const ArrayPagedLH_POD<unsigned char, 12, 256, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >& GetCompactedFont() const
            {
                return CompactedFontValue;
            }

            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedSwf> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool FUN_1423047f0(const FontDataCompactedSwf& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace f4m_1423047f0

// @f4 0x142304db0
namespace f4m_142304db0 {
// The caller's mode, passed as a small value type.  src: reasoned name
struct Mode {
    uint8_t m_uMode;   // +0x00
};

// Runs the operation on the object's payload.  src: traced callee
extern "C" void FUN_142304dd0(void* self, uint32_t uFlags, void* pPayload,
                              uint32_t uMode);

// The object holding the payload.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x08];
    void* m_pPayload8;   // +0x08
};

// Runs the operation with the default flags and the caller's mode.
// src: reasoned name
void FUN_142304db0(Self* self, Mode mode)
{
    FUN_142304dd0(self, 0, self->m_pPayload8, mode.m_uMode);
}
}   // namespace f4m_142304db0
