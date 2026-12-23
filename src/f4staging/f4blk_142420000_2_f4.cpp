// src/f4staging/f4blk_142420000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142422180
namespace f4m_142422180 {
namespace Scaleform
{
    class MemoryHeap;
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void Unk_01();
        virtual void Unk_02();
        virtual void Unk_03();
        virtual void Unk_04();
        virtual void Unk_05();
        virtual void Unk_06();
        virtual void Unk_07();
        virtual void Unk_08();
        virtual void Unk_09();
        virtual void* Alloc(size_t size, const void* pinfo);
    };

    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath();
        virtual bool IsValid();
    };

    namespace Render
    {
        struct ImageSize
        {
            void SetSize(unsigned w, unsigned h) { Width = w; Height = h; }
            ImageSize& operator=(const ImageSize& sz) { SetSize(sz.Width, sz.Height); return *this; }
            unsigned Width;
            unsigned Height;
        };

        enum ImageFormat
        {
        };

        class FileImageSource
        {
        public:
            virtual ~FileImageSource();

            int RefCount;
            unsigned unk0C;
            unsigned Use;
            ImageSize Size;
            File* pFile;
            uint64_t FilePos;
            uint64_t unk30;
        };

        namespace PNG
        {
            class Input
            {
            public:
                virtual ~Input();
                virtual void Unk_01();
                virtual void Unk_02();
                virtual void Unk_03();
                virtual ImageSize GetSize() const;
            };

            class LibPNGInput : public Input
            {
            public:
                LibPNGInput(File* pfile);

                bool IsValid() const { return Valid; }

                static void* operator new(size_t size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
                static void operator delete(void* p, MemoryHeap* pheap);
                static void operator delete(void* p);

                uint8_t unk008;
                uint8_t unk009[0x197];
                bool Valid;
            };

            class PNGFileImageSource : public FileImageSource
            {
            public:
                bool ReadHeader();

                ImageFormat SourceFormat;
                Input* pOriginalInput;
            };
        }
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace PNG
        {
            static Input* CreateInput(File* pfile)
            {
                if (!pfile || !pfile->IsValid())
                    return 0;
                LibPNGInput* pinput = new (DAT_146577eb0) LibPNGInput(pfile);
                if (!pinput)
                    return 0;
                if (!pinput->IsValid())
                {
                    delete pinput;
                    return 0;
                }
                return pinput;
            }

            // Opens the PNG decoder over the file and takes the image size from it.
            // src: PC_PDB_2019 0x142422180
            bool PNGFileImageSource::ReadHeader()
            {
                pOriginalInput = CreateInput(pFile);
                if (!pOriginalInput)
                    return false;

                Size = pOriginalInput->GetSize();
                if (Use == 0)
                    Use = 1;
                return true;
            }
        }
    }
}
}   // namespace f4m_142422180

// @f4 0x142422910
namespace f4m_142422910 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern void* DAT_142f1ac90;

namespace Scaleform
{
    namespace Render
    {
        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }

            volatile long RefCount;
        };

        template <class C>
        class Ptr
        {
        public:
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            C* pObject;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            void* unk00[3];
            Ptr<Palette> pPalette;
            void* unk20[2];
        };

        class FileImageSource
        {
        public:
            virtual ~FileImageSource();

            void* unk08[6];
        };

        namespace SIF
        {
            class SIFFileImageSource : public FileImageSource
            {
            public:
                void* FUN_142422910(unsigned flags);

                ImageData Data;
            };

            // src: PC_PDB_2019 0x142422910 (SIFFileImageSource scalar deleting dtor)
            void* SIFFileImageSource::FUN_142422910(unsigned flags)
            {
                *(void**)this = &DAT_142f1ac90;
                Data.~ImageData();
                this->FileImageSource::~FileImageSource();
                if (flags & 1)
                    DAT_146577eb0->Free(this);
                return this;
            }
        }
    }
}
}   // namespace f4m_142422910
