// src/f4staging/f4blk_142900000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142907ea0
namespace f4m_142907ea0 {
namespace Umbra {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct CellLocation {
    int32_t tile;
    int32_t cell;

    CellLocation() {}
};

class ImpTome {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t cellBaseOffset;
};

struct QueryState {
    const ImpTome* tome;
};

class ImpTile {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float metric;
    uint32_t cellCount;
    int32_t objectCount;

    float getMetric() const { return metric; }
};

class MappedTome {
public:
    int32_t tomeIndex;
    uint32_t pad04;
    void* ptr08;
    void* ptr10;
    void* ptr18;
    void* ptr20;
    void* ptr28;

    MappedTome() : tomeIndex(-1), ptr08(0), ptr10(0), ptr18(0) {}
};

class MappedTile {
public:
    MappedTome tome;
    const ImpTile* tile;
    void* tileAux;
    int32_t tileIndex;
    uint32_t pad44;

    MappedTile() : tile(0), tileAux(0) {}
};

class QueryContext {
public:
    QueryState* state;

    CellLocation findCell(const Vector3& pos);
};

class ImpOcclusionBuffer {
public:
    uint8_t unk00[0x570];
    int32_t bounds[4];
    uint64_t unk580;
    uint64_t unk588;
    void* buffer;
};

struct RayTraceOutput_142907ea0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImpOcclusionBuffer* occlusionBuffer;
};

struct StartCell_142907ea0 {
    int32_t tile;
    int32_t cell;
    int32_t globalCell;
};

// The unnamed element constructor at 0x1428fe4b0 and destructor at 0x1428fea10 are represented by
// placeholder namespaces so the compiler's generated array constructor/destructor symbols resolve to them.
namespace _FUN_1428fe4b0 {
    struct WriteBackElemBase {
        WriteBackElemBase();
        uint64_t head;
        void* target;
        int32_t savedValue;
        uint32_t pad14;
    };
}

namespace _FUN_1428fea10 {
    struct WriteBackElem_142907ea0 : public _FUN_1428fe4b0::WriteBackElemBase {
        using _FUN_1428fe4b0::WriteBackElemBase::WriteBackElemBase;
        ~WriteBackElem_142907ea0();
    };
}

using _FUN_1428fea10::WriteBackElem_142907ea0;

void RasterizerDebugCheck_142907ea0();

class Rasterizer_142907ea0 {
public:
    QueryContext* context;
    void* buffer;
    float clearDepth;
    bool dirty;
    WriteBackElem_142907ea0 writeBack[2];

    Rasterizer_142907ea0(QueryContext* ctx) : context(ctx), buffer(0), clearDepth(1.0f) {
        writeBack[0].head = 0;
        // Q14: compile-time-disabled check retains the EH unwind state emitted in the original build.
        if (false) {
            RasterizerDebugCheck_142907ea0();
        }
    }

    ~Rasterizer_142907ea0() {
        // Q14: compile-time-disabled check retains the EH unwind state emitted in the original build.
        if (false) {
            RasterizerDebugCheck_142907ea0();
        }
    }
};

class PortalRayTracer {
public:
    QueryContext* m_context;
    Vector3 m_cameraPos;
    uint32_t unk14;
    void* m_cameraTransform;
    float m_invViewProj[16];
    void* m_visitedBits;
    RayTraceOutput_142907ea0* m_output;
    Vector3 m_pixelStepX;
    Vector3 m_pixelStepY;
    uint64_t unk88;
    float m_rayOriginSimd[4];
    float m_rayDirSimd[4];
    float m_invRayDirSimd[4];
    float m_invRayDirLenSqSimd[4];
    uint64_t unkD0;
    uint64_t unkD8;
    Vector3 m_rayDir;
    Vector3 m_invRayDir;
    float m_invRayDirLenSq;
    float m_hitDist;
    float m_farZ;
    float m_tileMetric;

    // src: reasoned (Umbra::PortalRayTracer helper called from 0x142907110; class from ??1PortalRayTracer@Umbra@@QEAA@XZ at 0x142906b90)
    int32_t initStartCell(StartCell_142907ea0* outCell);
};

} // namespace Umbra

void FUN_142904ea0(Umbra::QueryContext* ctx, Umbra::MappedTile* outTile, int32_t tileIndex);

namespace Umbra {

int32_t PortalRayTracer::initStartCell(StartCell_142907ea0* outCell) {
    CellLocation loc = m_context->findCell(m_cameraPos);
    if (loc.tile == -1 || loc.cell == -1) {
        return 5;
    }

    MappedTile mappedTile;
    f4m_142907ea0::FUN_142904ea0(m_context, &mappedTile, loc.tile);
    if (mappedTile.tile->objectCount == 0) {
        return 3;
    }

    m_tileMetric = mappedTile.tile->getMetric();
    outCell->tile = loc.tile;
    outCell->cell = loc.cell;

    const ImpTome* tome = m_context->state->tome;
    const int32_t* cellBases = (const int32_t*)((const uint8_t*)tome + tome->cellBaseOffset);
    outCell->globalCell = cellBases[loc.tile] + loc.cell;

    if (m_output->occlusionBuffer != 0) {
        Rasterizer_142907ea0 rasterizer(m_context);
        void* buf = m_output->occlusionBuffer->buffer;
        rasterizer.buffer = buf;
        rasterizer.dirty = false;
        uint8_t* row = (uint8_t*)buf;
        uint8_t* end = row + 0x4000;
        for (; row < end; row += 0x400) {
            memset(row, 0, 0x400);
        }
        rasterizer.clearDepth = 0.0f;
    }

    return 0;
}

} // namespace Umbra
}   // namespace f4m_142907ea0
