// src/f4staging/f4blk_142910000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142918880
namespace f4m_142918880 {
namespace Umbra // src: PDB 1.10.155
{

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        Vector3& operator=(const Vector3& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            return *this;
        }

        float x;
        float y;
        float z;
    };

    class Vector4
    {
    public:
        union
        {
            __m128 mValues;
            float components[4];
        };

        Vector4() {}
        Vector4(float ax, float ay, float az) { components[0] = ax; components[1] = ay; components[2] = az; }
    };

    class QueryContext
    {
    public:
        void FUN_142902da0(const Vector3& mn, const Vector3& mx, const Vector4& color, bool solid); // addQueryDebugAABB in PDB 1.10.155; no address binding for that name yet
    };

#pragma pack(push, 4)
    union PortalBounds
    {
        struct
        {
            uint64_t minimumXY;
            uint64_t minimumZMaximumX;
            uint64_t maximumYZ;
        } pairs;
        struct { float minX, minY, minZ, maxX, maxY, maxZ; } coordinates;
    };

#pragma pack(pop)

    inline Vector3 ToVector3(__m128 lanes)
    {
        struct Coordinates
        {
            union
            {
                struct { float x, y, z, w; };
                float values[4];
            };

            Coordinates() : x(0.0f), y(0.0f), z(0.0f) {}
        };

        Coordinates point;
        _mm_storeu_ps(point.values, lanes);
        return Vector3(point.x, point.y, point.z);
    }

    struct GridData
    {
        uint64_t reserved000;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint32_t portalBoundsOffset;
    };

    class Portal
    {
    public:
        uint32_t link;
        uint32_t depth;
        uint32_t firstSpan;
        uint32_t secondSpan;
    };

    inline PortalBounds ReadPortalBounds(const GridData* grid, int boundsIndex)
    {
        const Vector3* points = reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(grid) + grid->portalBoundsOffset);
        const PortalBounds* packed = reinterpret_cast<const PortalBounds*>(&points[boundsIndex]);
        PortalBounds bounds;
        bounds.pairs.minimumXY = packed->pairs.minimumXY;
        bounds.pairs.minimumZMaximumX = packed->pairs.minimumZMaximumX;
        bounds.pairs.maximumYZ = packed->pairs.maximumYZ;
        return bounds;
    }

    class PortalCuller
    {
    public:
        QueryContext* pQueryContext;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint64_t reserved070;
        uint64_t reserved078;
        uint64_t reserved080;
        uint64_t reserved088;
        uint64_t reserved090;
        uint64_t reserved098;
        uint64_t reserved0A0;
        uint64_t reserved0A8;
        uint64_t reserved0B0;
        uint64_t reserved0B8;
        uint64_t reserved0C0;
        uint64_t reserved0C8;
        uint64_t reserved0D0;
        uint64_t reserved0D8;
        uint64_t reserved0E0;
        uint64_t reserved0E8;
        uint64_t reserved0F0;
        uint64_t reserved0F8;
        uint64_t reserved100;
        uint64_t reserved108;
        uint64_t reserved110;
        uint64_t reserved118;
        uint64_t reserved120;
        uint64_t reserved128;
        uint64_t reserved130;
        uint64_t reserved138;
        uint64_t reserved140;
        uint64_t reserved148;
        uint64_t reserved150;
        uint64_t reserved158;
        uint64_t reserved160;
        uint64_t reserved168;
        uint64_t reserved170;
        uint64_t reserved178;
        uint64_t reserved180;
        uint64_t reserved188;
        uint64_t reserved190;
        uint64_t reserved198;
        uint64_t reserved1A0;
        uint64_t reserved1A8;
        uint64_t reserved1B0;
        uint64_t reserved1B8;
        uint64_t reserved1C0;
        uint64_t reserved1C8;
        uint64_t reserved1D0;
        uint64_t reserved1D8;
        uint64_t reserved1E0;
        uint64_t reserved1E8;
        uint64_t reserved1F0;
        uint64_t reserved1F8;
        uint64_t reserved200;
        uint64_t reserved208;
        uint64_t reserved210;
        uint64_t reserved218;
        uint64_t reserved220;
        uint64_t reserved228;
        uint64_t reserved230;
        uint64_t reserved238;
        uint64_t reserved240;
        uint64_t reserved248;
        uint64_t reserved250;
        uint64_t reserved258;
        uint64_t reserved260;
        uint64_t reserved268;
        uint64_t reserved270;
        uint64_t reserved278;
        uint64_t reserved280;
        uint64_t reserved288;
        uint64_t reserved290;
        uint64_t reserved298;
        uint64_t reserved2A0;
        uint64_t reserved2A8;
        uint64_t reserved2B0;
        uint64_t reserved2B8;
        uint64_t reserved2C0;
        uint64_t reserved2C8;
        uint64_t reserved2D0;
        uint64_t reserved2D8;
        uint64_t reserved2E0;
        uint64_t reserved2E8;
        uint64_t reserved2F0;
        uint64_t reserved2F8;
        uint64_t reserved300;
        uint64_t reserved308;
        uint64_t reserved310;
        uint64_t reserved318;
        uint64_t reserved320;
        uint64_t reserved328;
        uint64_t reserved330;
        uint64_t reserved338;
        uint64_t reserved340;
        uint64_t reserved348;
        uint64_t reserved350;
        uint64_t reserved358;
        uint64_t reserved360;
        uint64_t reserved368;
        uint64_t reserved370;
        uint64_t reserved378;
        uint64_t reserved380;
        uint64_t reserved388;
        uint64_t reserved390;
        uint64_t reserved398;
        uint64_t reserved3A0;
        uint64_t reserved3A8;
        uint64_t reserved3B0;
        uint64_t reserved3B8;
        uint64_t reserved3C0;
        uint64_t reserved3C8;
        uint64_t reserved3D0;
        uint64_t reserved3D8;
        uint64_t reserved3E0;
        uint64_t reserved3E8;
        uint64_t reserved3F0;
        uint64_t reserved3F8;
        uint64_t reserved400;
        uint64_t reserved408;
        uint64_t reserved410;
        uint64_t reserved418;
        uint64_t reserved420;
        uint64_t reserved428;
        uint64_t reserved430;
        uint64_t reserved438;
        uint64_t reserved440;
        uint64_t reserved448;
        uint64_t reserved450;
        uint64_t reserved458;
        uint64_t reserved460;
        uint64_t reserved468;
        uint64_t reserved470;
        uint64_t reserved478;
        uint64_t reserved480;
        uint64_t reserved488;
        uint64_t reserved490;
        uint64_t reserved498;
        uint64_t reserved4A0;
        uint64_t reserved4A8;
        uint64_t reserved4B0;
        uint64_t reserved4B8;
        uint64_t reserved4C0;
        uint64_t reserved4C8;
        uint64_t reserved4D0;
        uint64_t reserved4D8;
        uint64_t reserved4E0;
        uint64_t reserved4E8;
        uint64_t reserved4F0;
        uint64_t reserved4F8;
        uint64_t reserved500;
        uint64_t reserved508;
        uint64_t reserved510;
        uint64_t reserved518;
        uint64_t reserved520;
        uint64_t reserved528;
        uint64_t reserved530;
        uint64_t reserved538;
        uint64_t reserved540;
        uint64_t reserved548;
        uint64_t reserved550;
        uint64_t reserved558;
        uint64_t reserved560;
        uint64_t reserved568;
        uint64_t reserved570;
        uint64_t reserved578;
        uint64_t reserved580;
        uint64_t reserved588;
        uint64_t reserved590;
        uint64_t reserved598;
        uint64_t reserved5A0;
        uint64_t reserved5A8;
        uint64_t reserved5B0;
        uint64_t reserved5B8;
        uint64_t reserved5C0;
        uint64_t reserved5C8;
        uint64_t reserved5D0;
        uint64_t reserved5D8;
        uint64_t reserved5E0;
        uint64_t reserved5E8;
        uint64_t reserved5F0;
        uint64_t reserved5F8;
        uint64_t reserved600;
        uint64_t reserved608;
        uint64_t reserved610;
        uint64_t reserved618;
        uint64_t reserved620;
        uint64_t reserved628;
        uint64_t reserved630;
        uint64_t reserved638;
        uint64_t reserved640;
        uint64_t reserved648;
        uint64_t reserved650;
        uint64_t reserved658;
        uint64_t reserved660;
        uint64_t reserved668;
        uint64_t reserved670;
        uint64_t reserved678;
        uint64_t reserved680;
        uint64_t reserved688;
        uint64_t reserved690;
        uint64_t reserved698;
        uint64_t reserved6A0;
        uint64_t reserved6A8;
        uint64_t reserved6B0;
        uint64_t reserved6B8;
        uint64_t reserved6C0;
        uint64_t reserved6C8;
        uint64_t reserved6D0;
        uint64_t reserved6D8;
        uint64_t reserved6E0;
        uint64_t reserved6E8;
        uint64_t reserved6F0;
        uint64_t reserved6F8;
        uint64_t reserved700;
        uint64_t reserved708;
        uint64_t reserved710;
        uint64_t reserved718;
        uint64_t reserved720;
        uint64_t reserved728;
        uint64_t reserved730;
        uint64_t reserved738;
        uint64_t reserved740;
        uint64_t reserved748;
        uint64_t reserved750;
        uint64_t reserved758;
        uint64_t reserved760;
        uint64_t reserved768;
        uint64_t reserved770;
        uint64_t reserved778;
        uint64_t reserved780;
        uint64_t reserved788;
        uint64_t reserved790;
        uint64_t reserved798;
        uint64_t reserved7A0;
        uint64_t reserved7A8;
        uint64_t reserved7B0;
        uint64_t reserved7B8;
        uint64_t reserved7C0;
        uint64_t reserved7C8;
        uint64_t reserved7D0;
        uint64_t reserved7D8;
        uint64_t reserved7E0;
        uint64_t reserved7E8;
        uint64_t reserved7F0;
        uint64_t reserved7F8;
        uint64_t reserved800;
        uint64_t reserved808;
        uint64_t reserved810;
        uint64_t reserved818;
        uint64_t reserved820;
        uint64_t reserved828;
        uint64_t reserved830;
        uint64_t reserved838;
        uint64_t reserved840;
        uint64_t reserved848;
        uint64_t reserved850;
        uint64_t reserved858;
        uint64_t reserved860;
        uint64_t reserved868;
        uint64_t reserved870;
        uint64_t reserved878;
        uint64_t reserved880;
        uint64_t reserved888;
        uint64_t reserved890;
        uint64_t reserved898;
        uint64_t reserved8A0;
        uint64_t reserved8A8;
        uint64_t reserved8B0;
        uint64_t reserved8B8;
        uint64_t reserved8C0;
        uint64_t reserved8C8;
        uint64_t reserved8D0;
        uint64_t reserved8D8;
        uint64_t reserved8E0;
        uint64_t reserved8E8;
        uint64_t reserved8F0;
        uint64_t reserved8F8;
        uint64_t reserved900;
        uint64_t reserved908;
        uint64_t reserved910;
        uint64_t reserved918;
        uint64_t reserved920;
        uint64_t reserved928;
        uint64_t reserved930;
        uint64_t reserved938;
        uint64_t reserved940;
        uint64_t reserved948;
        uint64_t reserved950;
        uint64_t reserved958;
        uint64_t reserved960;
        uint64_t reserved968;
        uint64_t reserved970;
        uint64_t reserved978;
        uint64_t reserved980;
        uint64_t reserved988;
        uint64_t reserved990;
        uint64_t reserved998;
        uint64_t reserved9A0;
        uint64_t reserved9A8;
        uint64_t reserved9B0;
        uint64_t reserved9B8;
        __m128 quantizationOrigin;
        __m128 quantizationScale;
        __m128 boundsExpansion;
        uint64_t reserved9F0;
        uint64_t reserved9F8;
        uint64_t reservedA00;
        uint64_t reservedA08;
        uint64_t reservedA10;
        uint64_t reservedA18;
        uint64_t reservedA20;
        uint64_t reservedA28;
        uint64_t reservedA30;
        uint64_t reservedA38;
        uint64_t reservedA40;
        uint64_t reservedA48;
        uint64_t reservedA50;
        uint64_t reservedA58;
        uint64_t reservedA60;
        uint64_t reservedA68;
        uint64_t reservedA70;
        uint64_t reservedA78;
        uint64_t reservedA80;
        uint64_t reservedA88;
        uint64_t reservedA90;
        uint64_t reservedA98;
        uint64_t reservedAA0;
        uint64_t reservedAA8;
        uint64_t reservedAB0;
        uint64_t reservedAB8;
        uint64_t reservedAC0;
        uint64_t reservedAC8;
        uint64_t reservedAD0;
        uint64_t reservedAD8;
        uint64_t reservedAE0;
        uint64_t reservedAE8;
        uint64_t reservedAF0;
        uint64_t reservedAF8;
        uint64_t reservedB00;
        uint64_t reservedB08;
        uint64_t reservedB10;
        uint64_t reservedB18;
        uint64_t reservedB20;
        uint64_t reservedB28;
        uint64_t reservedB30;
        uint64_t reservedB38;
        uint64_t reservedB40;
        GridData* pGridData;

    private:
        void visualizePortal(const Portal& portal, bool highlight, bool isOccluded) const;
    };
}

extern float DAT_142c89538;
extern float DAT_142c4b1a0;
extern float DAT_142c48d60;


// src: PDB 1.10.155
void Umbra::PortalCuller::visualizePortal(const Portal& arPortal, bool highlight, bool isOccluded) const
{
    Umbra::Vector4 color;
    if (isOccluded)
    {
        color.components[0] = DAT_142c89538;
        color.components[1] = 0.0f;
        color.components[2] = 0.0f;
    }
    else if (highlight)
    {
        color.components[0] = 0.6f;
        color.components[1] = DAT_142c89538;
        color.components[2] = 0.6f;
    }
    else
    {
        color.components[0] = 0.6f;
        color.components[1] = 0.6f;
        color.components[2] = DAT_142c89538;
    }
    color.components[3] = DAT_142c4b1a0;

    Umbra::Vector4 drawColor = color;
    Umbra::Vector3 minimum;
    Umbra::Vector3 maximum;

    uint32_t flags = arPortal.link;
    bool hasExplicitBounds = (flags >> 27) & 1;
    if (hasExplicitBounds)
    {
        Umbra::Vector3 margin(boundsExpansion.m128_f32[0], boundsExpansion.m128_f32[1], boundsExpansion.m128_f32[2]);
        const Umbra::GridData* grid = pGridData;
        int boundsIndex = arPortal.secondSpan >> 12;
        drawColor.components[0] = DAT_142c48d60;
        Umbra::PortalBounds bounds = Umbra::ReadPortalBounds(grid, boundsIndex);
        minimum = Umbra::Vector3(bounds.coordinates.minX - margin.x, bounds.coordinates.minY - margin.y, bounds.coordinates.minZ - margin.z);
        maximum = Umbra::Vector3(bounds.coordinates.maxX + margin.x, bounds.coordinates.maxY + margin.y, bounds.coordinates.maxZ + margin.z);
    }
    else
    {
        __m128 margin = boundsExpansion;
        int axisBits = (flags >> 29) & 6;
        int axis = axisBits >> 1;
        int axis1 = (1 << axis) & 3;
        int axis2 = (1 << axis1) & 3;
        union IndexLanes { __m128i v; int i[4]; };
        IndexLanes minimumIndices;
        IndexLanes maximumIndices;
        minimumIndices.i[axis1] = arPortal.firstSpan >> 16;
        minimumIndices.i[axis2] = arPortal.secondSpan >> 16;
        minimumIndices.i[axis] = arPortal.depth & 0xffff;
        minimumIndices.i[3] = 0;
        maximumIndices.i[axis1] = arPortal.firstSpan & 0xffff;
        maximumIndices.i[axis2] = arPortal.secondSpan & 0xffff;
        maximumIndices.i[axis] = arPortal.depth & 0xffff;
        maximumIndices.i[3] = 0;

        __m128 origin = quantizationOrigin;
        __m128 cellSize = quantizationScale;
        __m128 offsetMinimum = _mm_sub_ps(origin, margin);
        __m128 offsetMaximum = _mm_add_ps(origin, margin);
        __m128 minimumPosition = _mm_cvtepi32_ps(minimumIndices.v);
        __m128 maximumPosition = _mm_cvtepi32_ps(maximumIndices.v);
        minimumPosition = _mm_add_ps(_mm_mul_ps(minimumPosition, cellSize), offsetMinimum);
        maximumPosition = _mm_add_ps(_mm_mul_ps(maximumPosition, cellSize), offsetMaximum);

        minimum = Umbra::ToVector3(minimumPosition);
        maximum = Umbra::ToVector3(maximumPosition);
    }

    pQueryContext->FUN_142902da0(minimum, maximum, drawColor, false);
}
}   // namespace f4m_142918880

// @f4 0x142918bb0
namespace f4m_142918bb0 {
struct Box { float x0, y0, z0, x1, y1, z1; };
void FUN_142918c90(void* a, void* b, const float* pts, int n);
// src: PC_PDB_2019 0x142918bb0
void FUN_142918bb0(void* a, void* b, const Box* box)
{
    float p[8][3];
    const float* m = &box->x0;
    float zz = m[2];
    float yy = m[1];
    for (int i = 0; i < 8; i++)
    {
        p[i][0] = m[(i & 1) ? 3 : 0];
        p[i][1] = (i & 2) ? m[4] : yy;
        p[i][2] = (i & 4) ? m[5] : zz;
    }
    FUN_142918c90(a, b, &p[0][0], 8);
}
}   // namespace f4m_142918bb0
