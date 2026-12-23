// src/f4staging/f4blk_142310000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14231c1f0
namespace f4m_14231c1f0 {
// Shape decoding state carried across ReadEdge calls.
namespace Scaleform { namespace Render {

enum PathEdgeType {
    PathEdge_None,
    PathEdge_Line,
    PathEdge_Quadratic,
    PathEdge_Cubic
};

// Where the decoder is in the shape's path stream, plus the scale and fill/stroke bits read so far.
struct ShapePosInfo {
    unsigned int Pos;          // 0x00  packed byte, bit and fill/stroke position
    int StartX;                // 0x04
    int StartY;                // 0x08
    int LastX;                 // 0x0c
    int LastY;                 // 0x10
    unsigned int FillBase;     // 0x14
    unsigned int StrokeBase;   // 0x18
    unsigned int NumFillBits;  // 0x1c
    unsigned int NumStrokeBits;// 0x20
    unsigned int Fill0;        // 0x24
    unsigned int Fill1;        // 0x28
    unsigned int Stroke;       // 0x2c
    float Sfactor;             // 0x30
    bool Initialized;          // 0x34
};

// The shape data interface the path readers derive from.
class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();

    long long Reserved;  // 0x08  base member this reader does not touch
};

}}

namespace Scaleform { namespace GFx {

// One decoded path edge: the control point and the end point, both in twips.
struct Edge {
    int Cx;          // 0x00
    int Cy;          // 0x04
    int Ax;          // 0x08
    int Ay;          // 0x0c
    bool IsCurve;    // 0x10
};

// Reads bit-packed SWF shape records; keeps the stream and bit position between edges.
class SwfShapeDecoder {
public:
    const unsigned char* pData;         // 0x00  the path bytes
    long long LastPos;                  // 0x08
    unsigned long long BytePos;         // 0x10  byte offset of the bit stream cursor
    unsigned int BitPos;                // 0x18  bit inside that byte, 0 to 7
    Scaleform::Render::ShapePosInfo* pPos; // 0x20
};

class ShapeDataBase : public Scaleform::Render::ShapeDataInterface {
public:
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo* pos, float* coord) const;

    const unsigned char* Paths;  // 0x10
    unsigned char Flags;         // 0x18
};

}}

static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Paths) == 0x10, "Paths offset");
static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Flags) == 0x18, "Flags offset");
static_assert(sizeof(Scaleform::GFx::Edge) == 0x14, "Edge size");

void* FUN_142319380(Scaleform::GFx::SwfShapeDecoder* apThis, Scaleform::Render::ShapePosInfo* apPos,
                    const unsigned char* apData, float aScale);
Scaleform::Render::PathEdgeType FUN_14231c320(Scaleform::GFx::SwfShapeDecoder* apThis, Scaleform::GFx::Edge* apEdge);

extern const float DAT_142c54428;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x14231c1f0
Scaleform::Render::PathEdgeType Scaleform::GFx::ShapeDataBase::ReadEdge(Scaleform::Render::ShapePosInfo* pos, float* coord) const
{
    const float scale = (Flags & 2) ? DAT_142c54428 : DAT_142c48d60;
    Scaleform::GFx::SwfShapeDecoder decoder;
    FUN_142319380(&decoder, pos, Paths, scale);
    Scaleform::GFx::Edge edge;
    Scaleform::Render::PathEdgeType edgeType = Scaleform::Render::PathEdge_None;

    if (decoder.pData[decoder.BytePos] & (1 << (7 - decoder.BitPos))) {
        edgeType = FUN_14231c320(&decoder, &edge);
        if (edgeType == Scaleform::Render::PathEdge_Quadratic) {
            coord[0] = (float)edge.Cx * pos->Sfactor;
            coord[1] = (float)edge.Cy * pos->Sfactor;
            coord[2] = (float)edge.Ax * pos->Sfactor;
            coord[3] = (float)edge.Ay * pos->Sfactor;
        } else {
            coord[0] = (float)edge.Ax * pos->Sfactor;
            coord[1] = (float)edge.Ay * pos->Sfactor;
        }
    }

    Scaleform::Render::ShapePosInfo* pPos = decoder.pPos;
    pPos->Pos = ((((unsigned int)decoder.BytePos << 4) | (pPos->NumFillBits & 0xF)) << 4
                 | (pPos->NumStrokeBits & 0xF)) << 3 | (decoder.BitPos & 7);
    return edgeType;
}
}   // namespace f4m_14231c1f0

// @f4 0x14231c320
namespace f4m_14231c320 {
// Decodes one edge record of a packed shape: a quadratic curve (control and anchor deltas) or a straight
// line (general, horizontal or vertical), relative to the current pen position.

struct PenPosition
{
    uint8_t unk00[0xc];
    int32_t x;   // +0x0c
    int32_t y;   // +0x10
};

struct ShapeEdge
{
    int32_t controlX;
    int32_t controlY;
    int32_t anchorX;
    int32_t anchorY;
    bool curve;
};

inline void SkipStreamBit(uint64_t& bytePos, uint32_t& bitPos)
{
    ++bitPos;
    if (bitPos >= 8)
    {
        ++bytePos;
        bitPos = 0;
    }
}

inline uint32_t ReadStreamBit(const uint8_t* data, uint64_t& bytePos, uint32_t& bitPos)
{
    uint32_t pos = bitPos;
    uint32_t bit = (1 << (7 - pos)) & data[bytePos];
    bitPos = pos + 1;
    if (bitPos >= 8)
    {
        bitPos = 0;
        ++bytePos;
    }
    return bit;
}

struct ShapeEdgeReader
{
    const uint8_t* data;
    uint64_t size;
    uint64_t bytePos;      // +0x10
    uint32_t bitPos;       // +0x18
    PenPosition* pen;      // +0x20

    uint32_t FUN_1422fbd00(uint32_t bitCount);

    void SkipBit() { SkipStreamBit(bytePos, bitPos); }
    uint32_t ReadBit() { return ReadStreamBit(data, bytePos, bitPos); }

    int32_t ReadSInt(uint32_t bitCount)
    {
        int32_t value = FUN_1422fbd00(bitCount);
        if (value & (1 << (bitCount - 1)))
            value |= -1 << bitCount;
        return value;
    }

    int FUN_14231c320(ShapeEdge* edge);
};

int ShapeEdgeReader::FUN_14231c320(ShapeEdge* edge)
{
    SkipBit();
    if (ReadBit() == 0)
    {
        // Four-bit field: the bit count of each delta, minus two.
        uint32_t countField;
        switch (bitPos)
        {
        case 0:
            countField = data[bytePos] >> 4;
            bitPos = 4;
            break;
        case 1:
            countField = (data[bytePos] >> 3) & 0xf;
            bitPos = 5;
            break;
        case 2:
            countField = (data[bytePos] >> 2) & 0xf;
            bitPos = 6;
            break;
        case 3:
            countField = (data[bytePos] >> 1) & 0xf;
            bitPos = 7;
            break;
        case 4:
            countField = data[bytePos] & 0xf;
            bitPos = 0;
            ++bytePos;
            break;
        case 5:
            countField = ((data[bytePos] & 7) << 1) | (data[bytePos + 1] >> 7);
            bitPos = 1;
            ++bytePos;
            break;
        case 6:
            countField = ((data[bytePos] & 3) << 2) | (data[bytePos + 1] >> 6);
            bitPos = 2;
            ++bytePos;
            break;
        case 7:
            countField = ((data[bytePos] & 1) << 3) | (data[bytePos + 1] >> 5);
            bitPos = 3;
            ++bytePos;
            break;
        default:
            countField = 0;
            break;
        }
        uint32_t bitCount = countField + 2;
        int32_t controlX = ReadSInt(bitCount);
        int32_t controlY = ReadSInt(bitCount);
        int32_t anchorX = ReadSInt(bitCount);
        int32_t anchorY = ReadSInt(bitCount);

        edge->controlX = pen->x + controlX;
        edge->controlY = pen->y + controlY;
        pen->x += controlX + anchorX;
        pen->y += controlY + anchorY;
        edge->anchorX = pen->x;
        edge->anchorY = pen->y;
        edge->curve = true;
        return 2;
    }

    uint32_t countField;
    switch (bitPos)
    {
    case 0:
        countField = data[bytePos] >> 4;
        bitPos = 4;
        break;
    case 1:
        countField = (data[bytePos] >> 3) & 0xf;
        bitPos = 5;
        break;
    case 2:
        countField = (data[bytePos] >> 2) & 0xf;
        bitPos = 6;
        break;
    case 3:
        countField = (data[bytePos] >> 1) & 0xf;
        bitPos = 7;
        break;
    case 4:
        countField = data[bytePos] & 0xf;
        bitPos = 0;
        ++bytePos;
        break;
    case 5:
        countField = ((data[bytePos] & 7) << 1) | (data[bytePos + 1] >> 7);
        bitPos = 1;
        ++bytePos;
        break;
    case 6:
        countField = ((data[bytePos] & 3) << 2) | (data[bytePos + 1] >> 6);
        bitPos = 2;
        ++bytePos;
        break;
    case 7:
        countField = ((data[bytePos] & 1) << 3) | (data[bytePos + 1] >> 5);
        bitPos = 3;
        ++bytePos;
        break;
    default:
        countField = 0;
        break;
    }
    uint32_t bitCount = countField + 2;
    bool general = ReadBit() != 0;
    edge->curve = false;
    int32_t deltaX = 0;
    int32_t deltaY = 0;
    if (general)
    {
        deltaX = FUN_1422fbd00(bitCount);
        if (deltaX & (1 << (bitCount - 1)))
            deltaX |= -1 << bitCount;
        deltaY = ReadSInt(bitCount);
    }
    else
    {
        uint32_t pos = bitPos;
        uint32_t vertical = (1 << (7 - pos)) & data[bytePos];
        bitPos = pos + 1;
        if (bitPos >= 8)
        {
            bitPos = 0;
            ++bytePos;
        }
        if (vertical == 0)
            deltaX = ReadSInt(bitCount);
        else
            deltaY = ReadSInt(bitCount);
    }

    edge->anchorX = pen->x + deltaX;
    edge->anchorY = pen->y + deltaY;
    pen->x += deltaX;
    pen->y += deltaY;
    return 1;
}
}   // namespace f4m_14231c320

// @f4 0x14231ca00
namespace f4m_14231ca00 {
// src: PC_PDB_2019 0x14231ca00 (function name)
// src: PDB 1.10.155 (parameter name, layouts, member and enumerator names, the stream readers' names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members)
        struct ShapePosInfo
        {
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
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members and readers): a bit reader over SWF data, most significant bit first. The readers
        // below are forced inline because the library declares them so.
        struct StreamContext
        {
            unsigned int ReadUInt(unsigned int width);

            // moves to the start of the next byte unless already there
            __forceinline void Align()
            {
                if (CurBitIndex != 0)
                    ++CurByteIndex;
                CurBitIndex = 0;
            }

            __forceinline unsigned char ReadU8()
            {
                Align();
                return pData[CurByteIndex++];
            }

            __forceinline bool ReadUInt1()
            {
                unsigned int bit = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
                ++CurBitIndex;
                if (CurBitIndex >= 8)
                {
                    CurBitIndex = 0;
                    ++CurByteIndex;
                }
                return bit != 0;
            }

            // a four-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt4()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 4;
                    CurBitIndex += 4;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 3) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 2) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 3:
                    value = (pData[CurByteIndex] >> 1) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 4:
                    value = pData[CurByteIndex] & 0x0F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            // a five-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt5()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 3;
                    CurBitIndex += 5;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 2) & 0x1F;
                    CurBitIndex += 5;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 1) & 0x1F;
                    CurBitIndex += 5;
                    break;
                case 3:
                    value = pData[CurByteIndex] & 0x1F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 4:
                    value = ((pData[CurByteIndex] & 0x0F) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 4) | (pData[CurByteIndex + 1] >> 4);
                    CurBitIndex = 4;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            // a two's complement field of the given width
            __forceinline int ReadSInt(unsigned int width)
            {
                int value = (int)ReadUInt(width);
                if (value & (1 << (width - 1)))
                    value |= -1 << width;
                return value;
            }

            const unsigned char* pData;
            unsigned __int64 DataSize;
            unsigned __int64 CurByteIndex;
            unsigned int CurBitIndex;
        };

        // src: PDB 1.10.155 (members)
        class SwfShapeDecoder
        {
        public:
            Render::ShapePathType ReadNonEdgeRec(Render::ShapePathType retVal);

            StreamContext Stream;
            Render::ShapePosInfo* Pos;
        };

        // Reads a shape record that is not an edge: the end of the shape, or a change of position and styles, which may
        // start a new layer with its own style numbering. Returns retVal unless the record ends the shape or starts a
        // layer.
        Render::ShapePathType SwfShapeDecoder::ReadNonEdgeRec(Render::ShapePathType retVal)
        {
            Stream.ReadUInt1(); // the record kind, known to be zero here

            unsigned int changes = Stream.ReadUInt5();
            if (changes == 0)
            {
                retVal = Render::Shape_EndShape;
            }
            else
            {
                if (changes & 0x01)
                {
                    // a new pen position
                    unsigned int moveBits = Stream.ReadUInt5();
                    Pos->LastX = Stream.ReadSInt(moveBits);
                    Pos->LastY = Stream.ReadSInt(moveBits);
                }
                if ((changes & 0x02) && Pos->NumFillBits > 0)
                {
                    unsigned int fill = Stream.ReadUInt(Pos->NumFillBits);
                    if (fill > 0)
                        fill += Pos->FillBase;
                    Pos->Fill0 = fill;
                }
                if ((changes & 0x04) && Pos->NumFillBits > 0)
                {
                    int fill = Stream.ReadUInt(Pos->NumFillBits);
                    if (fill > 0)
                        fill += Pos->FillBase;
                    Pos->Fill1 = fill;
                }
                if ((changes & 0x08) && Pos->NumStrokeBits > 0)
                {
                    int stroke = Stream.ReadUInt(Pos->NumStrokeBits);
                    if (stroke > 0)
                        stroke += Pos->StrokeBase;
                    Pos->Stroke = stroke;
                }
                if (changes & 0x10)
                {
                    // a new layer: its styles are numbered after the ones read so far
                    retVal = Render::Shape_NewLayer;
                    Pos->Fill0 = Pos->Fill1 = Pos->Stroke = 0;
                    Stream.Align();

                    unsigned int fillBase = Stream.ReadU8();
                    if (fillBase != 0)
                    {
                        fillBase = (unsigned int)Stream.ReadU8() << 16;
                        fillBase |= (unsigned int)Stream.ReadU8() << 8;
                        fillBase |= (unsigned int)Stream.ReadU8();
                    }
                    unsigned int strokeBase = Stream.ReadU8();
                    if (strokeBase == 0xFF)
                    {
                        strokeBase = (unsigned int)Stream.ReadU8() << 16;
                        strokeBase |= (unsigned int)Stream.ReadU8() << 8;
                        strokeBase |= (unsigned int)Stream.ReadU8();
                    }
                    Pos->FillBase = fillBase;
                    Pos->StrokeBase = strokeBase;
                    Pos->NumFillBits = Stream.ReadUInt4();
                    Pos->NumStrokeBits = Stream.ReadUInt4();
                }
            }
            return retVal;
        }
    }
}
}   // namespace f4m_14231ca00
