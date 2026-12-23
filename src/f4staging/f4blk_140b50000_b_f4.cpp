// src/f4staging/f4blk_140b50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b5b880
namespace f4m_140b5b880 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

namespace CreationClub {
// A request to the mod service that runs in the background.  src: RTTI
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}

    uint8_t pad08[0x18];  // src: reasoned (the value starts at +0x20)
};

// A request that keeps a Scaleform value for its answer.  src: RTTI
class SavedGFxValueRequest : public AsyncModRequest {
public:
    virtual ~SavedGFxValueRequest();

    Scaleform::GFx::Value value;  // src: reasoned (+0x20)
};

// src: modding community (Buffout 4 PDB)
SavedGFxValueRequest::~SavedGFxValueRequest()
{
}
}
}   // namespace f4m_140b5b880
