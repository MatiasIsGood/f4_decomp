// src/f4staging/f4blk_140830000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14083f6f0
namespace f4m_14083f6f0 {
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
class Actor;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};
class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
        StateOutput() : Rotation(DAT_143848810), Translation(DAT_145c08da0), fFOV(0) {}
    };
    struct ModFuncStateCopy;
    struct ModFuncLookAtEuler;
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
    class ActorLookCameraState : public BaseState {
    public:
        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
        Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
        Modifier<ModFuncLookAtEuler, NiPoint3> LookEulerMod;
        ActorLookCameraState();
    };
};

// src: PC_PDB_2019 0x14083f6f0
VATSCamera::ActorLookCameraState::ActorLookCameraState()
    : ActorEuler(DAT_145c08da0), CopyStateMod(SavedOutput), LookEulerMod(ActorEuler) {
    Mods.reserve(2);
    Mods.push_back(&CopyStateMod);
    Mods.push_back(&LookEulerMod);
}
}   // namespace f4m_14083f6f0
