// src/f4staging/f4blk_140f70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f7e030
namespace f4m_140f7e030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFastEquipSoundHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerFastEquipSoundHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerFastEquipSoundHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e030

// @f4 0x140f7e080
namespace f4m_140f7e080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFurnitureExitHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerFurnitureExitHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerFurnitureExitHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e080

// @f4 0x140f7e0d0
namespace f4m_140f7e0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSightedStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerSightedStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e0d0

// @f4 0x140f7e120
namespace f4m_140f7e120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSneakStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerSneakStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerSneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerSneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerSneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerSneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e120

// @f4 0x140f7e170
namespace f4m_140f7e170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerTerminalEnterHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VPlayerTerminalEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VPlayerTerminalEnterHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VPlayerTerminalEnterHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e170

// @f4 0x140f7e1c0
namespace f4m_140f7e1c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollAndGetUpHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollAndGetUpHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRagdollAndGetUpHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRagdollAndGetUpHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e1c0

// @f4 0x140f7e210
namespace f4m_140f7e210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollStartHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRagdollStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRagdollStartHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRagdollStartHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RagdollStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RagdollStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RagdollStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RagdollStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e210

// @f4 0x140f7e260
namespace f4m_140f7e260 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReadyStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VReadyStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VReadyStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VReadyStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e260

// @f4 0x140f7e2b0
namespace f4m_140f7e2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RecoilStopHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRecoilStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRecoilStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRecoilStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e2b0

// @f4 0x140f7e300
namespace f4m_140f7e300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReevaluateGraphStateHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VReevaluateGraphStateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VReevaluateGraphStateHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VReevaluateGraphStateHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e300

// @f4 0x140f7e350
namespace f4m_140f7e350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RelaxedStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRelaxedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRelaxedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRelaxedStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e350

// @f4 0x140f7e3a0
namespace f4m_140f7e3a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadCompleteHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadCompleteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VReloadCompleteHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VReloadCompleteHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e3a0

// @f4 0x140f7e3f0
namespace f4m_140f7e3f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VReloadStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VReloadStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VReloadStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e3f0

// @f4 0x140f7e440
namespace f4m_140f7e440 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

class Actor;
class BSFixedString;

template<class Subject, class Key>
class IHandlerFunctor;

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_140f7e440(uint32_t flags);
};

template<>
IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >*
IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::FUN_140f7e440(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f7e440

// @f4 0x140f7e490
namespace f4m_140f7e490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellCastHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRightHandSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRightHandSpellCastHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e490

// @f4 0x140f7e4e0
namespace f4m_140f7e4e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellFireHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VRightHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VRightHandSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VRightHandSpellFireHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e4e0

// @f4 0x140f7e530
namespace f4m_140f7e530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SandManKillHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VSandManKillHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VSandManKillHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VSandManKillHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e530

// @f4 0x140f7e580
namespace f4m_140f7e580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SightedStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VSightedStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VSightedStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e580

// @f4 0x140f7e5d0
namespace f4m_140f7e5d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SneakStateChangeHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VSneakStateChangeHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VSneakStateChangeHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e5d0

// @f4 0x140f7e620
namespace f4m_140f7e620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StaggeredStopHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VStaggeredStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VStaggeredStopHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VStaggeredStopHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e620

// @f4 0x140f7e670
namespace f4m_140f7e670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartFloatingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VStartFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VStartFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VStartFloatingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<StartFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<StartFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<StartFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<StartFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e670

// @f4 0x140f7e6c0
namespace f4m_140f7e6c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartPCapVoiceHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VStartPCapVoiceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VStartPCapVoiceHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VStartPCapVoiceHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e6c0

// @f4 0x140f7e710
namespace f4m_140f7e710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopFloatingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VStopFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VStopFloatingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VStopFloatingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e710

// @f4 0x140f7e760
namespace f4m_140f7e760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopMountCameraHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VStopMountCameraHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VStopMountCameraHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VStopMountCameraHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e760

// @f4 0x140f7e7b0
namespace f4m_140f7e7b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncDeferDeathHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VSyncDeferDeathHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VSyncDeferDeathHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VSyncDeferDeathHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e7b0

// @f4 0x140f7e800
namespace f4m_140f7e800 {
struct MemoryManager;
struct ActorStringHandlerCreator;

struct ActorStringHandlerCreatorVTable;

struct ActorStringHandlerCreator
{
    const ActorStringHandlerCreatorVTable* vtable;
};

extern const ActorStringHandlerCreatorVTable DAT_142d4cbf8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ActorStringHandlerCreator* FUN_140f7e800(ActorStringHandlerCreator* creator, uint32_t flags)
{
    creator->vtable = &DAT_142d4cbf8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f7e800

// @f4 0x140f7e850
namespace f4m_140f7e850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullBoneHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VUncullBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VUncullBoneHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e850

// @f4 0x140f7e8a0
namespace f4m_140f7e8a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullFurnitureBoneHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullFurnitureBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VUncullFurnitureBoneHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VUncullFurnitureBoneHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<UncullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<UncullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<UncullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<UncullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e8a0

// @f4 0x140f7e8f0
namespace f4m_140f7e8f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullWeaponsHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VUncullWeaponsHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VUncullWeaponsHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VUncullWeaponsHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e8f0

// @f4 0x140f7e940
namespace f4m_140f7e940 {
struct MemoryManager;
class Actor;
class BSFixedString;
template <class Subject, class Argument> class IHandlerFunctor;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
    }
};

template class IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >;

IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >* FUN_140f7e940(IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >* creator, uint32_t flags)
{
    creator->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
    if (flags & 1)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::operator delete(creator);
    }
    return creator;
}
}   // namespace f4m_140f7e940

// @f4 0x140f7e990
namespace f4m_140f7e990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStealthBoyHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VUseStealthBoyHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VUseStealthBoyHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VUseStealthBoyHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e990

// @f4 0x140f7e9e0
namespace f4m_140f7e9e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStimpakHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VUseStimpakHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VUseStimpakHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VUseStimpakHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7e9e0

// @f4 0x140f7ea30
namespace f4m_140f7ea30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellCastHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VVoiceSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VVoiceSpellCastHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VVoiceSpellCastHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ea30

// @f4 0x140f7ea80
namespace f4m_140f7ea80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellFireHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VVoiceSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VVoiceSpellFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VVoiceSpellFireHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ea80

// @f4 0x140f7ead0
namespace f4m_140f7ead0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponAttachHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponAttachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponAttachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponAttachHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ead0

// @f4 0x140f7eb20
namespace f4m_140f7eb20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginDrawHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponBeginDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponBeginDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponBeginDrawHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7eb20

// @f4 0x140f7eb70
namespace f4m_140f7eb70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginSheatheHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponBeginSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponBeginSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponBeginSheatheHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7eb70

// @f4 0x140f7ebc0
namespace f4m_140f7ebc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDetachHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponDetachHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponDetachHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ebc0

// @f4 0x140f7ec10
namespace f4m_140f7ec10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDrawHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponDrawHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponDrawHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ec10

// @f4 0x140f7ec60
namespace f4m_140f7ec60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponFireHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponFireHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponFireHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ec60

// @f4 0x140f7ecb0
namespace f4m_140f7ecb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSheatheHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponSheatheHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponSheatheHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ecb0

// @f4 0x140f7ed00
namespace f4m_140f7ed00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSwingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VWeaponSwingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VWeaponSwingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VWeaponSwingHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<WeaponSwingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<WeaponSwingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<WeaponSwingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<WeaponSwingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ed00

// @f4 0x140f7ed50
namespace f4m_140f7ed50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ZeroPitchHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VZeroPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VZeroPitchHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VZeroPitchHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
struct AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ed50

// @f4 0x140f7eda0
namespace f4m_140f7eda0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActionActivateDoneHandler;

class Actor;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7eda0

// @f4 0x140f7edf0
namespace f4m_140f7edf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AddRagdollHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7edf0

// @f4 0x140f7ee40
namespace f4m_140f7ee40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AlertStateChangeHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ee40

// @f4 0x140f7ee90
namespace f4m_140f7ee90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AllowRotationHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ee90

// @f4 0x140f7eee0
namespace f4m_140f7eee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraDeltaStartHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7eee0

// @f4 0x140f7ef30
namespace f4m_140f7ef30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraEndHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ef30

// @f4 0x140f7ef80
namespace f4m_140f7ef80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimatedCameraStartHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ef80

// @f4 0x140f7efd0
namespace f4m_140f7efd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationDrivenHandler;

class BSFixedString;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7efd0
