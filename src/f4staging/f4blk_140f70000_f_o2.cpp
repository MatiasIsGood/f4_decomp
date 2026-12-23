// src/f4staging/f4blk_140f70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f7f020
namespace f4m_140f7f020 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectDrawHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f020

// @f4 0x140f7f070
namespace f4m_140f7f070 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnimationObjectLoadHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f070

// @f4 0x140f7f0c0
namespace f4m_140f7f0c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AnticipateAttackHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f0c0

// @f4 0x140f7f110
namespace f4m_140f7f110 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class Actor;
class BSFixedString;

template <class Owner, class Key>
class IHandlerFunctor;

// Factory creator interface (RTTI name IBSTCreator<T>).
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString>>, ...> (RTTI name).
class ArrowAttachHandlerFactory : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >
{
public:
    ArrowAttachHandlerFactory* FUN_140f7f110(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
ArrowAttachHandlerFactory* ArrowAttachHandlerFactory::FUN_140f7f110(uint32_t flags)
{
    this->IBSTCreator<IHandlerFunctor<Actor, BSFixedString> >::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140f7f110

// @f4 0x140f7f160
namespace f4m_140f7f160 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ArrowDetachHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f160

// @f4 0x140f7f1b0
namespace f4m_140f7f1b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttachReferenceHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f1b0

// @f4 0x140f7f200
namespace f4m_140f7f200 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler0;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f200

// @f4 0x140f7f250
namespace f4m_140f7f250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler1;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f250

// @f4 0x140f7f2a0
namespace f4m_140f7f2a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler2;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f2a0

// @f4 0x140f7f2f0
namespace f4m_140f7f2f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler3;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f2f0

// @f4 0x140f7f340
namespace f4m_140f7f340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler4;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f340

// @f4 0x140f7f390
namespace f4m_140f7f390 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStateChangeHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f390

// @f4 0x140f7f3e0
namespace f4m_140f7f3e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackStopHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f3e0

// @f4 0x140f7f430
namespace f4m_140f7f430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinEndHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f430

// @f4 0x140f7f480
namespace f4m_140f7f480 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AttackWinStartHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f480

// @f4 0x140f7f4d0
namespace f4m_140f7f4d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundFadeHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f4d0

// @f4 0x140f7f520
namespace f4m_140f7f520 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundPauseHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f520

// @f4 0x140f7f570
namespace f4m_140f7f570 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundResumeHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f570

// @f4 0x140f7f5c0
namespace f4m_140f7f5c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class AwakeSoundStopHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f5c0

// @f4 0x140f7f610
namespace f4m_140f7f610 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedEnterHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f610

// @f4 0x140f7f660
namespace f4m_140f7f660 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BedFurnitureExitHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f660

// @f4 0x140f7f6b0
namespace f4m_140f7f6b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowDrawnHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f6b0

// @f4 0x140f7f700
namespace f4m_140f7f700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowReleaseHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f700

// @f4 0x140f7f750
namespace f4m_140f7f750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStartHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f750

// @f4 0x140f7f7a0
namespace f4m_140f7f7a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class BowZoomStopHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f7a0

// @f4 0x140f7f7f0
namespace f4m_140f7f7f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStartHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f7f0

// @f4 0x140f7f840
namespace f4m_140f7f840 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraOverrideStopHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f840

// @f4 0x140f7f890
namespace f4m_140f7f890 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraShakeHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f890

// @f4 0x140f7f8e0
namespace f4m_140f7f8e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairEnterHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f8e0

// @f4 0x140f7f930
namespace f4m_140f7f930 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairFurnitureExitHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f930

// @f4 0x140f7f980
namespace f4m_140f7f980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullFurnitureBoneHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f980

// @f4 0x140f7f9d0
namespace f4m_140f7f9d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullWeaponsHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7f9d0

// @f4 0x140f7fa20
namespace f4m_140f7fa20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathEmoteHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fa20

// @f4 0x140f7fa70
namespace f4m_140f7fa70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathStopHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fa70

// @f4 0x140f7fac0
namespace f4m_140f7fac0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DesyncInteractionHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fac0

// @f4 0x140f7fb10
namespace f4m_140f7fb10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fb10

// @f4 0x140f7fb60
namespace f4m_140f7fb60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterPitchHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fb60

// @f4 0x140f7fbb0
namespace f4m_140f7fbb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCollisionHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fbb0

// @f4 0x140f7fc00
namespace f4m_140f7fc00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DoNotInterruptAnimationHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fc00

// @f4 0x140f7fc50
namespace f4m_140f7fc50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EjectShellCasingHandler;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VEjectShellCasingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@)
template <>
struct BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>> : public IBSTCreator<IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VEjectShellCasingHandler@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>> : public BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fc50

// @f4 0x140f7fca0
namespace f4m_140f7fca0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterBumperHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fca0

// @f4 0x140f7fcf0
namespace f4m_140f7fcf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fcf0

// @f4 0x140f7fd40
namespace f4m_140f7fd40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCollisionHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fd40

// @f4 0x140f7fd90
namespace f4m_140f7fd90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fd90

// @f4 0x140f7fde0
namespace f4m_140f7fde0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FaceEmotionalIdleHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fde0

// @f4 0x140f7fe30
namespace f4m_140f7fe30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEndHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fe30

// @f4 0x140f7fe80
namespace f4m_140f7fe80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fe80

// @f4 0x140f7fed0
namespace f4m_140f7fed0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionGrabHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7fed0

// @f4 0x140f7ff20
namespace f4m_140f7ff20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ff20

// @f4 0x140f7ff70
namespace f4m_140f7ff70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionReleaseHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ff70

// @f4 0x140f7ffc0
namespace f4m_140f7ffc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCrashLandStartHandler;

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

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f7ffc0
