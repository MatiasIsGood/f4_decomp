// src/f4staging/f4blk_142420000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142426c30
namespace f4m_142426c30 {
// src: PC_PDB_2019 0x142426c30 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    template <class T, int Id> class AllocatorPagedLH_POD;

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, int Shift, int Step, class Allocation>
    class ArrayPagedBase
    {
    public:
        T ValueAt(unsigned __int64 i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Step, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Step, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        extern const unsigned char DAT_142ee9a08[16];   // PathDataDecoder<...>::Sizes (src: PDB 1.10.155)

        // src: PDB 1.10.155 (member, ReadUInt30, ReadRawEdge)
        template <class Storage>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt30(unsigned int pos, unsigned int* data) const;

            unsigned int ReadRawEdge(unsigned int pos, unsigned char* data) const
            {
                *data = Data->ValueAt(pos++);
                unsigned int count = DAT_142ee9a08[*data & 0xF];
                ++data;
                for (unsigned int i = 0; i < count; ++i)
                {
                    *data++ = Data->ValueAt(pos++);
                }
                return count + 1;
            }

            const Storage* Data;
        };

        // src: PDB 1.10.155 (members)
        class FontCompactor
        {
        public:
            bool PathsEqual(unsigned int pos, const FontCompactor& cmpPath, unsigned int cmpPos) const;

            uint8_t unknown000[0x18];
            PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
        };

        bool FontCompactor::PathsEqual(unsigned int pos, const FontCompactor& cmpPath, unsigned int cmpPos) const
        {
            unsigned int size1, size2;
            unsigned int offset1 = pos + Decoder.ReadUInt30(pos, &size1);
            unsigned int offset2 = cmpPos + cmpPath.Decoder.ReadUInt30(cmpPos, &size2);
            if (size1 != size2)
            {
                return false;
            }

            unsigned char edge1[10];
            unsigned char edge2[10];
            unsigned int count = size1 >> 1;
            while (count--)
            {
                unsigned int length1 = Decoder.ReadRawEdge(offset1, edge1);
                unsigned int length2 = cmpPath.Decoder.ReadRawEdge(offset2, edge2);
                if (length1 != length2 || memcmp(edge1, edge2, length1) != 0)
                {
                    return false;
                }
                offset1 += length1;
                offset2 += length2;
            }
            return true;
        }
    }
}
}   // namespace f4m_142426c30
