// src/f4staging/f4blk_141120000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141126030
namespace f4m_141126030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126030

// @f4 0x141126080
namespace f4m_141126080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126080

// @f4 0x1411260d0
namespace f4m_1411260d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411260d0

// @f4 0x141126120
namespace f4m_141126120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126120

// @f4 0x141126170
namespace f4m_141126170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126170

// @f4 0x1411261c0
namespace f4m_1411261c0 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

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

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1411261c0(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_1411261c0

// @f4 0x141126210
namespace f4m_141126210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126210

// @f4 0x141126260
namespace f4m_141126260 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126260

// @f4 0x1411262b0
namespace f4m_1411262b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411262b0

// @f4 0x141126300
namespace f4m_141126300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126300

// @f4 0x141126350
namespace f4m_141126350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126350

// @f4 0x1411263a0
namespace f4m_1411263a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411263a0

// @f4 0x1411263f0
namespace f4m_1411263f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFlankingSearchData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatFlankingSearchData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatFlankingSearchData@@@@)
template <>
class AutoRegisterCombatObject<CombatFlankingSearchData> : public AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatFlankingSearchData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatFlankingSearchData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatFlankingSearchData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411263f0

// @f4 0x141126440
namespace f4m_141126440 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void FUN_141b0f450(void* mgr, uint32_t* state);
}

struct _141126440_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_141126440(uint32_t flags);
};

void* _141126440_Creators::ScalarDtor_141126440(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_141126440

// @f4 0x1411264c0
namespace f4m_1411264c0 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _1411264c0_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_1411264c0(uint32_t flags);
};

void* _1411264c0_Creators::ScalarDtor_1411264c0(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411264c0

// @f4 0x141126540
namespace f4m_141126540 {
// Scalar deleting destructor for AutoRegisterCombatPathingRequestGeneric // src: PDB 1.10.155
struct AutoRegisterCombatPathingRequestGeneric // src: PDB 1.10.155
{
    void *vftable_0;      // +0x00
    void *vftable_1;      // +0x08
    void *vftable_2;      // +0x10
    void *vftable_3;      // +0x18
    void *vftable_4;      // +0x20
    void *vftable_5;      // +0x28
};

extern const void *const DAT_142d096b8;
extern const void *const DAT_142c69d00;
extern const void *const DAT_142c69d18;
extern unsigned int DAT_1438cce00;
extern void *DAT_1438cc980;

void *FUN_141b0f450(void *a1, unsigned int *a2);
void FUN_141b0f2e0(void *a1, void *a2, int a3);

void *FUN_141126540(AutoRegisterCombatPathingRequestGeneric *thisPtr, char doDelete) // src: PDB 1.10.155
{
    thisPtr->vftable_5 = (void *)&DAT_142d096b8;
    thisPtr->vftable_4 = (void *)&DAT_142d096b8;
    thisPtr->vftable_3 = (void *)&DAT_142d096b8;
    thisPtr->vftable_2 = (void *)&DAT_142d096b8;
    thisPtr->vftable_1 = (void *)&DAT_142c69d00;
    thisPtr->vftable_0 = (void *)&DAT_142c69d18;

    if (doDelete & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_141126540

// @f4 0x1411265c0
namespace f4m_1411265c0 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct CombatCreatorSet
{
    IBSTCreator<CombatObjectBase> creators[4];

    CombatCreatorSet* FUN_1411265c0(uint8_t deleteFlags);
};

CombatCreatorSet* CombatCreatorSet::FUN_1411265c0(uint8_t deleteFlags)
{
    creators[3].IBSTCreator::~IBSTCreator();
    creators[2].IBSTCreator::~IBSTCreator();
    creators[1].IBSTCreator::~IBSTCreator();
    creators[0].IBSTCreator::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1411265c0

// @f4 0x141126620
namespace f4m_141126620 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* FUN_141126620(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141126620

// @f4 0x141126680
namespace f4m_141126680 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* FUN_141126680(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141126680

// @f4 0x1411266e0
namespace f4m_1411266e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411266e0

// @f4 0x141126730
namespace f4m_141126730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126730

// @f4 0x141126780
namespace f4m_141126780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126780

// @f4 0x1411267d0
namespace f4m_1411267d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411267d0

// @f4 0x141126820
namespace f4m_141126820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126820

// @f4 0x141126870
namespace f4m_141126870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126870

// @f4 0x1411268c0
namespace f4m_1411268c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411268c0

// @f4 0x141126910
namespace f4m_141126910 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126910

// @f4 0x141126960
namespace f4m_141126960 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126960

// @f4 0x1411269b0
namespace f4m_1411269b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411269b0

// @f4 0x141126a00
namespace f4m_141126a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126a00

// @f4 0x141126a50
namespace f4m_141126a50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126a50

// @f4 0x141126aa0
namespace f4m_141126aa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126aa0

// @f4 0x141126af0
namespace f4m_141126af0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126af0

// @f4 0x141126b40
namespace f4m_141126b40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126b40

// @f4 0x141126b90
namespace f4m_141126b90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFlankingSearchData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatFlankingSearchData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126b90

// @f4 0x141126be0
namespace f4m_141126be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126be0

// @f4 0x141126c30
namespace f4m_141126c30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126c30

// @f4 0x141126c80
namespace f4m_141126c80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126c80

// @f4 0x141126cd0
namespace f4m_141126cd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126cd0

// @f4 0x141126d20
namespace f4m_141126d20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126d20

// @f4 0x141126d70
namespace f4m_141126d70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126d70

// @f4 0x141126dc0
namespace f4m_141126dc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126dc0

// @f4 0x141126e10
namespace f4m_141126e10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126e10

// @f4 0x141126e60
namespace f4m_141126e60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126e60

// @f4 0x141126eb0
namespace f4m_141126eb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126eb0

// @f4 0x141126f00
namespace f4m_141126f00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126f00

// @f4 0x141126f50
namespace f4m_141126f50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126f50

// @f4 0x141126fa0
namespace f4m_141126fa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141126fa0

// @f4 0x141126ff0
namespace f4m_141126ff0 {
// FUN_141126ff0: deleting destructor of the auto-registered creator for flank combat pathing
// requests. Unwinds to IBSTCreator<BSPathingRequest>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class BSPathingRequest;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class FlankPathingRequestCreator : public IBSTCreator<BSPathingRequest>
{
public:
    FlankPathingRequestCreator* FUN_141126ff0(unsigned int a_flags);
};

FlankPathingRequestCreator* FlankPathingRequestCreator::FUN_141126ff0(unsigned int a_flags)
{
    this->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141126ff0
