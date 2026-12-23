// src/f4staging/f4blk_140680000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x140682290
namespace f4m_140682290 {
class BSFixedString;
class NiExtraData;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;

    uint64_t GetDynamicVertexDesc() const { return vertexDesc; }

private:
    unsigned char geometryData[0x150];
    uint64_t vertexDesc;
};

class BSTriShape : public BSGeometry
{
public:
    unsigned short GetVertexCount() const { return vertexCount; }

private:
    unsigned char triangleData[0xC];
    unsigned short vertexCount;
};

class BSDynamicTriShape : public BSTriShape
{
public:
    void UnlockDynamicData();
    void UpdateDynamicPositions(NiPoint3* positions, bool updateBounds);
    void UpdateDynamicPositionsEyeData(NiPoint3* positions, float* eyeData, bool updateBounds);
};

class ScrapHeap
{
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* buffer);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* GetBuffer() const { return buffer; }

    private:
        void* buffer;
    };

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* instance, unsigned int* state);
};

class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        CompactingStore* store;
        void* buffer;
    };
};

class BSFaceGenBaseMorphExtraData
{
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor& accessor) const;
};

struct FffTriMorphS
{
    unsigned char nameData[8];
    unsigned char type;
};

struct WrinkleWeightData;

namespace BSGraphics
{
namespace Utility
{
void ConvertHALFToNiPoint3Stream(const unsigned short* source, NiPoint3* destination, unsigned int count,
                                unsigned int stride);
void ConvertUByteToFloatStream(float* destination, unsigned int components, const unsigned char* source,
                               unsigned int stride, unsigned int count, float minimum, float maximum,
                               unsigned short* indices);
}
}

extern "C" const unsigned short* FUN_141bc3460(BSDynamicTriShape* shape);
extern "C" void FUN_140682a90(FffTriMorphS* morph, float weight, NiPoint3* positions, unsigned int vertexCount);
extern "C" void FUN_140682f50(WrinkleWeightData* wrinkle, float weight, float* eyeData, unsigned int vertexCount);
extern "C" void FUN_1406826b0(FffTriMorphS* morph, float weight, NiPoint3* positions, NiPoint3* basePositions);
extern "C" bool DAT_143733db8;
extern "C" const BSFixedString DAT_145a00ef0;

namespace BSFaceGenMorph
{
// src: PC_PDB_2019 0x140682290
void ApplyMorphs(unsigned int morphCount, FffTriMorphS** morphs, WrinkleWeightData** wrinkles, float* weights,
                 BSTriShape* shape)
{
    if (!shape || !morphs || !weights)
        return;

    BSDynamicTriShape* dynamicShape = static_cast<BSDynamicTriShape*>(shape);
    ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    const unsigned short* dynamicData = FUN_141bc3460(dynamicShape);
    const unsigned int stride = static_cast<unsigned int>(shape->GetDynamicVertexDesc() >> 2) & 0x3C;
    float* eyeData = nullptr;
    MemoryManager::AutoScrapBuffer positionBuffer(shape->GetVertexCount() * sizeof(NiPoint3), 8);
    NiPoint3* positions = static_cast<NiPoint3*>(positionBuffer.GetBuffer());
    BSGraphics::Utility::ConvertHALFToNiPoint3Stream(dynamicData, positions, shape->GetVertexCount(), stride);

    const uint64_t eyeDataMask = 0x4010000000000000ull;
    const bool hasEyeData = (shape->GetVertexDesc() & eyeDataMask) != 0;
    if (hasEyeData)
    {
        eyeData = static_cast<float*>(scrapHeap->Allocate(shape->GetVertexCount() * sizeof(float), 8));
        const unsigned int eyeDataOffset = static_cast<unsigned int>(shape->GetDynamicVertexDesc() >> 34) & 0x3C;
        BSGraphics::Utility::ConvertUByteToFloatStream(eyeData, 1,
                                                      reinterpret_cast<const unsigned char*>(dynamicData) + eyeDataOffset,
                                                      stride, shape->GetVertexCount(), 0.0f, 1.0f, nullptr);
    }

    CompactingStore::Accessor baseAccessor;
    NiPoint3* basePositions = nullptr;
    for (unsigned int i = 0; i < morphCount; ++i)
    {
        FffTriMorphS* morph = morphs[i];
        WrinkleWeightData* wrinkle = wrinkles ? wrinkles[i] : nullptr;
        const float weight = weights[i];
        if (morph->type == 0)
        {
            FUN_140682a90(morph, weight, positions, shape->GetVertexCount());
            if (wrinkle && hasEyeData && DAT_143733db8)
                FUN_140682f50(wrinkle, weight, eyeData, shape->GetVertexCount());
        }
        else
        {
            if (!basePositions)
            {
                BSFaceGenBaseMorphExtraData* baseMorph = reinterpret_cast<BSFaceGenBaseMorphExtraData*>(
                    shape->GetExtraData(DAT_145a00ef0));
                basePositions = baseMorph->AccessBaseVerts(baseAccessor);
            }
            FUN_1406826b0(morph, weight, positions, basePositions);
        }
    }

    if (hasEyeData)
        dynamicShape->UpdateDynamicPositionsEyeData(positions, eyeData, false);
    else
        dynamicShape->UpdateDynamicPositions(positions, false);
    dynamicShape->UnlockDynamicData();
    scrapHeap->Deallocate(eyeData);
}
}
}   // namespace f4m_140682290

// @f4 0x140682580
namespace f4m_140682580 {
class BSFixedString;
class NiPoint3;
class NiExtraData {};
class NiObjectNET {
public:
    NiExtraData* GetExtraData(BSFixedString const&) const;
};
class BSTriShape : public NiObjectNET {};
class CompactingStore {
public:
    class Accessor {
    public:
        Accessor();
        ~Accessor();
    private:
        CompactingStore* store;
        void* data;
    };
};
class BSFaceGenBaseMorphExtraData : public NiExtraData {
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor&) const;
    char morphData[0x24];
    unsigned int vertexCount;
};
struct FffTriMorphS {
    char name[8];
    unsigned char format;
};
struct SparseTriMorph : FffTriMorphS {
    char morphData[0x27];
    unsigned int requiredVertexCount;
};
struct DenseTriMorph : FffTriMorphS {
    char morphData[0x1f];
    unsigned int vertexCount;
};
extern "C" BSFixedString DAT_145a00ef0;
extern "C" void FUN_140682a90(SparseTriMorph*, float, NiPoint3*, unsigned int);
extern "C" void FUN_1406827a0(DenseTriMorph*, float, NiPoint3*, unsigned int);

namespace BSFaceGenMorph {
// src: PC_PDB_2019 0x140682580
void ApplyMorphsToBase(unsigned int count, FffTriMorphS** morphs, float* weights, BSTriShape* shape)
{
    if (!shape || !morphs || !weights)
        return;

    BSFaceGenBaseMorphExtraData* base = static_cast<BSFaceGenBaseMorphExtraData*>(shape->GetExtraData(DAT_145a00ef0));
    unsigned int vertexCount = base->vertexCount;
    CompactingStore::Accessor accessor;
    NiPoint3* verts = base->AccessBaseVerts(accessor);
    for (unsigned int i = 0; i < count; ++i) {
        FffTriMorphS* morph = *morphs;
        float weight = *weights;
        if (morph->format == 0 && weight >= -1.0f && !(weight > 1.0f) &&
            vertexCount >= static_cast<SparseTriMorph*>(morph)->requiredVertexCount) {
            FUN_140682a90(static_cast<SparseTriMorph*>(morph), weight, verts, vertexCount);
        } else if (morph->format == 1) {
            DenseTriMorph* dense = static_cast<DenseTriMorph*>(morph);
            FUN_1406827a0(dense, weight, verts, vertexCount < dense->vertexCount ? vertexCount : dense->vertexCount);
        }
        ++morphs;
        ++weights;
    }
}
}
}   // namespace f4m_140682580

// @f4 0x140682a90
namespace f4m_140682a90 {
namespace CompactingStore
{
    class StoreBlock;

    // src: PC_PDB_2019 (??0Accessor@CompactingStore@@QEAA@XZ 0x141b16c20, ??1Accessor@CompactingStore@@QEAA@XZ 0x141b16ce0);
    // layout as HandleType::Access 0x141b16bb0 fills it (store block, then the block's address)
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

        StoreBlock* pStoreBlock;
        void* pAddress;
    };
}

// src: PC_PDB_2019 (??0?$CSArray@I@@QEAA@XZ 0x142935bd0 builds the heap allocator, then BSTArrayBase at +0x10)
template <class T>
class CSArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (the element buffer, null while the array is empty)
    T* QData() const { return size ? static_cast<T*>(data) : 0; }
};

// src: PC_PDB_2019 (base of FffTriDiffMorphS; fields as the BSFaceGenMorph unit's other functions use them)
struct FffTriMorphS
{
    const char* label;
    unsigned char cType;
};

// src: PC_PDB_2019 (56 bytes)
struct FffTriDiffMorphS : FffTriMorphS
{
    CSArray<short> vtxDelta;            // 0x10
    float fScale;                       // 0x28
    unsigned int uiVertCount;           // 0x2c
    unsigned int uiDestVertCount;       // 0x30
    unsigned int uiRunCount;            // 0x34
};

// DirectXMath XMVECTOR constants used by XMLoadShort4 (no map names; their game addresses)
extern const __m128 DAT_142ceaea0;     // g_XMMaskX16Y16Z16W16
extern const __m128 DAT_142ceaeb0;     // g_XMFlipX16Y16Z16W16
extern const __m128 DAT_142ceaec0;     // g_XMFixX16Y16Z16W16
extern const __m128 DAT_142ceaed0;     // g_XMFixupY16W16

namespace
{
    // src: reasoned name (the body of DirectXMath's XMLoadShort4, Windows 8 SDK: four signed shorts to floats)
    inline __m128 LoadShort4(const short* apSource)
    {
        __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double*>(apSource));
        __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd), DAT_142ceaea0);
        vTemp = _mm_xor_ps(vTemp, DAT_142ceaeb0);
        vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
        vTemp = _mm_add_ps(vTemp, DAT_142ceaec0);
        vTemp = _mm_mul_ps(vTemp, DAT_142ceaed0);
        return _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 1, 2, 0));
    }

    // src: reasoned name (four vertices = three vectors of positions, moved by three vectors of packed deltas)
    inline void ApplyDeltaBlock(NiPoint3*& arpVert, const short*& arpDelta, __m128 aWeight)
    {
        float* pPos = &arpVert->x;
        __m128 vBase1 = _mm_loadu_ps(pPos + 0);
        __m128 vBase2 = _mm_loadu_ps(pPos + 4);
        __m128 vBase3 = _mm_loadu_ps(pPos + 8);
        __m128 vDelta1 = LoadShort4(arpDelta + 0);
        __m128 vDelta2 = LoadShort4(arpDelta + 4);
        __m128 vDelta3 = LoadShort4(arpDelta + 8);
        _mm_storeu_ps(pPos + 0, _mm_add_ps(_mm_mul_ps(vDelta1, aWeight), vBase1));
        _mm_storeu_ps(pPos + 4, _mm_add_ps(_mm_mul_ps(vDelta2, aWeight), vBase2));
        _mm_storeu_ps(pPos + 8, _mm_add_ps(_mm_mul_ps(vDelta3, aWeight), vBase3));
        arpVert += 4;
        arpDelta += 12;
    }

    // src: PC_PDB_2019 0x140682a90
    void ApplyDifferentialMorph(const FffTriDiffMorphS* apMorph, float afModifierValue, NiPoint3* apVerts, unsigned int auiNumVerts)
    {
        float fScale = afModifierValue * apMorph->fScale;
        if (auiNumVerts < apMorph->uiDestVertCount)
            return;
        unsigned int uiRuns = apMorph->uiRunCount;
        unsigned int uiRemaining = apMorph->uiVertCount;
        CompactingStore::Accessor runAccess;
        const short* pDeltaData = uiRuns ? apMorph->vtxDelta.QData() : 0;
        const signed char* pRun = pDeltaData ? reinterpret_cast<const signed char*>(pDeltaData + 3u * apMorph->uiVertCount) : 0;
        CompactingStore::Accessor srcVertAccess;
        const short* pDelta = apMorph->vtxDelta.QData();
        __m128 vWeight = _mm_set1_ps(fScale);
        while (uiRuns)
        {
            int iLength = *pRun++;
            --uiRuns;
            if (iLength < 0)
                apVerts += (-iLength) * 4;
            else
            {
                uiRemaining -= iLength * 4;
                while (iLength--)
                    ApplyDeltaBlock(apVerts, pDelta, vWeight);
            }
        }
        for (unsigned int i = 0; i < (uiRemaining >> 2); ++i)
            ApplyDeltaBlock(apVerts, pDelta, vWeight);
        uiRemaining %= 4;
        for (unsigned int i = 0; i < uiRemaining; ++i)
        {
            apVerts->x += (*pDelta++) * fScale;
            apVerts->y += (*pDelta++) * fScale;
            apVerts->z += (*pDelta++) * fScale;
            ++apVerts;
        }
    }
}
}   // namespace f4m_140682a90
