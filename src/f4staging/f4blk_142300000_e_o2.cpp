// src/f4staging/f4blk_142300000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14230ec60
namespace f4m_14230ec60 {
struct Inner
{
    uint8_t unknown000[0x20];
    uint8_t** unknown020;
};

struct Outer
{
    Inner* unknown000;
};

uint8_t FUN_14230ec60(Outer* object, uint32_t index)
{
    return object->unknown000->unknown020[(uint64_t)index >> 12][index & 0xfff];
}
}   // namespace f4m_14230ec60

// @f4 0x14230ec90
namespace f4m_14230ec90 {
// src: reasoned - reads a byte from a doubly indirect array using an unsigned index.
unsigned char GetIndirectArrayByte(const unsigned char* const* const* values, unsigned int index)
{
    return (**values)[index];
}
}   // namespace f4m_14230ec90

// @f4 0x14230eca0
namespace f4m_14230eca0 {
// "reading code table at offset %d\n"
extern const char DAT_142ee9fb8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C>
    class IdentityHash
    {
    public:
        UPInt operator()(const C& data) const { return (UPInt)data; }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashF()(*pFirst); }
        };

        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
            UPInt operator()(const NodeRef& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        template <class CRef>
        HashsetNodeEntry(const CRef& key, SPInt next) : NextInChain(next), Value(key) {}
        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
        void SetCachedHash(UPInt) {}

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

        void SetCapacity(void* pheapAddr, UPInt newSize)
        {
            UPInt newRawSize = (newSize * 5) / 4;
            if (newRawSize <= GetSize())
                return;
            setRawCapacity(pheapAddr, newRawSize);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

        void CheckExpand(void* pheapAddr)
        {
            if (pTable == 0)
                setRawCapacity(pheapAddr, 8);
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
                setRawCapacity(pheapAddr, (pTable->SizeMask + 1) * 2);
        }

        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue)
        {
            CheckExpand(pheapAddr);
            hashValue &= pTable->SizeMask;
            pTable->EntryCount++;

            SPInt index = (SPInt)hashValue;
            Entry* naturalEntry = &E(index);
            if (naturalEntry->IsEmpty())
            {
                ::new (naturalEntry) Entry(key, -1);
            }
            else
            {
                SPInt blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                Entry* blankEntry = &E(blankIndex);
                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
                {
                    ::new (blankEntry) Entry(*naturalEntry);
                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    SPInt collidedIndex = (SPInt)naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        Entry* e = &E(collidedIndex);
                        if (e->NextInChain == index)
                        {
                            ::new (blankEntry) Entry(*naturalEntry);
                            e->NextInChain = blankIndex;
                            break;
                        }
                        collidedIndex = e->NextInChain;
                    }
                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = -1;
                }
            }
            naturalEntry->SetCachedHash(hashValue);
        }

        void setRawCapacity(void* pheapAddr, UPInt newSize);

    public:
        TableType* pTable;
    };

    template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry>
    class Hash
    {
    public:
        typedef HashSetBase<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, Allocator, Entry> Container;

        void SetCapacity(UPInt newSize) { mHash.SetCapacity(this, newSize); }
        void Add(const C& key, const U& value)
        {
            typename HashNodeT::NodeRef e(key, value);
            mHash.Add(this, e);
        }

        Container mHash;
    };

    template <class C, class U, int SID, class HashF = IdentityHash<C> >
    class HashIdentityLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode<C, U, HashF>, HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> >
    {
    };

    namespace Render
    {
        class Font : public RefCountBase<Font, 75>
        {
        public:
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            void* hRef[2];
        };
    }

    namespace GFx
    {
        class Stream;
        class TextureGlyphData;
        class ShapeDataBase;

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();
            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            int Tell() const { return int(FilePos - DataSize + Pos); }
            void Align() { UnusedBits = 0; }

            UByte ReadU8()
            {
                Align();
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            UInt16 ReadU16()
            {
                Align();
                EnsureBufferSize(2);
                UInt16 val = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

            bool EnsureBufferSize1()
            {
                if (int(DataSize - Pos) < 1)
                    return PopulateBuffer1();
                return true;
            }

        private:
            bool PopulateBuffer(int size);
            bool PopulateBuffer1();

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };

        class FontData : public Render::Font
        {
        public:
            enum
            {
                FF_WideCodes = 0x4000
            };

            struct AdvanceEntry;

            void ReadCodeTable(Stream* in);
            bool AreWideCodes() const { return (Flags & FF_WideCodes) != 0; }

            char* Name;
            Ptr<TextureGlyphData> pTGData;
            ArrayLH<Ptr<ShapeDataBase>, 261> Glyphs;
            HashIdentityLH<UInt16, UInt16, 261> CodeTable;
            ArrayLH<AdvanceEntry, 261> AdvanceTable;
            void* KerningPairs;
        };

        // src: PC_PDB_2019 0x14230eca0
        void FontData::ReadCodeTable(Stream* in)
        {
            in->LogParse(DAT_142ee9fb8, in->Tell());

            CodeTable.SetCapacity(Glyphs.GetSize());

            if (AreWideCodes())
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU16(), (UInt16)i);
            }
            else
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU8(), (UInt16)i);
            }
        }
    }
}
}   // namespace f4m_14230eca0

// @f4 0x14230eee0
namespace f4m_14230eee0 {
// Vector-path outline iterator used by the compacted font reader: reads one
// edge of the current glyph outline and moves the pen.   // src: PDB 1.10.155

// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct PathDataDecoder
{
    const void* pData;
};

// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct GlyphPathIterator
{
    PathDataDecoder Data;
    unsigned int Pos;
    __int16 XMin;
    __int16 YMin;
    __int16 XMax;
    __int16 YMax;
    int MoveX;
    int MoveY;
    unsigned int NumContours;
    unsigned int NumEdges;
    unsigned int EdgePos;
    bool JumpToPos;
};

// Scaleform::GFx::PathDataDecoder<...>::ReadEdge(unsigned int, int*)  // src: PDB 1.10.155
extern unsigned int FUN_14230f5f0(PathDataDecoder* pdecoder, unsigned int pos, int* edge);

void FUN_14230eee0(GlyphPathIterator* this_, int* edge)
{
    this_->EdgePos += FUN_14230f5f0(&this_->Data, this_->EdgePos, edge);
    switch (*edge)
    {
    case 0:
        this_->MoveX += edge[1];
        *edge = 2;
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 1:
        this_->MoveY += edge[1];
        *edge = 2;
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 2:
        this_->MoveX += edge[1];
        this_->MoveY += edge[2];
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        break;
    case 3:
        this_->MoveX += edge[1];
        this_->MoveY += edge[2];
        edge[1] = this_->MoveX;
        edge[2] = this_->MoveY;
        this_->MoveX += edge[3];
        this_->MoveY += edge[4];
        edge[3] = this_->MoveX;
        edge[4] = this_->MoveY;
        break;
    default:
        break;
    }
    if (this_->NumEdges)
        this_->NumEdges--;
    if (!this_->NumEdges && this_->JumpToPos)
        this_->Pos = this_->EdgePos;
}
}   // namespace f4m_14230eee0
