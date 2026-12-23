// src/f4staging/f4blk_140f70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f7c0a0
namespace f4m_140f7c0a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActionActivateDoneHandler;

class Actor;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VActionActivateDoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VActionActivateDoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VActionActivateDoneHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c0a0

// @f4 0x140f7c0f0
namespace f4m_140f7c0f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AddRagdollHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAddRagdollHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAddRagdollHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAddRagdollHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c0f0

// @f4 0x140f7c140
namespace f4m_140f7c140 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AlertStateChangeHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAlertStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAlertStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAlertStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AlertStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AlertStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AlertStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AlertStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c140

// @f4 0x140f7c190
namespace f4m_140f7c190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AllowRotationHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAllowRotationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAllowRotationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAllowRotationHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c190

// @f4 0x140f7c1e0
namespace f4m_140f7c1e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraDeltaStartHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimatedCameraDeltaStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimatedCameraDeltaStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimatedCameraDeltaStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c1e0

// @f4 0x140f7c230
namespace f4m_140f7c230 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraEndHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimatedCameraEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimatedCameraEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimatedCameraEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c230

// @f4 0x140f7c280
namespace f4m_140f7c280 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraStartHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimatedCameraStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimatedCameraStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimatedCameraStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c280

// @f4 0x140f7c2d0
namespace f4m_140f7c2d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationDrivenHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimationDrivenHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimationDrivenHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimationDrivenHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c2d0

// @f4 0x140f7c320
namespace f4m_140f7c320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectDrawHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimationObjectDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimationObjectDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimationObjectDrawHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c320

// @f4 0x140f7c370
namespace f4m_140f7c370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectLoadHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnimationObjectLoadHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnimationObjectLoadHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnimationObjectLoadHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c370

// @f4 0x140f7c3c0
namespace f4m_140f7c3c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnticipateAttackHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAnticipateAttackHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAnticipateAttackHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAnticipateAttackHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c3c0

// @f4 0x140f7c410
namespace f4m_140f7c410 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ArrowAttachHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VArrowAttachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VArrowAttachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VArrowAttachHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c410

// @f4 0x140f7c460
namespace f4m_140f7c460 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ArrowDetachHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VArrowDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VArrowDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VArrowDetachHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c460

// @f4 0x140f7c4b0
namespace f4m_140f7c4b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttachReferenceHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttachReferenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttachReferenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttachReferenceHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c4b0

// @f4 0x140f7c500
namespace f4m_140f7c500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler0;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler0@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler0@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler0@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c500

// @f4 0x140f7c550
namespace f4m_140f7c550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler1;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler1@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler1@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler1@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c550

// @f4 0x140f7c5a0
namespace f4m_140f7c5a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler2;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler2@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler2@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler2@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c5a0

// @f4 0x140f7c5f0
namespace f4m_140f7c5f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler3;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler3@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler3@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler3@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c5f0

// @f4 0x140f7c640
namespace f4m_140f7c640 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler4;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler4@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler4@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler4@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c640

// @f4 0x140f7c690
namespace f4m_140f7c690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c690

// @f4 0x140f7c6e0
namespace f4m_140f7c6e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStopHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c6e0

// @f4 0x140f7c730
namespace f4m_140f7c730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinEndHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackWinEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackWinEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackWinEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c730

// @f4 0x140f7c780
namespace f4m_140f7c780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinStartHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAttackWinStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAttackWinStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAttackWinStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AttackWinStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AttackWinStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AttackWinStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AttackWinStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c780

// @f4 0x140f7c7d0
namespace f4m_140f7c7d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundFadeHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAwakeSoundFadeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAwakeSoundFadeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAwakeSoundFadeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c7d0

// @f4 0x140f7c820
namespace f4m_140f7c820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundPauseHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAwakeSoundPauseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAwakeSoundPauseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAwakeSoundPauseHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c820

// @f4 0x140f7c870
namespace f4m_140f7c870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundResumeHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAwakeSoundResumeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAwakeSoundResumeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAwakeSoundResumeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c870

// @f4 0x140f7c8c0
namespace f4m_140f7c8c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundStopHandler;

class BSFixedString;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VAwakeSoundStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VAwakeSoundStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VAwakeSoundStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<AwakeSoundStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<AwakeSoundStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<AwakeSoundStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<AwakeSoundStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c8c0

// @f4 0x140f7c910
namespace f4m_140f7c910 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedEnterHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBedEnterHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c910

// @f4 0x140f7c960
namespace f4m_140f7c960 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedFurnitureExitHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBedFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBedFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBedFurnitureExitHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c960

// @f4 0x140f7c9b0
namespace f4m_140f7c9b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowDrawnHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBowDrawnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBowDrawnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBowDrawnHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7c9b0

// @f4 0x140f7ca00
namespace f4m_140f7ca00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowReleaseHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBowReleaseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBowReleaseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBowReleaseHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BowReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BowReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BowReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BowReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ca00

// @f4 0x140f7ca50
namespace f4m_140f7ca50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStartHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBowZoomStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBowZoomStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBowZoomStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ca50

// @f4 0x140f7caa0
namespace f4m_140f7caa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStopHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBowZoomStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBowZoomStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBowZoomStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7caa0

// @f4 0x140f7caf0
namespace f4m_140f7caf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStartHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCameraOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCameraOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCameraOverrideStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7caf0

// @f4 0x140f7cb40
namespace f4m_140f7cb40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStopHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCameraOverrideStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCameraOverrideStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCameraOverrideStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cb40

// @f4 0x140f7cb90
namespace f4m_140f7cb90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraShakeHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCameraShakeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCameraShakeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCameraShakeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cb90

// @f4 0x140f7cbe0
namespace f4m_140f7cbe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairEnterHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VChairEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VChairEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VChairEnterHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cbe0

// @f4 0x140f7cc30
namespace f4m_140f7cc30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairFurnitureExitHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VChairFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VChairFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VChairFurnitureExitHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ChairFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ChairFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ChairFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ChairFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cc30

// @f4 0x140f7cc80
namespace f4m_140f7cc80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullFurnitureBoneHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCullFurnitureBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCullFurnitureBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCullFurnitureBoneHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cc80

// @f4 0x140f7ccd0
namespace f4m_140f7ccd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullWeaponsHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCullWeaponsHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCullWeaponsHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCullWeaponsHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ccd0

// @f4 0x140f7cd20
namespace f4m_140f7cd20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathEmoteHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDeathEmoteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDeathEmoteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDeathEmoteHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cd20

// @f4 0x140f7cd70
namespace f4m_140f7cd70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathStopHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDeathStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDeathStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDeathStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cd70

// @f4 0x140f7cdc0
namespace f4m_140f7cdc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DesyncInteractionHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDesyncInteractionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDesyncInteractionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDesyncInteractionHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cdc0

// @f4 0x140f7ce10
namespace f4m_140f7ce10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDisableCharacterBumperHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDisableCharacterBumperHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDisableCharacterBumperHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ce10

// @f4 0x140f7ce60
namespace f4m_140f7ce60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterPitchHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDisableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDisableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDisableCharacterPitchHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ce60

// @f4 0x140f7ceb0
namespace f4m_140f7ceb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCollisionHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDisableCollisionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDisableCollisionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDisableCollisionHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ceb0

// @f4 0x140f7cf00
namespace f4m_140f7cf00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DoNotInterruptAnimationHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDoNotInterruptAnimationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDoNotInterruptAnimationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDoNotInterruptAnimationHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cf00

// @f4 0x140f7cf50
namespace f4m_140f7cf50 {
struct MemoryManager;
struct CreatorMethods;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const CreatorMethods DAT_142d4cbf8;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ActorHandlerCreator
{
    const CreatorMethods* methods;
};

ActorHandlerCreator* FUN_140f7cf50(ActorHandlerCreator* creator, uint32_t flags)
{
    creator->methods = &DAT_142d4cbf8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f7cf50

// @f4 0x140f7cfa0
namespace f4m_140f7cfa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterBumperHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VEnableCharacterBumperHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VEnableCharacterBumperHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VEnableCharacterBumperHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cfa0

// @f4 0x140f7cff0
namespace f4m_140f7cff0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AU?$IBSTCreator@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VEnableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VEnableCharacterPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VEnableCharacterPitchHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7cff0
