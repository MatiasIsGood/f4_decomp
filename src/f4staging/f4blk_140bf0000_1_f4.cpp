// src/f4staging/f4blk_140bf0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x140bf1b20
namespace f4m_140bf1b20 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Arr_140bf1b20 {
    void* data;
    uint64_t cap;
    uint32_t size;
    uint32_t unk14;
};

struct Sub1E0_140bf1b20 {
    virtual void v00();
    virtual void v08(Arr_140bf1b20* a1, Arr_140bf1b20* a2);
};

struct Sub438_140bf1b20 {
    uint8_t unk00[0x1e0];
    Sub1E0_140bf1b20* ptr1e0;
};

struct Obj_140bf1b20 {
    uint8_t unk00[0x178];
    Arr_140bf1b20 arr178;
    Arr_140bf1b20 arr190;
    BSReadWriteLock lock1a8;
    uint8_t unk1b0[0x288];
    Sub438_140bf1b20* ptr438;
};

extern "C" {
void FUN_141b11720(Arr_140bf1b20* arr);
void FUN_140b32870(Obj_140bf1b20* self);
}

void FUN_140bf1b20(Obj_140bf1b20* self) {
    if (self->ptr438) {
        AutoWriteLock guard(&self->lock1a8);
        if (self->arr178.data) {
            FUN_141b11720(&self->arr178);
            self->arr178.size = 0;
        }
        if (self->arr190.data) {
            FUN_141b11720(&self->arr190);
            self->arr190.size = 0;
        }
        self->ptr438->ptr1e0->v08(&self->arr178, &self->arr190);
    }
    FUN_140b32870(self);
}
}   // namespace f4m_140bf1b20

// @f4 0x140bf1ee0
namespace f4m_140bf1ee0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
        bool SetMember(void* data, const char* name, const Value& val, bool isDisplayObj);
    };

    Value(uint32_t val) : pObjectInterface(0), Type(VT_UInt) {
        mValue.UIValue = val;
    }

    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (Type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}
}

class BSFixedString {
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};

class Actor;

class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString& name, float value);
};

class WorkshopMenuGeometry : public IAnimationGraphManagerHolder {
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace Workshop {

struct ContextData {
    ContextData(const Actor& actor);
    uint8_t contextFields[0x30];
};

bool CanNavigate();
bool QNewItemMode();
void ToggleEditMode(const ContextData& context);
bool HasActiveEditItem();
void CancelActiveEdit(const ContextData& context);

}

namespace UIUtils {
void PlayMenuSound(const char* soundName);
}

struct EaseOutInterpolator {};
struct GetCurrentPositionFunctor {};

template <class T, class Interp, class Functor>
struct BSTInterpolator {
    uint32_t interpolationState;
    T start;
    T end;
    float duration;
    float startTime;
    bool finished;

    void Start(T a_start, T a_end, float a_duration, float a_offset);
    void StartImmediate(T a_start, T a_end);
};

extern uint16_t DAT_1458df5dc;
extern uint64_t DAT_145b5b6d8;
extern const char* DAT_143783520[4];
extern Actor* DAT_145aa4388;
extern uint32_t DAT_1438cce04;
extern uint8_t DAT_1458df5e4;
extern uint32_t DAT_1458df96c;
extern SettingT<INISettingCollection> fWorkshopAnimTime;

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::Start(T a_start, T a_end, float a_duration, float a_offset) {
    start = a_start;
    end = a_end;
    const float currentTime = static_cast<float>(DAT_145b5b6d8);
    duration = a_duration;
    finished = false;
    // STEERING (not queueable): the natural "currentTime - a_duration * a_offset" keeps 0.0f in xmm7 for the whole
    // function (55 rows); this intrinsic form only stops that constant sharing.
    startTime = currentTime - _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a_duration), _mm_set_ss(a_offset)));
}

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::StartImmediate(T a_start, T a_end) {
    start = a_start;
    end = a_end;
    startTime = static_cast<float>(DAT_145b5b6d8);
    duration = 0.0f;
    finished = false;
}

class WorkshopMenu {
protected:
    void LoadDisplay3D(bool reload, bool preserveSelection);
    void UpdateRequirements(bool force);

public:
    void UpdateDisplayName();
    void DPadDown();  // src: PC_PDB_2019 0x140bf1ee0

    uint8_t menuBase[0x20];
    Scaleform::GFx::Value menuObj;
    uint8_t menuData[0x308 - 0x38];
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;
    uint8_t pad388[0x42E - 0x388];
    bool bInEditMode;
};

void WorkshopMenu::DPadDown() {
    if (!Workshop::CanNavigate()) {
        return;
    }

    if (DAT_1458df5dc != 0) {
        DAT_1458df5dc--;
        UpDownGlassAnimationInterpolator.Start(1.0f, 0.0f, fWorkshopAnimTime.uValue.f, 0.0f);
        menuObj.SetMember("filter", Scaleform::GFx::Value(1u));
    }

    for (unsigned int i = 0; i < 4; ++i) {
        LeftRightGlassAnimationInterpolator[i].StartImmediate(1.0f, 0.0f);
        spDisplayGeometry->SetGraphVariable(BSFixedString(DAT_143783520[i]), 0.0f);
    }

    {
        Workshop::ContextData context(*DAT_145aa4388);
        if (Workshop::QNewItemMode()) {
            Workshop::ToggleEditMode(context);
        } else if (Workshop::HasActiveEditItem()) {
            Workshop::CancelActiveEdit(context);
        }
    }

    bInEditMode = false;
    DAT_1458df5e4 = 0;
    DAT_1458df96c = DAT_1438cce04;

    LoadDisplay3D(true, false);
    UpdateRequirements(false);
    UpdateDisplayName();
    UIUtils::PlayMenuSound("UIWorkshopModeMenuVerticalBackward");
}
}   // namespace f4m_140bf1ee0
