// src/f4staging/f4blk_1403a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403a1fe0
namespace f4m_1403a1fe0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class IOTask {
public:
    virtual ~IOTask();

    uint8_t pad08[0x28];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void DecRefCount() {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis();
    }
    void DeleteThis() { delete this; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long iRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apRhs) {
        T* pOld = pObject;
        if (pOld != apRhs) {
            pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void SetAppCulled(bool abCulled);
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(uint16_t ausIndex) const { return ausIndex < usSize ? ppChildren[ausIndex] : 0; }

    uint8_t pad10[0x118];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class BSGeometry;

class BSShaderProperty : public NiRefObject {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void SetupGeometry(BSGeometry* apGeometry);

    BSGeometry* pOwner;
};

class NiProperty : public NiRefObject {
};

namespace BSGraphics {
    class TriShape;

    class Renderer {
    public:
        void DecRef(TriShape* apShape);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;

class BSGeometry {
public:
    void FUN_141bb15e0(BSGraphics::TriShape* apShape);

    void SetShaderProperty(BSShaderProperty* apProperty) {
        spShaderProperty = apProperty;
        if (spShaderProperty && spShaderProperty->pOwner != this)
            spShaderProperty->SetupGeometry(this);
    }

    uint8_t pad00[0x100];
    NiPointer<BSShaderProperty> spShaderProperty;
    uint8_t pad108[0x30];
    NiPointer<NiProperty> spAlphaProperty;
    uint8_t pad140[0x8];
    BSGraphics::TriShape* pRendererData;
};

class BSMultiBoundNode;

class BGSTerrainBlock {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Detach(BSMultiBoundNode* apNode);
};

class BSMultiBoundNode : public NiRefObject {
public:
    uint8_t pad10[0x18];
    BGSTerrainBlock* pBlock;
};

class NiObject;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0xc];
    uint32_t formID;
    uint32_t unk18;
    uint32_t unk1c;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

struct OBJ_LAND {
    uint32_t uiFlags;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
    void RemoveVisibilityCallBackForID(uint32_t auiID);
    void RemoveVisibilityCallBackForObj(NiAVObject* apObject);
}

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiAVObject* pMesh[4];
        uint8_t pad20[0x6370];
        BSGeometry* pGeometry[4];
        NiPointer<BSMultiBoundNode> spMultiBound;
    };

    void Detach3D();
    bool GetParentCellFlag() const { return (Data.uiFlags >> 10) & 1; }

    OBJ_LAND Data;
    uint32_t pad2c;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

// src: PC_PDB_2019 0x1403a1fe0
void TESObjectLAND::Detach3D()
{
    MemoryContextScope context(0x69);
    spQueuedTextures = 0;
    if (pLoadedData) {
        uint32_t uiID = GetParentCellFlag() ? pParentCell->formID : formID;
        BSPreCulledObjects::UpdateIDto3DMap(uiID, 0);
        BSPreCulledObjects::RemoveVisibilityCallBackForID(uiID);
        if (pLoadedData->pMesh[0]) {
            NiNode* p3D = pParentCell->Get3D();
            NiAVObject* pObject = p3D ? p3D->GetAt(2) : 0;
            DAT_1458d0aa8->UnregisterDynamicObject(pObject);
            BSPreCulledObjects::RemoveVisibilityCallBackForObj(pObject);
        }
        for (int i = 0; i < 4; ++i) {
            if (pLoadedData->pMesh[i])
                pLoadedData->pMesh[i]->SetAppCulled(false);
            pLoadedData->pMesh[i] = 0;
            if (pLoadedData->pGeometry[i] && pLoadedData->pGeometry[i]->pRendererData) {
                pLoadedData->pGeometry[i]->spAlphaProperty = 0;
                DAT_1461e0900.DecRef(pLoadedData->pGeometry[i]->pRendererData);
                pLoadedData->pGeometry[i]->FUN_141bb15e0(0);
                if (pLoadedData->pGeometry[i]->spShaderProperty) {
                    pLoadedData->pGeometry[i]->spShaderProperty->SetupGeometry(0);
                    pLoadedData->pGeometry[i]->SetShaderProperty(0);
                }
            }
        }
        if (pLoadedData->spMultiBound) {
            if (pLoadedData->spMultiBound->pBlock)
                pLoadedData->spMultiBound->pBlock->Detach(pLoadedData->spMultiBound);
            pLoadedData->spMultiBound = 0;
        }
    }
}
}   // namespace f4m_1403a1fe0
