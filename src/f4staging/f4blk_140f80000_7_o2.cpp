// src/f4staging/f4blk_140f80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140f87040
namespace f4m_140f87040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVUncullFurnitureBoneHandler@@)
class UncullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullFurnitureBoneHandler() {}
};

// src: RTTI (slot 0 of UncullFurnitureBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullFurnitureBoneHandler* object, unsigned int flags)
{
    object->UncullFurnitureBoneHandler::~UncullFurnitureBoneHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87040

// @f4 0x140f87090
namespace f4m_140f87090 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVUncullWeaponsHandler@@)
class UncullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UncullWeaponsHandler() {}
};

// src: RTTI (slot 0 of UncullWeaponsHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UncullWeaponsHandler* object, unsigned int flags)
{
    object->UncullWeaponsHandler::~UncullWeaponsHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87090

// @f4 0x140f870e0
namespace f4m_140f870e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVUpdateSightedHandler@@)
class UpdateSightedHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UpdateSightedHandler() {}
};

// src: RTTI (slot 0 of UpdateSightedHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UpdateSightedHandler* object, unsigned int flags)
{
    object->UpdateSightedHandler::~UpdateSightedHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f870e0

// @f4 0x140f87130
namespace f4m_140f87130 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVUseStealthBoyHandler@@)
class UseStealthBoyHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UseStealthBoyHandler() {}
};

// src: RTTI (slot 0 of UseStealthBoyHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UseStealthBoyHandler* object, unsigned int flags)
{
    object->UseStealthBoyHandler::~UseStealthBoyHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87130

// @f4 0x140f87180
namespace f4m_140f87180 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVUseStimpakHandler@@)
class UseStimpakHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~UseStimpakHandler() {}
};

// src: RTTI (slot 0 of UseStimpakHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(UseStimpakHandler* object, unsigned int flags)
{
    object->UseStimpakHandler::~UseStimpakHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87180

// @f4 0x140f871d0
namespace f4m_140f871d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVVoiceSpellCastHandler@@)
class VoiceSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~VoiceSpellCastHandler() {}
};

// src: RTTI (slot 0 of VoiceSpellCastHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VoiceSpellCastHandler* object, unsigned int flags)
{
    object->VoiceSpellCastHandler::~VoiceSpellCastHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f871d0

// @f4 0x140f87220
namespace f4m_140f87220 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVVoiceSpellFireHandler@@)
class VoiceSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~VoiceSpellFireHandler() {}
};

// src: RTTI (slot 0 of VoiceSpellFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VoiceSpellFireHandler* object, unsigned int flags)
{
    object->VoiceSpellFireHandler::~VoiceSpellFireHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87220

// @f4 0x140f87270
namespace f4m_140f87270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponAttachHandler@@)
class WeaponAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponAttachHandler() {}
};

// src: RTTI (slot 0 of WeaponAttachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponAttachHandler* object, unsigned int flags)
{
    object->WeaponAttachHandler::~WeaponAttachHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87270

// @f4 0x140f872c0
namespace f4m_140f872c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponBeginDrawHandler@@)
class WeaponBeginDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponBeginDrawHandler() {}
};

// src: RTTI (slot 0 of WeaponBeginDrawHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponBeginDrawHandler* object, unsigned int flags)
{
    object->WeaponBeginDrawHandler::~WeaponBeginDrawHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f872c0

// @f4 0x140f87310
namespace f4m_140f87310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponBeginSheatheHandler@@)
class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponBeginSheatheHandler() {}
};

// src: RTTI (slot 0 of WeaponBeginSheatheHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponBeginSheatheHandler* object, unsigned int flags)
{
    object->WeaponBeginSheatheHandler::~WeaponBeginSheatheHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87310

// @f4 0x140f87360
namespace f4m_140f87360 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponDetachHandler@@)
class WeaponDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponDetachHandler() {}
};

// src: RTTI (slot 0 of WeaponDetachHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponDetachHandler* object, unsigned int flags)
{
    object->WeaponDetachHandler::~WeaponDetachHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87360

// @f4 0x140f873b0
namespace f4m_140f873b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponDrawHandler@@)
class WeaponDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponDrawHandler() {}
};

// src: RTTI (slot 0 of WeaponDrawHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponDrawHandler* object, unsigned int flags)
{
    object->WeaponDrawHandler::~WeaponDrawHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f873b0

// @f4 0x140f87400
namespace f4m_140f87400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponFireHandler@@)
class WeaponFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponFireHandler() {}
};

// src: RTTI (slot 0 of WeaponFireHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponFireHandler* object, unsigned int flags)
{
    object->WeaponFireHandler::~WeaponFireHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87400

// @f4 0x140f87450
namespace f4m_140f87450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponSheatheHandler@@)
class WeaponSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponSheatheHandler() {}
};

// src: RTTI (slot 0 of WeaponSheatheHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponSheatheHandler* object, unsigned int flags)
{
    object->WeaponSheatheHandler::~WeaponSheatheHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f87450

// @f4 0x140f874a0
namespace f4m_140f874a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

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

// src: RTTI (.?AVWeaponSwingHandler@@)
class WeaponSwingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~WeaponSwingHandler() {}
};

// src: RTTI (slot 0 of WeaponSwingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponSwingHandler* object, unsigned int flags)
{
    object->WeaponSwingHandler::~WeaponSwingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f874a0

// @f4 0x140f874f0
namespace f4m_140f874f0 {
struct MemoryManager;

struct ActorStringHandler
{
    const void* vtable;
};

extern const void* DAT_142d4be60[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ActorStringHandler* FUN_140f874f0(ActorStringHandler* handler, uint32_t destructionFlags)
{
    handler->vtable = DAT_142d4be60;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, handler, false);
    }
    return handler;
}
}   // namespace f4m_140f874f0

// @f4 0x140f87560
namespace f4m_140f87560 {
struct FixedString
{
    const char* text;
};

struct EventContext;
struct EventSource;

struct EventBinding
{
    FixedString name;
    EventSource* source;
    EventContext* context;
};

void FUN_141b41d70(FixedString* destination, const FixedString& source);

void FUN_140f87560(EventBinding* binding, EventContext* context, const FixedString& name,
    EventSource* const& source)
{
    if (binding)
    {
        FUN_141b41d70(&binding->name, name);
        binding->source = source;
        binding->context = context;
    }
}
}   // namespace f4m_140f87560

// @f4 0x140f875b0
namespace f4m_140f875b0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c3d0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f875b0 {
    void* vtbl;
    int refcount;
};

Handler140f875b0* FUN_140f875b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f875b0* p = (Handler140f875b0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c3d0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f875b0

// @f4 0x140f87610
namespace f4m_140f87610 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c478;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87610 {
    void* vtbl;
    int refcount;
};

Handler140f87610* FUN_140f87610()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87610* p = (Handler140f87610*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c478;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87610

// @f4 0x140f87670
namespace f4m_140f87670 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class AlertStateChangeHandler
{
public:
    AlertStateChangeHandler() : state(0) {}
    virtual ~AlertStateChangeHandler();

private:
    uint32_t state;
};

AlertStateChangeHandler* FUN_140f87670()
{
    void* memory = Allocate(sizeof(AlertStateChangeHandler));
    return memory ? new (memory) AlertStateChangeHandler : 0;
}
}   // namespace f4m_140f87670

// @f4 0x140f876d0
namespace f4m_140f876d0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c4c0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f876d0 {
    void* vtbl;
    int refcount;
};

Handler140f876d0* FUN_140f876d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f876d0* p = (Handler140f876d0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c4c0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f876d0

// @f4 0x140f87730
namespace f4m_140f87730 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c6e8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87730 {
    void* vtbl;
    int refcount;
};

Handler140f87730* FUN_140f87730()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87730* p = (Handler140f87730*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c6e8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87730

// @f4 0x140f87790
namespace f4m_140f87790 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c700;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87790 {
    void* vtbl;
    int refcount;
};

Handler140f87790* FUN_140f87790()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87790* p = (Handler140f87790*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c700;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87790

// @f4 0x140f877f0
namespace f4m_140f877f0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c6d0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f877f0 {
    void* vtbl;
    int refcount;
};

Handler140f877f0* FUN_140f877f0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f877f0* p = (Handler140f877f0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c6d0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f877f0

// @f4 0x140f87850
namespace f4m_140f87850 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c4a8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87850 {
    void* vtbl;
    int refcount;
};

Handler140f87850* FUN_140f87850()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87850* p = (Handler140f87850*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c4a8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87850

// @f4 0x140f878b0
namespace f4m_140f878b0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c640;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f878b0 {
    void* vtbl;
    int refcount;
};

Handler140f878b0* FUN_140f878b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f878b0* p = (Handler140f878b0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c640;
        return p;
    }
    return p;
}
}   // namespace f4m_140f878b0

// @f4 0x140f87910
namespace f4m_140f87910 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c628;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87910 {
    void* vtbl;
    int refcount;
};

Handler140f87910* FUN_140f87910()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87910* p = (Handler140f87910*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c628;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87910

// @f4 0x140f87970
namespace f4m_140f87970 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c028;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87970 {
    void* vtbl;
    int refcount;
};

Handler140f87970* FUN_140f87970()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87970* p = (Handler140f87970*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c028;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87970

// @f4 0x140f879d0
namespace f4m_140f879d0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c2f8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f879d0 {
    void* vtbl;
    int refcount;
};

Handler140f879d0* FUN_140f879d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f879d0* p = (Handler140f879d0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c2f8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f879d0

// @f4 0x140f87a30
namespace f4m_140f87a30 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c310;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87a30 {
    void* vtbl;
    int refcount;
};

Handler140f87a30* FUN_140f87a30()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87a30* p = (Handler140f87a30*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c310;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87a30

// @f4 0x140f87a90
namespace f4m_140f87a90 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c9d0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87a90 {
    void* vtbl;
    int refcount;
};

Handler140f87a90* FUN_140f87a90()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87a90* p = (Handler140f87a90*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c9d0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87a90

// @f4 0x140f87af0
namespace f4m_140f87af0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c7f0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87af0 {
    void* vtbl;
    int refcount;
};

Handler140f87af0* FUN_140f87af0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87af0* p = (Handler140f87af0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c7f0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87af0

// @f4 0x140f87b50
namespace f4m_140f87b50 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c808;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87b50 {
    void* vtbl;
    int refcount;
};

Handler140f87b50* FUN_140f87b50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87b50* p = (Handler140f87b50*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c808;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87b50

// @f4 0x140f87bb0
namespace f4m_140f87bb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AttackStateChangeHandler2
{
    virtual ~AttackStateChangeHandler2();
    uint32_t referenceCount;
    AttackStateChangeHandler2() : referenceCount(0) {}
};

AttackStateChangeHandler2* FUN_140f87bb0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(AttackStateChangeHandler2), 0, false);
    return memory ? new (memory) AttackStateChangeHandler2 : 0;
}
}   // namespace f4m_140f87bb0

// @f4 0x140f87c10
namespace f4m_140f87c10 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c838;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87c10 {
    void* vtbl;
    int refcount;
};

Handler140f87c10* FUN_140f87c10()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87c10* p = (Handler140f87c10*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c838;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87c10

// @f4 0x140f87c70
namespace f4m_140f87c70 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c850;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87c70 {
    void* vtbl;
    int refcount;
};

Handler140f87c70* FUN_140f87c70()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87c70* p = (Handler140f87c70*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c850;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87c70

// @f4 0x140f87cd0
namespace f4m_140f87cd0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c7d8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87cd0 {
    void* vtbl;
    int refcount;
};

Handler140f87cd0* FUN_140f87cd0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87cd0* p = (Handler140f87cd0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c7d8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87cd0

// @f4 0x140f87d30
namespace f4m_140f87d30 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4bec0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87d30 {
    void* vtbl;
    int refcount;
};

Handler140f87d30* FUN_140f87d30()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87d30* p = (Handler140f87d30*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4bec0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87d30

// @f4 0x140f87d90
namespace f4m_140f87d90 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4bea8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87d90 {
    void* vtbl;
    int refcount;
};

Handler140f87d90* FUN_140f87d90()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87d90* p = (Handler140f87d90*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4bea8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87d90

// @f4 0x140f87df0
namespace f4m_140f87df0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4be90;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87df0 {
    void* vtbl;
    int refcount;
};

Handler140f87df0* FUN_140f87df0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87df0* p = (Handler140f87df0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4be90;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87df0

// @f4 0x140f87e50
namespace f4m_140f87e50 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4ca60;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87e50 {
    void* vtbl;
    int refcount;
};

Handler140f87e50* FUN_140f87e50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87e50* p = (Handler140f87e50*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4ca60;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87e50

// @f4 0x140f87eb0
namespace f4m_140f87eb0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4ca90;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87eb0 {
    void* vtbl;
    int refcount;
};

Handler140f87eb0* FUN_140f87eb0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87eb0* p = (Handler140f87eb0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4ca90;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87eb0

// @f4 0x140f87f10
namespace f4m_140f87f10 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4caa8;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87f10 {
    void* vtbl;
    int refcount;
};

Handler140f87f10* FUN_140f87f10()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87f10* p = (Handler140f87f10*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4caa8;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87f10

// @f4 0x140f87f70
namespace f4m_140f87f70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class Actor;
class BSFixedString;

// Animation-event handler interface with an intrusive reference count.
template <class Owner, class Key>
class IHandlerFunctor
{
public:
    IHandlerFunctor() : refCount(0) {}
    virtual ~IHandlerFunctor() {}
    virtual bool Handle(Owner* owner, const Key& key) = 0;

    uint32_t refCount;  // 0x08
};

// Handler that stops the awake sound.
class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
    bool Handle(Actor* owner, const BSFixedString& key);

    void* operator new(size_t size) { return GameHeapAllocate(size); }
};

// BSTDerivedCreator<AwakeSoundStopHandler, IHandlerFunctor<Actor, BSFixedString>>.
class AwakeSoundStopHandlerCreator
{
public:
    IHandlerFunctor<Actor, BSFixedString>* FUN_140f87f70();
};

// Creates a new handler on the game heap.
IHandlerFunctor<Actor, BSFixedString>* AwakeSoundStopHandlerCreator::FUN_140f87f70()
{
    return new AwakeSoundStopHandler;
}
}   // namespace f4m_140f87f70

// @f4 0x140f87fd0
namespace f4m_140f87fd0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern char DAT_142d4c0a0;                 // ??_7FlightActionReleaseHandler@@6B@

extern void FUN_141b0f450(BSSpinLock*, int*);
extern void* FUN_141b0efd0(BSSpinLock*, int, int, int);

// Allocated object: vtable + refcount (0x10 bytes).
struct Handler140f87fd0 {
    void* vtbl;
    int refcount;
};

Handler140f87fd0* FUN_140f87fd0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Handler140f87fd0* p = (Handler140f87fd0*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
    if (p) {
        p->refcount = 0;
        p->vtbl = &DAT_142d4c0a0;
        return p;
    }
    return p;
}
}   // namespace f4m_140f87fd0
