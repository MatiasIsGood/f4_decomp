// src/f4staging/f4blk_142420000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142429c40
namespace f4m_142429c40 {
extern "C" const unsigned char DAT_142ee9a08[];

namespace Scaleform {
template <class T, int PageShift = 12, int PageSize = 256, int Stat = 261>
class ArrayPagedLH_POD {
public:
    void* pad[4];
    T* const* Pages;
};

namespace GFx {
template <class Container>
class PathDataDecoder {
public:
    const Container* pData;

    unsigned int ReadUInt30(unsigned int pos, unsigned int* pval) const;

    struct EdgeReader {
        const Container* pData;
        const unsigned char* const* pages;
        EdgeReader(const Container* d) : pData(d), pages(d->Pages) {}

        unsigned char getByte(unsigned int p) const { return pages[p >> 12][p & 0xFFF]; }

        unsigned int ReadUInt15(unsigned int pos, unsigned int* pval) const {
            unsigned int t = (unsigned int)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (t >> 1);
            *pval = (unsigned int)(t | (unsigned int)((unsigned int)getByte(pos + 1) << 7));
            return 2;
        }

        unsigned int ReadSInt15(unsigned int pos, int* pval) const {
            int t = (int)(signed char)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (int)((t >> 1) & 0x7F);
            *pval = (int)(t | ((int)(signed char)getByte(pos + 1) << 7));
            return 2;
        }

        unsigned int ReadRawEdge(unsigned int pos, unsigned char* data) const {
            *data = getByte(pos++);
            unsigned int nb = DAT_142ee9a08[*data & 0xF];
            unsigned int i;
            ++data;
            for (i = 0; i < nb; i++) *data++ = getByte(pos++);
            return nb + 1;
        }
    };
};

class FontCompactor {
    void* pad[3];
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
    unsigned int navigateToEndGlyph(unsigned int pos) const;
};
}
}

typedef Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > DecoderType;

// src: PC_PDB_2019 0x142429c40
unsigned int Scaleform::GFx::FontCompactor::navigateToEndGlyph(unsigned int pos) const {
    DecoderType::EdgeReader reader(Decoder.pData);
    int t1;
    unsigned int numContours;
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadUInt15(pos, &numContours);
    while (numContours) {
        --numContours;
        pos += reader.ReadSInt15(pos, &t1);
        pos += reader.ReadSInt15(pos, &t1);
        unsigned int numEdges;
        pos += Decoder.ReadUInt30(pos, &numEdges);
        if ((numEdges & 1) == 0) {
            unsigned int n = numEdges >> 1;
            unsigned char edge[10];
            while (n--) {
                pos += reader.ReadRawEdge(pos, edge);
            }
            if (numEdges) numEdges = n; else numEdges = n;
        }
    }
    return pos;
}
}   // namespace f4m_142429c40
