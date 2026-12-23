// src/f4staging/f4blk_140f70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f7d040
namespace f4m_140f7d040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCollisionHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VEnableCollisionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VEnableCollisionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VEnableCollisionHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d040

// @f4 0x140f7d090
namespace f4m_140f7d090 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VEndSummonAnimationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VEndSummonAnimationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VEndSummonAnimationHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<EndSummonAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<EndSummonAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<EndSummonAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<EndSummonAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d090

// @f4 0x140f7d0e0
namespace f4m_140f7d0e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FaceEmotionalIdleHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFaceEmotionalIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFaceEmotionalIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFaceEmotionalIdleHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d0e0

// @f4 0x140f7d130
namespace f4m_140f7d130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightActionEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightActionEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightActionEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d130

// @f4 0x140f7d180
namespace f4m_140f7d180 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightActionEntryEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightActionEntryEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightActionEntryEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d180

// @f4 0x140f7d1d0
namespace f4m_140f7d1d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionGrabHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightActionGrabHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightActionGrabHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightActionGrabHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d1d0

// @f4 0x140f7d220
namespace f4m_140f7d220 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightActionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightActionHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightActionHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d220

// @f4 0x140f7d270
namespace f4m_140f7d270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionReleaseHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightActionReleaseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightActionReleaseHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightActionReleaseHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d270

// @f4 0x140f7d2c0
namespace f4m_140f7d2c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCrashLandStartHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightCrashLandStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightCrashLandStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightCrashLandStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightCrashLandStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightCrashLandStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightCrashLandStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightCrashLandStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d2c0

// @f4 0x140f7d310
namespace f4m_140f7d310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCruisingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightCruisingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightCruisingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightCruisingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightCruisingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightCruisingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightCruisingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightCruisingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d310

// @f4 0x140f7d360
namespace f4m_140f7d360 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightHoveringHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightHoveringHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightHoveringHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightHoveringHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d360

// @f4 0x140f7d3b0
namespace f4m_140f7d3b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightLandEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightLandEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightLandEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d3b0

// @f4 0x140f7d400
namespace f4m_140f7d400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightLandHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightLandHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightLandHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d400

// @f4 0x140f7d450
namespace f4m_140f7d450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightLandingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightLandingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightLandingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d450

// @f4 0x140f7d4a0
namespace f4m_140f7d4a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightPerchingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightPerchingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightPerchingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightPerchingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d4a0

// @f4 0x140f7d4f0
namespace f4m_140f7d4f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightTakeOffHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VFlightTakeOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VFlightTakeOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VFlightTakeOffHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d4f0

// @f4 0x140f7d540
namespace f4m_140f7d540 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VGetUpEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VGetUpEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VGetUpEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d540

// @f4 0x140f7d590
namespace f4m_140f7d590 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpStartHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VGetUpStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VGetUpStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VGetUpStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d590

// @f4 0x140f7d5e0
namespace f4m_140f7d5e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GunDownStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VGunDownStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VGunDownStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VGunDownStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<GunDownStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<GunDownStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<GunDownStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<GunDownStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d5e0

// @f4 0x140f7d630
namespace f4m_140f7d630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOffHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHeadTrackingOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHeadTrackingOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHeadTrackingOffHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d630

// @f4 0x140f7d680
namespace f4m_140f7d680 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOnHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHeadTrackingOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHeadTrackingOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHeadTrackingOnHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d680

// @f4 0x140f7d6d0
namespace f4m_140f7d6d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOffHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHeadTrackingRotationOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHeadTrackingRotationOffHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHeadTrackingRotationOffHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HeadTrackingRotationOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HeadTrackingRotationOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HeadTrackingRotationOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HeadTrackingRotationOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d6d0

// @f4 0x140f7d720
namespace f4m_140f7d720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOnHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHeadTrackingRotationOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHeadTrackingRotationOnHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHeadTrackingRotationOnHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d720

// @f4 0x140f7d770
namespace f4m_140f7d770 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HitFrameHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHitFrameHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHitFrameHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHitFrameHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d770

// @f4 0x140f7d7c0
namespace f4m_140f7d7c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HolotapeLoadedHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VHolotapeLoadedHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VHolotapeLoadedHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VHolotapeLoadedHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d7c0

// @f4 0x140f7d810
namespace f4m_140f7d810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueEnterHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VIdleDialogueEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VIdleDialogueEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VIdleDialogueEnterHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d810

// @f4 0x140f7d860
namespace f4m_140f7d860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueExitHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VIdleDialogueExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VIdleDialogueExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VIdleDialogueExitHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d860

// @f4 0x140f7d8b0
namespace f4m_140f7d8b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleFlavorHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VIdleFlavorHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VIdleFlavorHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VIdleFlavorHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d8b0

// @f4 0x140f7d900
namespace f4m_140f7d900 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class InterruptCastHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VInterruptCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VInterruptCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VInterruptCastHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d900

// @f4 0x140f7d950
namespace f4m_140f7d950 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class JumpAnimEventHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VJumpAnimEventHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VJumpAnimEventHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VJumpAnimEventHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d950

// @f4 0x140f7d9a0
namespace f4m_140f7d9a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillActorHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VKillActorHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VKillActorHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VKillActorHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d9a0

// @f4 0x140f7d9f0
namespace f4m_140f7d9f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VKillMoveEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VKillMoveEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VKillMoveEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7d9f0

// @f4 0x140f7da40
namespace f4m_140f7da40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveStartHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VKillMoveStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VKillMoveStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VKillMoveStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7da40

// @f4 0x140f7da90
namespace f4m_140f7da90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VKnockdownHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VKnockdownHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VKnockdownHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7da90

// @f4 0x140f7dae0
namespace f4m_140f7dae0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownTargetHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VKnockdownTargetHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VKnockdownTargetHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VKnockdownTargetHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dae0

// @f4 0x140f7db30
namespace f4m_140f7db30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellCastHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VLeftHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VLeftHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VLeftHandSpellCastHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7db30

// @f4 0x140f7db80
namespace f4m_140f7db80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellFireHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VLeftHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VLeftHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VLeftHandSpellFireHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7db80

// @f4 0x140f7dbd0
namespace f4m_140f7dbd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LoopingActivateHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VLoopingActivateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VLoopingActivateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VLoopingActivateHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dbd0

// @f4 0x140f7dc20
namespace f4m_140f7dc20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MotionDrivenHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMotionDrivenHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMotionDrivenHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMotionDrivenHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dc20

// @f4 0x140f7dc70
namespace f4m_140f7dc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MountDismountEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMountDismountEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMountDismountEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMountDismountEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dc70

// @f4 0x140f7dcc0
namespace f4m_140f7dcc0 {
struct HandlerCreator
{
    const void* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d4cbf8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

HandlerCreator* FUN_140f7dcc0(HandlerCreator* creator, uint32_t deletionFlags)
{
    creator->vtable = DAT_142d4cbf8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f7dcc0

// @f4 0x140f7dd10
namespace f4m_140f7dd10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class NPCDetachHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VNPCDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VNPCDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VNPCDetachHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dd10

// @f4 0x140f7dd60
namespace f4m_140f7dd60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedAttackDialogueHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedAttackDialogueHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPairedAttackDialogueHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPairedAttackDialogueHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PairedAttackDialogueHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PairedAttackDialogueHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PairedAttackDialogueHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PairedAttackDialogueHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dd60

// @f4 0x140f7ddb0
namespace f4m_140f7ddb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedStopHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPairedStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPairedStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPairedStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ddb0

// @f4 0x140f7de00
namespace f4m_140f7de00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PerformActivationHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPerformActivationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPerformActivationHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPerformActivationHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PerformActivationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PerformActivationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PerformActivationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PerformActivationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7de00

// @f4 0x140f7de50
namespace f4m_140f7de50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PickNewIdleHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPickNewIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPickNewIdleHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPickNewIdleHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7de50

// @f4 0x140f7dea0
namespace f4m_140f7dea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PipboyBootSequenceHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPipboyBootSequenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPipboyBootSequenceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPipboyBootSequenceHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PipboyBootSequenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PipboyBootSequenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PipboyBootSequenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PipboyBootSequenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7dea0

// @f4 0x140f7def0
namespace f4m_140f7def0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideEndHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPitchOverrideEndHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPitchOverrideEndHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7def0

// @f4 0x140f7df40
namespace f4m_140f7df40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideStartHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPitchOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPitchOverrideStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPitchOverrideStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7df40

// @f4 0x140f7df90
namespace f4m_140f7df90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerBedEnterHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerBedEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerBedEnterHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7df90

// @f4 0x140f7dfe0
namespace f4m_140f7dfe0 {
class Actor;
class BSFixedString;

template <class Receiver, class EventName>
class IHandlerFunctor;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator base for actor event handlers. The delete flag controls whether storage is released.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_140f7dfe0(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >;
}   // namespace f4m_140f7dfe0
