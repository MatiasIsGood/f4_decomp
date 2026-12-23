// src/f4staging/f4blk_142300000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14230d7e0
namespace f4m_14230d7e0 {
// src: PC_PDB_2019 0x14230d7e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* fileName, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* p, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* p, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(p, size, &info);
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory)
        {
            // an empty array has nothing to free
            if (memory)
            {
                Memory::Free(memory);
            }
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* p, const T& source)
        {
            T* target = static_cast<T*>(p);
            *target = source;
        }
        static void ConstructArray(T*, unsigned __int64) {}
        static void DestructArray(T*, unsigned __int64) {}
    };

    template <class T, int Stat>
    struct AllocatorGH_POD : AllocatorBaseGH<Stat>, ConstructorPOD<T>
    {
    };

    template <class T, int Stat>
    struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, destructor, Reserve, Resize, PushBack, operator[])
    template <class T, class Allocator>
    class ArrayUnsafeBase
    {
    public:
        ArrayUnsafeBase() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafeBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        void Reserve(unsigned __int64 cap, unsigned __int64 extraTail = 0);

        void Resize(unsigned __int64 size, unsigned __int64 extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
            Allocator::ConstructArray(Data, size);
        }

        void PushBack(const T& value) { Allocator::Construct(&Data[Size++], value); }
        T& operator[](unsigned __int64 index) { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Reserve)
    template <class T, class Allocator>
    inline void ArrayUnsafeBase<T, Allocator>::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
    {
        Allocator::DestructArray(Data, Size);
        if (cap > Capacity)
        {
            Allocator::Free(Data);
            Capacity = cap + extraTail;
            Data = Capacity ? (T*)Allocator::Alloc(this, Capacity * sizeof(T), 0, 0) : 0;
        }
    }

    template <class T, int Stat>
    class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, Stat> >
    {
    };

    template <class T, int Stat>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Stat> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, SetFontMetrics)
        class Font
        {
        public:
            virtual ~Font();
            virtual const char* GetName() const = 0;

            void SetFontMetrics(float leading, float ascent, float descent)
            {
                Leading = leading;
                Ascent = ascent;
                Descent = descent;
            }

            uint8_t unknown008[0x8];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (LogParse, LogError)
        template <class T>
        class LogBase
        {
        public:
            void LogParse(const char* fmt, ...) const;
            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (base, ReadToBuffer)
        class Stream : public LogBase<Stream>
        {
        public:
            int ReadToBuffer(unsigned char* pdestBuf, unsigned int sz);
        };

        // src: PDB 1.10.155 (member)
        struct SWFProcessInfo
        {
            Stream Stream;
        };

        // src: PDB 1.10.155 (members, GetStream)
        class LoadProcess
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }

            uint8_t unknown000[0x50];
            SWFProcessInfo ProcessInfo;
            uint8_t unknown051[0x3c7];
            Stream* pAltStream;
        };

        // src: PDB 1.10.155 (member)
        struct TagInfo
        {
            uint8_t unknown000[0x8];
            int TagLength;
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, AcquireFont, getters)
        template <>
        class CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >
        {
        public:
            unsigned int AcquireFont(unsigned int startPos);

            float GetAscent() const { return Ascent; }
            float GetDescent() const { return Descent; }
            float GetLeading() const { return Leading; }
            unsigned int GetFontFlags() const { return Flags; }
            unsigned int GetNominalSize() const { return NominalSize; }

            uint8_t unknown000[0x40];
            unsigned int Flags;
            unsigned int NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PDB 1.10.155 (base, members, Read)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            void Read(LoadProcess* p, const TagInfo& tagInfo);

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        void FontDataCompactedGfx::Read(LoadProcess* p, const TagInfo& tagInfo)
        {
            Stream* stream = p->GetStream();

            stream->LogParse("reading DefineCompactedFont:\n");

            // the tag holds the packed font after a 2-byte id
            int dataSize = tagInfo.TagLength - 2;
            ArrayUnsafePOD<unsigned char, 2> buffer;
            buffer.Resize(4096);
            Container.Reserve(dataSize);
            int total = 0;
            do
            {
                int wanted = (4096 < dataSize - total) ? 4096 : dataSize - total;
                int got = stream->ReadToBuffer(&buffer[0], wanted);
                total += got;
                if (got > 0)
                {
                    for (int i = 0; i < got; ++i)
                    {
                        Container.PushBack(buffer[i]);
                    }
                }
                if (got != wanted)
                {
                    stream->LogError("Could not read tag DefineCompactedFont. Broken gfx file.");
                    break;
                }
            } while (total < dataSize);

            CompactedFontValue.AcquireFont(0);
            if (CompactedFontValue.GetNominalSize() <= 0)
            {
                stream->LogError("Invalid nominal size for DefineCompactedFont, font %s. Broken gfx file.", GetName());
                SetFontMetrics(0, 960, 1024 - 960);
            }
            else
            {
                const float scale = 1024.f / CompactedFontValue.GetNominalSize();
                SetFontMetrics(CompactedFontValue.GetLeading() * scale, CompactedFontValue.GetAscent() * scale,
                               CompactedFontValue.GetDescent() * scale);
                stream->LogParse("read font \"%s\"\n", GetName());
                Flags = CompactedFontValue.GetFontFlags();
            }
        }
    }
}
}   // namespace f4m_14230d7e0
