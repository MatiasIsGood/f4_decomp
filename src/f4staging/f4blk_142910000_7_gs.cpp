// src/f4staging/f4blk_142910000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142917340
namespace f4m_142917340 {
// src: class Umbra::PortalCuller from its constructor 0x142910bf0, enterTile 0x142911ef0, execute 0x1429121e0 and
// nextCellToProcess 0x142916410 in the symbol map; the function itself has no known name
// Umbra occlusion runtime: the portal culler's main traversal. Tiles are entered in the order of the tile tree. Every
// cell queued in a tile is processed: its portals are projected and rasterised into the buffer of the cell behind them,
// and that cell is queued in turn. When the tile is done its cells go to FUN_1429123c0 and are freed. Portals to the outside end
// in the root cell, whose buffer updates the depth buffer at the end.
// Names that are not in the symbol map are our own, from what the code does; layouts are stand-ins from the uses in this
// function and in the functions around it.

namespace Umbra
{
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }

    static inline __m128 SIMDAdd(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static inline __m128 SIMDSub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
    static inline __m128 SIMDMultiply(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static inline __m128 SIMDBitwiseAnd(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
    static inline __m128 SIMDBitwiseOr(__m128 a, __m128 b) { return _mm_or_ps(a, b); }
    static inline __m128 SIMDBitwiseAndNot(__m128 a, __m128 b) { return _mm_andnot_ps(a, b); }
    static inline __m128 SIMDBitwiseXor(__m128 a, __m128 b) { return _mm_xor_ps(a, b); }
    static inline __m128 SIMDMax(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
    static inline __m128 SIMDMin(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
    static inline __m128 SIMDMergeLow(__m128 a, __m128 b) { return _mm_unpacklo_ps(a, b); }
    static inline __m128 SIMDMergeHigh(__m128 a, __m128 b) { return _mm_unpackhi_ps(a, b); }
    static inline __m128 SIMDMoveLowHigh(__m128 a, __m128 b) { return _mm_movelh_ps(a, b); }
    static inline __m128 SIMDMoveHighLow(__m128 a, __m128 b) { return _mm_movehl_ps(a, b); }
    static inline __m128 SIMDCompareEQ(__m128 a, __m128 b) { return _mm_cmpeq_ps(a, b); }
    static inline __m128 SIMDCompareLE(__m128 a, __m128 b) { return _mm_cmple_ps(a, b); }
    static inline __m128 SIMDCompareLT(__m128 a, __m128 b) { return _mm_cmplt_ps(a, b); }
    static inline __m128i SIMDBitwiseAnd32(__m128i a, __m128i b) { return _mm_and_si128(a, b); }
    static inline __m128i SIMDBitwiseOr32(__m128i a, __m128i b) { return _mm_or_si128(a, b); }
    static inline __m128i SIMDBitwiseAndNot32(__m128i a, __m128i b) { return _mm_andnot_si128(a, b); }
    static inline __m128i SIMDCompareGT32(__m128i a, __m128i b) { return _mm_cmpgt_epi32(a, b); }
    static inline __m128 SIMDReciprocal(__m128 a) { return _mm_rcp_ps(a); }
    static inline int SIMDMoveMask(__m128 a) { return _mm_movemask_ps(a); }
    static inline __m128i SIMDFloatToInt32(__m128 a) { return _mm_cvttps_epi32(a); }
    static inline __m128 SIMDIntToFloatBits(__m128i a) { return _mm_castsi128_ps(a); }
    static inline __m128i SIMDFloatBitsToInt(__m128 a) { return _mm_castps_si128(a); }
    static inline __m128 SIMDOne() { return _mm_set1_ps(1.0f); }
    static inline __m128 SIMDMinusOne() { return _mm_set1_ps(-1.0f); }
    static inline __m128 SIMDZero() { return _mm_setzero_ps(); }
    static inline __m128 SIMDLoadConst(float v) { return _mm_set1_ps(v); }
    static inline __m128 SIMDReplicateX(__m128 a) { return _mm_shuffle_ps(a, a, 0x00); }
    static inline __m128 SIMDReplicateY(__m128 a) { return _mm_shuffle_ps(a, a, 0x55); }
    static inline __m128 SIMDReplicateZ(__m128 a) { return _mm_shuffle_ps(a, a, 0xaa); }
    static inline __m128 SIMDReplicateW(__m128 a) { return _mm_shuffle_ps(a, a, 0xff); }
    inline __m128 SIMDNegate(const __m128& a) { return SIMDBitwiseXor(SIMDIntToFloatBits(_mm_set1_epi32(0x80000000)), a); }
    // Raises the low corner of a rectangle to the bounds and lowers the high corner to them.
    inline __m128i clampRect(const __m128i& rect, const __m128i& bounds)
    {
        __m128i mn = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), rect), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), bounds));
        __m128i mx = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), bounds), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), rect));
        // Q14: the mask of the low corner is the same value both times, given once in each argument order
        return SIMDFloatBitsToInt(SIMDBitwiseOr(SIMDBitwiseAndNot(SIMDIntToFloatBits(_mm_setr_epi32(-1, -1, 0, 0)), SIMDIntToFloatBits(mn)), SIMDBitwiseAnd(SIMDIntToFloatBits(_mm_set_epi32(0, 0, -1, -1)), SIMDIntToFloatBits(mx))));
    }
    struct ClipMasks { __m128 left; __m128 right; __m128 bottom; __m128 top; };
    inline void getClipMasks(const __m128& x, const __m128& y, const __m128& w, ClipMasks& masks)
    {
        __m128 nw = SIMDNegate(w);
        masks.left = SIMDCompareLT(nw, x);
        masks.right = SIMDCompareLT(x, w);
        masks.bottom = SIMDCompareLT(nw, y);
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

    static inline __m128 SIMDLoadAligned(const float* source) { return _mm_load_ps(source); }
    static inline __m128i SIMDLoadAligned32(const int* source) { return _mm_load_si128((const __m128i*)source); }

    class __declspec(align(16)) Vector4
    {
    public:
        Vector4(const Vector3& v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}

        const float& operator[](int axis) const { return (&x)[axis]; }
        Vector3 xyz() const { return Vector3(x, y, z); }
        __m128 load() const { return SIMDLoadAligned(&x); }

        float x;
        float y;
        float z;
        float w;
    };

    class Vector4i
    {
    public:
        Vector4i(int ai, int aj, int ak, int al) { i = ai; j = aj; k = ak; l = al; }

        int& operator[](int axis) { return (&i)[axis]; }
        const int& operator[](int axis) const { return (&i)[axis]; }
        __m128i load() const { return SIMDLoadAligned32(&i); }

        int i;
        int j;
        int k;
        int l;
    };

    // Grid coordinates of a tile to world space.
    static inline __m128 dequantize(const Vector4i& position, const __m128& scale, const __m128& origin)
    {
        return SIMDAdd(SIMDMultiply(_mm_cvtepi32_ps(position.load()), scale), origin);
    }

    // The blocks touched by a pixel rectangle.
    inline Vector4i getBlockRect(const Vector4i& rect) { return Vector4i(rect.i >> 3, rect.j >> 2, (rect.k + 7) >> 3, (rect.l + 3) >> 2); }

    // Whether a rectangle has any area.
    inline bool isNonEmpty(const Vector4i& rect) { return rect.i < rect.k && rect.j < rect.l; }

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

    struct VQuad
    {
        __m128 x;
        __m128 y;
        __m128 w;
        __m128 edge;
    };

    struct AxisNormals
    {
        __m128 x;
        __m128 y;
        __m128 z;
    };

    // The axis of a face and its side on that axis.
    static inline int getFaceAxis(int face) { return (face >> 1) & 3; }
    static inline int getFaceDirection(int face) { return face & 1; }
    static inline int getNextAxis(int axis) { return (1 << axis) & 3; }

    // Distance from b to a along the axis of a face, counted in the direction of the face.
    static inline int getSignedDistance(int a, int b, int face)
    {
        int sign = (face & 1) - 1;
        return ((a - b) ^ sign) - sign;
    }

    // The two halves of a packed pair of coordinates.
    static inline int getLowHalf(unsigned int pair) { return pair & 0xffff; }
    static inline int getHighHalf(unsigned int pair) { return pair >> 16; }

    // Keeps the face with the largest distance.
    static inline void keepLargest(int distance, int face, int& best, int& bestFace)
    {
        if (distance > best)
        {
            best = distance;
            bestFace = face;
        }
    }

    class Offset
    {
    public:
        Offset(unsigned int value = 0) : offset(value) {}
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        return (word >> shift) & ((1u << bits) - 1);
    }

    class Portal
    {
    public:
        int getTarget() const { return unpackBits(link, 0, 26); }
        bool isGate() const { return unpackBits(link, 27, 1) != 0; }
        bool isOutside() const { return unpackBits(link, 28, 1) != 0; }
        int getFace() const { return unpackBits(link, 29, 3); }
        int getPlane() const { return unpackBits(plane, 0, 16); }
        int getTargetCell() const { return unpackBits(plane, 16, 16); }
        unsigned int getVertexOffset() const { return unpackBits(second, 12, 20); }
        unsigned int getFirst() const { return first; }
        unsigned int getSecond() const { return second; }

        unsigned int link;
        unsigned int plane;
        unsigned int first;
        unsigned int second;
    };

    struct PortalRange
    {
        PortalRange() : first(0), count(0) {}

        unsigned int first;
        int count;
    };

    struct CellRecord
    {
        PortalRange portals;
        PortalRange objects;
        unsigned int unk10;
        unsigned int unk14;
        unsigned int bounds0;
        unsigned int bounds1;
        unsigned int bounds2;
    };

    class DataArray
    {
    public:
        DataArray() : base(0), offset(0), elementSize(0), count(0) {}
        DataArray(const void* b, const Offset& o, int e, int c = -1) : base(b), offset(o), elementSize(e), count(c) {}

        template <class T> const T& get(int index) const { return ((const T*)((const unsigned char*)base + offset))[index]; }

        int getCount() const { return count; }
        const Portal* getPtr() const
        {
            if (offset == 0)
                return 0;
            return (const Portal*)((const unsigned char*)base + offset);
        }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // Reads a packed value from the tome data.
    template <class T> inline T loadUnaligned(const void* source)
    {
        T value;
        memcpy(&value, source, sizeof(T));
        return value;
    }

    class ImpTome
    {
    public:
        const Vector3* getVertices() const { return (const Vector3*)((const unsigned char*)this + vertices); }
        AABB getPortalBounds(const Portal& portal) const { return loadUnaligned<AABB>(&getVertices()[portal.getVertexOffset()]); }

        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
        uint32_t unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
        uint32_t unk60, unk64, unk68, unk6c;
        Offset vertices;
    };

    struct ImpTile
    {
        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34;
        Offset cells;
        Offset portals;

        DataArray getPortals(const PortalRange& range) const { return DataArray(this, range.first * sizeof(Portal) + portals, sizeof(Portal), range.count); }
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04, unk08;
        // The tile index table.
        DataArray getTileMap(const void* base) const { return DataArray(base, tileMap, sizeof(int)); }

        Offset tileMap;
    };

    struct ExternalCells
    {
        uint32_t unk00;
        uint32_t faceMask;
        Offset cells;
        Offset portals;

        DataArray getPortals(const void* base, unsigned int first, int count) const { return DataArray(base, first * sizeof(Portal) + portals, sizeof(Portal), count); }
    };

    class MappedTile
    {
    public:
        const ImpTome* getTome() const { return tome; }
        const ImpTile* getTile() const { return tile; }
        bool hasExternalCells() const { return ext && ext->cells; }

        // The portals of the external cell data; none when the tile has no such data.
        DataArray getExternalPortals(const PortalRange& range) const
        {
            if (!ext)
                return DataArray();
            return ext->getPortals(base, range.first, range.count);
        }

        unsigned int getFaceMask() const { return ext ? ext->faceMask : 0x3f; }

        // The index among all loaded tiles of a tile named in this tile's own data.
        int mapTile(int target) const
        {
            if (!external)
                return target;
            return external->getTileMap(base).get<int>(target);
        }

        int index;
        int unk04;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int unk20;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
    };

    // Reads the portals of one array in order.
    class PortalReader
    {
    public:
        int getCount() const { return m_count; }

        void setPortals(const DataArray& portals)
        {
            const Portal* portal = portals.getPtr();
            m_count = portal ? portals.getCount() : 0;
            m_portal = portal;
            _mm_prefetch((const char*)portal, _MM_HINT_T0);
        }

        const Portal& next()
        {
            m_count--;
            const Portal* portal = m_portal++;
            _mm_prefetch((const char*)m_portal, _MM_HINT_T0);
            return *portal;
        }

    private:
        const ImpTile* m_tile;
        const Portal* m_portal;
        int m_count;
    };

    // Walks the portals of a cell: first those of the tile, then those of the external cell data.
    class CellPortalIterator
    {
    public:
        // Without external only the portals of the tile are walked.
        void init(const MappedTile& tile, const PortalRange& portals, const PortalRange* external)
        {
            m_external.count = 0;
            m_isExternal = 0;
            if (external && tile.hasExternalCells())
                m_external = tile.getExternalPortals(*external);
            m_portals.setPortals(tile.getTile()->getPortals(portals));
        }

        int getRemaining() const { return m_external.count + m_portals.getCount(); }
        bool isExternal() const { return m_isExternal != 0; }

        const Portal& next()
        {
            if (!m_portals.getCount())
            {
                m_isExternal = 1;
                m_portals.setPortals(m_external);
                m_external = DataArray();
            }
            return m_portals.next();
        }

    private:
        PortalReader m_portals;
        DataArray m_external;
        uint8_t m_isExternal;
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
        bool isGateOpen(const MappedTile& tile, const Portal& portal);

        void setError(int error) { m_error = error; }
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

    class DepthResult
    {
    public:
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
        uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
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
        uint64_t unk580, unk588, unk590;
        uint32_t unk598;
        float m_depth;

        void setDepth(float depth) { m_depth = depth; }
    };

    class QueryOutput
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
        DepthResult* depth;
        void* depthMerge;

        DepthResult* getDepth() const { return depth; }
        void* getDepthMerge() const { return depthMerge; }
    };

    class Transformer
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        __m128 m_worldToClip[4];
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
        uint64_t unk480, unk488, unk490, unk498;
        Vector3 m_cameraPos;
        uint32_t unk4ac, unk4b0;
        bool m_flip;
        uint8_t unk4b5, unk4b6, unk4b7;
        uint64_t unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558;
        uint8_t unk560;
        bool m_ortho;

        bool isOrtho() const { return m_ortho; }

        const Vector3& getCameraPos() const { return m_cameraPos; }

        const __m128* getMatrix() const { return m_worldToClip; }
        bool isFlipped() const { return m_flip; }

        // src: symbol map, 0x142916e70. Projects a portal box: the corners of one side go to the quad together with the edge
        // to the opposite side, and the pixel rectangle around all eight corners is clamped to the bounds.
        // Q14: forced inline; the game has it inside this caller and also as a function of its own
        // Q14: exact where it is inlined into FUN_142917340; compiled on its own it is not byte equal to the game's separate copy.
        __forceinline void transformPortal(Vector4i& rect, VQuad& quad, const __m128& mn, const __m128& mx, int face, bool clip, const Vector4i& bounds) const
        {
            const __m128* rows = getMatrix();
            __m128 a = mn;
            __m128 base = SIMDAdd(SIMDMultiply(SIMDReplicateX(a), rows[0]), SIMDAdd(SIMDMultiply(SIMDReplicateY(a), rows[1]), SIMDAdd(SIMDMultiply(SIMDReplicateZ(a), rows[2]), rows[3])));
            __m128 d = SIMDSub(mx, a);
            __m128 dx = SIMDMultiply(SIMDReplicateX(d), rows[0]);
            __m128 dy = SIMDMultiply(SIMDReplicateY(d), rows[1]);
            __m128 dz = SIMDMultiply(SIMDReplicateZ(d), rows[2]);
            __m128 edge;
            __m128 left;
            __m128 right;
            switch ((face >> 1) & 3)
            {
            case 0:
                edge = dx;
                left = dy;
                right = dz;
                break;
            case 1:
                edge = dy;
                left = dz;
                right = dx;
                break;
            default:
                edge = dz;
                left = dx;
                right = dy;
                break;
            }
            if ((face & 1) != isFlipped())
            {
                __m128 t = right;
                right = left;
                left = t;
            }
            __m128 c1 = SIMDAdd(left, base);
            __m128 c3 = SIMDAdd(c1, right);
            __m128 c2 = SIMDAdd(base, right);
            __m128 x0;
            __m128 y0;
            __m128 z0;
            __m128 w0;
            SIMDTranspose(x0, y0, z0, w0, base, c1, c3, c2);
            quad.edge = edge;
            quad.x = x0;
            quad.y = y0;
            quad.w = w0;
            __m128 x1 = SIMDAdd(SIMDReplicateX(edge), x0);
            __m128 y1 = SIMDAdd(SIMDReplicateY(edge), y0);
            __m128 z1 = SIMDAdd(SIMDReplicateZ(edge), z0);
            __m128 w1 = SIMDAdd(SIMDReplicateW(edge), w0);
            __m128 visible = SIMDBitwiseAnd(SIMDBitwiseOr(SIMDCompareLE(z0, w0), SIMDCompareLE(z1, w1)), SIMDCompareLE(SIMDZero(), SIMDMax(w0, w1)));
            __m128 zero0 = SIMDCompareEQ(SIMDZero(), w0);
            __m128 rcp0 = SIMDReciprocal(SIMDBitwiseOr(SIMDBitwiseAndNot(zero0, w0), SIMDBitwiseAnd(zero0, SIMDOne())));
            __m128 zero1 = SIMDCompareEQ(SIMDZero(), w1);
            __m128 rcp1 = SIMDReciprocal(SIMDBitwiseOr(SIMDBitwiseAndNot(zero1, w1), SIMDBitwiseAnd(zero1, SIMDOne())));
            __m128 px0 = SIMDMultiply(x0, rcp0);
            __m128 py0 = SIMDMultiply(y0, rcp0);
            __m128 px1 = SIMDMultiply(x1, rcp1);
            __m128 py1 = SIMDMultiply(y1, rcp1);
            if (SIMDMoveMask(visible) == 0)
            {
                rect = Vector4i(0, 0, 0, 0);
                return;
            }
            __m128 screen;
            if (clip && SIMDMoveMask(SIMDCompareLT(SIMDMin(w0, w1), SIMDZero())))
            {
                ClipMasks masks0;
                ClipMasks masks1;
                getClipMasks(x0, y0, w0, masks0);
                getClipMasks(x1, y1, w1, masks1);
                __m128 inX0 = SIMDBitwiseAnd(masks0.left, masks0.right);
                __m128 inY0 = SIMDBitwiseAnd(masks0.bottom, masks0.top);
                __m128 inX1 = SIMDBitwiseAnd(masks1.left, masks1.right);
                __m128 inY1 = SIMDBitwiseAnd(masks1.bottom, masks1.top);
                __m128 maxXY = combineMax(SIMDMax(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.right, SIMDOne()), SIMDBitwiseAnd(masks0.right, SIMDBitwiseOr(SIMDBitwiseAndNot(inX0, SIMDMinusOne()), SIMDBitwiseAnd(inX0, px0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.right, SIMDOne()), SIMDBitwiseAnd(masks1.right, SIMDBitwiseOr(SIMDBitwiseAndNot(inX1, SIMDMinusOne()), SIMDBitwiseAnd(inX1, px1))))), SIMDMax(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.top, SIMDOne()), SIMDBitwiseAnd(masks0.top, SIMDBitwiseOr(SIMDBitwiseAndNot(inY0, SIMDMinusOne()), SIMDBitwiseAnd(inY0, py0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.top, SIMDOne()), SIMDBitwiseAnd(masks1.top, SIMDBitwiseOr(SIMDBitwiseAndNot(inY1, SIMDMinusOne()), SIMDBitwiseAnd(inY1, py1))))));
                __m128 minXY = combineMin(SIMDMin(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.left, SIMDMinusOne()), SIMDBitwiseAnd(masks0.left, SIMDBitwiseOr(SIMDBitwiseAndNot(inX0, SIMDOne()), SIMDBitwiseAnd(inX0, px0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.left, SIMDMinusOne()), SIMDBitwiseAnd(masks1.left, SIMDBitwiseOr(SIMDBitwiseAndNot(inX1, SIMDOne()), SIMDBitwiseAnd(inX1, px1))))), SIMDMin(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.bottom, SIMDMinusOne()), SIMDBitwiseAnd(masks0.bottom, SIMDBitwiseOr(SIMDBitwiseAndNot(inY0, SIMDOne()), SIMDBitwiseAnd(inY0, py0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.bottom, SIMDMinusOne()), SIMDBitwiseAnd(masks1.bottom, SIMDBitwiseOr(SIMDBitwiseAndNot(inY1, SIMDOne()), SIMDBitwiseAnd(inY1, py1))))));
                screen = SIMDMoveLowHigh(minXY, maxXY);
            }
            else
                screen = getMinMaxXY(px0, px1, py0, py1);
            _mm_store_si128((__m128i*)&rect, clampRect(SIMDFloatToInt32(SIMDAdd(SIMDMultiply(SIMDLoadConst(32.0f), screen), _mm_setr_ps(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f))), _mm_load_si128((const __m128i*)&bounds)));
        }
    };

    class BlockRect
    {
    public:
        BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}

        // The rectangle in pixels.
        Vector4i getBounds() const { return Vector4i(minX << 3, minY << 2, maxX << 3, maxY << 2); }

        Vector4i getRect() const { return Vector4i(minX, minY, maxX, maxY); }

        uint8_t minX;
        uint8_t minY;
        uint8_t maxX;
        uint8_t maxY;
    };

    class BlockRasterBuffer
    {
    public:
        Vector4i getBounds() const { return rect.getBounds(); }
        bool isNull() const { return buffer == 0; }

        // Clears the rectangle and the block pointer.
        void reset()
        {
            rect = BlockRect();
            buffer = 0;
        }

        BlockRect rect;
        void* buffer;
    };

    class DepthBuffer
    {
    public:
        uint64_t unk00;
        uint8_t* data;
        float getMaxValue() const { return maxValue; }
        // Raises the largest value of the buffer.
        void raiseMaxValue(float value) { maxValue = max2(maxValue, value); }
        float maxValue;
        uint32_t unk14;
        uint64_t unk18, unk20, unk28, unk30, unk38, unk40;
    };

    // One row of a pair of depth tiles.
    // Q14: helpers of our own; the row is read through a reference
    static inline const __m128& SIMDLoadRow(const __m128* row) { return *row; }
    static inline void SIMDStoreRow(__m128 a, __m128* row) { *row = a; }

    // One 128-byte pair of depth tiles: eight rows of four lanes.
    class DepthTile
    {
    public:
        DepthTile(__m128* data) : rows(data) {}

        __m128* rows;
    };

    // Keeps the smaller depths of two tile pairs in the first one.
    static inline void combineMin(const DepthTile& tile, const DepthTile& other)
    {
        __m128* a = tile.rows;
        const __m128* b = other.rows;
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[0]), SIMDLoadRow(&b[0])), &a[0]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[1]), SIMDLoadRow(&b[1])), &a[1]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[2]), SIMDLoadRow(&b[2])), &a[2]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[3]), SIMDLoadRow(&b[3])), &a[3]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[4]), SIMDLoadRow(&b[4])), &a[4]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[5]), SIMDLoadRow(&b[5])), &a[5]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[6]), SIMDLoadRow(&b[6])), &a[6]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[7]), SIMDLoadRow(&b[7])), &a[7]);
    }

    // Walks the tile rows of a depth buffer.
    class DepthRowIterator
    {
    public:
        DepthRowIterator() {}
        DepthRowIterator(DepthBuffer& buffer, int y, int height) : m_buffer(&buffer), m_unk08(0)
        {
            m_row = m_buffer->data + y * 0x400;
            m_end = m_row + height * 0x400;
        }

        // Q14: written out, but it copies member by member as the implicit one would
        DepthRowIterator& operator=(const DepthRowIterator& other)
        {
            m_buffer = other.m_buffer;
            m_unk08 = other.m_unk08;
            m_row = other.m_row;
            m_end = other.m_end;
            return *this;
        }

        uint8_t* getRow() const { return m_row; }
        bool isEnd() const { return m_row >= m_end; }
        void next() { m_row += 0x400; }

    private:
        DepthBuffer* m_buffer;
        int m_unk08;
        uint8_t* m_row;
        uint8_t* m_end;
    };

    // Walks the tile pairs of a depth buffer inside a rectangle, row by row.
    class DepthTileIterator
    {
    public:
        DepthTileIterator(DepthBuffer& buffer, const Vector4i& rect)
        {
            m_rows = DepthRowIterator(buffer, rect.j, rect.l - rect.j);
            m_column = rect.i * 0x40;
            m_width = (rect.k - rect.i) / 2 - 1;
            m_remaining = m_width;
            m_tile = m_rows.getRow() + m_column;
        }

        bool done() const { return m_remaining == 0 && m_rows.isEnd(); }
        DepthTile getTile() const { return DepthTile((__m128*)m_tile); }

        void next()
        {
            if (m_remaining == 0)
            {
                m_rows.next();
                if (!m_rows.isEnd())
                {
                    m_tile = m_rows.getRow() + m_column;
                    m_remaining = m_width;
                }
            }
            else
            {
                m_tile += 0x80;
                m_remaining--;
            }
        }

    private:
        DepthRowIterator m_rows;
        int m_column;
        int m_width;
        uint8_t* m_tile;
        int m_remaining;
    };

    class BufferAllocator
    {
    public:
        // Grows a buffer to take in a block rectangle, from the upper end of the pool or the lower one; false when no blocks are left.
        bool FUN_1429206f0(BlockRasterBuffer& buffer, const Vector4i& rect, bool top);
        void FUN_142924d30(BlockRasterBuffer& buffer);

        // Gives back the upper end of the pool, where the buffers of the current tile are placed.
        void resetTop() { m_freeEnd = 0x400; }

        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
        uint32_t unk80;
        int m_freeBegin;
        int m_freeEnd;
    };

    class RasterOps
    {
    public:
        static bool FUN_142923870(BlockRasterBuffer& dst, const Vector4i& rect, const VQuad& quad, const AxisNormals& normals, const BlockRasterBuffer& src);
        static bool blitOr(BlockRasterBuffer& dst, const BlockRasterBuffer& src);
        static void FUN_142925500(const BlockRasterBuffer& buffer, DepthBuffer& depth, float scale);
    };

    struct Tile
    {
        Tile() : leaf(-1) {}

        // The node of the tile in the tile tree, and the tile itself.
        int index;
        int leaf;
    };

    template <class T, class I> class DoublyLinkedList
    {
    public:
        DoublyLinkedList(T* nodes) : m_nodes(nodes), m_head(nodes) {}

        void insertTail(I node)
        {
            T& head = m_nodes[0];
            T& entry = m_nodes[node];
            entry.prev = head.prev;
            entry.next = 0;
            m_nodes[head.prev].next = node;
            head.prev = node;
        }

        T* m_nodes;
        T* m_head;
    };

    // Singly linked index list over an element array, with its head index stored elsewhere.
    template <class T, class I> class LinkedList
    {
    public:
        LinkedList(T* nodes, I& head) : m_nodes(nodes), m_head(&head) {}

        bool isEmpty() const { return *m_head == 0; }
        I first() const { return *m_head; }
        I next(I node) const { return m_nodes[node].next; }
        T& get(I node) const { return m_nodes[node]; }

        I pop()
        {
            I node = *m_head;
            if (node)
                *m_head = m_nodes[node].next;
            return node;
        }

        void push(I node)
        {
            m_nodes[node].next = *m_head;
            *m_head = node;
        }

        void remove(I node)
        {
            I* link = m_head;
            while (*link != node)
                link = &m_nodes[*link].next;
            *link = m_nodes[node].next;
        }

        T* m_nodes;
        I* m_head;
    };

    // Tests one bit of a bit array.
    static inline bool testBit(const uint32_t* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }

    class TileTraverseTree
    {
    public:
        // The node of the next tile to enter, or zero, and the tile in leaf.
        int FUN_142916190(int& leaf);
        // The node of a tile; the path to it is kept.
        int FUN_142915670(int tile);

        // Marks the nodes on the path to the tile looked up last: cells are queued below them.
        void markPath()
        {
            for (ptrdiff_t i = m_pathLength; i != 0;)
            {
                i--;
                m_cellLists[(uint16_t)m_path[i]] |= 0x4000;
            }
        }

        uint16_t& getCellList(int node) { return m_cellLists[node]; }

        bool isTraversable(int tile) const { return testBit(m_traversable, tile); }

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

    class ArrayMapper
    {
    public:
        template <class T> void get(T& value, int index) const { value = *(const T*)((const unsigned char*)data + (intptr_t)elementSize * index); }

        int getCount() const { return size; }

        void* workStorage;
        const void* data;
        uint64_t unk10, unk18, unk20;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    // The frustum planes that cross the current tile, by increasing index.
    struct ActivePlaneSet
    {
        // Whether plane 0 is one of them; the projection of a portal is clipped only then.
        bool hasFirstPlane() const { return count > 0 && planes[0] == 0; }

        int count;
        int planes[22];
    };

    class PortalCuller
    {
    public:
        // The state of a slot of the current tile: no cell, a processed cell, a cell in the traversal list.
        enum SlotState { SLOT_EMPTY = 0, SLOT_READY = 1, SLOT_QUEUED = 2 };

        class CellData
        {
        public:
            uint16_t next;
            uint16_t prev;
            uint16_t slot;
            uint16_t unk06;
            BlockRasterBuffer buffer;

            int getSlot() const { return slot; }
            void setSlot(uint16_t value) { slot = value; }
            BlockRasterBuffer& getBuffer() { return buffer; }
            const BlockRasterBuffer& getBuffer() const { return buffer; }
        };

        typedef LinkedList<CellData, uint16_t> CellList;
        typedef DoublyLinkedList<CellData, uint16_t> CellTraversalList;

        uint16_t reclaimReadyCell();

    private:
        void FUN_142917340();
        void enterTile(const Tile& tile);
        uint16_t nextCellToProcess(DoublyLinkedList<CellData, uint16_t>& list);
        void visualizePortal(const Portal& portal, bool leavesTile, bool external) const;
        void FUN_1429123c0(uint16_t cell);

        // Whether a portal faces away from the camera, or from the view direction of an orthographic view.
        bool isBackFacing(const Portal& portal) const
        {
            int face = portal.getFace();
            unsigned int axis = getFaceAxis(face);
            if (!m_transformer->isOrtho())
            {
                return getSignedDistance(m_gridCamera[axis], portal.getPlane(), face) > m_gridExpand[axis];
            }
            return getFaceDirection(face) != m_dirSign[axis];
        }

        bool isOpen(const Portal& portal) const
        {
            if (!portal.isGate())
                return !isBackFacing(portal);
            return m_query->isGateOpen(m_tile, portal);
        }

        CellData& getCell(uint16_t cell) const { return m_cells[cell]; }
        QueryOutput& getOutput() const { return *m_output; }
        uint16_t getRootCell() const { return m_rootCell; }
        DepthBuffer& getDepthBuffer() { return m_depthBuffer; }
        DepthBuffer& getDepthMergeBuffer() { return m_depthMerge; }
        const BlockRect& getDepthRect() const { return m_depthRect; }
        CellTraversalList getTraversalList() { return CellTraversalList(m_cells); }
        CellList getFreeCells() { return CellList(m_cells, m_freeCells); }
        CellList getReadyCells() { return CellList(m_cells, m_readyCells); }
        CellList getQueuedCells(const Tile& tile) { return CellList(m_cells, m_traverse.getCellList(tile.index)); }

        int getSlotState(int slot) const { return m_slotCells[slot] >> 14; }
        int getSlotCell(int slot) const { return m_slotCells[slot] & 0x3fff; }
        void setCellState(uint16_t cell, uint16_t state) { m_slotCells[getCell(cell).getSlot()] = (uint16_t)((state << 14) | cell); }

        // A free cell for a slot, reclaiming a ready one when the free list is empty; zero when there is none.
        uint16_t getFreeCell(int slot)
        {
            uint16_t cell = getFreeCells().pop();
            if (!cell)
            {
                cell = reclaimReadyCell();
                if (!cell)
                    return 0;
            }
            getCell(cell).setSlot((uint16_t)slot);
            return cell;
        }

        // The cell of a slot in the current tile.
        uint16_t getActiveCell(int slot, int& state)
        {
            state = getSlotState(slot);
            if (state)
                return getSlotCell(slot);
            return getFreeCell(slot);
        }

        // The cell of a slot queued in another tile.
        uint16_t getQueuedCell(Tile& tile, int leaf, int slot, int& state)
        {
            const int index = m_traverse.FUN_142915670(leaf);
            CellList queued(m_cells, m_traverse.getCellList(index));
            uint16_t cell = queued.first();
            while (cell && queued.get(cell).slot != slot)
                cell = queued.next(cell);
            if (cell)
                state = SLOT_QUEUED;
            else
            {
                state = SLOT_EMPTY;
                cell = getFreeCell(slot);
            }
            tile.index = index;
            tile.leaf = leaf;
            return cell;
        }

        BufferAllocator& getAllocator() const { return *m_allocator; }

        // src: symbol map, 0x142914b90
        void freeCellBuffer(uint16_t cell)
        {
            CellData& data = getCell(cell);
            getAllocator().FUN_142924d30(data.getBuffer());
            data.getBuffer().reset();
        }

        QueryContext* m_query;
        Transformer* m_transformer;
        QueryOutput* m_output;
        uint64_t unk018, unk020, unk028, unk030, unk038;
        uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        BufferAllocator* m_allocator;
        float unk148;
        // For each axis, whether the view direction points to its positive side.
        int m_dirSign[3];
        uint64_t unk158, unk160, unk168, unk170, unk178;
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
        ActivePlaneSet m_activePlanes;
        ArrayMapper m_cellRecords;
        ArrayMapper m_externalRanges;
        uint64_t unkc50, unkc58, unkc60, unkc68, unkc70, unkc78;
        uint16_t m_slotCells[0x7ff];
        uint16_t m_rootCell;
        // The number of cells in the traversal list.
        int m_numQueued;
        uint32_t unk1c84, unk1c88, unk1c8c;
        // How many more ready cells may be reclaimed before their tile is done.
        int m_reclaimBudget;
    };

    void PortalCuller::FUN_142917340()
    {
        CellTraversalList list = getTraversalList();
        // Q14: a second object for the same list; cells are taken from the first and added through this one
        CellTraversalList queued = getTraversalList();
        CellList readyCells = getReadyCells();
        CellList freeCells = getFreeCells();
        // Q14: used for two of the calls; the others name the member
        TileTraverseTree& tree = m_traverse;
        Tile tile;

        while ((tile.index = tree.FUN_142916190(tile.leaf)) != 0)
        {
            enterTile(tile);

            for (;;)
            {
                if (m_reclaimBudget < 0)
                {
                    m_query->setError(2);
                    return;
                }

                uint16_t cell = nextCellToProcess(list);
                if (!cell)
                    break;

                const CellData& cellData = getCell(cell);
                CellPortalIterator it;
                PortalRange external;
                CellRecord record;
                m_cellRecords.get(record, cellData.getSlot());
                if (m_externalRanges.getCount())
                    m_externalRanges.get(external, cellData.getSlot());
                it.init(m_tile, record.portals, &external);
                __declspec(align(16)) Vector4i bounds = cellData.getBuffer().getBounds();

                while (it.getRemaining())
                {
                    const Portal& portal = it.next();
                    if (!isOpen(portal))
                        continue;

                    bool sameTile = !it.isExternal() && !portal.isOutside() && portal.getTarget() == m_tileIndex;
                    int target = -1;
                    if (!sameTile)
                    {
                        if (portal.isOutside())
                        {
                            if (!getOutput().getDepth())
                                continue;
                            if (!(m_tile.getFaceMask() & (1u << portal.getFace())))
                                continue;
                        }
                        else
                        {
                            target = portal.getTarget();
                            if (!it.isExternal())
                                target = m_tile.mapTile(target);
                            if (!m_traverse.isTraversable(target))
                                continue;
                        }
                    }

                    int face = portal.getFace();
                    __m128 mn;
                    __m128 mx;
                    int bestFace;
                    if (!portal.isGate())
                    {
                        int plane = portal.getPlane();
                        int axis = getFaceAxis(face);
                        __declspec(align(16)) Vector4i lo(0, 0, 0, 0);
                        __declspec(align(16)) Vector4i hi(0, 0, 0, 0);
                        hi[axis] = plane;
                        lo[axis] = plane;
                        int axis1 = getNextAxis(axis);
                        lo[axis1] = getHighHalf(portal.getFirst());
                        hi[axis1] = getLowHalf(portal.getFirst());
                        int axis2 = getNextAxis(axis1);
                        lo[axis2] = getHighHalf(portal.getSecond());
                        hi[axis2] = getLowHalf(portal.getSecond());
                        __m128 expand = m_expand.load();
                        __m128 cellSize = m_cellSize.load();
                        __m128 origin = m_origin.load();
                        mn = SIMDSub(dequantize(lo, cellSize, origin), expand);
                        mx = SIMDAdd(dequantize(hi, cellSize, origin), expand);

                        // When the camera is not clearly in front of the portal's own face, take the side of the box it is
                        // farthest in front of; -1 when it is in front of none.
                        bestFace = face;
                        if (!m_transformer->isOrtho())
                        {
                            // Q14: the axis is worked out a second time for this test
                            int faceAxis = getFaceAxis(face);
                            if (!(getSignedDistance(portal.getPlane(), m_gridCamera[faceAxis], face) > m_gridExpand[faceAxis]))
                            {
                                bestFace = -1;
                                int best = 0;
                                int a = getNextAxis(faceAxis);
                                int b = getNextAxis(a);
                                keepLargest(lo[a] - m_gridCamera[a] - m_gridExpand[a], (a << 1) | 1, best, bestFace);
                                keepLargest(m_gridCamera[a] - hi[a] - m_gridExpand[a], a << 1, best, bestFace);
                                keepLargest(lo[b] - m_gridCamera[b] - m_gridExpand[b], (b << 1) | 1, best, bestFace);
                                keepLargest(m_gridCamera[b] - hi[b] - m_gridExpand[b], b << 1, best, bestFace);
                            }
                        }
                    }
                    else
                    {
                        AABB box = m_tile.getTome()->getPortalBounds(portal);
                        Vector3 expand = m_expand.xyz();
                        Vector4 lo(box.mn - expand, 1.0f);
                        Vector4 hi(box.mx + expand, 1.0f);
                        mn = lo.load();
                        mx = hi.load();
                        if (m_transformer->isOrtho())
                            bestFace = m_viewFace;
                        else
                        {
                            const Vector3& camera = m_transformer->getCameraPos();
                            bestFace = -1;
                            float best = 0.0f;
                            for (int axis = 0; axis < 3; axis++)
                            {
                                float d = lo[axis] - camera[axis];
                                if (d > best)
                                {
                                    best = d;
                                    bestFace = (axis << 1) | 1;
                                }
                                else
                                {
                                    d = camera[axis] - hi[axis];
                                    if (d > best)
                                    {
                                        best = d;
                                        bestFace = axis << 1;
                                    }
                                }
                            }
                        }
                    }

                    VQuad quad;
                    __declspec(align(16)) Vector4i rect(0, 0, 0, 0);
                    if (bestFace != -1)
                    {
                        m_transformer->transformPortal(rect, quad, mn, mx, bestFace, m_activePlanes.hasFirstPlane(), bounds);
                        if (!isNonEmpty(rect))
                            continue;
                    }
                    else
                        rect = bounds; // the camera is at the portal: everything visible in the cell passes

                    Tile targetTile;
                    targetTile.index = 0;
                    int state;
                    uint16_t targetCell;
                    if (sameTile)
                        targetCell = getActiveCell(portal.getTargetCell(), state);
                    else if (portal.isOutside())
                    {
                        targetCell = getRootCell();
                        state = SLOT_QUEUED;
                    }
                    else
                        targetCell = getQueuedCell(targetTile, target, portal.getTargetCell(), state);
                    if (!targetCell)
                        continue;

                    if (getAllocator().FUN_1429206f0(getCell(targetCell).getBuffer(), getBlockRect(rect), sameTile))
                    {
                        m_query->setStat(1, m_query->getStat(1) + 1);
                        if (!sameTile)
                            m_query->setStat(2, m_query->getStat(2) + 1);

                        bool drawn;
                        if (bestFace != -1)
                            drawn = RasterOps::FUN_142923870(getCell(targetCell).getBuffer(), rect, quad, m_axisNormals[bestFace], getCell(cell).getBuffer());
                        else
                            drawn = RasterOps::blitOr(getCell(targetCell).getBuffer(), getCell(cell).getBuffer());
                        if (!drawn)
                        {
                            if (state == SLOT_EMPTY)
                            {
                                freeCellBuffer(targetCell);
                                freeCells.push(targetCell);
                            }
                            continue;
                        }
                        if (m_query->debugEnabled(0x20))
                            visualizePortal(portal, !sameTile, it.isExternal());
                    }

                    if (state == SLOT_QUEUED)
                        continue;
                    if (state == SLOT_READY)
                    {
                        m_query->setStat(6, m_query->getStat(6) + 1);
                        readyCells.remove(targetCell);
                    }
                    if (sameTile)
                    {
                        setCellState(targetCell, SLOT_QUEUED);
                        m_numQueued++;
                        queued.insertTail(targetCell);
                    }
                    else
                    {
                        getQueuedCells(targetTile).push(targetCell);
                        tree.markPath();
                    }
                }

                readyCells.push(cell);
                setCellState(cell, SLOT_READY);
                m_query->setStat(3, m_query->getStat(3) + 1);
            }

            // Q14: the test asks a new list object; readyCells is the same list
            while (!getReadyCells().isEmpty())
            {
                uint16_t cell = readyCells.pop();
                FUN_1429123c0(cell);
                freeCellBuffer(cell);
                freeCells.push(cell);
                setCellState(cell, SLOT_EMPTY);
            }

            getAllocator().resetTop();
        }

        if (getOutput().getDepth())
        {
            if (!getCell(getRootCell()).getBuffer().isNull())
                RasterOps::FUN_142925500(getCell(getRootCell()).getBuffer(), getDepthBuffer(), 1.0f);
            if (getOutput().getDepthMerge())
            {
                getDepthBuffer().raiseMaxValue(getDepthMergeBuffer().getMaxValue());
                Vector4i rect = getDepthRect().getRect();
                rect.i *= 2;
                rect.k *= 2;
                DepthTileIterator dst(getDepthBuffer(), rect);
                DepthTileIterator src(getDepthMergeBuffer(), rect);
                while (!dst.done())
                {
                    combineMin(dst.getTile(), src.getTile());
                    dst.next();
                    src.next();
                }
            }
            getOutput().getDepth()->setDepth(getDepthBuffer().getMaxValue());
        }

        freeCellBuffer(getRootCell());
        // Q14: a new list object here as well; freeCells is the same list
        getFreeCells().push(getRootCell());
    }
}
}   // namespace f4m_142917340
