// src/f4staging/f4blk_1413a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1413a0050
namespace f4m_1413a0050 {
struct ScriptArguments;

struct ScriptValue
{
    uintptr_t type;
    int32_t integer;
};

struct StackFrame
{
    ScriptArguments* arguments;
    uint8_t frameState[0x30];
    uint32_t argumentCount;
};

const ScriptValue* FUN_142704060(ScriptArguments* arguments, const StackFrame* frame,
                                 uint32_t index, uint32_t pageHint);
uint32_t FUN_1404de1a0(const ScriptValue* value);

int32_t FUN_1413a0050(const StackFrame* frame, uint32_t index, uint32_t pageHint)
{
    if (index < frame->argumentCount)
    {
        const ScriptValue* value = FUN_142704060(frame->arguments, frame, index, pageHint);
        return FUN_1404de1a0(value) == 3 ? value->integer : 0;
    }
    return 0;
}
}   // namespace f4m_1413a0050

// @f4 0x1413a0100
namespace f4m_1413a0100 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f290(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0100(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f290(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0100

// @f4 0x1413a0140
namespace f4m_1413a0140 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f350(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0140(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f350(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0140

// @f4 0x1413a0180
namespace f4m_1413a0180 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f410(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0180(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f410(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0180

// @f4 0x1413a01c0
namespace f4m_1413a01c0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f4d0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a01c0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f4d0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a01c0

// @f4 0x1413a0200
namespace f4m_1413a0200 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f590(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0200(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f590(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0200

// @f4 0x1413a0240
namespace f4m_1413a0240 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f650(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0240(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f650(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0240

// @f4 0x1413a0280
namespace f4m_1413a0280 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f710(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0280(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f710(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0280

// @f4 0x1413a02c0
namespace f4m_1413a02c0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f7d0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a02c0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f7d0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a02c0

// @f4 0x1413a0300
namespace f4m_1413a0300 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f890(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0300(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f890(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0300

// @f4 0x1413a0340
namespace f4m_1413a0340 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139f950(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0340(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139f950(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0340

// @f4 0x1413a0380
namespace f4m_1413a0380 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fa10(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0380(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fa10(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0380

// @f4 0x1413a03c0
namespace f4m_1413a03c0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fad0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a03c0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fad0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a03c0

// @f4 0x1413a0400
namespace f4m_1413a0400 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fb90(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0400(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fb90(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0400

// @f4 0x1413a0440
namespace f4m_1413a0440 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fc50(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0440(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fc50(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0440

// @f4 0x1413a0480
namespace f4m_1413a0480 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fd10(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0480(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fd10(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0480

// @f4 0x1413a04c0
namespace f4m_1413a04c0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fdd0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a04c0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fdd0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a04c0

// @f4 0x1413a0500
namespace f4m_1413a0500 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14139fe90(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413a0500(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14139fe90(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413a0500

// @f4 0x1413a0540
namespace f4m_1413a0540 {
struct StackFrames;

struct ScriptFrame
{
    StackFrames* frames;
    std::aligned_storage<0x30, 8>::type frameState;
    uint32_t variableCount;
};

enum ScriptValueType
{
    ScriptBoolean = 5
};

struct ScriptValue
{
    uint64_t type;
    uint64_t data;
};

ScriptValue* FUN_142704060(StackFrames* stack, ScriptFrame* frame, uint32_t index, uint32_t pageHint);
ScriptValueType FUN_1404de1a0(const ScriptValue* value);

bool FUN_1413a0540(ScriptFrame* frame, uint32_t index, uint32_t pageHint)
{
    if (index < frame->variableCount)
    {
        ScriptValue* value = FUN_142704060(frame->frames, frame, index, pageHint);
        if (FUN_1404de1a0(value) == ScriptBoolean)
            return value->data ? true : false;
        return false;
    }
    return false;
}
}   // namespace f4m_1413a0540

// @f4 0x1413a05a0
namespace f4m_1413a05a0 {
namespace GameScript {
namespace {
class AttachAshPileFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kAttachAshPileFunctorTypeID = 13;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<AttachAshPileFunctor, kAttachAshPileFunctorTypeID>*)
{
    return kAttachAshPileFunctorTypeID;
}
}
}   // namespace f4m_1413a05a0

// @f4 0x1413a05b0
namespace f4m_1413a05b0 {
namespace GameScript {
namespace {
class MoveToPackLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToPackLocFunctorTypeID = 10;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToPackLocFunctor, kMoveToPackLocFunctorTypeID>*)
{
    return kMoveToPackLocFunctorTypeID;
}
}
}   // namespace f4m_1413a05b0

// @f4 0x1413a05c0
namespace f4m_1413a05c0 {
namespace GameScript {
namespace {
class ResurrectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kResurrectFunctorTypeID = 20;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ResurrectFunctor, kResurrectFunctorTypeID>*)
{
    return kResurrectFunctorTypeID;
}
}
}   // namespace f4m_1413a05c0

// @f4 0x1413a05d0
namespace f4m_1413a05d0 {
namespace GameScript {
namespace {
class AttachAshPileFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const AttachAshPileFunctor*)
{
    return 13;
}
}
}   // namespace f4m_1413a05d0

// @f4 0x1413a05e0
namespace f4m_1413a05e0 {
namespace GameScript {
namespace {
class MoveToPackLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToPackLocFunctor*)
{
    return 10;
}
}
}   // namespace f4m_1413a05e0

// @f4 0x1413a05f0
namespace f4m_1413a05f0 {
namespace GameScript {
namespace {
class ResurrectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ResurrectFunctor*)
{
    return 20;
}
}
}   // namespace f4m_1413a05f0

// @f4 0x1413a0600
namespace f4m_1413a0600 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0600
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0600(const NativeFunctionState0600* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0600

// @f4 0x1413a0610
namespace f4m_1413a0610 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0610
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0610(const NativeFunctionState0610* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0610

// @f4 0x1413a0620
namespace f4m_1413a0620 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0620
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0620(const NativeFunctionState0620* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0620

// @f4 0x1413a0630
namespace f4m_1413a0630 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0630
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0630(const NativeFunctionState0630* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0630

// @f4 0x1413a0640
namespace f4m_1413a0640 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0640
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0640(const NativeFunctionState0640* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0640

// @f4 0x1413a0650
namespace f4m_1413a0650 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0650
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0650(const NativeFunctionState0650* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0650

// @f4 0x1413a0660
namespace f4m_1413a0660 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0660
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0660(const NativeFunctionState0660* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0660

// @f4 0x1413a0670
namespace f4m_1413a0670 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0670
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0670(const NativeFunctionState0670* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0670

// @f4 0x1413a0680
namespace f4m_1413a0680 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0680
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0680(const NativeFunctionState0680* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0680

// @f4 0x1413a0690
namespace f4m_1413a0690 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0690
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a0690(const NativeFunctionState0690* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a0690

// @f4 0x1413a06a0
namespace f4m_1413a06a0 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState06A0
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a06a0(const NativeFunctionState06A0* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a06a0

// @f4 0x1413a06b0
namespace f4m_1413a06b0 {
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState06B0
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* unk10;                     // 0x10
    void* unk18;                     // 0x18
    void* unk20;                     // 0x20
    void* unk28;                     // 0x28
    void* unk30;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* unk48;                     // 0x48
    void* boundObject;               // 0x50
};

// Reports whether the call has a bound object.
bool FUN_1413a06b0(const NativeFunctionState06B0* function)
{
    return function->boundObject != 0;
}
}   // namespace f4m_1413a06b0

// @f4 0x1413a06c0
namespace f4m_1413a06c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a06c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a06c0

// @f4 0x1413a06d0
namespace f4m_1413a06d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a06d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a06d0

// @f4 0x1413a06e0
namespace f4m_1413a06e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a06e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a06e0

// @f4 0x1413a06f0
namespace f4m_1413a06f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a06f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a06f0

// @f4 0x1413a0700
namespace f4m_1413a0700 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0700(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0700

// @f4 0x1413a0710
namespace f4m_1413a0710 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0710(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0710

// @f4 0x1413a0720
namespace f4m_1413a0720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0720(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0720

// @f4 0x1413a0730
namespace f4m_1413a0730 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0730(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0730

// @f4 0x1413a0740
namespace f4m_1413a0740 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0740(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0740

// @f4 0x1413a0750
namespace f4m_1413a0750 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0750(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0750

// @f4 0x1413a0760
namespace f4m_1413a0760 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0760(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0760

// @f4 0x1413a0770
namespace f4m_1413a0770 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0770(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0770

// @f4 0x1413a0780
namespace f4m_1413a0780 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0780(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0780

// @f4 0x1413a0790
namespace f4m_1413a0790 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0790(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0790

// @f4 0x1413a07a0
namespace f4m_1413a07a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07a0

// @f4 0x1413a07b0
namespace f4m_1413a07b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07b0

// @f4 0x1413a07c0
namespace f4m_1413a07c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07c0

// @f4 0x1413a07d0
namespace f4m_1413a07d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07d0

// @f4 0x1413a07e0
namespace f4m_1413a07e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07e0

// @f4 0x1413a07f0
namespace f4m_1413a07f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a07f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a07f0

// @f4 0x1413a0800
namespace f4m_1413a0800 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0800(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0800

// @f4 0x1413a0810
namespace f4m_1413a0810 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0810(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0810

// @f4 0x1413a0820
namespace f4m_1413a0820 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0820(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0820

// @f4 0x1413a0830
namespace f4m_1413a0830 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0830(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0830

// @f4 0x1413a0840
namespace f4m_1413a0840 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0840(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0840

// @f4 0x1413a0850
namespace f4m_1413a0850 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0850(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0850

// @f4 0x1413a0860
namespace f4m_1413a0860 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0860(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0860

// @f4 0x1413a0870
namespace f4m_1413a0870 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0870(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0870

// @f4 0x1413a0880
namespace f4m_1413a0880 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0880(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0880

// @f4 0x1413a0890
namespace f4m_1413a0890 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0890(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0890

// @f4 0x1413a08a0
namespace f4m_1413a08a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08a0

// @f4 0x1413a08b0
namespace f4m_1413a08b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08b0

// @f4 0x1413a08c0
namespace f4m_1413a08c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08c0

// @f4 0x1413a08d0
namespace f4m_1413a08d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08d0

// @f4 0x1413a08e0
namespace f4m_1413a08e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08e0

// @f4 0x1413a08f0
namespace f4m_1413a08f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a08f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a08f0

// @f4 0x1413a0900
namespace f4m_1413a0900 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0900(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0900

// @f4 0x1413a0910
namespace f4m_1413a0910 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0910(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0910

// @f4 0x1413a0920
namespace f4m_1413a0920 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0920(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0920

// @f4 0x1413a0930
namespace f4m_1413a0930 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0930(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0930

// @f4 0x1413a0940
namespace f4m_1413a0940 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0940(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0940

// @f4 0x1413a0950
namespace f4m_1413a0950 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0950(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0950

// @f4 0x1413a0960
namespace f4m_1413a0960 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0960(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0960

// @f4 0x1413a0970
namespace f4m_1413a0970 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0970(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0970

// @f4 0x1413a0980
namespace f4m_1413a0980 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0980(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0980

// @f4 0x1413a0990
namespace f4m_1413a0990 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0990(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0990

// @f4 0x1413a09a0
namespace f4m_1413a09a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09a0

// @f4 0x1413a09b0
namespace f4m_1413a09b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09b0

// @f4 0x1413a09c0
namespace f4m_1413a09c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09c0

// @f4 0x1413a09d0
namespace f4m_1413a09d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09d0

// @f4 0x1413a09e0
namespace f4m_1413a09e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09e0

// @f4 0x1413a09f0
namespace f4m_1413a09f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a09f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a09f0

// @f4 0x1413a0a00
namespace f4m_1413a0a00 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0a00(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0a00

// @f4 0x1413a0a10
namespace f4m_1413a0a10 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a0a10(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a0a10

// @f4 0x1413a0a20
namespace f4m_1413a0a20 {
// Always false (a trivial override).
bool FUN_1413a0a20()
{
    return false;
}
}   // namespace f4m_1413a0a20

// @f4 0x1413a0a30
namespace f4m_1413a0a30 {
// Always true (a trivial override).
bool FUN_1413a0a30()
{
    return true;
}
}   // namespace f4m_1413a0a30

// @f4 0x1413a0a40
namespace f4m_1413a0a40 {
// Always true (a trivial override).
bool FUN_1413a0a40()
{
    return true;
}
}   // namespace f4m_1413a0a40

// @f4 0x1413a0a50
namespace f4m_1413a0a50 {
class NiObject {
public:
    bool FUN_1413a0a50();

    void* vtable;
};

bool NiObject::FUN_1413a0a50()
{
    return vtable != 0;
}
}   // namespace f4m_1413a0a50

// @f4 0x1413a0a60
namespace f4m_1413a0a60 {
// GameScript::PathingCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_PathingCallbackMgr {
public:
    virtual ~GameScript_PathingCallbackMgr();
};

extern GameScript_PathingCallbackMgr* g_145adcf30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_PathingCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_PathingCallbackMgrSDM::KillSDM()
{
    if (g_145adcf30) {
        g_145adcf30->~GameScript_PathingCallbackMgr();
        g_145adcf30 = nullptr;
    }
}
}   // namespace f4m_1413a0a60

// @f4 0x1413a0a90
namespace f4m_1413a0a90 {
// GameScript::PathingCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_PathingCallbackMgr {
public:
    virtual ~GameScript_PathingCallbackMgr();
};

extern GameScript_PathingCallbackMgr* g_145adcf30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>
struct GameScript_PathingCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_PathingCallbackMgrSDMBase::KillSDM()
{
    if (g_145adcf30) {
        g_145adcf30->~GameScript_PathingCallbackMgr();
        g_145adcf30 = nullptr;
    }
}
}   // namespace f4m_1413a0a90

// @f4 0x1413a0ac0
namespace f4m_1413a0ac0 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139b610(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139b610(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0ac0

// @f4 0x1413a0b20
namespace f4m_1413a0b20 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139b910(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139b910(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0b20

// @f4 0x1413a0b80
namespace f4m_1413a0b80 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139bb50(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139bb50(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0b80

// @f4 0x1413a0be0
namespace f4m_1413a0be0 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139bc10(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139bc10(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0be0

// @f4 0x1413a0c40
namespace f4m_1413a0c40 {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139bd50(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139bd50(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0c40

// @f4 0x1413a0ca0
namespace f4m_1413a0ca0 {
class Actor;
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139bdf0(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139bdf0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0ca0

// @f4 0x1413a0d00
namespace f4m_1413a0d00 {
class Actor;
class TESObjectARMO;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139be90(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESObjectARMO*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139be90(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESObjectARMO*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0d00

// @f4 0x1413a0d60
namespace f4m_1413a0d60 {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139bf30(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESObjectREFR*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139bf30(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0d60

// @f4 0x1413a0dc0
namespace f4m_1413a0dc0 {
class Actor;
class TESPackage;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139c070(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESPackage*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139c070(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0dc0

// @f4 0x1413a0e20
namespace f4m_1413a0e20 {
class Actor;
class TESRace;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139c110(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESRace*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139c110(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, TESRace*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0e20

// @f4 0x1413a0e80
namespace f4m_1413a0e80 {
class Actor;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139c1b0(BSScript::Variable& baseValue, void* callback, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R>
class NativeFunction0 {
public:
    virtual ~NativeFunction0() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor*>>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139c1b0(baseValue, callback, vm, stackID, result);
}
}   // namespace f4m_1413a0e80

// @f4 0x1413a0ee0
namespace f4m_1413a0ee0 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139c290(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139c290(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0ee0

// @f4 0x1413a0f40
namespace f4m_1413a0f40 {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_14139e020(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14139e020(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<Actor, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413a0f40

// @f4 0x1413a0fa0
namespace f4m_1413a0fa0 {
class Actor;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_14139b6d0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<Actor, int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_14139b6d0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413a0fa0
