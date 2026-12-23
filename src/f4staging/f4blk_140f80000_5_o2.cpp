// src/f4staging/f4blk_140f80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f85010
namespace f4m_140f85010 {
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

// src: RTTI (.?AVAwakeSoundResumeHandler@@)
class AwakeSoundResumeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundResumeHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundResumeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundResumeHandler* object, unsigned int flags)
{
    object->AwakeSoundResumeHandler::~AwakeSoundResumeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85010

// @f4 0x140f85060
namespace f4m_140f85060 {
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

// src: RTTI (.?AVAwakeSoundStopHandler@@)
class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~AwakeSoundStopHandler() {}
};

// src: RTTI (slot 0 of AwakeSoundStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AwakeSoundStopHandler* object, unsigned int flags)
{
    object->AwakeSoundStopHandler::~AwakeSoundStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85060

// @f4 0x140f850b0
namespace f4m_140f850b0 {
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

// src: RTTI (.?AVBedEnterHandler@@)
class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedEnterHandler() {}
};

// src: RTTI (slot 0 of BedEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BedEnterHandler* object, unsigned int flags)
{
    object->BedEnterHandler::~BedEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f850b0

// @f4 0x140f85100
namespace f4m_140f85100 {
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

// src: RTTI (.?AVBedFurnitureExitHandler@@)
class BedFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BedFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of BedFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BedFurnitureExitHandler* object, unsigned int flags)
{
    object->BedFurnitureExitHandler::~BedFurnitureExitHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85100

// @f4 0x140f85150
namespace f4m_140f85150 {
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

// src: RTTI (.?AVBowDrawnHandler@@)
class BowDrawnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowDrawnHandler() {}
};

// src: RTTI (slot 0 of BowDrawnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowDrawnHandler* object, unsigned int flags)
{
    object->BowDrawnHandler::~BowDrawnHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85150

// @f4 0x140f851a0
namespace f4m_140f851a0 {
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

// src: RTTI (.?AVBowReleaseHandler@@)
class BowReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowReleaseHandler() {}
};

// src: RTTI (slot 0 of BowReleaseHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowReleaseHandler* object, unsigned int flags)
{
    object->BowReleaseHandler::~BowReleaseHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f851a0

// @f4 0x140f851f0
namespace f4m_140f851f0 {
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

// src: RTTI (.?AVBowZoomStartHandler@@)
class BowZoomStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowZoomStartHandler() {}
};

// src: RTTI (slot 0 of BowZoomStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowZoomStartHandler* object, unsigned int flags)
{
    object->BowZoomStartHandler::~BowZoomStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f851f0

// @f4 0x140f85240
namespace f4m_140f85240 {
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

// src: RTTI (.?AVBowZoomStopHandler@@)
class BowZoomStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~BowZoomStopHandler() {}
};

// src: RTTI (slot 0 of BowZoomStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BowZoomStopHandler* object, unsigned int flags)
{
    object->BowZoomStopHandler::~BowZoomStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85240

// @f4 0x140f85290
namespace f4m_140f85290 {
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

// src: RTTI (.?AVCameraOverrideStartHandler@@)
class CameraOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraOverrideStartHandler() {}
};

// src: RTTI (slot 0 of CameraOverrideStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraOverrideStartHandler* object, unsigned int flags)
{
    object->CameraOverrideStartHandler::~CameraOverrideStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85290

// @f4 0x140f852e0
namespace f4m_140f852e0 {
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

// src: RTTI (.?AVCameraOverrideStopHandler@@)
class CameraOverrideStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraOverrideStopHandler() {}
};

// src: RTTI (slot 0 of CameraOverrideStopHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraOverrideStopHandler* object, unsigned int flags)
{
    object->CameraOverrideStopHandler::~CameraOverrideStopHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f852e0

// @f4 0x140f85330
namespace f4m_140f85330 {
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

// src: RTTI (.?AVCameraShakeHandler@@)
class CameraShakeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CameraShakeHandler() {}
};

// src: RTTI (slot 0 of CameraShakeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CameraShakeHandler* object, unsigned int flags)
{
    object->CameraShakeHandler::~CameraShakeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85330

// @f4 0x140f85380
namespace f4m_140f85380 {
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

// src: RTTI (.?AVChairEnterHandler@@)
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairEnterHandler() {}
};

// src: RTTI (slot 0 of ChairEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChairEnterHandler* object, unsigned int flags)
{
    object->ChairEnterHandler::~ChairEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85380

// @f4 0x140f853d0
namespace f4m_140f853d0 {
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

// src: RTTI (.?AVChairFurnitureExitHandler@@)
class ChairFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~ChairFurnitureExitHandler() {}
};

// src: RTTI (slot 0 of ChairFurnitureExitHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChairFurnitureExitHandler* object, unsigned int flags)
{
    object->ChairFurnitureExitHandler::~ChairFurnitureExitHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f853d0

// @f4 0x140f85420
namespace f4m_140f85420 {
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

// src: RTTI (.?AVCullFurnitureBoneHandler@@)
class CullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CullFurnitureBoneHandler() {}
};

// src: RTTI (slot 0 of CullFurnitureBoneHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CullFurnitureBoneHandler* object, unsigned int flags)
{
    object->CullFurnitureBoneHandler::~CullFurnitureBoneHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85420

// @f4 0x140f85470
namespace f4m_140f85470 {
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

// src: RTTI (.?AVCullWeaponsHandler@@)
class CullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~CullWeaponsHandler() {}
};

// src: RTTI (slot 0 of CullWeaponsHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CullWeaponsHandler* object, unsigned int flags)
{
    object->CullWeaponsHandler::~CullWeaponsHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85470

// @f4 0x140f854c0
namespace f4m_140f854c0 {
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

// src: RTTI (.?AVDeathEmoteHandler@@)
class DeathEmoteHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DeathEmoteHandler() {}
};

// src: RTTI (slot 0 of DeathEmoteHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeathEmoteHandler* object, unsigned int flags)
{
    object->DeathEmoteHandler::~DeathEmoteHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f854c0

// @f4 0x140f85510
namespace f4m_140f85510 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class Actor;
class BSFixedString;

template<class Receiver, class Event>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor() throw() {}
    IHandlerFunctor* FUN_140f85510(uint32_t flags);
};

template<>
IHandlerFunctor<Actor, BSFixedString>*
IHandlerFunctor<Actor, BSFixedString>::FUN_140f85510(uint32_t flags)
{
    this->IHandlerFunctor::~IHandlerFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f85510

// @f4 0x140f85560
namespace f4m_140f85560 {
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

// src: RTTI (.?AVDesyncInteractionHandler@@)
class DesyncInteractionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DesyncInteractionHandler() {}
};

// src: RTTI (slot 0 of DesyncInteractionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DesyncInteractionHandler* object, unsigned int flags)
{
    object->DesyncInteractionHandler::~DesyncInteractionHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85560

// @f4 0x140f855b0
namespace f4m_140f855b0 {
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

// src: RTTI (.?AVDisableCharacterBumperHandler@@)
class DisableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCharacterBumperHandler() {}
};

// src: RTTI (slot 0 of DisableCharacterBumperHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCharacterBumperHandler* object, unsigned int flags)
{
    object->DisableCharacterBumperHandler::~DisableCharacterBumperHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f855b0

// @f4 0x140f85600
namespace f4m_140f85600 {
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

// src: RTTI (.?AVDisableCharacterPitchHandler@@)
class DisableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCharacterPitchHandler() {}
};

// src: RTTI (slot 0 of DisableCharacterPitchHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCharacterPitchHandler* object, unsigned int flags)
{
    object->DisableCharacterPitchHandler::~DisableCharacterPitchHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85600

// @f4 0x140f85650
namespace f4m_140f85650 {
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

// src: RTTI (.?AVDisableCollisionHandler@@)
class DisableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DisableCollisionHandler() {}
};

// src: RTTI (slot 0 of DisableCollisionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisableCollisionHandler* object, unsigned int flags)
{
    object->DisableCollisionHandler::~DisableCollisionHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85650

// @f4 0x140f856a0
namespace f4m_140f856a0 {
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

// src: RTTI (.?AVDoNotInterruptAnimationHandler@@)
class DoNotInterruptAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~DoNotInterruptAnimationHandler() {}
};

// src: RTTI (slot 0 of DoNotInterruptAnimationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DoNotInterruptAnimationHandler* object, unsigned int flags)
{
    object->DoNotInterruptAnimationHandler::~DoNotInterruptAnimationHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f856a0

// @f4 0x140f856f0
namespace f4m_140f856f0 {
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

// src: RTTI (.?AVEjectShellCasingHandler@@)
class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EjectShellCasingHandler() {}
};

// src: RTTI (slot 0 of EjectShellCasingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EjectShellCasingHandler* object, unsigned int flags)
{
    object->EjectShellCasingHandler::~EjectShellCasingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f856f0

// @f4 0x140f85740
namespace f4m_140f85740 {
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

// src: RTTI (.?AVEnableCharacterBumperHandler@@)
class EnableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCharacterBumperHandler() {}
};

// src: RTTI (slot 0 of EnableCharacterBumperHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCharacterBumperHandler* object, unsigned int flags)
{
    object->EnableCharacterBumperHandler::~EnableCharacterBumperHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85740

// @f4 0x140f85790
namespace f4m_140f85790 {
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

// src: RTTI (.?AVEnableCharacterPitchHandler@@)
class EnableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCharacterPitchHandler() {}
};

// src: RTTI (slot 0 of EnableCharacterPitchHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCharacterPitchHandler* object, unsigned int flags)
{
    object->EnableCharacterPitchHandler::~EnableCharacterPitchHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85790

// @f4 0x140f857e0
namespace f4m_140f857e0 {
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

// src: RTTI (.?AVEnableCollisionHandler@@)
class EnableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EnableCollisionHandler() {}
};

// src: RTTI (slot 0 of EnableCollisionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnableCollisionHandler* object, unsigned int flags)
{
    object->EnableCollisionHandler::~EnableCollisionHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f857e0

// @f4 0x140f85830
namespace f4m_140f85830 {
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

// src: RTTI (.?AVEndSummonAnimationHandler@@)
class EndSummonAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~EndSummonAnimationHandler() {}
};

// src: RTTI (slot 0 of EndSummonAnimationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EndSummonAnimationHandler* object, unsigned int flags)
{
    object->EndSummonAnimationHandler::~EndSummonAnimationHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85830

// @f4 0x140f85880
namespace f4m_140f85880 {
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

// src: RTTI (.?AVFaceEmotionalIdleHandler@@)
class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FaceEmotionalIdleHandler() {}
};

// src: RTTI (slot 0 of FaceEmotionalIdleHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FaceEmotionalIdleHandler* object, unsigned int flags)
{
    object->FaceEmotionalIdleHandler::~FaceEmotionalIdleHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85880

// @f4 0x140f858d0
namespace f4m_140f858d0 {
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

// src: RTTI (.?AVFlightActionEndHandler@@)
class FlightActionEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionEndHandler() {}
};

// src: RTTI (slot 0 of FlightActionEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionEndHandler* object, unsigned int flags)
{
    object->FlightActionEndHandler::~FlightActionEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f858d0

// @f4 0x140f85920
namespace f4m_140f85920 {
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

// src: RTTI (.?AVFlightActionEntryEndHandler@@)
class FlightActionEntryEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionEntryEndHandler() {}
};

// src: RTTI (slot 0 of FlightActionEntryEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionEntryEndHandler* object, unsigned int flags)
{
    object->FlightActionEntryEndHandler::~FlightActionEntryEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85920

// @f4 0x140f85970
namespace f4m_140f85970 {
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

// src: RTTI (.?AVFlightActionGrabHandler@@)
class FlightActionGrabHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionGrabHandler() {}
};

// src: RTTI (slot 0 of FlightActionGrabHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionGrabHandler* object, unsigned int flags)
{
    object->FlightActionGrabHandler::~FlightActionGrabHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85970

// @f4 0x140f859c0
namespace f4m_140f859c0 {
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

// src: RTTI (.?AVFlightActionHandler@@)
class FlightActionHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionHandler() {}
};

// src: RTTI (slot 0 of FlightActionHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionHandler* object, unsigned int flags)
{
    object->FlightActionHandler::~FlightActionHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f859c0

// @f4 0x140f85a10
namespace f4m_140f85a10 {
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

// src: RTTI (.?AVFlightActionReleaseHandler@@)
class FlightActionReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightActionReleaseHandler() {}
};

// src: RTTI (slot 0 of FlightActionReleaseHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightActionReleaseHandler* object, unsigned int flags)
{
    object->FlightActionReleaseHandler::~FlightActionReleaseHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85a10

// @f4 0x140f85a60
namespace f4m_140f85a60 {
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

// src: RTTI (.?AVFlightCrashLandStartHandler@@)
class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightCrashLandStartHandler() {}
};

// src: RTTI (slot 0 of FlightCrashLandStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightCrashLandStartHandler* object, unsigned int flags)
{
    object->FlightCrashLandStartHandler::~FlightCrashLandStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85a60

// @f4 0x140f85ab0
namespace f4m_140f85ab0 {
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

// src: RTTI (.?AVFlightCruisingHandler@@)
class FlightCruisingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightCruisingHandler() {}
};

// src: RTTI (slot 0 of FlightCruisingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightCruisingHandler* object, unsigned int flags)
{
    object->FlightCruisingHandler::~FlightCruisingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85ab0

// @f4 0x140f85b00
namespace f4m_140f85b00 {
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

// src: RTTI (.?AVFlightHoveringHandler@@)
class FlightHoveringHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightHoveringHandler() {}
};

// src: RTTI (slot 0 of FlightHoveringHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightHoveringHandler* object, unsigned int flags)
{
    object->FlightHoveringHandler::~FlightHoveringHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85b00

// @f4 0x140f85b50
namespace f4m_140f85b50 {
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

// src: RTTI (.?AVFlightLandEndHandler@@)
class FlightLandEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandEndHandler() {}
};

// src: RTTI (slot 0 of FlightLandEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandEndHandler* object, unsigned int flags)
{
    object->FlightLandEndHandler::~FlightLandEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85b50

// @f4 0x140f85ba0
namespace f4m_140f85ba0 {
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

// src: RTTI (.?AVFlightLandHandler@@)
class FlightLandHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandHandler() {}
};

// src: RTTI (slot 0 of FlightLandHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandHandler* object, unsigned int flags)
{
    object->FlightLandHandler::~FlightLandHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85ba0

// @f4 0x140f85bf0
namespace f4m_140f85bf0 {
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

// src: RTTI (.?AVFlightLandingHandler@@)
class FlightLandingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightLandingHandler() {}
};

// src: RTTI (slot 0 of FlightLandingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightLandingHandler* object, unsigned int flags)
{
    object->FlightLandingHandler::~FlightLandingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85bf0

// @f4 0x140f85c40
namespace f4m_140f85c40 {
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

// src: RTTI (.?AVFlightPerchingHandler@@)
class FlightPerchingHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightPerchingHandler() {}
};

// src: RTTI (slot 0 of FlightPerchingHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightPerchingHandler* object, unsigned int flags)
{
    object->FlightPerchingHandler::~FlightPerchingHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85c40

// @f4 0x140f85c90
namespace f4m_140f85c90 {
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

// src: RTTI (.?AVFlightTakeOffHandler@@)
class FlightTakeOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~FlightTakeOffHandler() {}
};

// src: RTTI (slot 0 of FlightTakeOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlightTakeOffHandler* object, unsigned int flags)
{
    object->FlightTakeOffHandler::~FlightTakeOffHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85c90

// @f4 0x140f85ce0
namespace f4m_140f85ce0 {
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

// src: RTTI (.?AVGetUpEndHandler@@)
class GetUpEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GetUpEndHandler() {}
};

// src: RTTI (slot 0 of GetUpEndHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GetUpEndHandler* object, unsigned int flags)
{
    object->GetUpEndHandler::~GetUpEndHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85ce0

// @f4 0x140f85d30
namespace f4m_140f85d30 {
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

// src: RTTI (.?AVGetUpStartHandler@@)
class GetUpStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GetUpStartHandler() {}
};

// src: RTTI (slot 0 of GetUpStartHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GetUpStartHandler* object, unsigned int flags)
{
    object->GetUpStartHandler::~GetUpStartHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85d30

// @f4 0x140f85d80
namespace f4m_140f85d80 {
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

// src: RTTI (.?AVGunDownStateChangeHandler@@)
class GunDownStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~GunDownStateChangeHandler() {}
};

// src: RTTI (slot 0 of GunDownStateChangeHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GunDownStateChangeHandler* object, unsigned int flags)
{
    object->GunDownStateChangeHandler::~GunDownStateChangeHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85d80

// @f4 0x140f85dd0
namespace f4m_140f85dd0 {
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

// src: RTTI (.?AVHeadTrackingOffHandler@@)
class HeadTrackingOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingOffHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingOffHandler* object, unsigned int flags)
{
    object->HeadTrackingOffHandler::~HeadTrackingOffHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85dd0

// @f4 0x140f85e20
namespace f4m_140f85e20 {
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

// src: RTTI (.?AVHeadTrackingOnHandler@@)
class HeadTrackingOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingOnHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingOnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingOnHandler* object, unsigned int flags)
{
    object->HeadTrackingOnHandler::~HeadTrackingOnHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85e20

// @f4 0x140f85e70
namespace f4m_140f85e70 {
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

// src: RTTI (.?AVHeadTrackingRotationOffHandler@@)
class HeadTrackingRotationOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingRotationOffHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingRotationOffHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingRotationOffHandler* object, unsigned int flags)
{
    object->HeadTrackingRotationOffHandler::~HeadTrackingRotationOffHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85e70

// @f4 0x140f85ec0
namespace f4m_140f85ec0 {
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

// src: RTTI (.?AVHeadTrackingRotationOnHandler@@)
class HeadTrackingRotationOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HeadTrackingRotationOnHandler() {}
};

// src: RTTI (slot 0 of HeadTrackingRotationOnHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HeadTrackingRotationOnHandler* object, unsigned int flags)
{
    object->HeadTrackingRotationOnHandler::~HeadTrackingRotationOnHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85ec0

// @f4 0x140f85f10
namespace f4m_140f85f10 {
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

// src: RTTI (.?AVHitFrameHandler@@)
class HitFrameHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HitFrameHandler() {}
};

// src: RTTI (slot 0 of HitFrameHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HitFrameHandler* object, unsigned int flags)
{
    object->HitFrameHandler::~HitFrameHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85f10

// @f4 0x140f85f60
namespace f4m_140f85f60 {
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

// src: RTTI (.?AVHolotapeLoadedHandler@@)
class HolotapeLoadedHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~HolotapeLoadedHandler() {}
};

// src: RTTI (slot 0 of HolotapeLoadedHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HolotapeLoadedHandler* object, unsigned int flags)
{
    object->HolotapeLoadedHandler::~HolotapeLoadedHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85f60

// @f4 0x140f85fb0
namespace f4m_140f85fb0 {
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

// src: RTTI (.?AVIdleDialogueEnterHandler@@)
class IdleDialogueEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    virtual ~IdleDialogueEnterHandler() {}
};

// src: RTTI (slot 0 of IdleDialogueEnterHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IdleDialogueEnterHandler* object, unsigned int flags)
{
    object->IdleDialogueEnterHandler::~IdleDialogueEnterHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f85fb0
