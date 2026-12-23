// src/f4staging/f4blk_140f80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f8b010
namespace f4m_140f8b010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CameraShakeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b010

// @f4 0x140f8b030
namespace f4m_140f8b030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b030

// @f4 0x140f8b050
namespace f4m_140f8b050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ChairFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b050

// @f4 0x140f8b070
namespace f4m_140f8b070 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullFurnitureBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b070

// @f4 0x140f8b090
namespace f4m_140f8b090 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class CullWeaponsHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b090

// @f4 0x140f8b0b0
namespace f4m_140f8b0b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathEmoteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b0b0

// @f4 0x140f8b0d0
namespace f4m_140f8b0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DeathStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b0d0

// @f4 0x140f8b0f0
namespace f4m_140f8b0f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DesyncInteractionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b0f0

// @f4 0x140f8b110
namespace f4m_140f8b110 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b110

// @f4 0x140f8b130
namespace f4m_140f8b130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b130

// @f4 0x140f8b150
namespace f4m_140f8b150 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DisableCollisionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b150

// @f4 0x140f8b170
namespace f4m_140f8b170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class DoNotInterruptAnimationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b170

// @f4 0x140f8b190
namespace f4m_140f8b190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EjectShellCasingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b190

// @f4 0x140f8b1b0
namespace f4m_140f8b1b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterBumperHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b1b0

// @f4 0x140f8b1d0
namespace f4m_140f8b1d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCharacterPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b1d0

// @f4 0x140f8b1f0
namespace f4m_140f8b1f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EnableCollisionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b1f0

// @f4 0x140f8b210
namespace f4m_140f8b210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class EndSummonAnimationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<EndSummonAnimationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b210

// @f4 0x140f8b230
namespace f4m_140f8b230 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FaceEmotionalIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FaceEmotionalIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b230

// @f4 0x140f8b250
namespace f4m_140f8b250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b250

// @f4 0x140f8b270
namespace f4m_140f8b270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionEntryEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b270

// @f4 0x140f8b290
namespace f4m_140f8b290 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionGrabHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b290

// @f4 0x140f8b2b0
namespace f4m_140f8b2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b2b0

// @f4 0x140f8b2d0
namespace f4m_140f8b2d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightActionReleaseHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b2d0

// @f4 0x140f8b2f0
namespace f4m_140f8b2f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCrashLandStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightCrashLandStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b2f0

// @f4 0x140f8b310
namespace f4m_140f8b310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightCruisingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightCruisingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b310

// @f4 0x140f8b330
namespace f4m_140f8b330 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightHoveringHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b330

// @f4 0x140f8b350
namespace f4m_140f8b350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b350

// @f4 0x140f8b370
namespace f4m_140f8b370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b370

// @f4 0x140f8b390
namespace f4m_140f8b390 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightLandingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b390

// @f4 0x140f8b3b0
namespace f4m_140f8b3b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightPerchingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b3b0

// @f4 0x140f8b3d0
namespace f4m_140f8b3d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class FlightTakeOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b3d0

// @f4 0x140f8b3f0
namespace f4m_140f8b3f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b3f0

// @f4 0x140f8b410
namespace f4m_140f8b410 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GetUpStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GetUpStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b410

// @f4 0x140f8b430
namespace f4m_140f8b430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class GunDownStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<GunDownStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b430

// @f4 0x140f8b450
namespace f4m_140f8b450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b450

// @f4 0x140f8b470
namespace f4m_140f8b470 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingOnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b470

// @f4 0x140f8b490
namespace f4m_140f8b490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOffHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingRotationOffHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b490

// @f4 0x140f8b4b0
namespace f4m_140f8b4b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HeadTrackingRotationOnHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b4b0

// @f4 0x140f8b4d0
namespace f4m_140f8b4d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HitFrameHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b4d0

// @f4 0x140f8b4f0
namespace f4m_140f8b4f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class HolotapeLoadedHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b4f0

// @f4 0x140f8b510
namespace f4m_140f8b510 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b510

// @f4 0x140f8b530
namespace f4m_140f8b530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleDialogueExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b530

// @f4 0x140f8b550
namespace f4m_140f8b550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class IdleFlavorHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b550

// @f4 0x140f8b570
namespace f4m_140f8b570 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class InterruptCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b570

// @f4 0x140f8b590
namespace f4m_140f8b590 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class JumpAnimEventHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b590

// @f4 0x140f8b5b0
namespace f4m_140f8b5b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillActorHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b5b0

// @f4 0x140f8b5d0
namespace f4m_140f8b5d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b5d0

// @f4 0x140f8b5f0
namespace f4m_140f8b5f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KillMoveStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b5f0

// @f4 0x140f8b610
namespace f4m_140f8b610 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b610

// @f4 0x140f8b630
namespace f4m_140f8b630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class KnockdownTargetHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b630

// @f4 0x140f8b650
namespace f4m_140f8b650 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b650

// @f4 0x140f8b670
namespace f4m_140f8b670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LeftHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b670

// @f4 0x140f8b690
namespace f4m_140f8b690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class LoopingActivateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b690

// @f4 0x140f8b6b0
namespace f4m_140f8b6b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MotionDrivenHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b6b0

// @f4 0x140f8b6d0
namespace f4m_140f8b6d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class MountDismountEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b6d0

// @f4 0x140f8b6f0
namespace f4m_140f8b6f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class NPCAttachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b6f0

// @f4 0x140f8b710
namespace f4m_140f8b710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class NPCDetachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b710

// @f4 0x140f8b730
namespace f4m_140f8b730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedAttackDialogueHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b730

// @f4 0x140f8b750
namespace f4m_140f8b750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PairedStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b750

// @f4 0x140f8b770
namespace f4m_140f8b770 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PerformActivationHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b770

// @f4 0x140f8b790
namespace f4m_140f8b790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PickNewIdleHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b790

// @f4 0x140f8b7b0
namespace f4m_140f8b7b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PipboyBootSequenceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PipboyBootSequenceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b7b0

// @f4 0x140f8b7d0
namespace f4m_140f8b7d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideEndHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b7d0

// @f4 0x140f8b7f0
namespace f4m_140f8b7f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PitchOverrideStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b7f0

// @f4 0x140f8b810
namespace f4m_140f8b810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerBedEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b810

// @f4 0x140f8b830
namespace f4m_140f8b830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerChairEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b830

// @f4 0x140f8b850
namespace f4m_140f8b850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b850

// @f4 0x140f8b870
namespace f4m_140f8b870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerFurnitureExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b870

// @f4 0x140f8b890
namespace f4m_140f8b890 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b890

// @f4 0x140f8b8b0
namespace f4m_140f8b8b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerSneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b8b0

// @f4 0x140f8b8d0
namespace f4m_140f8b8d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class PlayerTerminalEnterHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b8d0

// @f4 0x140f8b8f0
namespace f4m_140f8b8f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollAndGetUpHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b8f0

// @f4 0x140f8b910
namespace f4m_140f8b910 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RagdollStartHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b910

// @f4 0x140f8b930
namespace f4m_140f8b930 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReadyStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b930

// @f4 0x140f8b950
namespace f4m_140f8b950 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RecoilStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b950

// @f4 0x140f8b970
namespace f4m_140f8b970 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReevaluateGraphStateHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b970

// @f4 0x140f8b990
namespace f4m_140f8b990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RelaxedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b990

// @f4 0x140f8b9b0
namespace f4m_140f8b9b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadCompleteHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b9b0

// @f4 0x140f8b9d0
namespace f4m_140f8b9d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b9d0

// @f4 0x140f8b9f0
namespace f4m_140f8b9f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RemoveRagdollHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8b9f0

// @f4 0x140f8ba10
namespace f4m_140f8ba10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ba10

// @f4 0x140f8ba30
namespace f4m_140f8ba30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class RightHandSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ba30

// @f4 0x140f8ba50
namespace f4m_140f8ba50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SandManKillHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ba50

// @f4 0x140f8ba70
namespace f4m_140f8ba70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SightedStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ba70

// @f4 0x140f8ba90
namespace f4m_140f8ba90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SneakStateChangeHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8ba90

// @f4 0x140f8bab0
namespace f4m_140f8bab0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StaggeredStopHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bab0

// @f4 0x140f8bad0
namespace f4m_140f8bad0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bad0

// @f4 0x140f8baf0
namespace f4m_140f8baf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StartPCapVoiceHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8baf0

// @f4 0x140f8bb10
namespace f4m_140f8bb10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopFloatingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bb10

// @f4 0x140f8bb30
namespace f4m_140f8bb30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class StopMountCameraHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bb30

// @f4 0x140f8bb50
namespace f4m_140f8bb50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncDeferDeathHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bb50

// @f4 0x140f8bb70
namespace f4m_140f8bb70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class SyncEarlyExitHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bb70

// @f4 0x140f8bb90
namespace f4m_140f8bb90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bb90

// @f4 0x140f8bbb0
namespace f4m_140f8bbb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullFurnitureBoneHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bbb0

// @f4 0x140f8bbd0
namespace f4m_140f8bbd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UncullWeaponsHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bbd0

// @f4 0x140f8bbf0
namespace f4m_140f8bbf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UpdateSightedHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bbf0

// @f4 0x140f8bc10
namespace f4m_140f8bc10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStealthBoyHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bc10

// @f4 0x140f8bc30
namespace f4m_140f8bc30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class UseStimpakHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bc30

// @f4 0x140f8bc50
namespace f4m_140f8bc50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellCastHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bc50

// @f4 0x140f8bc70
namespace f4m_140f8bc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class VoiceSpellFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bc70

// @f4 0x140f8bc90
namespace f4m_140f8bc90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponAttachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bc90

// @f4 0x140f8bcb0
namespace f4m_140f8bcb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bcb0

// @f4 0x140f8bcd0
namespace f4m_140f8bcd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponBeginSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bcd0

// @f4 0x140f8bcf0
namespace f4m_140f8bcf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDetachHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bcf0

// @f4 0x140f8bd10
namespace f4m_140f8bd10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponDrawHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bd10

// @f4 0x140f8bd30
namespace f4m_140f8bd30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponFireHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bd30

// @f4 0x140f8bd50
namespace f4m_140f8bd50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSheatheHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bd50

// @f4 0x140f8bd70
namespace f4m_140f8bd70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class WeaponSwingHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bd70

// @f4 0x140f8bd90
namespace f4m_140f8bd90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

class ZeroPitchHandler;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AV?$IHandlerFunctor@VActor@@VBSFixedString@@@@)
template <>
class IHandlerFunctor<Actor, BSFixedString> : public BSIntrusiveRefCounted {
public:
    virtual ~IHandlerFunctor() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>* creator, IHandlerFunctor<Actor, BSFixedString>* object)
{
    delete object;
}
}   // namespace f4m_140f8bd90

// @f4 0x140f8bdb0
namespace f4m_140f8bdb0 {
struct TargetStruct
{
    uint8_t unk00[0x1d0];
    void* unk1d0;
};

struct ParamStruct
{
    uint8_t unk00[0x38];
    void* unk38;
};

extern "C" void* FUN_140f8bdb0(TargetStruct* self, ParamStruct* param)
{
    if (param != nullptr)
    {
        return param->unk38;
    }

    return self->unk1d0;
}
}   // namespace f4m_140f8bdb0

// @f4 0x140f8bdd0
namespace f4m_140f8bdd0 {
struct TargetStruct
{
    uint8_t unk00[0x1e0];
    void* unk1e0;
};

struct ParamStruct
{
    uint8_t unk00[0x48];
    void* unk48;
};

extern "C" void* FUN_140f8bdd0(TargetStruct* self, ParamStruct* param)
{
    if (param != nullptr)
    {
        return param->unk48;
    }

    return self->unk1e0;
}
}   // namespace f4m_140f8bdd0

// @f4 0x140f8bdf0
namespace f4m_140f8bdf0 {
// FUN_140f8bdf0: qword field getter at far offset 0x1b0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140f8bdf0(void* self) { return *(long long*)((char*)self + 0x1b0); }
}   // namespace f4m_140f8bdf0

// @f4 0x140f8be00
namespace f4m_140f8be00 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IHandlerFunctor<Actor,BSFixedString>>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entries)
{
    BSFixedStringIBSTCreatorIHandlerFunctorActorBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140f8be00

// @f4 0x140f8bee0
namespace f4m_140f8bee0 {
struct Ret {
    char m_pad_0x0[0x68];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140f8bee0() { return *(void**)((char*)FUN_14006b1f0() + 0x68); }
}   // namespace f4m_140f8bee0

// @f4 0x140f8bf70
namespace f4m_140f8bf70 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot220() {
    return FUN_14006b1f0()[68];
}
}   // namespace f4m_140f8bf70

// @f4 0x140f8bfa0
namespace f4m_140f8bfa0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_140f8bfa0(Arg* first, Arg* second);
};

void FUN_140f8c1d0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_140f8bfa0(Arg* first, Arg* second)
{
    FUN_140f8c1d0(&member, first, &second);
    return true;
}
}   // namespace f4m_140f8bfa0

// @f4 0x140f8bfc0
namespace f4m_140f8bfc0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_140f8c080(void* table, void* entries, uint32_t hash, void* entry);

void FUN_140f8bfc0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_140f8c080(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140f8bfc0
