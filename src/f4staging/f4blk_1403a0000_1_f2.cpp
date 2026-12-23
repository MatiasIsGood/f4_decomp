// src/f4staging/f4blk_1403a0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x1403a18f0
namespace f4m_1403a18f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3& operator=(const NiPoint3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

extern void* DAT_145aa4288;
extern void* DAT_1458d0aa8;
extern uint32_t DAT_145b02960;
extern NiPoint3 DAT_145c08da0;
extern void DAT_1403a9200();

struct TESObjectLAND;
struct TESObjectCELL;
struct NiAVObject;
struct hknpBSMaterialProperties;

struct HeightBounds {
    float minZ;
    float maxZ;
};

struct NiUpdateData {
    float time;
    uint32_t pad04;
    void* camera;
    uint32_t flags10;
    uint32_t flags14;
    uint32_t flags18;

    NiUpdateData() : time(0.0f), camera(0), flags10(0), flags14(0), flags18(0) {}
};

struct LandCallback {
    void (*callback)();
    TESObjectCELL* cell;
};

extern bool FUN_1400f73a0(void* manager, TESObjectCELL* cell, bool flag);
extern void* FUN_140109d10(TESObjectCELL* cell, uint32_t index);
extern bool FUN_140153cc0(TESObjectLAND* land);
extern void* FUN_14039d7b0(TESObjectLAND* land, uint8_t quad, uint16_t vert);
extern void FUN_1403a22c0(TESObjectLAND* land);
extern void FUN_1403a3ab0(TESObjectLAND* land, HeightBounds* outBounds, uint32_t quad);
extern void FUN_1403a6a60(TESObjectLAND* land, void* unk, uint16_t* materialIds, hknpBSMaterialProperties* props, uint32_t count, bool flag);
extern void FUN_1403a6d40(TESObjectLAND* land, uint8_t quad);
extern uint32_t FUN_1403ab690(void* textureSet);
extern int32_t FUN_1403b1040(TESObjectCELL* cell);
extern int32_t FUN_1403b1060(TESObjectCELL* cell);
extern NiAVObject* FUN_1403b30f0(TESObjectCELL* cell);
extern void FUN_141ba3be0(NiAVObject* object, NiUpdateData* updateData);
extern uint16_t FUN_141d8c200(hknpBSMaterialProperties* props, uint32_t materialId);
extern void FUN_1427af460(void* manager, void* obj);
extern void FUN_142809160(uint32_t formId, NiAVObject* node);
extern void FUN_142809310(uint32_t formId, const LandCallback* cb);
extern void FUN_142809720(void* obj, const LandCallback* cb);

struct AllocContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

struct hkMemoryAllocator {
    virtual void VFunc00() = 0;
    virtual void* BlockAlloc(int32_t numBytes) = 0;
};

struct hkMemoryRouter {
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
    hkMemoryAllocator* heap;
};

struct hkReferencedObject {
    virtual void VFunc00() {}
    virtual void VFunc08() {}
    virtual void VFunc10() {}
    virtual void DeleteThisAndDeallocate() {}

    union {
        struct {
            uint16_t referenceCount;
            uint16_t memSizeAndFlags;
        };
        long refCountAndFlags;
    };

    hkReferencedObject() {
        referenceCount = 1;
        memSizeAndFlags = 0xffff;
    }

    void RemoveReference() {
        if (memSizeAndFlags != 0) {
            long oldVal;
            union {
                struct {
                    uint32_t refCount : 16;
                    uint32_t flags : 16;
                };
                long raw;
            } nextVal;
            do {
                oldVal = refCountAndFlags;
                nextVal.raw = oldVal;
                nextVal.refCount = nextVal.refCount - 1;
            } while (_InterlockedCompareExchange(&refCountAndFlags, nextVal.raw, oldVal) != oldVal);
            if (nextVal.refCount == 0) {
                DeleteThisAndDeallocate();
            }
        }
    }
};

struct hkArrayBase {
    void* data;
    uint32_t size;
    uint32_t capacityAndFlags;

    hkArrayBase() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct hknpBSMaterialProperties : hkReferencedObject {
    hkArrayBase materials;

    hknpBSMaterialProperties() {}
};

struct BSMultiBoundShape {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
    virtual void SetCenter(const NiPoint3& center) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPoint3 center;
    uint32_t pad2C;
    NiPoint3 halfExtents;
};

struct BSMultiBound {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* shape;
};

struct NiAVObject {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual NiAVObject* GetMultiBoundNode() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void SetAppCulled(bool culled) = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc208(bool flag, void* shape) = 0;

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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint8_t flags;
    uint8_t pad109;
    uint16_t pad10A;
    uint32_t pad10C;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** children;
    uint16_t maxChildren;
    uint16_t numChildren;
    uint32_t pad134;
    uint64_t unk138;
    BSMultiBound* multiBound;

    void Update() {
        NiUpdateData updateData;
        FUN_141ba3be0(this, &updateData);
    }
};

struct TESObjectCELL {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;

    NiAVObject* GetLandNode() {
        NiAVObject* cellNode = FUN_1403b30f0(this);
        if (cellNode && 2 < cellNode->numChildren) {
            return cellNode->children[2];
        }
        return 0;
    }
};

struct LoadedLandData {
    NiAVObject* quadNodes[4];          // +0x0000
    NiPoint3 vertexPositions[4][289];  // +0x0020 .. +0x364F
    uint8_t vertexNormals[4][289][3];  // +0x3650 .. +0x43DB
    uint8_t vertexColors[4][289][3];   // +0x43DC .. +0x5167
    float vertexHeights[4][289];       // +0x5168 .. +0x6377
    uint64_t unk6378;
    uint64_t unk6380;
    uint64_t unk6388;
    void* quadShapes[4];               // +0x6390
    void* defaultTextures[4];          // +0x63B0
    void* quadTextures[4][6];          // +0x63D0
    float quadMinMax[4][2];            // +0x6490
    uint64_t unk64B0;
    uint64_t unk64B8;
    uint64_t unk64C0;
    uint64_t unk64C8;
    uint64_t unk64D0;
    uint64_t unk64D8;
    uint64_t unk64E0;
    uint64_t unk64E8;
    uint64_t unk64F0;
    uint64_t unk64F8;
    uint64_t unk6500;
    uint64_t unk6508;
    uint64_t unk6510;
    uint64_t unk6518;
    uint64_t unk6520;
    uint64_t unk6528;
    uint64_t unk6530;
    uint64_t unk6538;
    uint64_t unk6540;
    uint64_t unk6548;
    uint64_t unk6550;
    uint64_t unk6558;
    int32_t coordX;                    // +0x6560
    int32_t coordY;                    // +0x6564
};

struct TESObjectLAND {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;             // +0x14
    uint64_t unk18;
    uint64_t unk20;
    uint32_t landFlags;          // +0x28
    uint32_t pad2C;
    TESObjectCELL* parentCell;   // +0x30
    uint64_t unk38;
    LoadedLandData* loadedData;  // +0x40

    bool IsFlag10() const {
        return ((landFlags >> 10) & 1) != 0;
    }

    int32_t GetCoordX() const {
        if (loadedData) {
            return loadedData->coordX;
        }
        return parentCell ? FUN_1403b1040(parentCell) : 0;
    }

    int32_t GetCoordY() const {
        if (loadedData) {
            return loadedData->coordY;
        }
        return parentCell ? FUN_1403b1060(parentCell) : 0;
    }

    void FUN_1403a18f0(bool createPhysics);
};

void TESObjectLAND::FUN_1403a18f0(bool createPhysics) {
    if (!loadedData) {
        return;
    }

    AllocContextScope allocScope;
    allocScope.Enter(0x69);

    if (!parentCell || !FUN_1403b30f0(parentCell)) {
        allocScope.Leave();
        return;
    }

    if (FUN_140153cc0(this) && !IsFlag10()) {
        if (FUN_1400f73a0(DAT_145aa4288, parentCell, true)) {
            void* obj = FUN_140109d10(parentCell, 2);
            FUN_1427af460(DAT_1458d0aa8, obj);
            LandCallback cb;
            cb.callback = &DAT_1403a9200;
            cb.cell = parentCell;
            FUN_142809720(obj, &cb);
        }
    } else {
        uint32_t targetId = IsFlag10() ? parentCell->formId : formId;
        NiAVObject* landNode = parentCell->GetLandNode();
        FUN_142809160(targetId, landNode);
        LandCallback cb;
        cb.callback = &DAT_1403a9200;
        cb.cell = parentCell;
        FUN_142809310(targetId, &cb);
    }

    hknpBSMaterialProperties* materialProperties = 0;
    if (createPhysics) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        void* mem = router->heap->BlockAlloc(sizeof(hknpBSMaterialProperties));
        materialProperties = mem ? new (mem) hknpBSMaterialProperties() : 0;
    }

    if (!loadedData->quadNodes[0]) {
        bool savedAppCulled[4];
        memset(savedAppCulled, 0, sizeof(savedAppCulled));
        HeightBounds totalBounds = { FLT_MAX, -FLT_MAX };
        void* quadShapes[4];
        uint16_t materialIds[4][289];

        for (uint8_t quad = 0; quad < 4; ++quad) {
            NiAVObject* landNode = parentCell->GetLandNode();
            loadedData->quadNodes[quad] = landNode ? landNode->children[quad] : 0;
            if (loadedData->quadNodes[quad]) {
                savedAppCulled[quad] = (loadedData->quadNodes[quad]->flags & 1) != 0;
                loadedData->quadNodes[quad]->SetAppCulled(true);
                FUN_1403a6d40(this, quad);
                quadShapes[quad] = loadedData->quadShapes[quad];
                loadedData->quadNodes[quad]->VFunc208(false, quadShapes[quad]);

                if (createPhysics) {
                    for (uint16_t vert = 0; vert < 289; ++vert) {
                        void* texSet = FUN_14039d7b0(this, quad, vert);
                        uint32_t matId = 0;
                        if (texSet) {
                            matId = FUN_1403ab690(texSet);
                        }
                        materialIds[quad][vert] = FUN_141d8c200(materialProperties, matId);
                    }
                }

                BSMultiBoundShape* quadShape = loadedData->quadNodes[quad]->multiBound->shape;
                HeightBounds quadBounds;
                FUN_1403a3ab0(this, &quadBounds, quad);
                quadShape->halfExtents.x = 1024.0f;
                float maxZ = quadBounds.maxZ;
                float minZ = quadBounds.minZ;
                NiPoint3& quadHalfExtents = quadShape->halfExtents;
                quadHalfExtents = NiPoint3(quadHalfExtents.x, 1024.0f, (maxZ - minZ) * 0.5f);

                NiPoint3 center = DAT_145c08da0;
                float baseX = static_cast<float>(GetCoordX() * 4096) + 1024.0f;
                center.x = baseX + static_cast<float>((static_cast<int32_t>(quad) % 2) * 2048);
                float baseY = static_cast<float>(GetCoordY() * 4096) + 1024.0f;
                center.y = baseY + static_cast<float>((quad >> 1) * 2048);
                center.z = (maxZ + minZ) * 0.5f;
                quadShape->SetCenter(center);

                if (totalBounds.minZ > minZ) {
                    totalBounds.minZ = minZ;
                }
                if (totalBounds.maxZ < maxZ) {
                    totalBounds.maxZ = maxZ;
                }
            }
        }

        NiAVObject* cellNode = FUN_1403b30f0(parentCell);
        NiAVObject* boundNode = cellNode->GetMultiBoundNode();
        if (boundNode) {
            BSMultiBoundShape* shape = boundNode->multiBound->shape;
            HeightBounds cellBounds = totalBounds;
            float maxZ = cellBounds.maxZ + 4096.0f;
            NiPoint3& cellHalfExtents = shape->halfExtents;
            cellHalfExtents = NiPoint3(cellHalfExtents.x, shape->halfExtents.y, (maxZ - cellBounds.minZ) * 0.5f);
            NiPoint3 center;
            center.x = shape->center.x;
            center.y = shape->center.y;
            center.z = (cellBounds.minZ + maxZ) * 0.5f;
            shape->SetCenter(center);
        }

        if (createPhysics) {
            FUN_1403a6a60(this, 0, &materialIds[0][0], materialProperties, 0x484, false);
        }

        landFlags |= 8;

        for (uint32_t quad = 0; quad < 4; ++quad) {
            if (loadedData->quadNodes[quad] != 0) {
                NiAVObject* const& quadNode = loadedData->quadNodes[quad];
                quadNode->SetAppCulled(savedAppCulled[quad]);
                NiUpdateData updateData;
                FUN_141ba3be0(loadedData->quadNodes[quad], &updateData);
            }
        }
    }

    FUN_1403a22c0(this);

    if (createPhysics) {
        materialProperties->RemoveReference();
    }

    allocScope.Leave();
}
}   // namespace f4m_1403a18f0
