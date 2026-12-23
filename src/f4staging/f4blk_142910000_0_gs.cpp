// src/f4staging/f4blk_142910000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142910bf0
namespace f4m_142910bf0 {
// The unnamed element constructor at 0x1428fe4b0 and destructor at 0x1428fea10 are
// represented by placeholder namespaces so compiler-generated array cleanup binds to them.

namespace Umbra
{
    template <class T>
    inline const T& umbraMin(const T& a, const T& b)
    {
        return (a <= b) ? a : b;
    }

    template <class T>
    inline const T& umbraMax(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

// src: PDB 1.10.155 (function, class and callee names); member layouts are stand-ins built from the uses here.

namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28, unknown30, unknown38, unknown40;
    };

    class KDTree
    {
    public:
        static int getLUTSize(int count);
    };

    struct MapperIdPool
    {
        int32_t unknown00;
        int32_t nextId;

        int allocateId() { return nextId++; }
    };

    struct ImpTome
    {
        uint64_t unknown00;
        uint32_t unknown08;
        float lodBaseDistance;
        uint32_t unknown10, unknown14, unknown18, unknown1c, unknown20, unknown24, unknown28;
        uint32_t numCells;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40;
        uint32_t tileTreeOffset;
        uint32_t extraOffset;
    };

    struct QueryState
    {
        const ImpTome* tome;
    };

    struct QueryContext
    {
        QueryState* state;
        StackAlloc allocator;
        MapperIdPool mapperIds;

        const ImpTome* getTome() const { return state->tome; }
    };

    struct Vector3
    {
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        bool operator==(const Vector3& o) const { return x == o.x && y == o.y && z == o.z; }
        bool operator!=(const Vector3& o) const { return !(*this == o); }

        float x;
        float y;
        float z;
    };

    inline Vector3 cross(const Vector3& a, const Vector3& b)
    {
        return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }

    struct Vector4
    {
        Vector4() {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        float x;
        float y;
        float z;
        float w;
    };

    struct __declspec(align(16)) SimdVector4
    {
        SimdVector4() {}
        SimdVector4(const Vector3& v, float aw) { x = v.x; y = v.y; z = v.z; w = aw; }
        __m128 vec() const { return _mm_load_ps(&x); }
        float x;
        float y;
        float z;
        float w;
    };

    class Transformer
    {
    public:
        uint64_t unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038;
        float worldToClip[4][4];
        float direction[3];
        uint32_t unknown08c;
        uint64_t unknown090, unknown098;
        uint64_t unknown0a0, unknown0a8, unknown0b0, unknown0b8, unknown0c0, unknown0c8, unknown0d0, unknown0d8;
        uint64_t unknown0e0, unknown0e8, unknown0f0, unknown0f8, unknown100, unknown108, unknown110, unknown118;
        uint64_t unknown120, unknown128, unknown130, unknown138, unknown140, unknown148, unknown150, unknown158;
        uint64_t unknown160, unknown168, unknown170, unknown178, unknown180, unknown188, unknown190, unknown198;
        uint64_t unknown1a0, unknown1a8, unknown1b0, unknown1b8, unknown1c0, unknown1c8, unknown1d0, unknown1d8;
        uint64_t unknown1e0, unknown1e8, unknown1f0, unknown1f8, unknown200, unknown208, unknown210, unknown218;
        uint64_t unknown220, unknown228, unknown230, unknown238, unknown240, unknown248, unknown250, unknown258;
        uint64_t unknown260, unknown268, unknown270, unknown278, unknown280, unknown288, unknown290, unknown298;
        uint64_t unknown2a0, unknown2a8, unknown2b0, unknown2b8, unknown2c0, unknown2c8, unknown2d0, unknown2d8;
        uint64_t unknown2e0, unknown2e8, unknown2f0, unknown2f8, unknown300, unknown308, unknown310, unknown318;
        uint64_t unknown320, unknown328, unknown330, unknown338, unknown340, unknown348, unknown350, unknown358;
        uint64_t unknown360, unknown368, unknown370, unknown378, unknown380, unknown388, unknown390, unknown398;
        uint64_t unknown3a0, unknown3a8, unknown3b0, unknown3b8, unknown3c0, unknown3c8, unknown3d0, unknown3d8;
        uint64_t unknown3e0, unknown3e8, unknown3f0, unknown3f8, unknown400, unknown408, unknown410, unknown418;
        uint64_t unknown420, unknown428, unknown430, unknown438, unknown440, unknown448, unknown450, unknown458;
        uint64_t unknown460, unknown468, unknown470, unknown478, unknown480, unknown488, unknown490, unknown498;
        Vector3 cameraPos;
        uint32_t unknown4ac, unknown4b0;
        bool rightHanded;
        uint8_t unknown4b5, unknown4b6, unknown4b7;
        uint64_t unknown4b8;
        uint64_t unknown4c0, unknown4c8, unknown4d0, unknown4d8, unknown4e0, unknown4e8, unknown4f0, unknown4f8;
        uint64_t unknown500, unknown508, unknown510, unknown518, unknown520, unknown528, unknown530, unknown538;
        uint64_t unknown540, unknown548, unknown550, unknown558, unknown560, unknown568;
        int32_t scissorMinX;
        int32_t scissorMinY;
        int32_t scissorMaxX;
        int32_t scissorMaxY;
    };

    class ImpObjectDistanceParams
    {
    public:
        Vector3 reference;
        float scale;
        bool hasReference;
        float bias;
    };

    struct TileTreeData;

    struct TilePtr
    {
        TilePtr() : ptr(0) {}
        TilePtr(const ImpTome* base, uint32_t offset);
        void set(const ImpTome* base, uint32_t offset);

        const TileTreeData* ptr;
        uint64_t extra;
    };

    inline const TileTreeData* offsetPtr(const ImpTome* base, uint32_t offset)
    {
        if (!offset)
            return 0;
        return (const TileTreeData*)((const uint8_t*)base + offset);
    }

    inline TilePtr::TilePtr(const ImpTome* base, uint32_t offset) : ptr(offsetPtr(base, offset)), extra(0) {}
    inline void TilePtr::set(const ImpTome* base, uint32_t offset) { extra = 0; ptr = offsetPtr(base, offset); }

    struct BlockRect
    {
        BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
        BlockRect(int x0, int y0, int x1, int y1) : packed((uint32_t)x0)
        {
            minX = (uint8_t)x0;
            minY = (uint8_t)y0;
            maxX = (uint8_t)x1;
            maxY = (uint8_t)y1;
        }

        union
        {
            uint32_t packed;
            struct
            {
                uint8_t minX;
                uint8_t minY;
                uint8_t maxX;
                uint8_t maxY;
            };
        };
    };

    class BlockBuffer
    {
    public:
        BlockBuffer() : buffer(0) {}
        BlockBuffer(int x0, int y0, int x1, int y1, void* b) : rect(x0, y0, x1, y1), buffer(b) {}

        void FUN_142920970();

        BlockRect rect;
        void* buffer;
    };

    namespace _FUN_1428fe4b0
    {
        struct CellSlotBase
        {
            CellSlotBase();
            void* first;
            void* second;
            int32_t third;
        };
    }

    namespace _FUN_1428fea10
    {
        struct CellSlot_142910bf0 : public _FUN_1428fe4b0::CellSlotBase
        {
            using _FUN_1428fe4b0::CellSlotBase::CellSlotBase;
            ~CellSlot_142910bf0();
        };
    }

    using _FUN_1428fea10::CellSlot_142910bf0;

    class CellBufferPool
    {
    public:
        CellBufferPool(QueryContext* q, size_t initialSize = 0) : query(q), used(0), growth(1.0f)
        {
            slots[0].first = 0;
            if (initialSize > 0)
                reserve(initialSize);
        }
        ~CellBufferPool();
        void reserve(size_t size);

        QueryContext* query;
        uint64_t used;
        float growth;
        CellSlot_142910bf0 slots[2];
    };

    struct TileNodeEntry
    {
        uint32_t lo0, hi0;
        int32_t f08;
        int32_t f0c;
        uint32_t lo1, hi1;
        int32_t f18;
        uint32_t pad1c, pad20, pad24;
    };

    struct TileTreeAllocDesc
    {
        const ImpTome* tome;
        uint32_t offset;
        int32_t elemSize;
        int32_t count;
        int32_t reserved;
    };

    class TileTraverseTree
    {
    public:
        TileTraverseTree(QueryContext* q, int mode);
        ~TileTraverseTree();

        QueryContext* query;
        void* unknown008;
        int32_t unknown010;
        uint32_t pad014;
        void* visitedMask;
        int32_t unknown020;
        uint32_t pad024;
        void* unknown028;
        void* unknown030;
        const ImpTome* tomePtr;
        uint64_t unknown040;
        int32_t unknown048;
        uint32_t pad04c;
        uint16_t* nodeStack;
        int32_t maxNodes;
        uint32_t pad05c;
        int32_t unknown060;
        uint32_t pad064;
        void* unknown068;
        uint64_t unknown070;
        void* unknown078;
        uint64_t unknown080;
        int32_t unknown088;
        uint32_t pad08c;
        uint32_t pad090;
        TileNodeEntry entries[40];
        uint32_t tail[43];
    };

    struct PortalState
    {
        uint64_t unknown00;
        BlockBuffer buffer;
    };

    struct PortalStateArrayHeader
    {
        int32_t count;
        uint32_t pad04;
        uint64_t pad08;
    };

    struct MapperId
    {
        MapperId(MapperIdPool* p) : pool(p), id(p->allocateId()) {}
        ~MapperId();

        MapperIdPool* pool;
        int32_t id;
        int32_t unknown0c;
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* q, int elemSize) : allocator(&q->allocator), mapperId(&q->mapperIds)
        {
            FUN_142904c20(elemSize, 512);
        }
        ~ArrayMapper();

        void FUN_142904c20(int elemSize, int pageSize);

        StackAlloc* allocator;
        uint64_t unknown08, unknown10;
        MapperId mapperId;
        int32_t elemSize;
        int32_t unknown2c;
        uint64_t unknown30;
    };

    class PortalCuller
    {
    public:
        PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode);

        QueryContext* m_query;
        Transformer* m_transformer;
        uint64_t m_unknown010;
        TilePtr m_tileTree;
        TilePtr m_extra;
        uint64_t m_unknown038, m_unknown040, m_unknown048, m_unknown050, m_unknown058, m_unknown060, m_unknown068, m_unknown070;
        uint64_t m_unknown078, m_unknown080, m_unknown088, m_unknown090, m_unknown098, m_unknown0a0, m_unknown0a8, m_unknown0b0;
        uint64_t m_unknown0b8, m_unknown0c0, m_unknown0c8, m_unknown0d0, m_unknown0d8, m_unknown0e0, m_unknown0e8, m_unknown0f0;
        uint64_t m_unknown0f8, m_unknown100, m_unknown108, m_unknown110, m_unknown118, m_unknown120, m_unknown128, m_unknown130;
        int32_t m_unknown138;
        uint32_t m_unknown13c;
        void* m_unknown140;
        float m_accurateDistance;
        int32_t m_dirSign[3];
        uint64_t m_unknown158;
        __m128 m_distanceScaleSqr;
        __m128 m_reference;
        BlockBuffer m_blockBuffer;
        CellBufferPool m_cellPoolA;
        CellBufferPool m_cellPoolB;
        TileTraverseTree m_tileTraverse;
        int32_t m_numPortalStates;
        uint32_t m_unknown9a4;
        PortalState* m_portalStates;
        uint64_t m_unknown9b0, m_unknown9b8, m_unknown9c0, m_unknown9c8, m_unknown9d0, m_unknown9d8;
        union
        {
            struct
            {
                uint64_t m_zero9e0, m_zero9e8, m_zero9f0, m_zero9f8, m_zeroa00, m_zeroa08, m_zeroa10, m_zeroa18;
                uint64_t m_zeroa20, m_zeroa28, m_zeroa30, m_zeroa38, m_zeroa40, m_zeroa48, m_zeroa50, m_zeroa58;
                uint64_t m_zeroa60, m_zeroa68, m_zeroa70, m_zeroa78, m_zeroa80, m_zeroa88, m_zeroa90, m_zeroa98;
                uint64_t m_zeroaa0, m_zeroaa8, m_zeroab0, m_zeroab8, m_zeroac0, m_zeroac8, m_zeroad0, m_zeroad8;
                uint64_t m_zeroae0, m_zeroae8, m_zeroaf0, m_zeroaf8, m_zerob00, m_zerob08, m_zerob10, m_zerob18;
                uint64_t m_zerob20, m_zerob28;
            };
            struct
            {
                uint64_t m_unknown9e0, m_unknown9e8;
                Vector4 m_planes[6][3];
                uint64_t m_unknownb10, m_unknownb18, m_unknownb20, m_unknownb28;
            };
        };
        int32_t m_dirAxis;
        uint32_t m_unknownb34;
        int32_t m_unknownb38;
        uint32_t m_unknownb3c;
        uint64_t m_unknownb40, m_unknownb48, m_unknownb50, m_unknownb58, m_unknownb60, m_unknownb68, m_unknownb70;
        uint64_t m_unknownb78, m_unknownb80, m_unknownb88, m_unknownb90, m_unknownb98, m_unknownba0, m_unknownba8, m_unknownbb0;
        uint64_t m_unknownbb8, m_unknownbc0, m_unknownbc8, m_unknownbd0, m_unknownbd8;
        ArrayMapper m_mapperA;
        ArrayMapper m_mapperB;
        uint64_t m_unknownc50;
        uint64_t m_unknownc58, m_unknownc60, m_unknownc68, m_unknownc70;
        int32_t m_unknownc78;
        int32_t m_cellStack[0x402];
        int32_t m_unknown1c84;
        uint32_t m_unknown1c88;
        float m_distanceBias;
    };

    // src: PDB 1.10.155 ??0PortalCuller@Umbra@@QEAA@PEAVQueryContext@1@PEAVTransformer@1@MPEBVImpObjectDistanceParams@1@HH@Z
    PortalCuller::PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode)
        : m_query(query),
          m_transformer(transformer),
          m_unknown140(0),
          m_accurateDistance(accurateDistance),
          m_cellPoolA(query),
          m_cellPoolB(query),
          m_tileTraverse(query, mode),
          m_numPortalStates(numPortalStates),
          m_zero9e0(0),
          m_zero9e8(0),
          m_zero9f0(0),
          m_zero9f8(0),
          m_zeroa00(0),
          m_zeroa08(0),
          m_zeroa10(0),
          m_zeroa18(0),
          m_zeroa20(0),
          m_zeroa28(0),
          m_zeroa30(0),
          m_zeroa38(0),
          m_zeroa40(0),
          m_zeroa48(0),
          m_zeroa50(0),
          m_zeroa58(0),
          m_zeroa60(0),
          m_zeroa68(0),
          m_zeroa70(0),
          m_zeroa78(0),
          m_zeroa80(0),
          m_zeroa88(0),
          m_zeroa90(0),
          m_zeroa98(0),
          m_zeroaa0(0),
          m_zeroaa8(0),
          m_zeroab0(0),
          m_zeroab8(0),
          m_zeroac0(0),
          m_zeroac8(0),
          m_zeroad0(0),
          m_zeroad8(0),
          m_zeroae0(0),
          m_zeroae8(0),
          m_zeroaf0(0),
          m_zeroaf8(0),
          m_zerob00(0),
          m_zerob08(0),
          m_zerob10(0),
          m_zerob18(0),
          m_zerob20(0),
          m_zerob28(0),
          m_unknownb38(-1),
          m_unknownb40(0),
          m_unknownb48(0),
          m_unknownb50(0),
          m_unknownb68(0),
          m_unknownb70(0),
          m_mapperA(query, 36),
          m_mapperB(query, 8),
          m_unknownc58(0),
          m_unknownc60(0),
          m_unknownc68(0),
          m_unknownc70(0),
          m_unknownc78(0),
          m_unknown1c84(0)
    {
        float& accRef = m_accurateDistance;
        size_t stateBytes = m_numPortalStates * sizeof(PortalState) + sizeof(PortalStateArrayHeader);
        PortalStateArrayHeader* stateHdr = (PortalStateArrayHeader*)query->allocator.allocate(stateBytes, 0);
        int numStates = m_numPortalStates;
        stateHdr->count = numStates;
        PortalState* states = (PortalState*)(stateHdr + 1);
        for (int i = 0; i < numStates; i++)
            new (&states[i]) PortalState();
        m_portalStates = states;

        float maxDir = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float dir = m_transformer->direction[axis];
            m_dirSign[axis] = dir >= 0.0f;
            float d = (float)fabs((double)dir);
            if (d > maxDir)
            {
                m_dirAxis = (axis << 1) | (m_dirSign[axis] & 1);
                maxDir = d;
            }
        }

        m_tileTree.set(query->getTome(), query->getTome()->tileTreeOffset);
        m_extra.set(query->getTome(), query->getTome()->extraOffset);
        m_unknown138 = 0;

        float scale = (!distanceParams || distanceParams->scale <= 0.0f) ? 1.0f : distanceParams->scale;
        m_distanceScaleSqr = _mm_set1_ps(scale * scale);
        const float one = 1.0f;
        float lodDist = query->getTome()->lodBaseDistance;
        accRef = umbraMax(accRef, lodDist / umbraMin(scale, one));
        m_distanceBias = distanceParams ? distanceParams->bias : 0.0f;

        const Transformer* t = m_transformer;
        Vector3 reference;
        if (distanceParams && distanceParams->hasReference)
            reference = distanceParams->reference;
        else
            reference = t->cameraPos;
        if (query->getTome()->extraOffset && reference != m_transformer->cameraPos)
            accRef = -1.0f;
        m_reference = SimdVector4(reference, 1.0f).vec();

        Vector3 a;
        const float* r0 = t->worldToClip[0];
        a.x = r0[0];
        a.y = r0[1];
        a.z = r0[3];
        const float* r1 = t->worldToClip[1];
        Vector3 b;
        b.x = r1[0];
        b.y = r1[1];
        b.z = r1[3];
        const float* r2 = t->worldToClip[2];
        Vector3 c;
        c.x = r2[0];
        c.y = r2[1];
        c.z = r2[3];
        Vector3 n[3];
        n[0] = cross(b, c);
        n[1] = cross(c, a);
        n[2] = cross(a, b);

        for (int k = 0; k < 3; k++)
        {
            int i = (1 << k) & 3;
            int j = (1 << i) & 3;
            const Vector3& ni = n[i];
            const Vector3& nj = n[j];
            int rowA = k * 2;
            int rowB = k * 2 + 1;
            if (!m_transformer->rightHanded)
            {
                rowA = k * 2 + 1;
                rowB = k * 2;
            }
            m_planes[rowA][0] = Vector4(ni.x, -nj.x, -ni.x, nj.x);
            m_planes[rowA][1] = Vector4(ni.y, -nj.y, -ni.y, nj.y);
            float njz = nj.z, niz = ni.z;
            float mniz = -ni.z, mnjz = -nj.z;
            m_planes[rowA][2] = Vector4(niz, mnjz, mniz, njz);
            m_planes[rowB][0] = Vector4(-nj.x, ni.x, nj.x, -ni.x);
            m_planes[rowB][1] = Vector4(-nj.y, ni.y, nj.y, -ni.y);
            m_planes[rowB][2] = Vector4(mnjz, niz, njz, mniz);
        }

        void* blockMem = query->allocator.allocate(512, 0);
        m_blockBuffer = BlockBuffer(m_transformer->scissorMinX >> 3, m_transformer->scissorMinY >> 2, (m_transformer->scissorMaxX + 7) >> 3, (m_transformer->scissorMaxY + 3) >> 2, blockMem);
        if (m_blockBuffer.buffer)
            m_blockBuffer.FUN_142920970();
    }

    extern void* FUN_142904e20(StackAlloc* alloc, TileTreeAllocDesc* desc, int flags, int extra);

    // @f4-second-body 0x142911560
    TileTraverseTree::TileTraverseTree(QueryContext* q, int mode)
        : query(q),
          unknown008(0),
          unknown010(0),
          unknown020(0),
          unknown028(0),
          tomePtr(0),
          unknown040(0),
          unknown048(0),
          maxNodes(mode),
          unknown060(0),
          unknown068(0),
          unknown078(0),
          unknown080(0),
          unknown088(0)
    {
        for (int i = 0; i < 40; i++)
        {
            entries[i].lo0 = 0;
            entries[i].hi0 = 0;
            entries[i].f08 = 0;
            entries[i].f0c = -1;
            entries[i].lo1 = 0;
            entries[i].hi1 = 0;
            entries[i].f18 = 0;
        }
        const ImpTome* tome = q->getTome();
        int cellGroups = (int)(tome->numCells >> 5);
        int lutWords = KDTree::getLUTSize(cellGroups) >> 2;
        int bitWords = (cellGroups * 2 + 31) >> 5;
        TileTreeAllocDesc desc;
        desc.tome = tome;
        desc.offset = tome->unknown30;
        desc.elemSize = 4;
        desc.count = bitWords + lutWords;
        void* lutBuf = FUN_142904e20(&q->allocator, &desc, 0, -1);
        const ImpTome* t2 = q->getTome();
        int n2 = (int)(t2->numCells >> 5);
        int b2 = (n2 * 2 + 31) >> 5;
        unknown020 = n2;
        unknown028 = lutBuf;
        unknown030 = (uint32_t*)lutBuf + b2;
        tomePtr = t2;
        unknown040 = (uint64_t)t2->unknown3c;
        unknown048 = n2;
        int maskWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
        PortalStateArrayHeader* maskHdr = (PortalStateArrayHeader*)q->allocator.allocate((size_t)maskWords * 4 + sizeof(PortalStateArrayHeader), 0);
        maskHdr->count = maskWords;
        visitedMask = maskHdr + 1;
        if (visitedMask)
        {
            int clearWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
            memset(visitedMask, 0, (size_t)clearWords * 4);
        }
        nodeStack = (uint16_t*)q->allocator.allocate((size_t)maxNodes * 2, 0);
        nodeStack[0] = 0;
    }
}
}   // namespace f4m_142910bf0
