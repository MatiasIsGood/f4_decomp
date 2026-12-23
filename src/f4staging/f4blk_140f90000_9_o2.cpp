// src/f4staging/f4blk_140f90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include <cstdint>

// @f4 0x140f99010
namespace f4m_140f99010 {
uint64_t FUN_141b107a0(uint64_t, uint32_t, uint32_t);

uint32_t FUN_140f99010(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    FUN_141b107a0(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_140f99010

// @f4 0x140f99060
namespace f4m_140f99060 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac6b68;
extern SingletonSource DAT_145ad69f0;
Singleton* FUN_140f96790(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99060()
{
    if (!DAT_145ac6b68)
        DAT_145ac6b68 = FUN_140f96790(&DAT_145ad69f0);
}
}   // namespace f4m_140f99060

// @f4 0x140f990a0
namespace f4m_140f990a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* FUN_1416a65b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f990a0()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = FUN_1416a65b0(&DAT_145ad6920);
}
}   // namespace f4m_140f990a0

// @f4 0x140f990d0
namespace f4m_140f990d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac72f8;
extern SingletonSource DAT_145ad6930;
Singleton* FUN_140f8c370(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f990d0()
{
    if (!DAT_145ac72f8)
        DAT_145ac72f8 = FUN_140f8c370(&DAT_145ad6930);
}
}   // namespace f4m_140f990d0

// @f4 0x140f99100
namespace f4m_140f99100 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* FUN_140833330(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99100()
{
    if (!DAT_145a59060)
        DAT_145a59060 = FUN_140833330(&DAT_145ad6950);
}
}   // namespace f4m_140f99100

// @f4 0x140f99130
namespace f4m_140f99130 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* FUN_140f9abd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99130()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = FUN_140f9abd0(&DAT_145ad6940);
}
}   // namespace f4m_140f99130

// @f4 0x140f99160
namespace f4m_140f99160 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a590b0;
extern SingletonSource DAT_145ad6960;
Singleton* FUN_1408348e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99160()
{
    if (!DAT_145a590b0)
        DAT_145a590b0 = FUN_1408348e0(&DAT_145ad6960);
}
}   // namespace f4m_140f99160

// @f4 0x140f99190
namespace f4m_140f99190 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6908;
extern SingletonSource DAT_145ad6970;
Singleton* FUN_140f9b630(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99190()
{
    if (!DAT_145ad6908)
        DAT_145ad6908 = FUN_140f9b630(&DAT_145ad6970);
}
}   // namespace f4m_140f99190

// @f4 0x140f991c0
namespace f4m_140f991c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d6e08;
extern SingletonSource DAT_145ad6980;
Singleton* FUN_140f9bc80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f991c0()
{
    if (!DAT_1459d6e08)
        DAT_1459d6e08 = FUN_140f9bc80(&DAT_145ad6980);
}
}   // namespace f4m_140f991c0

// @f4 0x140f991f0
namespace f4m_140f991f0 {
extern "C" void FUN_141701a40(void* self);
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* DAT_145ad6990;

extern "C" void FUN_140f991f0()
{
    if (DAT_145ad6910 == nullptr) {
        void* obj = &DAT_145ad6990;
        FUN_141701a40(obj);
        DAT_145ad6910 = obj;
        DAT_145ad6990 = &DAT_142d51528;
    }
}
}   // namespace f4m_140f991f0

// @f4 0x140f99240
namespace f4m_140f99240 {
struct FormRegistry;
struct Form;

extern FormRegistry DAT_145ad69f0;
extern Form* DAT_145ac6b68;
extern Form* FUN_140f96790(FormRegistry* registry);

void FUN_140f99240() {
    if (!DAT_145ac6b68) {
        DAT_145ac6b68 = FUN_140f96790(&DAT_145ad69f0);
    }
}
}   // namespace f4m_140f99240

// @f4 0x140f99270
namespace f4m_140f99270 {
union State
{
    volatile __int64 value;
    uint32_t halves[2];
};

extern void* DAT_145ad6210;
extern unsigned char DAT_142d51758[];
extern unsigned char DAT_142d51768[];
extern unsigned char DAT_14379b72c[];
extern void* DAT_145ad69a0;
extern void* DAT_145ad69a8;
extern void* DAT_145ad69c4;
extern uint32_t DAT_145ad69cc;
extern volatile uint32_t DAT_145ad69ec;
extern void* DAT_145ad69d0;
extern void* DAT_145ad69e0;
extern State DAT_145ad69e8;

void FUN_140f99270(void)
{
    if (DAT_145ad6210 == nullptr) {
        __int64 zero = 0;
        void* v1 = DAT_142d51758;
        void* v2 = &DAT_145ad69a0;
        void* v4 = DAT_14379b72c;
        DAT_145ad69a0 = v1;
        DAT_145ad6210 = v2;
        DAT_145ad69a8 = DAT_142d51768;
        DAT_145ad69e8.halves[0] = (uint32_t)zero;
        DAT_145ad69d0 = v4;
        DAT_145ad69c4 = (void*)zero;
        DAT_145ad69cc = (uint32_t)zero;
        DAT_145ad69e0 = (void*)zero;
        DAT_145ad69ec = (uint32_t)zero;
        DAT_145ad69e8.value;
        DAT_145ad6210 = v2;
    }
}
}   // namespace f4m_140f99270

// @f4 0x140f992f0
namespace f4m_140f992f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* FUN_1416a65b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f992f0()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = FUN_1416a65b0(&DAT_145ad6920);
}
}   // namespace f4m_140f992f0

// @f4 0x140f99320
namespace f4m_140f99320 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac72f8;
extern SingletonSource DAT_145ad6930;
Singleton* FUN_140f8c370(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99320()
{
    if (!DAT_145ac72f8)
        DAT_145ac72f8 = FUN_140f8c370(&DAT_145ad6930);
}
}   // namespace f4m_140f99320

// @f4 0x140f99350
namespace f4m_140f99350 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* FUN_140833330(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99350()
{
    if (!DAT_145a59060)
        DAT_145a59060 = FUN_140833330(&DAT_145ad6950);
}
}   // namespace f4m_140f99350

// @f4 0x140f99380
namespace f4m_140f99380 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* FUN_140f9abd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99380()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = FUN_140f9abd0(&DAT_145ad6940);
}
}   // namespace f4m_140f99380

// @f4 0x140f993b0
namespace f4m_140f993b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a590b0;
extern SingletonSource DAT_145ad6960;
Singleton* FUN_1408348e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f993b0()
{
    if (!DAT_145a590b0)
        DAT_145a590b0 = FUN_1408348e0(&DAT_145ad6960);
}
}   // namespace f4m_140f993b0

// @f4 0x140f993e0
namespace f4m_140f993e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6908;
extern SingletonSource DAT_145ad6970;
Singleton* FUN_140f9b630(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f993e0()
{
    if (!DAT_145ad6908)
        DAT_145ad6908 = FUN_140f9b630(&DAT_145ad6970);
}
}   // namespace f4m_140f993e0

// @f4 0x140f99410
namespace f4m_140f99410 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d6e08;
extern SingletonSource DAT_145ad6980;
Singleton* FUN_140f9bc80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140f99410()
{
    if (!DAT_1459d6e08)
        DAT_1459d6e08 = FUN_140f9bc80(&DAT_145ad6980);
}
}   // namespace f4m_140f99410

// @f4 0x140f99440
namespace f4m_140f99440 {
extern "C" void FUN_141701a40(void* self);
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* DAT_145ad6990;

extern "C" void FUN_140f99440()
{
    if (DAT_145ad6910 == nullptr) {
        void* obj = &DAT_145ad6990;
        FUN_141701a40(obj);
        DAT_145ad6910 = obj;
        DAT_145ad6990 = &DAT_142d51528;
    }
}
}   // namespace f4m_140f99440

// @f4 0x140f99490
namespace f4m_140f99490 {
extern void* DAT_1459db6a8;
extern void* DAT_145ad6920;
extern void* DAT_145b06900;

void* FUN_1416a65b0(void* aManager);

void FUN_140f99490()
{
    if (DAT_1459db6a8 == 0)
    {
        DAT_1459db6a8 = FUN_1416a65b0(&DAT_145ad6920);
    }
    DAT_145b06900 = DAT_1459db6a8;
}
}   // namespace f4m_140f99490

// @f4 0x140f994c0
namespace f4m_140f994c0 {
extern void* DAT_145a59060;
extern void* DAT_145ad6950;
extern void* DAT_145b067d8;

void* FUN_140833330(void* aManager);

void FUN_140f994c0()
{
    if (DAT_145a59060 == 0)
    {
        DAT_145a59060 = FUN_140833330(&DAT_145ad6950);
    }
    DAT_145b067d8 = DAT_145a59060;
}
}   // namespace f4m_140f994c0

// @f4 0x140f994f0
namespace f4m_140f994f0 {
extern unsigned char DAT_145ad6940[];
extern void* DAT_145ad6900;
extern void* DAT_145b06908;

void* FUN_140f9abd0(const void* source);

void FUN_140f994f0()
{
    void* instance = DAT_145ad6900;
    if (instance == 0)
    {
        instance = FUN_140f9abd0(&DAT_145ad6940);
        DAT_145ad6900 = instance;
    }
    DAT_145b06908 = instance;
}
}   // namespace f4m_140f994f0

// @f4 0x140f99520
namespace f4m_140f99520 {
extern void* DAT_145a590b0;
extern void* DAT_145ad6960;
extern void* DAT_145b067e0;

void* FUN_1408348e0(void* aManager);

void FUN_140f99520()
{
    if (DAT_145a590b0 == 0)
    {
        DAT_145a590b0 = FUN_1408348e0(&DAT_145ad6960);
    }
    DAT_145b067e0 = DAT_145a590b0;
}
}   // namespace f4m_140f99520

// @f4 0x140f99550
namespace f4m_140f99550 {
extern void* DAT_145ad6908;
extern void* DAT_145ad6970;
extern void* DAT_145b06910;

void* FUN_140f9b630(void* aManager);

void FUN_140f99550()
{
    if (DAT_145ad6908 == 0)
    {
        DAT_145ad6908 = FUN_140f9b630(&DAT_145ad6970);
    }
    DAT_145b06910 = DAT_145ad6908;
}
}   // namespace f4m_140f99550

// @f4 0x140f99580
namespace f4m_140f99580 {
extern void* DAT_1459d6e08;
extern void* DAT_145ad6980;
extern void* DAT_145b06918;

void* FUN_140f9bc80(void* aManager);

void FUN_140f99580()
{
    if (DAT_1459d6e08 == 0)
    {
        DAT_1459d6e08 = FUN_140f9bc80(&DAT_145ad6980);
    }
    DAT_145b06918 = DAT_1459d6e08;
}
}   // namespace f4m_140f99580

// @f4 0x140f995b0
namespace f4m_140f995b0 {
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* DAT_145b04738;
extern "C" char DAT_145ad6990;
extern "C" void FUN_141701a40(void* self);

extern "C" void FUN_140f995b0()
{
    void* p = DAT_145ad6910;
    if (p == nullptr) {
        char* obj = &DAT_145ad6990;
        FUN_141701a40(obj);
        *reinterpret_cast<void**>(obj) = &DAT_142d51528;
        DAT_145ad6910 = obj;
        DAT_145b04738 = obj;
        return;
    }
    DAT_145b04738 = p;
}
}   // namespace f4m_140f995b0

// @f4 0x140f99620
namespace f4m_140f99620 {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* g_145ac6b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM::KillSDM()
{
    if (g_145ac6b68) {
        g_145ac6b68->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        g_145ac6b68 = nullptr;
    }
}
}   // namespace f4m_140f99620

// @f4 0x140f99650
namespace f4m_140f99650 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* g_145ad6210;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM::KillSDM()
{
    if (g_145ad6210) {
        g_145ad6210->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        g_145ad6210 = nullptr;
    }
}
}   // namespace f4m_140f99650

// @f4 0x140f99680
namespace f4m_140f99680 {
extern void* DAT_145ac72f8;
void FUN_140f8c390(void*);

void FUN_140f99680()
{
    if (DAT_145ac72f8 != 0)
    {
        FUN_140f8c390(DAT_145ac72f8);
        DAT_145ac72f8 = 0;
    }
}
}   // namespace f4m_140f99680

// @f4 0x140f996b0
namespace f4m_140f996b0 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSAlignBoneModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDM::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f996b0

// @f4 0x140f996e0
namespace f4m_140f996e0 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSDirectAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDM::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f996e0

// @f4 0x140f99710
namespace f4m_140f99710 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* g_145a590b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSLookAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDM::KillSDM()
{
    if (g_145a590b0) {
        g_145a590b0->~BSLookAtModifierInterface();
        g_145a590b0 = nullptr;
    }
}
}   // namespace f4m_140f99710

// @f4 0x140f99740
namespace f4m_140f99740 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* g_145ad6908;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSPassByTargetTriggerModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDM::KillSDM()
{
    if (g_145ad6908) {
        g_145ad6908->~BSPassByTargetTriggerModifierInterface();
        g_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f99740

// @f4 0x140f99770
namespace f4m_140f99770 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* g_145ad6910;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDM::KillSDM()
{
    if (g_145ad6910) {
        g_145ad6910->~Anonymous_namespace_BSRagdollDriverInterface();
        g_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f99770

// @f4 0x140f997a0
namespace f4m_140f997a0 {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* g_145ac6b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase::KillSDM()
{
    if (g_145ac6b68) {
        g_145ac6b68->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        g_145ac6b68 = nullptr;
    }
}
}   // namespace f4m_140f997a0

// @f4 0x140f997d0
namespace f4m_140f997d0 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* g_145ad6210;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase::KillSDM()
{
    if (g_145ad6210) {
        g_145ad6210->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        g_145ad6210 = nullptr;
    }
}
}   // namespace f4m_140f997d0

// @f4 0x140f99800
namespace f4m_140f99800 {
extern void* DAT_145ac72f8;
void FUN_140f8c390(void*);

void FUN_140f99800()
{
    if (DAT_145ac72f8 != 0)
    {
        FUN_140f8c390(DAT_145ac72f8);
        DAT_145ac72f8 = 0;
    }
}
}   // namespace f4m_140f99800

// @f4 0x140f99830
namespace f4m_140f99830 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>
struct BSAlignBoneModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDMBase::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f99830

// @f4 0x140f99860
namespace f4m_140f99860 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>
struct BSDirectAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDMBase::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f99860

// @f4 0x140f99890
namespace f4m_140f99890 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* g_145a590b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>
struct BSLookAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDMBase::KillSDM()
{
    if (g_145a590b0) {
        g_145a590b0->~BSLookAtModifierInterface();
        g_145a590b0 = nullptr;
    }
}
}   // namespace f4m_140f99890

// @f4 0x140f998c0
namespace f4m_140f998c0 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* g_145ad6908;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>
struct BSPassByTargetTriggerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDMBase::KillSDM()
{
    if (g_145ad6908) {
        g_145ad6908->~BSPassByTargetTriggerModifierInterface();
        g_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f998c0

// @f4 0x140f998f0
namespace f4m_140f998f0 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* g_145ad6910;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSRagdollDriverInterface>>>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDMBase::KillSDM()
{
    if (g_145ad6910) {
        g_145ad6910->~Anonymous_namespace_BSRagdollDriverInterface();
        g_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f998f0

// @f4 0x140f99920
namespace f4m_140f99920 {
extern "C" void* DAT_145a59060;
extern "C" uint64_t DAT_145b067d8;

extern "C" void FUN_140f99920()
{
    void* obj = DAT_145a59060;
    DAT_145b067d8 = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f99920

// @f4 0x140f99960
namespace f4m_140f99960 {
extern unsigned __int64 DAT_145ad6900; // static buffer instance pointer
extern unsigned __int64 DAT_145b06908; // singleton instance pointer

// src: PDB 1.10.155 — BSIDirectAtModifierSingleton
struct BSIDirectAtModifierSingleton
{
    virtual ~BSIDirectAtModifierSingleton() {}
};

void FUN_140f99960()
{
    BSIDirectAtModifierSingleton* instance = (BSIDirectAtModifierSingleton*)DAT_145ad6900;
    DAT_145b06908 = 0;
    if (instance != nullptr)
    {
        instance->~BSIDirectAtModifierSingleton();
        DAT_145ad6900 = 0;
    }
}
}   // namespace f4m_140f99960

// @f4 0x140f999a0
namespace f4m_140f999a0 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a590b0;  // the cached result
extern void* DAT_145b067e0;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a590b0). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void FUN_140f999a0()
{
    LazyResult* result = DAT_145a590b0;
    DAT_145b067e0 = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a590b0 = 0;
    }
}
}   // namespace f4m_140f999a0

// @f4 0x140f999e0
namespace f4m_140f999e0 {
extern "C" void* DAT_145ad6908;
extern "C" uint64_t DAT_145b06910;

extern "C" void FUN_140f999e0()
{
    void* obj = DAT_145ad6908;
    DAT_145b06910 = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f999e0

// @f4 0x140f99a20
namespace f4m_140f99a20 {
extern "C" void* DAT_145ad6910;
extern "C" uint64_t DAT_145b04738;

extern "C" void FUN_140f99a20()
{
    void* obj = DAT_145ad6910;
    DAT_145b04738 = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f99a20

// @f4 0x140f99a60
namespace f4m_140f99a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140f99a60()
{
}
}   // namespace f4m_140f99a60

// @f4 0x140f99d40
namespace f4m_140f99d40 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140f99d40(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140f99d40

// @f4 0x140f99dc0
namespace f4m_140f99dc0 {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

void FUN_140f99dc0(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        FUN_141b138c0(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_140f99dc0

// @f4 0x140f99e40
namespace f4m_140f99e40 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140f99e40(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140f99e40

// @f4 0x140f99ed0
namespace f4m_140f99ed0 {
extern "C" uint8_t* FUN_141b13790(void* alloc, uint32_t sz);

void* FUN_140f99ed0(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 768) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 768);
        } else {
            blk = FUN_141b13790(pool, 776);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 768) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 768;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 24;
    return res;
}
}   // namespace f4m_140f99ed0

// @f4 0x140f99f60
namespace f4m_140f99f60 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140f99f60(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x300) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x308);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace f4m_140f99f60

// @f4 0x140f99ff0
namespace f4m_140f99ff0 {
struct PoolBlock_140f99ff0
{
    void* items[32];
    PoolBlock_140f99ff0* next;
};

struct BlockPool_140f99ff0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140f99ff0** tailLink;
    PoolBlock_140f99ff0* current;
    PoolBlock_140f99ff0* freeList;
    void** cursor;
    PoolBlock_140f99ff0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140f99ff0* pool, size_t size);

void** FUN_140f99ff0(BlockPool_140f99ff0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140f99ff0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140f99ff0*)FUN_141b138a0(pool, sizeof(PoolBlock_140f99ff0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140f99ff0
