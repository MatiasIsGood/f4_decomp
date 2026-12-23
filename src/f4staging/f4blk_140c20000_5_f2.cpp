// src/f4staging/f4blk_140c20000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140c25940
namespace f4m_140c25940 {
// src: PC_PDB_2019 0x140c25940

extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
float fmodf(float value, float base);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void OnChanged() {}
    char reserved[0x10];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& key);
};

class TESObjectCELL {
public:
    float GetNorthRotation();
};

struct PlayerCamera {
    char reserved[0x194];
    float yaw;
};

struct MapDataSingleton {
    char reserved[0xb8];
    TESObjectCELL* cell;
};

extern PlayerCamera* DAT_1458ceb28;
extern const float DAT_143784ed0;
extern const float DAT_142c66a6c;
extern BSFixedString DAT_145a696f0;
extern MapDataSingleton* DAT_145aa4388;

class PipboyMapData {
    char reserved0[0x60];
    char criticalSection[0x28];
    char reserved1[0x170];
    PipboyObject* pLocalPlayerMarker;
    PipboyObject* pWorldPlayerMarker;

    void UpdatePlayerMarkerRotation();
};

void PipboyMapData::UpdatePlayerMarkerRotation()
{
    TESObjectCELL* cell = DAT_145aa4388->cell;
    if (!cell)
        return;

    float rotation = DAT_1458ceb28->yaw;
    rotation += cell->GetNorthRotation();
    rotation *= DAT_143784ed0;

    const float fullCircle = DAT_142c66a6c;
    if (rotation > fullCircle)
        rotation = fmodf(rotation, fullCircle);
    else if (!(rotation >= 0.0f))
        rotation = fmodf(rotation, fullCircle) + fullCircle;

    void* lock = &criticalSection;
    EnterCriticalSection(lock);

    PipboyPrimitiveValue<float>* localMarker =
        pLocalPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(DAT_145a696f0);
    if (rotation != localMarker->value) {
        localMarker->value = rotation;
        localMarker->OnChanged();
    }

    PipboyPrimitiveValue<float>* worldMarker =
        pWorldPlayerMarker->GetMember<PipboyPrimitiveValue<float> >(DAT_145a696f0);
    if (rotation != worldMarker->value) {
        worldMarker->value = rotation;
        worldMarker->OnChanged();
    }

    if (lock)
        LeaveCriticalSection(lock);
}
}   // namespace f4m_140c25940
