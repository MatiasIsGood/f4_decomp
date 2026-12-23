// src/f4staging/f4blk_142310000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14231bfb0
namespace f4m_14231bfb0 {
// src: PC_PDB_2019 0x14231bfb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; helper names)
// Written after the Scaleform GFx 4.3 source.
// The library declares its stream helpers and its smart pointer's operations forced inline (SF_INLINE); written as __forceinline.
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef unsigned short UInt16;

    // src: PDB 1.10.155 (class, the reference counted base: the count and the two operations)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (class template, the smart pointer; the operations are forced inline in the library)
    template <class ObjT>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<ObjT>& operator=(const Ptr<ObjT>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        __forceinline const Ptr<ObjT>& operator=(ObjT* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        ObjT* operator->() const { return pObject; }
        operator ObjT*() const { return pObject; }

        ObjT* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, the packed colour: the raw word)
        class Color
        {
        public:
            UInt32 ToColor32() const { return Raw; }

            UInt32 Raw;
        };

        // src: PDB 1.10.155 (class, one gradient stop: ratio and colour)
        class GradientRecord
        {
        public:
            unsigned char Ratio;
            Color ColorV;
        };

        // src: PDB 1.10.155 (class, the gradient: the record count and the records)
        class GradientData : public RefCountImpl
        {
        public:
            UInt16 GetRecordCount() const { return RecordCount; }
            GradientRecord& At(unsigned index) { return pRecords[index]; }

            uint8_t unknown010[2];
            UInt16 RecordCount;
            uint8_t unknown014[4];
            GradientRecord* pRecords;
        };

        // src: PDB 1.10.155 (struct, the complex fill: image, gradient, bind index)
        struct ComplexFill : public RefCountImpl
        {
            void* pImage;
            GradientData* pGradient;
            uint8_t unknown020[0x24];
            unsigned int BindIndex;
        };

        // src: PDB 1.10.155 (struct, the fill style: colour and complex fill)
        struct FillStyleType
        {
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (struct, the stroke style)
        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned Flags;
            float Miter;
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enum, the shape tag with the stroke extensions)
        enum TagType
        {
            Tag_DefineShape4 = 83
        };

        // src: PDB 1.10.155 (class template, the logging base)
        template <class Owner>
        class LogBase
        {
        public:
            uint8_t unknown000[0x8];
        };

        // src: PDB 1.10.155 (class, the tag stream: the buffer helpers and the 16-bit read; forced inline in the library)
        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }

            __forceinline bool EnsureBufferSize(int size)
            {
                Align();
                if (((int)DataSize - (int)Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

            __forceinline UInt16 ReadU16()
            {
                EnsureBufferSize(sizeof(UInt16));
                UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
                Pos += sizeof(UInt16);
                return val;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            uint8_t unknown008[0x21];
            unsigned char UnusedBits;
            uint8_t unknown02a[0x22];
            unsigned int Pos;
            unsigned int DataSize;
            unsigned int FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            uint8_t unknown068[0x208];
        };

        // src: PDB 1.10.155 (struct, the process info holding the stream)
        struct SWFProcessInfo
        {
            Stream Stream;
        };

        // src: PDB 1.10.155 (class, the loader task base with its destructor slot)
        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            uint8_t unknown008[0x18];
        };

        // src: PDB 1.10.155 (class, the load process: stream access and tag colour reading)
        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            Stream* GetStream() { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
            UInt16 ReadU16() { return GetStream()->ReadU16(); }
            void ReadRgbaTag(Render::Color* pcolor, TagType tagType);

            uint8_t unknown028[0x28];
            SWFProcessInfo ProcessInfo;
            uint8_t unknown2c0[0x158];
            Stream* pAltStream;
        };

        // src: PDB 1.10.155 (class, the fill style reader)
        class FillStyleSwfReader
        {
        public:
            FillStyleSwfReader(Render::FillStyleType& style) : FillStyle(style) {}

            void Read(LoadProcess* p, TagType tagType);

            Render::FillStyleType& FillStyle;
        };

        // src: PC_PDB_2019 0x14231bfb0
        class StrokeStyleSwfReader
        {
            enum Style
            {
                LineJoin_Miter = 0x0020,
                StrokeFlag_ComplexFill = 0x0008
            };

            Render::StrokeStyleType& StrokeStyle;

        public:
            static unsigned ConvertSwfLineStyles(unsigned swfLineStyle);

            void Read(LoadProcess* p, TagType tagType);
        };

        void StrokeStyleSwfReader::Read(LoadProcess* p, TagType tagType)
        {
            unsigned width = p->ReadU16();
            float miterSize = 3;

            UInt16 styleFlags = 0;

            if (tagType == Tag_DefineShape4)
            {
                styleFlags = p->ReadU16();

                if (styleFlags & LineJoin_Miter)
                {
                    miterSize = (float)(p->ReadU16()) / 256.0f;
                }
            }

            unsigned flags = ConvertSwfLineStyles(styleFlags);

            if (flags & StrokeFlag_ComplexFill)
            {
                Render::FillStyleType fs;
                FillStyleSwfReader fsr(fs);
                fsr.Read(p, tagType);

                StrokeStyle.Color = fs.Color;
                StrokeStyle.Miter = miterSize;
                StrokeStyle.Width = (float)width;

                StrokeStyle.pFill = fs.pFill;

                if (!fs.pFill)
                    StrokeStyle.Color = fs.Color;
                else if (fs.pFill->pGradient)
                {
                    Render::GradientData* pgdata = fs.pFill->pGradient;
                    if (pgdata && pgdata->GetRecordCount() > 0)
                        StrokeStyle.Color = pgdata->At(0).ColorV.ToColor32();
                }
            }
            else
            {
                Render::Color color;
                p->ReadRgbaTag(&color, tagType);

                StrokeStyle.Color = color.ToColor32();
                StrokeStyle.Miter = miterSize;
                StrokeStyle.pFill = 0;
                StrokeStyle.Width = (float)width;
            }
            StrokeStyle.Units = 0.05f;
            StrokeStyle.Flags = flags;
        }
    }
}
}   // namespace f4m_14231bfb0
