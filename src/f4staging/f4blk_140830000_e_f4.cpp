// src/f4staging/f4blk_140830000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14083ef60
namespace f4m_14083ef60 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10f40(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    BSTArray() {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&base);
    }
    void reserve(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        FUN_141b10f40(&base, allocator, storage.capacity, count, sizeof(T));
    }
    void push_back(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned i = base.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (i != ~0u) new (static_cast<T*>(storage.data) + i) T(value);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;
struct __declspec(align(16)) NiPoint4 { float x, y, z, w; };
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 rows[3];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(&rows[0].x, _mm_load_ps(&rhs.rows[0].x));
        _mm_store_ps(&rows[1].x, _mm_load_ps(&rhs.rows[1].x));
        _mm_store_ps(&rows[2].x, _mm_load_ps(&rhs.rows[2].x));
    }
};
extern const NiMatrix3 DAT_143848810;
class TESObjectREFR;
class NiAVObject;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};
namespace BSSpring {
    template<class T> class SpringState {
    public:
        T Position, Velocity;
        float fSpringConstant;
        SpringState(const T& zero) : Position(zero), Velocity(zero), fSpringConstant(1.0f) {}
    };
}
class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
        StateOutput() : Rotation(DAT_143848810), Translation(DAT_145c08da0), fFOV(0) {}
    };
    template<class T> class ModFuncSpringData {
    public:
        BSSpring::SpringState<T> SpringState;
        float fTimeDelta;
        ModFuncSpringData(const T& zero) : SpringState(zero), fTimeDelta(0) {}
    };
    struct ModFuncLookAtRefr {
        struct Data {
            const NiPointer<TESObjectREFR>& spTarget;
            BSSpring::SpringState<NiPoint3>& rPositionSpring;
            BSSpring::SpringState<float>& rMaxExtentSpring;
            float fTimeDelta;
            Data(const NiPointer<TESObjectREFR>& target, BSSpring::SpringState<NiPoint3>& position, BSSpring::SpringState<float>& extent)
                : spTarget(target), rPositionSpring(position), rMaxExtentSpring(extent), fTimeDelta(0) {}
        };
    };
    struct ModFuncStateCopy;
    struct ModFuncLookAtObject;
    struct ModFuncEulerAngleSpring;
    struct ModFuncFOVSpring;
    class ModifierBase {
    public:
        virtual ~ModifierBase();
    };
    template<class Func, class Data> class Modifier : public ModifierBase {
        Data& rData;
    public:
        Modifier(Data& data) : rData(data) {}
    };
    class BaseState {
    public:
        virtual ~BaseState();
        BSTArray<ModifierBase*> Mods;
    };
    class LookAtCameraState : public BaseState {
    public:
        NiPointer<TESObjectREFR> spLookAtTarget;
        NiPointer<NiAVObject> spLookAtPart;
        ModFuncSpringData<NiPoint3> RotationSpringData;
        ModFuncSpringData<float> FOVSpringData;
        ModFuncLookAtRefr::Data LookAtRefrData;
        StateOutput SavedOutput;
        BSSpring::SpringState<NiPoint3> TargetPositionSpring;
        BSSpring::SpringState<float> TargetMaxExtentSpring;
        Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
        Modifier<ModFuncLookAtRefr, ModFuncLookAtRefr::Data> LookAtRefrMod;
        Modifier<ModFuncLookAtObject, NiPointer<NiAVObject> > LookAtObjMod;
        Modifier<ModFuncEulerAngleSpring, ModFuncSpringData<NiPoint3> > RotationSpringMod;
        Modifier<ModFuncFOVSpring, ModFuncSpringData<float> > FOVSpringMod;
        LookAtCameraState();
    };
};

// src: PC_PDB_2019 0x14083ef60
VATSCamera::LookAtCameraState::LookAtCameraState()
    : RotationSpringData(DAT_145c08da0), FOVSpringData(0),
      LookAtRefrData(spLookAtTarget, TargetPositionSpring, TargetMaxExtentSpring),
      TargetPositionSpring(DAT_145c08da0), TargetMaxExtentSpring(0),
      CopyStateMod(SavedOutput), LookAtRefrMod(LookAtRefrData), LookAtObjMod(spLookAtPart),
      RotationSpringMod(RotationSpringData), FOVSpringMod(FOVSpringData) {
    Mods.reserve(5);
    Mods.push_back(&CopyStateMod);
    Mods.push_back(&LookAtRefrMod);
    Mods.push_back(&LookAtObjMod);
    Mods.push_back(&RotationSpringMod);
    Mods.push_back(&FOVSpringMod);
}
}   // namespace f4m_14083ef60
