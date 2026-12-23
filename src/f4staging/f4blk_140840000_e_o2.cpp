// src/f4staging/f4blk_140840000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14084e230
namespace f4m_14084e230 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(class NiPoint3A* apData, uint32_t auiSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

class TESObjectREFR;

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// A countdown in game time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// src: PC_PDB_2019 (CombatNonSupportContactEvent)
class CombatNonSupportContactEvent;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// Flips a dynamic object out of the way.  src: PC_PDB_2019 CombatBehaviorFlipDynamicObject
class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent> {
public:
    // src: PC_PDB_2019 CombatBehaviorFlipDynamicObject::FLIP_STATE
    enum FLIP_STATE {
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    AITimer fFlipTimer;
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Reads the path, the aim controller, the object, the phase and the flip point from a save game.
// src: PC_PDB_2019 0x14084e230
void CombatBehaviorFlipDynamicObject::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hRefToFlip);
    AllowRecheckPath.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase));
    if (apLoadGameBuffer->GetVersion() >= 6) {
        apLoadGameBuffer->LoadData(&FlipPoint, sizeof(FlipPoint));
    }
}
}   // namespace f4m_14084e230

// @f4 0x14084e350
namespace f4m_14084e350 {
struct Shape
{
    uint16_t size;
    uint8_t type;
    uint8_t flags;
};

struct ShapeQuery
{
    const Shape* otherShape;
};

typedef uint8_t (*ShapePairTest)(const Shape* shape, const Shape* other);

extern ShapePairTest** DAT_145a5cf50;

uint32_t FUN_14084e350(const ShapeQuery* query, const Shape* shape)
{
    if ((shape->flags & 0x80) == 0)
    {
        const Shape* other = query->otherShape;
        uint8_t type = shape->type;
        uint8_t result = DAT_145a5cf50[type][other->type](shape, other);
        if (result == (shape->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14084e350

// @f4 0x14084e3c0
namespace f4m_14084e3c0 {
struct TypeContainer {
    void* object;
};

struct TypeData {
    uint8_t field_00;
    uint8_t field_01;
    uint8_t subtype_id;
    uint8_t flags;
};


typedef bool (*TypeCompareFn)(TypeData* data1, TypeData* data2);

extern TypeCompareFn** DAT_145a5cf50;

int FUN_14084e3c0(TypeContainer* container, TypeData* type_data) {
    if ((type_data->flags & 0x80) == 0) {
        TypeData* container_data = (TypeData*)container->object;
        bool result = DAT_145a5cf50[type_data->subtype_id][container_data->subtype_id](type_data, container_data);
        bool flag_check = (type_data->flags & 1) != 0;
        if (result == flag_check) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_14084e3c0

// @f4 0x14084e430
namespace f4m_14084e430 {
typedef bool (*FUN_14084e430_Test)(unsigned char* item, unsigned char* other);

extern FUN_14084e430_Test** DAT_145a5cf50;

int FUN_14084e430(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14084e430
