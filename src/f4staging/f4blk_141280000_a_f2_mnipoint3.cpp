// src/f4staging/f4blk_141280000_a_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14128af80
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128af80 {
#define NIPOINT3_SPECIAL_MEMBERS

class IOManager;
class IOTask {
public:
    virtual ~IOTask();
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    long iRefCount;
};
class NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3&);
};
extern NiPoint3 DAT_145c08da0;
extern float DAT_143807bd0;
inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) {
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) {
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}

class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z), m_iRadiusAsInt(0) {}
};
class NiAVObject;
struct ObjectMethods {
    void* earlierMethods[45];
    void (*SetAppCulled)(NiAVObject*, bool);
};
class NiAVObject {
public:
    const ObjectMethods* methods;
    char sceneState[40];
    struct LocalTransform {
        NiMatrix3 m_Rotate;
        NiPoint3 m_Translate;
        float m_fScale;
    } m_kLocal;
};
struct LoadedInventoryModel {
    void* pItemBase;
    void* pModelObj;
    NiAVObject* spModel;
    char modelAndInterpolation[136];
};
struct RotationPositionInfo {
    NiPoint3 Position;
    NiQuaternion Rotation;
    RotationPositionInfo() {}
    RotationPositionInfo(const RotationPositionInfo& rhs)
        : Position(rhs.Position.x, rhs.Position.y, rhs.Position.z) {
        Rotation.m_fW = rhs.Rotation.m_fW;
        Rotation.m_fX = rhs.Rotation.m_fX;
        Rotation.m_fY = rhs.Rotation.m_fY;
        Rotation.m_fZ = rhs.Rotation.m_fZ;
    }
};
class ProcessLists {
public:
    void KillInterfaceTempEffects();
};
extern ProcessLists* DAT_1458cee98;
extern IOManager* DAT_145fff088;
extern bool FUN_141ca35a0(IOManager*, IOTask*, void*);
namespace nsInventory3DManager { void CalcWorldBound(NiAVObject*, NiBound&); }

class Inventory3DManager {
public:
    void UnloadInventoryItem();
protected:
    void StartItemInterpolation(LoadedInventoryModel&, RotationPositionInfo, RotationPositionInfo);
    char inputEventUser[16];
    bool bUseBoundForScale : 1, bStartedZoomThisFrame : 1, bUseStoredModelPosition : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    char beforeLoadedModels[12];
    struct ModelArray : BSTArrayHeapAllocator, BSTArrayBase {
        LoadedInventoryModel* last() const {
            if (!size) return 0;
            return static_cast<LoadedInventoryModel*>(data) + (size - 1);
        }
    } LoadedModelsA;
    char viewState[96];
    IOTask* spLoadTask;
};

// src: PC_PDB_2019 0x14128af80
void Inventory3DManager::UnloadInventoryItem()
{
    if (spLoadTask) {
        FUN_141ca35a0(DAT_145fff088, spLoadTask, 0);
        IOTask* task = spLoadTask;
        if (task) {
            spLoadTask = 0;
            long count = _InterlockedDecrement(&task->iRefCount);
            if (count == 0)
                delete task;
        }
    } else if (LoadedModelsA.size) {
        LoadedInventoryModel& model = *LoadedModelsA.last();
        NiPoint3 offset(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
        if (bUseBoundForScale) {
            NiBound bound;
            nsInventory3DManager::CalcWorldBound(model.spModel, bound);
            offset.x = bound.m_kCenter.x - model.spModel->m_kLocal.m_Translate.x;
            offset.y = bound.m_kCenter.y - model.spModel->m_kLocal.m_Translate.y;
            offset.z = bound.m_kCenter.z - model.spModel->m_kLocal.m_Translate.z;
        }
        RotationPositionInfo start, finish;
        NiPoint3 delta(0.0f, -DAT_143807bd0, -DAT_143807bd0);
        finish.Position = start.Position = delta + ModelPosition - offset;
        finish.Rotation.FromRotation(model.spModel->m_kLocal.m_Rotate);
        start.Rotation = finish.Rotation;
        StartItemInterpolation(model, start, finish);
        model.spModel->methods->SetAppCulled(model.spModel, true);
        bUseStoredModelPosition = false;
    }
    DAT_1458cee98->KillInterfaceTempEffects();
}
}   // namespace f4m_14128af80
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
