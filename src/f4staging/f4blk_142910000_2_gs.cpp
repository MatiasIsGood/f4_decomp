// src/f4staging/f4blk_142910000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x1429123c0
#pragma push_macro("SIMDAdd")
#pragma push_macro("SIMDBitwiseAnd")
#pragma push_macro("SIMDBitwiseAnd32")
#pragma push_macro("SIMDBitwiseAndNot")
#pragma push_macro("SIMDBitwiseAndNot32")
#pragma push_macro("SIMDBitwiseOr")
#pragma push_macro("SIMDBitwiseOr32")
#pragma push_macro("SIMDBitwiseXor")
#pragma push_macro("SIMDCompareEQ")
#pragma push_macro("SIMDCompareGE")
#pragma push_macro("SIMDCompareGT")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDCompareLT")
#pragma push_macro("SIMDFloatBitsToInt")
#pragma push_macro("SIMDFloatToInt32")
#pragma push_macro("SIMDIntToFloatBits")
#pragma push_macro("SIMDMax")
#pragma push_macro("SIMDMergeHigh")
#pragma push_macro("SIMDMergeLow")
#pragma push_macro("SIMDMin")
#pragma push_macro("SIMDMinusOne")
#pragma push_macro("SIMDMoveHighLow")
#pragma push_macro("SIMDMoveLowHigh")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDOne")
#pragma push_macro("SIMDReciprocal")
#pragma push_macro("SIMDReplicateW")
#pragma push_macro("SIMDReplicateX")
#pragma push_macro("SIMDReplicateY")
#pragma push_macro("SIMDReplicateZ")
#pragma push_macro("SIMDSelect")
#pragma push_macro("SIMDSub")
#pragma push_macro("SIMDZero")
namespace f4m_1429123c0 {
// src: class Umbra::PortalCuller from its constructor 0x142910bf0, enterTile 0x142911ef0, execute 0x1429121e0 and
// nextCellToProcess 0x142916410 in the symbol map; the function itself has no known name
// Umbra occlusion runtime: the portal culler finishes one cell. The cell's objects are decoded from the tome's
// run-length index stream in batches of 32; each untested object is distance-, frustum- and visibility-tested,
// projected to a screen rectangle and tested against the cell's raster buffer; visible ones are written to the
// query output. The cell's buffer and its farthest depth then update the depth buffer, and its clusters are written to
// the output.
// Names that are not in the symbol map are our own, from what the code does; layouts are stand-ins from the uses in this
// function and in the functions around it.
// Q14: __forceinline marks the larger helpers that are inlined in this function in the game.

namespace Umbra
{
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
    template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

    // Q14: vector operations that the game keeps no separate copy of are macros here; the helpers it keeps copies of are
    // functions. A select is a macro, so it evaluates its mask twice.
    #define SIMDAdd(a, b) _mm_add_ps((a), (b))
    #define SIMDSub(a, b) _mm_sub_ps((a), (b))
    #define SIMDMultiply(a, b) _mm_mul_ps((a), (b))
    #define SIMDBitwiseAnd(a, b) _mm_and_ps((a), (b))
    #define SIMDBitwiseOr(a, b) _mm_or_ps((a), (b))
    #define SIMDBitwiseAndNot(a, b) _mm_andnot_ps((a), (b))
    #define SIMDBitwiseXor(a, b) _mm_xor_ps((a), (b))
    #define SIMDMax(a, b) _mm_max_ps((a), (b))
    #define SIMDMin(a, b) _mm_min_ps((a), (b))
    #define SIMDMergeLow(a, b) _mm_unpacklo_ps((a), (b))
    #define SIMDMergeHigh(a, b) _mm_unpackhi_ps((a), (b))
    #define SIMDMoveLowHigh(a, b) _mm_movelh_ps((a), (b))
    #define SIMDMoveHighLow(a, b) _mm_movehl_ps((a), (b))
    #define SIMDCompareEQ(a, b) _mm_cmpeq_ps((a), (b))
    #define SIMDCompareGE(a, b) _mm_cmpge_ps((a), (b))
    #define SIMDCompareGT(a, b) _mm_cmpgt_ps((a), (b))
    #define SIMDCompareLT(a, b) _mm_cmplt_ps((a), (b))
    #define SIMDBitwiseAnd32(a, b) _mm_and_si128((a), (b))
    #define SIMDBitwiseOr32(a, b) _mm_or_si128((a), (b))
    #define SIMDBitwiseAndNot32(a, b) _mm_andnot_si128((a), (b))
    #define SIMDCompareGT32(a, b) _mm_cmpgt_epi32((a), (b))
    #define SIMDReciprocal(a) _mm_rcp_ps((a))
    static inline int SIMDMoveMask(__m128 a) { return _mm_movemask_ps(a); }
    #define SIMDFloatToInt32(a) _mm_cvttps_epi32((a))
    #define SIMDIntToFloatBits(a) _mm_castsi128_ps((a))
    #define SIMDFloatBitsToInt(a) _mm_castps_si128((a))
    #define SIMDZero() _mm_setzero_ps()
    static inline __m128 SIMDLoadConst(float v) { return _mm_set1_ps(v); }
    #define SIMDOne() SIMDLoadConst(1.0f)
    #define SIMDMinusOne() SIMDLoadConst(-1.0f)
    #define SIMDReplicateX(a) _mm_shuffle_ps((a), (a), 0x00)
    #define SIMDReplicateY(a) _mm_shuffle_ps((a), (a), 0x55)
    #define SIMDReplicateZ(a) _mm_shuffle_ps((a), (a), 0xaa)
    #define SIMDReplicateW(a) _mm_shuffle_ps((a), (a), 0xff)
    static inline __m128 SIMDLoadAligned(const float* source) { return _mm_load_ps(source); }
    static inline __m128 SIMDLoad(const float* source) { return _mm_loadu_ps(source); }
    static inline __m128i SIMDLoadAligned32(const int* source) { return _mm_load_si128((const __m128i*)source); }
    // Q14: the four integers go through an array that is read back as a vector.
    static inline __m128 SIMDSet(int i, int j, int k, int l) { __declspec(align(16)) int v[4]; v[0] = i; v[1] = j; v[2] = k; v[3] = l; return *(const __m128*)v; }
    static inline __m128 SIMDSet(float i, float j, float k, float l) { return _mm_setr_ps(i, j, k, l); }
    static inline __m128i SIMDReplicate(int v) { return _mm_set1_epi32(v); }
    inline __m128 SIMDNegate(const __m128& a) { return SIMDBitwiseXor(SIMDIntToFloatBits(SIMDReplicate(0x80000000)), a); }

    static inline int SIMDCompareGTTestAny(const __m128& a, const __m128& b) { return SIMDMoveMask(SIMDCompareGT(a, b)); }
    static inline int SIMDOrTestAny(const __m128& a, const __m128& b) { return SIMDMoveMask(SIMDBitwiseOr(a, b)); }
    // Takes b where the mask is set and a elsewhere.
    #define SIMDSelect(a, b, mask) SIMDBitwiseOr(SIMDBitwiseAndNot(mask, a), SIMDBitwiseAnd(mask, b))

    // The reciprocal; zero counts as one.
    inline __m128 SIMDSafeReciprocal(const __m128& a)
    {
        __m128 zero = SIMDCompareEQ(SIMDZero(), a);
        return SIMDReciprocal(SIMDSelect(a, SIMDOne(), zero));
    }

    // Four-lane dot product, the same value in every lane.
    inline __m128 SIMDDot4(const __m128& a, const __m128& b)
    {
        __m128 p = SIMDMultiply(a, b);
        __m128 x = SIMDReplicateX(p);
        __m128 y = SIMDReplicateY(p);
        __m128 z = SIMDReplicateZ(p);
        __m128 w = SIMDReplicateW(p);
        return SIMDAdd(SIMDAdd(SIMDAdd(x, y), z), w);
    }

    // Raises the low corner of a rectangle to the bounds and lowers the high corner to them.
    inline __m128i clampRect(const __m128i& rect, const __m128i& bounds)
    {
        __m128i mn = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), rect), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), bounds));
        __m128i mx = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), bounds), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), rect));
        return SIMDFloatBitsToInt(SIMDSelect(SIMDIntToFloatBits(mn), SIMDIntToFloatBits(mx), SIMDSet(-1, -1, 0, 0)));
    }

    struct ClipMasks { __m128 left; __m128 right; __m128 bottom; __m128 top; };

    inline void getClipMasks(const __m128& x, const __m128& y, const __m128& w, ClipMasks& masks)
    {
        masks.left = SIMDCompareLT(SIMDNegate(w), x);
        masks.right = SIMDCompareLT(x, w);
        masks.bottom = SIMDCompareLT(SIMDNegate(w), y);
        masks.top = SIMDCompareLT(y, w);
    }

    inline __m128 combineMax(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMax(lo, hi);
        return SIMDMax(m, SIMDMoveHighLow(m, m));
    }

    inline __m128 combineMin(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMin(lo, hi);
        return SIMDMin(m, SIMDMoveHighLow(m, m));
    }

    inline __m128 getMinMaxXY(const __m128& x0, const __m128& x1, const __m128& y0, const __m128& y1)
    {
        __m128 minXY = combineMin(SIMDMin(x0, x1), SIMDMin(y0, y1));
        __m128 maxXY = combineMax(SIMDMax(x0, x1), SIMDMax(y0, y1));
        return SIMDMoveLowHigh(minXY, maxXY);
    }

    inline void SIMDTranspose(__m128& x, __m128& y, __m128& z, __m128& w, const __m128& a, const __m128& b, const __m128& c, const __m128& d)
    {
        __m128 t0 = SIMDMergeLow(a, c);
        __m128 t1 = SIMDMergeLow(b, d);
        __m128 t2 = SIMDMergeHigh(a, c);
        __m128 t3 = SIMDMergeHigh(b, d);
        x = SIMDMergeLow(t0, t1);
        y = SIMDMergeHigh(t0, t1);
        z = SIMDMergeLow(t2, t3);
        w = SIMDMergeHigh(t2, t3);
    }

    // Squared distance from a point to a box, the fourth lane left out.
    inline __m128 getDistanceSquared(const __m128& point, const __m128& mn, const __m128& mx)
    {
        __m128 d = SIMDBitwiseAnd(SIMDSub(SIMDMin(mx, SIMDMax(mn, point)), point), SIMDSet(-1, -1, -1, 0));
        return SIMDDot4(d, d);
    }

    // The bits of a float as an integer and back.
    static inline unsigned int floatToBits(float f)
    {
        union { float f; unsigned int u; } value;
        value.f = f;
        return value.u;
    }

    static inline float bitsToFloat(unsigned int u)
    {
        union { unsigned int u; float f; } value;
        value.u = u;
        return value.f;
    }

    // The bits of a float without its sign: larger absolute values give larger integers.
    static inline int getAbsoluteBits(float f) { return floatToBits(f) & 0x7fffffff; }
    // One for a negative float.
    static inline unsigned int getSignBit(const float& f) { return *(const unsigned int*)&f >> 31; }
    static inline float absolute(float f) { return (float)fabs(f); }

    class Vector2i
    {
    public:
        Vector2i() {}
        Vector2i(int ai, int aj) : i(ai), j(aj) {}
        // Q14: written out, but it copies member by member as the implicit one would.
        Vector2i& operator=(const Vector2i& v) { i = v.i; j = v.j; return *this; }

        int i;
        int j;
    };

    class Vector3i
    {
    public:
        Vector3i(int ai, int aj, int ak) : i(ai), j(aj), k(ak) {}

        const int& operator[](int axis) const { return (&i)[axis]; }

        int i;
        int j;
        int k;
    };

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

        const float& operator[](int axis) const { return (&x)[axis]; }

        float x;
        float y;
        float z;
    };

    class Vector4
    {
    public:
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        const float& operator[](int axis) const { return (&x)[axis]; }
        __m128 load() const { return SIMDLoadAligned(&x); }

        float x;
        float y;
        float z;
        float w;
    };

    class Vector4i
    {
    public:
        Vector4i() : i(0), j(0), k(0), l(0) {}
        Vector4i(int ai, int aj, int ak, int al) { i = ai; j = aj; k = ak; l = al; }

        __m128i load() const { return SIMDLoadAligned32(&i); }

        int i;
        int j;
        int k;
        int l;
    };

    // Whether a rectangle has any area.
    inline bool isNonEmpty(const Vector4i& rect) { return rect.k > rect.i && rect.l > rect.j; }

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    // The box of an object for the distance test: its low and its high corner, with the squared near limit and the squared
    // far limit in their fourth lanes.
    struct DistanceRange
    {
        Vector4 mn;
        Vector4 mx;
    };

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline float dot(const Vector4& plane, const Vector3& p) { return plane.x * p.x + plane.y * p.y + plane.z * p.z + plane.w; }

    // A point with one in the fourth lane.
    inline __m128 SIMDLoadW1(const Vector3& v)
    {
        return SIMDSelect(SIMDLoad(&v.x), SIMDOne(), SIMDSet(0, 0, 0, -1));
    }

    // Whether the scaled squared distance from a point to the box is at least the near limit and less than the far one.
    inline bool isInRange(const __m128& point, const DistanceRange& range, const __m128& scale)
    {
        __m128 mn = range.mn.load();
        __m128 mx = range.mx.load();
        __m128 distanceSquared = SIMDMultiply(getDistanceSquared(point, mn, mx), scale);
        return SIMDOrTestAny(SIMDCompareGE(distanceSquared, SIMDReplicateW(mx)), SIMDCompareLT(distanceSquared, SIMDReplicateW(mn))) == 0;
    }

    // Test and set one bit of a bit array; the last one does both and returns the old value.
    static inline bool testBit(const unsigned int* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }
    static inline void setBit(unsigned int* bits, int index) { bits[index >> 5] |= 1 << (index & 31); }
    static inline bool testAndSetBit(unsigned int* bits, int index)
    {
        unsigned int& word = bits[index >> 5];
        unsigned int mask = 1u << (index & 31);
        unsigned int old = word;
        word = old | mask;
        return (old & mask) != 0;
    }

    class Offset
    {
    public:
        const void* getAddress(const void* base) const
        {
            if (offset == 0)
                return 0;
            return (const unsigned char*)base + offset;
        }
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, const Offset& o, int e, int c = -1) : base(b), offset(o), elementSize(e), count(c) {}

        template <class T> const T& get(int index) const { return ((const T*)((const unsigned char*)base + offset))[index]; }
        const void* getBase() const { return (const unsigned char*)base + offset; }
        int getCount() const { return count; }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // The words that hold a number of bits.
    static inline unsigned int getWordCount(unsigned int bits) { return (bits + 31) / 32; }

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        return (word >> shift) & ((1u << bits) - 1);
    }

    struct Range
    {
        unsigned int first;
        int count;
    };

    // The upper half of a packed pair of coordinates.
    static inline int getHighHalf(unsigned int pair) { return pair >> 16; }

    // A box in the grid of a tile.
    struct PackedAABB
    {
        __m128 getMin() const { return _mm_cvtepi32_ps(_mm_set_epi32(0, getHighHalf(zx), (unsigned short)xy, getHighHalf(xy))); }
        __m128 getMax() const { return _mm_cvtepi32_ps(_mm_set_epi32(0, (unsigned short)yz, getHighHalf(yz), (unsigned short)zx)); }

        unsigned int xy;
        unsigned int zx;
        unsigned int yz;
    };

    struct CellRecord
    {
        Range portals;
        Range objects;
        Range clusters;
        PackedAABB bounds;
    };

    class ImpTome
    {
    public:

        Offset getVisibility() const { return visibility; }
        Offset getVisibilityIndices() const { return visibilityIndices; }
        Offset getVisibilityLimits() const { return visibilityLimits; }
        int getVisibilityStride() const { return visibilityStride; }
        // The bits of an index and of a run length in the object lists, and the same for the cluster lists.
        int getObjectIndexBits() const { return unpackBits(listBits, 0, 5); }
        int getObjectRunBits() const { return unpackBits(listBits, 5, 5); }
        int getClusterIndexBits() const { return unpackBits(listBits, 10, 5); }
        int getClusterRunBits() const { return unpackBits(listBits, 15, 5); }

        // Q14: the bit counts are unpacked here again instead of calling the getters above
        DataArray getObjectLists() const { return DataArray(this, objectLists, sizeof(unsigned int), getWordCount((unpackBits(listBits, 0, 5) + unpackBits(listBits, 5, 5)) * objectListCount)); }
        DataArray getClusterLists() const { return DataArray(this, clusterLists, sizeof(unsigned int), getWordCount((unpackBits(listBits, 10, 5) + unpackBits(listBits, 15, 5)) * clusterListCount)); }

        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
        uint32_t unk40, unk44, unk48, unk4c, unk50;
        unsigned int listBits;
        Offset objectLists;
        int objectListCount;
        Offset clusterLists;
        int clusterListCount;
        uint32_t unk68, unk6c;
        Offset vertices;
        uint32_t unk74, unk78, unk7c;
        uint32_t unk80, unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
        uint32_t unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc;
        uint32_t unkc0, unkc4, unkc8, unkcc, unkd0, unkd4, unkd8, unkdc;
        uint32_t unke0, unke4, unke8, unkec, unkf0, unkf4, unkf8, unkfc;
        uint32_t unk100, unk104, unk108, unk10c, unk110, unk114, unk118, unk11c;
        uint32_t unk120, unk124, unk128, unk12c, unk130, unk134, unk138;
        Offset visibility;
        Offset visibilityIndices;
        Offset visibilityLimits;
        int visibilityStride;
    };

    // A position on the cube around an object: the face, and the cell in its 16x16 grid.
    struct CubeCell
    {
        Vector2i uv;
        int face;
    };

    // The axis with the largest value.
    static inline int getMajorAxis(const Vector3i& v)
    {
        if (v.i >= v.j)
            return (v.i >= v.k) ? 0 : 2;
        return (v.j >= v.k) ? 1 : 2;
    }

    static inline int getNextAxis(int axis) { return (1 << axis) & 3; }
    static inline int getFaceAxis(int face) { return (face >> 1) & 3; }

    // The cell of the cube that a direction points to.
    static __forceinline CubeCell getCubeCell(const Vector3& direction)
    {
        CubeCell cell;
        Vector3i size(getAbsoluteBits(direction.x), getAbsoluteBits(direction.y), getAbsoluteBits(direction.z));
        int axis = getMajorAxis(size);
        int axis1 = getNextAxis(axis);
        if (size[axis] == 0)
        {
            cell.uv = Vector2i(0, 0);
            cell.face = 0;
            return cell;
        }
        float scale = 8.0f / absolute(direction[axis]);
        cell.face = (axis << 1) | (~getSignBit(direction[axis]) & 1);
        int axis2 = getNextAxis(axis1);
        cell.uv = Vector2i((int)(direction[axis1] * scale + 8.0f), (int)(direction[axis2] * scale + 8.0f));
        return cell;
    }

    // How far each object can be seen in every direction.
    class ObjectVisibility
    {
    public:
        struct Entry
        {
            struct Face
            {
                // Where the 4-bit limit numbers of the face start, and where its limits do.
                int first;
                unsigned int limits;
            };

            Face faces[6];
            Vector3 center;
            float unk3c;
        };

        ObjectVisibility(const ImpTome* tome)
            : m_entries((const Entry*)tome->getVisibility().getAddress(tome)), m_indices((const unsigned int*)tome->getVisibilityIndices().getAddress(tome)),
              m_limits((const uint16_t*)tome->getVisibilityLimits().getAddress(tome)), m_stride(tome->getVisibilityStride())
        {
        }

        const Entry& getEntry(int object) const { return m_entries[object]; }

        static int getBitOffset(int first, int stride, int u, int v) { return (((v << 4) + u) * stride + first) << 2; }

        // The distance limit of an object in a cell of the cube, along the axis of the face; it is stored as the high half
        // of a float.
        float getLimit(const Entry& entry, const CubeCell& cell) const
        {
            const Entry::Face& face = entry.faces[cell.face];
            int bit = getBitOffset(face.first, m_stride, cell.uv.i, cell.uv.j);
            uint16_t index = (uint16_t)((m_indices[bit >> 5] >> (bit & 31)) & 15);
            const uint16_t* limits = m_limits + face.limits;
            return bitsToFloat(limits[index] << 16);
        }

    private:
        const Entry* m_entries;
        const unsigned int* m_indices;
        const uint16_t* m_limits;
        int m_stride;
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04;
        // The object index table.
        DataArray getObjectMap(const void* base) const { return DataArray(base, objectMap, sizeof(int)); }

        Offset objectMap;
        Offset tileMap;
    };

    struct ImpTile;
    struct ExternalCells;

    class MappedTile
    {
    public:
        const ImpTome* getTome() const { return tome; }
        bool hasExternalData() const { return ext != 0; }

        // The indices among all loaded objects and clusters of one named in this tile's own data.
        int mapObject(int object) const
        {
            if (!external)
                return object;
            return external->getObjectMap(base).get<int>(object);
        }

        int mapCluster(int cluster) const
        {
            if (external && cluster != -1)
                cluster += clusterOffset;
            return cluster;
        }

        int index;
        int unk04;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int clusterOffset;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
    };

    class DebugState
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        void* debugRenderer;
    };

    class QueryContext
    {
    public:
        enum Stat
        {
            STAT_OBJECTS_TESTED = 7,
            STAT_OBJECTS_VISIBLE = 8,
            STAT_OBJECTS_FRUSTUM_CULLED = 9,
            STAT_OBJECTS_DISTANCE_CULLED = 10,
            STAT_OBJECTS_VISIBILITY_CULLED = 11,
            STAT_OBJECTS_CONTRIBUTION_CULLED = 12
        };

        // Draws a box with the debug renderer; with faceLines as lines on each of its faces.
        void FUN_142902da0(const Vector3& mn, const Vector3& mx, const Vector4& color, bool faceLines);

        bool debugEnabled(unsigned int flag) const { return m_state->debugRenderer && (m_debugFlags & flag); }
        int getStat(int stat) const { return max2(m_stats[stat], 0); }
        void setStat(int stat, int value) { m_stats[stat] = value; }

        DebugState* m_state;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        int unk30;
        int m_error;
        unsigned int m_debugFlags;
        unsigned int unk3c;
        uint64_t unk40, unk48, unk50, unk58, unk60;
        int* m_stats;
    };

    // An output array of the user; values past its end are counted only.
    template <class T> class UserList
    {
    public:
        bool isNull() const { return items == 0; }

        bool append(const T& value)
        {
            bool fits = count < capacity;
            if (fits)
                items[count] = value;
            count++;
            return fits;
        }

        T* items;
        int capacity;
        int count;
    };

    class DepthBuffer
    {
    public:
        uint64_t unk00;
        uint8_t* data;
        float maxValue;
        uint32_t unk14;
        uint64_t unk18, unk20, unk28, unk30, unk38, unk40;
    };

    class DepthResult;

    class QueryOutput
    {
    public:
        UserList<int>* getObjects() const { return objects; }
        UserList<int>* getClusters() const { return clusters; }
        unsigned int* getProcessedObjects() const { return processedObjects; }
        unsigned int* getObjectMask() const { return objectMask; }
        unsigned int* getClusterMask() const { return clusterMask; }
        DepthResult* getDepth() const { return depth; }
        void* getDepthMerge() const { return depthMerge; }
        // The squared distances and the contributions of the objects in the object list.
        UserList<float>& getDistances() { return distances; }
        UserList<float>& getContributions() { return contributions; }

        void* unk00;
        UserList<int>* objects;
        UserList<int>* clusters;
        unsigned int* processedObjects;
        unsigned int* objectMask;
        unsigned int* clusterMask;
        DepthResult* depth;
        void* depthMerge;
        uint64_t unk40;
        UserList<float> distances;
        UserList<float> contributions;
    };

    // The frustum planes that cross the current tile, by increasing index.
    struct ActivePlaneSet
    {
        int count;
        int planes[22];
    };

    class Transformer
    {
    public:
        bool isOrtho() const { return m_ortho; }
        const Vector3& getCameraPos() const { return m_cameraPos; }
        Vector4 getViewPlane() const { return m_viewPlane; }
        // Against the view direction: from the scene towards the camera of an orthographic view.
        Vector3 getDirectionToCamera() const { return Vector3(-m_viewPlane.x, -m_viewPlane.y, -m_viewPlane.z); }
        const Vector4* getMatrix() const { return m_worldToClip; }

        // The distance of the box corner that lies farthest inside a frustum plane.
        __m128 getPlaneDistance(int plane, __m128 mn, __m128 mx) const
        {
            __m128 corner = SIMDSelect(mn, mx, m_planeMasks[plane].load());
            return SIMDDot4(corner, m_planes[plane].load());
        }

        __m128 getExpand() const { return m_expand.load(); }

        // Whether a box is outside one of the planes or outside the bounds of the transformer. Without a set the active
        // planes of the transformer are taken; without any plane no box is outside.
        __forceinline bool isBoxOutside(const ActivePlaneSet* active, const __m128& mn, const __m128& mx) const
        {
            const int* planes = m_activePlanes;
            int count = m_activePlaneCount;
            if (active)
            {
                planes = active->planes;
                count = active->count;
            }
            if (count == 0)
                return false;

            __m128 outside = SIMDBitwiseOr(SIMDCompareGT(mn, m_boundsMax.load()), SIMDCompareLT(mx, m_boundsMin.load()));
            __m128 zero = SIMDZero();
            __m128 nearest = zero;
            while (count >= 4)
            {
                int plane0 = planes[0];
                int plane1 = planes[1];
                int plane2 = planes[2];
                int plane3 = planes[3];
                planes += 4;
                __m128 d0 = getPlaneDistance(plane0, mn, mx);
                __m128 d1 = getPlaneDistance(plane1, mn, mx);
                __m128 d2 = getPlaneDistance(plane2, mn, mx);
                __m128 d3 = getPlaneDistance(plane3, mn, mx);
                nearest = SIMDMin(nearest, SIMDMin(SIMDMin(d0, d1), SIMDMin(d2, d3)));
                count -= 4;
            }
            int plane;
            switch (count)
            {
            case 3:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            case 2:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            case 1:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            }
            return SIMDOrTestAny(SIMDCompareLT(nearest, zero), outside) != 0;
        }

        // The depth, after the division by w, of the box corner that is farthest along the first plane. With the two corners
        // swapped it is the depth of the nearest one.
        float getDepth(const __m128& mn, const __m128& mx) const
        {
            __m128 corner = SIMDSelect(mn, mx, m_planeMasks[0].load());
            return getPointDepth(corner);
        }

        float getPointDepth(const __m128& p) const
        {
            __declspec(align(16)) Vector4 zw;
            _mm_store_ps(&zw.x, SIMDMergeLow(SIMDDot4(m_depthNumerator.load(), p), SIMDDot4(m_depthDenominator.load(), p)));
            if (zw.x <= 0.0f)
                return 0.0f;
            return zw.x / zw.y;
        }

        // src: symbol map, 0x1428b9130. Projects a box and clamps the pixel rectangle around it to the bounds; the
        // contribution is the part of the view it covers.
        // Q14: exact where it is inlined into this function; the corners come by reference here but by value in the symbol, so
        // a separate copy of it is not the game's.
        __forceinline void transformBox(Vector4i& rect, const __m128& mn, const __m128& mx, bool clip, const Vector4i& bounds, float& contribution) const
        {
            const Vector4* rows = getMatrix();
            __m128 d = SIMDSub(mx, mn);
            __m128 dx = SIMDMultiply(SIMDReplicateX(d), rows[0].load());
            __m128 dy = SIMDMultiply(SIMDReplicateY(d), rows[1].load());
            __m128 dz = SIMDMultiply(SIMDReplicateZ(d), rows[2].load());
            __m128 base = SIMDAdd(SIMDMultiply(SIMDReplicateX(mn), rows[0].load()), SIMDAdd(SIMDMultiply(SIMDReplicateY(mn), rows[1].load()), SIMDAdd(SIMDMultiply(SIMDReplicateZ(mn), rows[2].load()), rows[3].load())));
            __m128 c1 = SIMDAdd(base, dx);
            __m128 c3 = SIMDAdd(c1, dy);
            __m128 c2 = SIMDAdd(base, dy);
            __m128 x0;
            __m128 y0;
            __m128 z0;
            __m128 w0;
            SIMDTranspose(x0, y0, z0, w0, base, c1, c3, c2);
            __m128 x1 = SIMDAdd(SIMDReplicateX(dz), x0);
            __m128 y1 = SIMDAdd(SIMDReplicateY(dz), y0);
            __m128 w1 = SIMDAdd(SIMDReplicateW(dz), w0);
            __m128 rcp0 = SIMDSafeReciprocal(w0);
            // Q14: the same as SIMDSafeReciprocal, written out: the game takes the operands of its masking in another order here.
            __m128 zero1 = SIMDCompareEQ(SIMDZero(), w1);
            __m128 rcp1 = SIMDReciprocal(SIMDSelect(w1, SIMDOne(), zero1));
            __m128 px0 = SIMDMultiply(x0, rcp0);
            __m128 py0 = SIMDMultiply(y0, rcp0);
            __m128 px1 = SIMDMultiply(x1, rcp1);
            __m128 py1 = SIMDMultiply(y1, rcp1);
            __m128 screen;
            if (clip && SIMDCompareGTTestAny(SIMDZero(), SIMDMin(w0, w1)))
            {
                ClipMasks masks0;
                ClipMasks masks1;
                getClipMasks(x0, y0, w0, masks0);
                getClipMasks(x1, y1, w1, masks1);
                // Q14: the limit has a name of its own; the name is our choice
                __m128 one = SIMDOne();
                __m128 inX0 = SIMDBitwiseAnd(masks0.left, masks0.right);
                __m128 inY0 = SIMDBitwiseAnd(masks0.bottom, masks0.top);
                __m128 inX1 = SIMDBitwiseAnd(masks1.left, masks1.right);
                __m128 inY1 = SIMDBitwiseAnd(masks1.bottom, masks1.top);
                // A corner beyond a side of the view takes the limit of that side.
                __m128 minXY = combineMin(SIMDMin(SIMDSelect(SIMDMinusOne(), SIMDSelect(one, px0, inX0), masks0.left), SIMDSelect(SIMDMinusOne(), SIMDSelect(one, px1, inX1), masks1.left)), SIMDMin(SIMDSelect(SIMDMinusOne(), SIMDSelect(one, py0, inY0), masks0.bottom), SIMDSelect(SIMDMinusOne(), SIMDSelect(one, py1, inY1), masks1.bottom)));
                __m128 maxXY = combineMax(SIMDMax(SIMDSelect(one, SIMDSelect(SIMDMinusOne(), px0, inX0), masks0.right), SIMDSelect(one, SIMDSelect(SIMDMinusOne(), px1, inX1), masks1.right)), SIMDMax(SIMDSelect(one, SIMDSelect(SIMDMinusOne(), py0, inY0), masks0.top), SIMDSelect(one, SIMDSelect(SIMDMinusOne(), py1, inY1), masks1.top)));
                screen = SIMDMoveLowHigh(minXY, maxXY);
            }
            else
                screen = getMinMaxXY(px0, px1, py0, py1);
            __m128 clamped = SIMDMin(screen, SIMDOne());
            clamped = SIMDMax(clamped, SIMDMinusOne());
            __m128 size = SIMDSub(SIMDMoveHighLow(clamped, clamped), clamped);
            _mm_store_ss(&contribution, SIMDMultiply(size, SIMDReplicateY(size)));
            contribution *= 0.25f;
            _mm_store_si128((__m128i*)&rect, clampRect(SIMDFloatToInt32(SIMDAdd(SIMDMultiply(SIMDLoadConst(32.0f), screen), SIMDSet(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f))), _mm_load_si128((const __m128i*)&bounds)));
        }

        // Collects the planes of a set that a box is not fully inside of, and tells whether there are any.
        bool FUN_1428fbe00(ActivePlaneSet& active, const ActivePlaneSet* planes, __m128 mn, __m128 mx) const;
        // src: symbol map. Clips a box to a set of planes.
        void frustumShrinkBox(const ActivePlaneSet* planes, __m128 mn, __m128 mx, __m128& clippedMin, __m128& clippedMax) const;

        uint64_t unk00, unk08, unk10, unk18;
        Vector4 m_depthNumerator;
        Vector4 m_depthDenominator;
        Vector4 m_worldToClip[4];
        // The normal of this plane is the view direction.
        Vector4 m_viewPlane;
        uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
        Vector4 m_planes[22];
        Vector4 m_planeMasks[22];
        Vector3 m_cameraPos;
        int m_activePlaneCount;
        uint32_t unk4b0;
        bool m_flip;
        uint8_t unk4b5, unk4b6, unk4b7;
        uint64_t unk4b8;
        Vector4 m_expand;
        uint32_t unk4d0;
        int m_activePlanes[22];
        uint32_t unk52c;
        Vector4 m_boundsMin;
        Vector4 m_boundsMax;
        uint64_t unk550, unk558;
        uint8_t unk560;
        bool m_ortho;
    };

    // Up to 31 bits at a bit position.
    static __forceinline unsigned int extractNarrow(const unsigned int* data, int position, int bits)
    {
        unsigned int word = position >> 5;
        unsigned int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        unsigned int hi = data[word + 1] << (32 - shift);
        hi &= ~((1u << (31 - shift)) - 1);
        return (hi | lo) & ((1u << bits) - 1);
    }

    // 32 bits at a bit position.
    static inline unsigned int extractWide(const unsigned int* data, int position)
    {
        unsigned int word = position >> 5;
        int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        int up = 32 - shift;
        unsigned int hi = (data[word + 1] << up) & ~((1u << up) - 1);
        hi &= (unsigned int)((-shift) >> 31);
        return hi | lo;
    }

    // Reads values of any width from a packed bit stream.
    class BitReader
    {
    public:
        void init(const DataArray& words, int position, int bits)
        {
            if (!bits)
                return;
            m_words = (const unsigned int*)words.getBase();
            m_bitsLeft = bits;
            m_position = position;
        }

        __forceinline unsigned int readShort(int bits)
        {
            unsigned int value = extractNarrow(m_words, m_position, bits);
            m_position += bits;
            m_bitsLeft -= bits;
            return value;
        }

        __forceinline unsigned int read(int bits)
        {
            unsigned int value = (bits < 32) ? extractNarrow(m_words, m_position, bits) : extractWide(m_words, m_position);
            m_position += bits;
            m_bitsLeft -= bits;
            return value;
        }

    private:
        const unsigned int* m_words;
        int m_bitsLeft;
        int m_position;
    };

    // Reads a list of indices that is stored as runs of consecutive ones.
    class IndexListReader
    {
    public:
        void init(const DataArray& lists, int indexBits, int runBits, int first, int count)
        {
            int width = indexBits + runBits;
            int start = width * first;
            m_bits.init(lists, start, lists.getCount() * 32 - start);
            m_indexBits = indexBits;
            m_runBits = runBits;
            m_wide = width > 31;
            m_runLeft = 0;
            m_count = count;
        }

        __forceinline int next()
        {
            if (m_runLeft == 0)
            {
                if (!m_wide)
                {
                    unsigned int value = m_bits.readShort(m_indexBits + m_runBits);
                    m_next = value & ((1u << m_indexBits) - 1);
                    m_runLeft = value >> m_indexBits;
                }
                else
                {
                    m_next = m_bits.read(m_indexBits);
                    m_runLeft = m_bits.read(m_runBits);
                }
            }
            m_count--;
            m_runLeft--;
            return m_next++;
        }

    private:
        BitReader m_bits;
        int m_indexBits;
        int m_runBits;
        int m_count;
        int m_next;
        int m_runLeft;
        bool m_wide;
    };

    class BlockRect
    {
    public:
        // The rectangle in pixels.
        Vector4i getBounds() const { return Vector4i(minX << 3, minY << 2, maxX << 3, maxY << 2); }

        uint8_t minX;
        uint8_t minY;
        uint8_t maxX;
        uint8_t maxY;
    };

    class BlockRasterBuffer
    {
    public:
        Vector4i getBounds() const { return rect.getBounds(); }

        BlockRect rect;
        void* buffer;
    };

    class RasterOps
    {
    public:
        // Whether any set pixel of the buffer is inside a rectangle; with a depth buffer only pixels whose stored depth is at
        // least z count.
        static bool FUN_142924fb0(const BlockRasterBuffer& buffer, const Vector4i& rect);
        static bool FUN_142925110(const BlockRasterBuffer& buffer, const Vector4i& rect, const DepthBuffer& depth, float z);
        // Raises the depth buffer to z where the raster buffer has set pixels.
        static void FUN_142925500(const BlockRasterBuffer& buffer, DepthBuffer& depth, float z);
    };

    class ArrayMapper
    {
    public:
        template <class T> void get(T& value, int index) const { value = *(const T*)((const unsigned char*)data + (intptr_t)elementSize * index); }

        void* workStorage;
        const void* data;
        uint64_t unk10, unk18, unk20;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    // An array that is read through a list of indices.
    template <class T> class IndexedArray
    {
    public:
        bool isNull() const { return m_data == 0; }
        // Q14: the indices are read as unsigned ones.
        void setIndices(const int* indices) { m_indices = (const unsigned int*)indices; }

        // Loads the first two elements into the cache.
        void prefetch() const
        {
            _mm_prefetch((const char*)&m_data[m_indices[0]], _MM_HINT_T0);
            _mm_prefetch((const char*)&m_data[m_indices[1]], _MM_HINT_T0);
        }

        const T& get(int index) const
        {
            _mm_prefetch((const char*)&m_data[m_indices[index + 2]], _MM_HINT_T0);
            return m_data[m_indices[index]];
        }

    private:
        const T* m_data;
        const unsigned int* m_indices;
    };

    class BufferAllocator;

    class TileTraverseTree
    {
    public:
        uint64_t unk000, unk008, unk010;
        const uint32_t* m_traversable;
        uint64_t unk020, unk028, unk030, unk038, unk040, unk048;
        uint16_t* m_cellLists;
        uint64_t unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
        uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
        uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
        uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
        uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
        uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
        uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
        uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
        uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
        uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
        uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
        uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
        uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
        uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
        uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
        uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
        uint64_t unk6c0, unk6c8, unk6d0;
        int m_path[40];
        int m_pathLength;
        int m_pathTile;
    };

    struct AxisNormals
    {
        __m128 x;
        __m128 y;
        __m128 z;
    };

    class PortalCuller
    {
    public:
        class CellData
        {
        public:
            int getSlot() const { return slot; }
            const BlockRasterBuffer& getBuffer() const { return buffer; }

            uint16_t next;
            uint16_t prev;
            uint16_t slot;
            uint16_t unk06;
            BlockRasterBuffer buffer;
        };

    private:
        void FUN_1429123c0(uint16_t cell);

        CellData& getCell(uint16_t cell) const { return m_cells[cell]; }
        QueryOutput& getOutput() const { return *m_output; }

        // Counts one more event of a kind.
        void countStat(int stat) { m_query->setStat(stat, m_query->getStat(stat) + 1); }

        // The farthest depth of the part of a cell's box that is inside the frustum.
        __forceinline float getCellDepth(const CellRecord& record) const
        {
            __m128 mn = SIMDAdd(SIMDMultiply(record.bounds.getMin(), m_cellSize.load()), SIMDSub(m_origin.load(), m_expand.load()));
            __m128 mx = SIMDAdd(SIMDMultiply(record.bounds.getMax(), m_cellSize.load()), SIMDAdd(m_origin.load(), m_expand.load()));
            if (m_activePlanes.count > 0)
            {
                ActivePlaneSet crossing;
                m_transformer->FUN_1428fbe00(crossing, &m_activePlanes, mn, mx);
                if (crossing.count > 0)
                    m_transformer->frustumShrinkBox(&crossing, mn, mx, mn, mx);
            }
            return m_transformer->getDepth(mn, mx);
        }

        __forceinline void outputCluster(int cluster)
        {
            if (!testAndSetBit(getOutput().getClusterMask(), cluster))
                getOutput().getClusters()->append(cluster);
        }

        QueryContext* m_query;
        Transformer* m_transformer;
        QueryOutput* m_output;
        IndexedArray<AABB> m_objectBounds;
        IndexedArray<DistanceRange> m_objectDistances;
        // The objects being tested: their indices among all loaded tomes and in the tome of the current tile.
        int m_objects[32];
        int m_objectLocals[32];
        uint64_t unk138;
        BufferAllocator* m_allocator;
        float unk148;
        // For each axis, whether the view direction points to its positive side.
        int m_dirSign[3];
        uint64_t unk158;
        // The factor on squared distances, and the point they are measured from.
        Vector4 m_distanceScale;
        Vector4 m_distancePoint;
        BlockRect m_depthRect;
        uint32_t unk184;
        uint64_t unk188;
        DepthBuffer m_depthBuffer;
        DepthBuffer m_depthMerge;
        TileTraverseTree m_traverse;
        int unk9a0;
        uint32_t unk9a4;
        CellData* m_cells;
        uint16_t m_freeCells;
        uint16_t m_readyCells;
        uint32_t unk9b4;
        uint64_t unk9b8;
        Vector4 m_origin;
        Vector4 m_cellSize;
        Vector4 m_expand;
        AxisNormals m_axisNormals[6];
        // The camera and the portal expansion in the grid of the current tile.
        Vector4i m_gridCamera;
        Vector4i m_gridExpand;
        // The face of the main axis of an orthographic view direction.
        int m_viewFace;
        uint32_t unkb34;
        MappedTile m_tile;
        int m_tileIndex;
        uint32_t unkb7c;
        // The frustum planes that cross the current tile.
        ActivePlaneSet m_activePlanes;
        uint32_t unkbdc;
        ArrayMapper m_cellRecords;
        ArrayMapper m_externalRanges;
        uint64_t unkc50;
        IndexListReader m_indexList;
        uint16_t m_slotCells[0x7ff];
        uint16_t m_rootCell;
        int m_numQueued;
        float m_visibilityTolerance;
        uint8_t unk1c88;
        bool m_testVisibility;
        uint8_t unk1c8a, unk1c8b;
        float m_minContribution;
        int m_reclaimBudget;
    };

    void PortalCuller::FUN_1429123c0(uint16_t cell)
    {
        const CellData& cellData = getCell(cell);
        CellRecord record;
        m_cellRecords.get(record, cellData.getSlot());
        const ImpTome* tome = m_tile.getTome();
        ObjectVisibility visibility(tome);

        if (getOutput().getObjects() || getOutput().getObjectMask())
        {
            m_indexList.init(tome->getObjectLists(), tome->getObjectIndexBits(), tome->getObjectRunBits(), record.objects.first, record.objects.count);
            bool hasDistances = !m_objectDistances.isNull();
            __declspec(align(16)) Vector4i bounds = cellData.getBuffer().getBounds();
            bool hasExternalData = m_tile.hasExternalData();
            bool ortho = m_transformer->isOrtho();
            Vector3 orthoToCamera = m_transformer->getDirectionToCamera();

            // Q14: two counters with the same steps; the second is lowered after the batch is set up and ends the loop.
            int numUnread = record.objects.count;
            int numLeft = numUnread;
            while (numLeft)
            {
                int numObjects = 0;
                int batch = min2(numUnread, 32);
                numUnread -= batch;
                for (int j = 0; j < batch; j++)
                {
                    int local = m_indexList.next();
                    int object = m_tile.mapObject(local);
                    if (!testBit(getOutput().getProcessedObjects(), object))
                    {
                        m_objectLocals[numObjects] = local;
                        m_objects[numObjects] = object;
                        numObjects++;
                    }
                }
                // Q14: two tests of the same count, one after the other; an else would mean the same
                if (numObjects)
                {
                    if (hasDistances)
                        m_objectDistances.setIndices(m_objects);
                    m_objectBounds.setIndices(m_objects);
                }
                numLeft -= batch;
                if (!numObjects)
                    continue;

                if (hasDistances)
                    m_objectDistances.prefetch();
                m_objectBounds.prefetch();
                for (int i = 0; i < numObjects; i++)
                {
                    countStat(QueryContext::STAT_OBJECTS_TESTED);
                    int object = m_objects[i];
                    int local = m_objectLocals[i];

                    if (hasDistances && !isInRange(m_distancePoint.load(), m_objectDistances.get(i), m_distanceScale.load()))
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_DISTANCE_CULLED);
                        continue;
                    }

                    const AABB& box = m_objectBounds.get(i);
                    const Transformer* transformer = m_transformer;
                    __m128 mn = SIMDLoadW1(box.mn);
                    __m128 mx = SIMDLoadW1(box.mx);
                    mn = SIMDSub(mn, transformer->getExpand());
                    mx = SIMDAdd(mx, transformer->getExpand());
                    if (transformer->isBoxOutside(&m_activePlanes, mn, mx))
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_FRUSTUM_CULLED);
                        continue;
                    }

                    if (m_testVisibility)
                    {
                        bool visible = false;
                        if (!ortho)
                        {
                            const ObjectVisibility::Entry& entry = visibility.getEntry(local);
                            Vector3 toCamera = transformer->getCameraPos() - entry.center;
                            CubeCell cell = getCubeCell(toCamera);
                            float limit = visibility.getLimit(entry, cell);
                            if (absolute(toCamera[getFaceAxis(cell.face)]) < limit + m_visibilityTolerance)
                                visible = true;
                        }
                        else
                        {
                            const ObjectVisibility::Entry& entry = visibility.getEntry(local);
                            Vector4 plane = transformer->getViewPlane();
                            CubeCell cell = getCubeCell(orthoToCamera);
                            float distance = dot(plane, entry.center);
                            float limit = visibility.getLimit(entry, cell);
                            if (limit > absolute(distance * plane[getFaceAxis(cell.face)]))
                                visible = true;
                        }
                        if (!visible)
                        {
                            if (!hasExternalData)
                                setBit(getOutput().getProcessedObjects(), object);
                            countStat(QueryContext::STAT_OBJECTS_VISIBILITY_CULLED);
                            continue;
                        }
                    }

                    __declspec(align(16)) Vector4i rect;
                    float contribution;
                    transformer->transformBox(rect, mn, mx, true, bounds, contribution);
                    if (contribution < m_minContribution)
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_CONTRIBUTION_CULLED);
                        continue;
                    }
                    if (!isNonEmpty(rect))
                        continue;

                    bool visible;
                    if (getOutput().getDepthMerge())
                        visible = RasterOps::FUN_142925110(cellData.getBuffer(), rect, m_depthMerge, transformer->getDepth(mx, mn)); // the nearest depth of the box
                    else
                        visible = RasterOps::FUN_142924fb0(cellData.getBuffer(), rect);
                    if (visible)
                    {
                        countStat(QueryContext::STAT_OBJECTS_VISIBLE);
                        setBit(getOutput().getProcessedObjects(), object);
                        if (getOutput().getObjects())
                            getOutput().getObjects()->append(object);
                        if (getOutput().getObjectMask())
                            setBit(getOutput().getObjectMask(), object);
                        if (!getOutput().getDistances().isNull())
                        {
                            __m128 lo = SIMDLoad(hasDistances ? &m_objectDistances.get(i).mn.x : &box.mn.x);
                            __m128 hi = SIMDLoad(hasDistances ? &m_objectDistances.get(i).mx.x : &box.mx.x);
                            float distanceSquared;
                            _mm_store_ss(&distanceSquared, getDistanceSquared(m_distancePoint.load(), lo, hi));
                            getOutput().getDistances().append(distanceSquared);
                        }
                        if (!getOutput().getContributions().isNull())
                            getOutput().getContributions().append(contribution);
                        // Q14: the corners are passed as copies, written out by component.
                        if (m_query->debugEnabled(0x80))
                            m_query->FUN_142902da0(Vector3(box.mn.x, box.mn.y, box.mn.z), Vector3(box.mx.x, box.mx.y, box.mx.z), Vector4(0.1f, 0.0f, 1.2f, 1.0f), false);
                    }
                }
            }
        }

        if (getOutput().getDepth())
        {
            float depth = getCellDepth(record);
            if (depth > 1.0f)
                depth = 1.0f;
            RasterOps::FUN_142925500(cellData.getBuffer(), m_depthBuffer, depth);
        }

        if (getOutput().getClusters())
        {
            // Q14: the range has a reference of its own; the name is our choice
            const Range& clusters = record.clusters;
            int count = clusters.count;
            if (!count)
                outputCluster(m_tile.mapCluster(clusters.first));
            else
            {
                m_indexList.init(tome->getClusterLists(), tome->getClusterIndexBits(), tome->getClusterRunBits(), clusters.first, count);
                while (count)
                {
                    count--;
                    outputCluster(m_tile.mapCluster(m_indexList.next()));
                }
            }
        }
    }
}
}   // namespace f4m_1429123c0
#pragma pop_macro("SIMDAdd")
#pragma pop_macro("SIMDBitwiseAnd")
#pragma pop_macro("SIMDBitwiseAnd32")
#pragma pop_macro("SIMDBitwiseAndNot")
#pragma pop_macro("SIMDBitwiseAndNot32")
#pragma pop_macro("SIMDBitwiseOr")
#pragma pop_macro("SIMDBitwiseOr32")
#pragma pop_macro("SIMDBitwiseXor")
#pragma pop_macro("SIMDCompareEQ")
#pragma pop_macro("SIMDCompareGE")
#pragma pop_macro("SIMDCompareGT")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDCompareLT")
#pragma pop_macro("SIMDFloatBitsToInt")
#pragma pop_macro("SIMDFloatToInt32")
#pragma pop_macro("SIMDIntToFloatBits")
#pragma pop_macro("SIMDMax")
#pragma pop_macro("SIMDMergeHigh")
#pragma pop_macro("SIMDMergeLow")
#pragma pop_macro("SIMDMin")
#pragma pop_macro("SIMDMinusOne")
#pragma pop_macro("SIMDMoveHighLow")
#pragma pop_macro("SIMDMoveLowHigh")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDOne")
#pragma pop_macro("SIMDReciprocal")
#pragma pop_macro("SIMDReplicateW")
#pragma pop_macro("SIMDReplicateX")
#pragma pop_macro("SIMDReplicateY")
#pragma pop_macro("SIMDReplicateZ")
#pragma pop_macro("SIMDSelect")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("SIMDZero")
