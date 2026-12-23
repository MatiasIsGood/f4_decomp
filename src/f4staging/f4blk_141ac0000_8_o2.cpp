// src/f4staging/f4blk_141ac0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141ac8040
namespace f4m_141ac8040 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8040 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acb010(void* manager, int id);

// src: reasoned; marks the handle state 1 and tells the manager (FUN_141acb010); false for an empty handle. Name unknown.
bool FUN_141ac8040(Handle_141ac8040* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 1;
        FUN_141acb010(FUN_141ac9a70(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8040

// @f4 0x141ac8080
namespace f4m_141ac8080 {
extern "C" void* FUN_141ac9a70(void* self);
extern "C" void FUN_141acb0d0(void* self, uint32_t id, void* ptr);

struct FUN_141ac8080_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

extern "C" bool FUN_141ac8080(FUN_141ac8080_Struct* self, void* ptr)
{
    uint32_t id = self->unk00;
    if (id != 0xFFFFFFFF) {
        self->unk05 = 1;
        void* obj = FUN_141ac9a70(self);
        FUN_141acb0d0(obj, id, ptr);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8080

// @f4 0x141ac80d0
namespace f4m_141ac80d0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac80d0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acb1a0(void* manager, int id);

// src: reasoned; marks the handle state 3 and tells the manager (FUN_141acb1a0); false for an empty handle. Name unknown.
bool FUN_141ac80d0(Handle_141ac80d0* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 3;
        FUN_141acb1a0(FUN_141ac9a70(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac80d0

// @f4 0x141ac8110
namespace f4m_141ac8110 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8110 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acb320(void* manager, int id);

// src: reasoned; marks the handle state 2 and tells the manager (FUN_141acb320); false for an empty handle. Name unknown.
bool FUN_141ac8110(Handle_141ac8110* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 2;
        FUN_141acb320(FUN_141ac9a70(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8110

// @f4 0x141ac8150
namespace f4m_141ac8150 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
};

unsigned __int64 FUN_141ac9a70();
unsigned char FUN_141acb680(unsigned __int64, unsigned int);

unsigned char FUN_141ac8150(Object* apThis)
{
	if (apThis->u0 != 0xffffffff)
	{
	if (apThis->u4)
	{
	return apThis->u5 == 1;
	}
	unsigned int v0 = apThis->u0;
	unsigned __int64 r0 = FUN_141ac9a70();
	return FUN_141acb680(r0, v0);

	}
	return 0;
}
}   // namespace f4m_141ac8150

// @f4 0x141ac81a0
namespace f4m_141ac81a0 {
struct HandleManager
{
    bool FUN_141acb730(uint32_t id);
};

HandleManager* FUN_141ac9a70();

struct ManagedHandle
{
    uint32_t id;
    bool cached;
    uint8_t state;

    bool FUN_141ac81a0() const;
};

// True when the handle is valid and its state is 3: read from the cached copy when present, otherwise asked
// of the manager.
bool ManagedHandle::FUN_141ac81a0() const
{
    uint32_t handle = id;
    if (handle != 0xFFFFFFFF)
    {
        if (cached)
            return state == 3 ? true : false;
        return FUN_141ac9a70()->FUN_141acb730(handle);
    }
    return false;
}
}   // namespace f4m_141ac81a0

// @f4 0x141ac81f0
namespace f4m_141ac81f0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac81f0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

bool FUN_141acc3f0(void* manager, int id);

// src: reasoned; the manager value for the handle (FUN_141acc3f0), or false for an empty handle. Name unknown.
bool FUN_141ac81f0(const Handle_141ac81f0* handle)
{
    int id = handle->id;
    if (id != -1) {
        return FUN_141acc3f0(FUN_141ac9a70(), id);
    }
    return false;
}
}   // namespace f4m_141ac81f0

// @f4 0x141ac8220
namespace f4m_141ac8220 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 FUN_141ac9a70();
unsigned int FUN_141acb7e0(unsigned __int64, unsigned int);

unsigned int FUN_141ac8220(Object* apThis)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = FUN_141ac9a70();
	unsigned __int64 v1 = r0;
	return FUN_141acb7e0(r0, v0);

	}
	return 0;
}
}   // namespace f4m_141ac8220

// @f4 0x141ac8250
namespace f4m_141ac8250 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8250 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int FUN_141acb7e0(void* manager, int id);

// src: reasoned; the handle kind from the manager flags (0x800: 1, 0x1000: 2, 0x2000: 3, otherwise 0). Name unknown.
int FUN_141ac8250(const Handle_141ac8250* handle)
{
    int id = handle->id;
    if (id != -1) {
        switch (FUN_141acb7e0(FUN_141ac9a70(), id) & 0x3800) {
        case 0x800:
            return 1;
        case 0x1000:
            return 2;
        case 0x2000:
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_141ac8250

// @f4 0x141ac82c0
namespace f4m_141ac82c0 {
struct Handle
{
    uint32_t id;
};

void* FUN_141ac9a70();
uint32_t FUN_141acb7e0(void* mgr, uint32_t id);

bool FUN_141ac82c0(Handle* handle)
{
    uint32_t id = handle->id;
    if (id != 0xffffffff)
    {
        uint32_t kind = FUN_141acb7e0(FUN_141ac9a70(), id) & 0x3800;
        if (kind == 0x1000 || kind == 0x2000)
            return true;
    }
    return false;
}
}   // namespace f4m_141ac82c0

// @f4 0x141ac8310
namespace f4m_141ac8310 {
extern "C" void* FUN_141ac9a70(void* self);
extern "C" void FUN_141acbb00(void* a, uint32_t b, void* c, uint16_t d);

extern "C" void FUN_141ac8310(void* self, void* arg2, uint16_t arg3)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(self);
    if (id == 0xFFFFFFFFU || arg2 == nullptr) {
        return;
    }
    void* p = FUN_141ac9a70(self);
    FUN_141acbb00(p, id, arg2, arg3);
}
}   // namespace f4m_141ac8310

// @f4 0x141ac8360
namespace f4m_141ac8360 {
// src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned __int8 eState;
};

struct BSISoundOutputModel;
struct BSAudioManager;

// src: PDB 1.10.155  BSAudioManager::QInstance
extern BSAudioManager* FUN_141ac9a70(void);
// src: PDB 1.10.155  BSAudioManager::SetSoundOutputModel
extern void FUN_141acbb40(BSAudioManager* instance, unsigned int soundID, const BSISoundOutputModel* model);

void FUN_141ac8360(BSSoundHandle* handle, const BSISoundOutputModel* apOutputModel) // src: PDB 1.10.155 BSSoundHandle::SetOutputModel
{
    unsigned int iSoundID = handle->iSoundID;
    if (iSoundID != -1 && apOutputModel != nullptr)
    {
        BSAudioManager* manager = FUN_141ac9a70();
        FUN_141acbb40(manager, iSoundID, apOutputModel);
    }
}
}   // namespace f4m_141ac8360

// @f4 0x141ac83a0
namespace f4m_141ac83a0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac83a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acbb80(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (FUN_141acbb80). Name unknown.
void FUN_141ac83a0(const Handle_141ac83a0* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acbb80(FUN_141ac9a70(), id, value);
    }
}
}   // namespace f4m_141ac83a0

// @f4 0x141ac83e0
namespace f4m_141ac83e0 {
void* FUN_141ac9a70();
void FUN_141accd00(void* manager, uint32_t id, bool enable);

// Passes the handle's id and the flag to the manager from FUN_141ac9a70, unless the id is invalid (-1).
void FUN_141ac83e0(const uint32_t* handle, bool enable)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
        FUN_141accd00(FUN_141ac9a70(), id, enable);
}
}   // namespace f4m_141ac83e0

// @f4 0x141ac8420
namespace f4m_141ac8420 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8420 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

float FUN_141acbc30(void* manager, int id);

// src: reasoned; the manager value for the handle (FUN_141acbc30), or 0.0f for an empty handle. Name unknown.
float FUN_141ac8420(const Handle_141ac8420* handle)
{
    int id = handle->id;
    if (id != -1) {
        return FUN_141acbc30(FUN_141ac9a70(), id);
    }
    return 0.0f;
}
}   // namespace f4m_141ac8420

// @f4 0x141ac8450
namespace f4m_141ac8450 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8450 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acbce0(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (FUN_141acbce0); false for an empty handle. Name unknown.
bool FUN_141ac8450(const Handle_141ac8450* handle, float value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acbce0(FUN_141ac9a70(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8450

// @f4 0x141ac84a0
namespace f4m_141ac84a0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac84a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acbda0(void* manager, int id, float value, unsigned short a, unsigned short b, unsigned short c);

// src: reasoned; passes the value and three 16-bit parameters to the manager for the handle (FUN_141acbda0). Name unknown.
bool FUN_141ac84a0(const Handle_141ac84a0* handle, float value, unsigned short a, unsigned short b, unsigned short c)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acbda0(FUN_141ac9a70(), id, value, a, b, c);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac84a0

// @f4 0x141ac8510
namespace f4m_141ac8510 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8510 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acc0a0(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (FUN_141acc0a0); false for an empty handle. Name unknown.
bool FUN_141ac8510(const Handle_141ac8510* handle, float value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acc0a0(FUN_141ac9a70(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8510

// @f4 0x141ac8560
namespace f4m_141ac8560 {
void* FUN_141ac9a70();
void FUN_141acc160(void* manager, uint32_t id, bool flag);

bool FUN_141ac8560(const uint32_t* handle, bool flag)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
    {
        FUN_141acc160(FUN_141ac9a70(), id, flag);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8560

// @f4 0x141ac85b0
namespace f4m_141ac85b0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac85b0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acc330(void* manager, int id, unsigned short value);

// src: reasoned; passes the 16-bit value to the manager for the handle (FUN_141acc330); false for an empty handle. Name unknown.
bool FUN_141ac85b0(const Handle_141ac85b0* handle, unsigned short value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acc330(FUN_141ac9a70(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac85b0

// @f4 0x141ac8600
namespace f4m_141ac8600 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8600 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int FUN_141acc220(void* manager, int id);

// src: reasoned; the manager value for the handle (FUN_141acc220), or 0 for an empty handle. Name unknown.
unsigned int FUN_141ac8600(const Handle_141ac8600* handle)
{
    int id = handle->id;
    if (id != -1) {
        return FUN_141acc220(FUN_141ac9a70(), id);
    }
    return 0;
}
}   // namespace f4m_141ac8600

// @f4 0x141ac8630
namespace f4m_141ac8630 {
struct BSSoundHandle  // src: PDB 1.10.155
{
    unsigned int iSoundID;      // 0x0
    bool bAssumeSuccess;        // 0x4
    unsigned char eState;       // 0x5

    bool IsReady() const;       // src: PC_PDB_2019 0x141ac8630
};

struct BSAudioManager  // src: PDB 1.10.155
{
    char pad00[0x20c];
    unsigned int uiStateFlags;  // 0x20c

    bool IsGlobalSoundReady() const  // src: reasoned
    {
        return ((uiStateFlags >> 5) & 1) != 0;
    }
};

extern "C" {
BSAudioManager* FUN_141ac9a70();
unsigned __int64 FUN_141acc220(BSAudioManager* manager, unsigned int soundID);
}

bool BSSoundHandle::IsReady() const  // src: PC_PDB_2019 0x141ac8630
{
    unsigned int soundID = iSoundID;
    return (soundID != 0xffffffff && FUN_141acc220(FUN_141ac9a70(), soundID) != 0)
        || FUN_141ac9a70()->IsGlobalSoundReady();
}
}   // namespace f4m_141ac8630

// @f4 0x141ac8680
namespace f4m_141ac8680 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8680 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acc2d0(void* manager, int id, void* value);

// src: reasoned; passes the pointer value to the manager for the handle (FUN_141acc2d0); false for an empty handle. Name unknown.
bool FUN_141ac8680(const Handle_141ac8680* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acc2d0(FUN_141ac9a70(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8680

// @f4 0x141ac86d0
namespace f4m_141ac86d0 {
// HandleHolder::TryRegister: a handle holder registers a valid handle with the manager.
// src: reasoned name (handle validity check followed by manager registration)
extern "C" void* FUN_141ac9a70();
extern "C" void FUN_141acc300(void* manager, int handle, void* data);

struct HandleHolder {
    int handle;

    bool TryRegister(void* data);
};

bool HandleHolder::TryRegister(void* data)
{
    int handle = this->handle;
    if (handle != -1) {
        void* manager = FUN_141ac9a70();
        FUN_141acc300(manager, handle, data);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac86d0

// @f4 0x141ac8720
namespace f4m_141ac8720 {
struct Manager;

typedef void (*PrepareCallback)(void* data);

extern PrepareCallback DAT_145b0d198;

Manager* FUN_141ac9a70();
void FUN_141acc660(Manager* manager, int32_t id, void* data);

struct Handle
{
    int32_t id;

    void FUN_141ac8720(void* data);
};

// For a valid id and data: runs the optional prepare callback, then hands the data to the manager under this id.
void Handle::FUN_141ac8720(void* data)
{
    if (id != -1 && data) {
        if (DAT_145b0d198)
            DAT_145b0d198(data);
        FUN_141acc660(FUN_141ac9a70(), id, data);
    }
}
}   // namespace f4m_141ac8720

// @f4 0x141ac8770
namespace f4m_141ac8770 {
struct Manager{void FUN_141acc720(unsigned);};Manager* FUN_141ac9a70();struct Handle{unsigned id;void FUN_141ac8770();};void Handle::FUN_141ac8770(){if(id!=0xffffffffu)FUN_141ac9a70()->FUN_141acc720(id);}
}   // namespace f4m_141ac8770

// @f4 0x141ac87a0
namespace f4m_141ac87a0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac87a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acc8a0(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (FUN_141acc8a0). Name unknown.
void FUN_141ac87a0(const Handle_141ac87a0* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acc8a0(FUN_141ac9a70(), id, value);
    }
}
}   // namespace f4m_141ac87a0

// @f4 0x141ac87e0
namespace f4m_141ac87e0 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac87e0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int FUN_141acc950(void* manager, int id);

// src: reasoned; the manager value for the handle (FUN_141acc950), or 0 for an empty handle. Name unknown.
unsigned int FUN_141ac87e0(const Handle_141ac87e0* handle)
{
    int id = handle->id;
    if (id != -1) {
        return FUN_141acc950(FUN_141ac9a70(), id);
    }
    return 0;
}
}   // namespace f4m_141ac87e0

// @f4 0x141ac8810
namespace f4m_141ac8810 {
struct Manager_141ac8810
{
    void FUN_141acca00(uint32_t id, bool flag);
};

Manager_141ac8810* FUN_141ac9a70();

struct Handle_141ac8810
{
    uint32_t id;

    void FUN_141ac8810(bool flag);
};


void Handle_141ac8810::FUN_141ac8810(bool flag)
{
    if (id != 0xffffffff)
        FUN_141ac9a70()->FUN_141acca00(id, flag);
}
}   // namespace f4m_141ac8810

// @f4 0x141ac8850
namespace f4m_141ac8850 {
typedef void (*NotifyFunction)(void* context, uint32_t state);

// The manager that holds the registered callbacks.
struct CallbackManager {
    enum { Deferring = 1 };

    void FUN_141acc620(uint32_t id, NotifyFunction function, void* context);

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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint32_t unk208;
    uint8_t flags;
};

CallbackManager* FUN_141ac9a70();

// The number of something that callbacks can be attached to; -1 means none.
struct CallbackTarget {
    void FUN_141ac8850(NotifyFunction function, void* context) const;

    uint32_t id;
};

// Calls the function at once unless the manager is deferring, then registers it for the target when there is one.
void CallbackTarget::FUN_141ac8850(NotifyFunction function, void* context) const
{
    if (!(FUN_141ac9a70()->flags & CallbackManager::Deferring) && function) {
        function(context, 0);
    }
    uint32_t target = id;
    if (target != 0xFFFFFFFF) {
        FUN_141ac9a70()->FUN_141acc620(target, function, context);
    }
}
}   // namespace f4m_141ac8850

// @f4 0x141ac88c0
namespace f4m_141ac88c0 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 FUN_141ac9a70();
unsigned __int64 FUN_141acc4a0(unsigned __int64, unsigned int, unsigned int);

unsigned char FUN_141ac88c0(Object* apThis, unsigned char auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = FUN_141ac9a70();
	unsigned __int64 r1 = FUN_141acc4a0(r0, v0, (unsigned char)((unsigned char)auiArg1));
	unsigned __int64 v1 = r1;
	apThis->u0 = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac88c0

// @f4 0x141ac8920
namespace f4m_141ac8920 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 FUN_141ac9a70();
unsigned __int64 FUN_141acc560(unsigned __int64, unsigned int, unsigned int);

unsigned char FUN_141ac8920(Object* apThis, unsigned char auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = FUN_141ac9a70();
	unsigned __int64 r1 = FUN_141acc560(r0, v0, (unsigned char)((unsigned char)auiArg1));
	unsigned __int64 v1 = r1;
	apThis->u0 = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac8920

// @f4 0x141ac8980
namespace f4m_141ac8980 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8980 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141acb3e0(void* manager, int id, unsigned short a, unsigned short b, int extra);

// src: reasoned; passes two 16-bit parameters (and 0) to the manager for the handle (FUN_141acb3e0). Name unknown.
bool FUN_141ac8980(const Handle_141ac8980* handle, unsigned short a, unsigned short b)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141acb3e0(FUN_141ac9a70(), id, a, b, 0);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8980

// @f4 0x141ac89f0
namespace f4m_141ac89f0 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x1];
	unsigned char u5;
};

unsigned __int64 FUN_141ac9a70();
void FUN_141acb010(unsigned __int64, unsigned int);
void FUN_141acb540(unsigned __int64, unsigned int, unsigned int);

unsigned char FUN_141ac89f0(Object* apThis, unsigned short auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	apThis->u5 = 1;
	unsigned __int64 r0 = FUN_141ac9a70();
	unsigned __int64 v1 = r0;
	if (!(unsigned short)((unsigned short)auiArg1))
	{
	FUN_141acb010(v1, v0);
	return 1;
	}
	FUN_141acb540(v1, v0, (unsigned short)((unsigned short)auiArg1));
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac89f0

// @f4 0x141ac8a60
namespace f4m_141ac8a60 {
// src: PC_PDB_2019 0x141ac8a60

class BSAudioManager
{
public:
	void FadeTo(
		unsigned int auiID,
		unsigned short ausTargetAttenuation,
		unsigned short ausMilliseconds,
		unsigned int auiFollowUpAction);
};

class BSSoundHandle
{
public:
	bool FadeOutAndRelease(unsigned short ausMilliseconds);

	unsigned int iSoundID;
	bool bAssumeSuccess;
	unsigned char eState;
};

BSAudioManager& FUN_141ac9a70();

bool BSSoundHandle::FadeOutAndRelease(unsigned short ausMilliseconds)
{
	if (iSoundID != 0xffffffff)
	{
		FUN_141ac9a70().FadeTo(iSoundID, 0xfa0, ausMilliseconds, 0x18);
		iSoundID = 0xffffffff;
		return true;
	}
	return false;
}
}   // namespace f4m_141ac8a60

// @f4 0x141ac8ae0
namespace f4m_141ac8ae0 {
struct Manager{void FUN_141accb80(unsigned,unsigned char);};Manager* FUN_141ac9a70();struct Handle{unsigned id;void FUN_141ac8ae0(unsigned char);};void Handle::FUN_141ac8ae0(unsigned char value){if(id!=0xffffffffu)FUN_141ac9a70()->FUN_141accb80(id,value);}
}   // namespace f4m_141ac8ae0

// @f4 0x141ac8b20
namespace f4m_141ac8b20 {
void* FUN_141ac9a70();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8b20 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void FUN_141accc40(void* manager, unsigned int value, int id);

// src: reasoned; passes the value to the manager for the handle (FUN_141accc40, value first). Name unknown.
void FUN_141ac8b20(const Handle_141ac8b20* handle, unsigned int value)
{
    int id = handle->id;
    if (id != -1) {
        FUN_141accc40(FUN_141ac9a70(), value, id);
    }
}
}   // namespace f4m_141ac8b20

// @f4 0x141ac8b60
namespace f4m_141ac8b60 {
class FormTable;
struct EntryFinder { void** result; uint32_t key; };
void FUN_141ad7260(FormTable* table, EntryFinder* finder);
void* FUN_141ac8b60(FormTable* table, uint32_t key) {
    void* result = 0;
    FormTable* t = table;
    EntryFinder finder = { &result, key };
    FUN_141ad7260(t, &finder);
    return result;
}
}   // namespace f4m_141ac8b60

// @f4 0x141ac8ba0
namespace f4m_141ac8ba0 {
struct HashEntry_141ac8ba0
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry_141ac8ba0* next;        // 0x10: null when the slot is empty
};

struct Map_141ac8ba0
{
    char pad00[0x34];
    uint32_t capacity;                // 0x34: power of two
    char pad38[8];
    HashEntry_141ac8ba0* sentinel;    // 0x40
    char pad48[8];
    HashEntry_141ac8ba0* entries;     // 0x50
};

extern Map_141ac8ba0* DAT_145b0d208;
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry_141ac8ba0* Find_141ac8ba0(Map_141ac8ba0* table, HashEntry_141ac8ba0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_141ac8ba0* result = 0;
    if (entries)
    {
        HashEntry_141ac8ba0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline bool Get_141ac8ba0(Map_141ac8ba0* table, const uint32_t& key, void*& out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry_141ac8ba0* found = Find_141ac8ba0(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* FUN_141ac8ba0(void* unused, uint32_t key)
{
    void* value = 0;
    Get_141ac8ba0(DAT_145b0d208, key, value);
    return value;
}
}   // namespace f4m_141ac8ba0

// @f4 0x141ac8c30
namespace f4m_141ac8c30 {
class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    // MonitorsA: BSTSmallArray<BSAudioMonitor::Request, 3> (0x08..0x2F)
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;              // 0x30
    NiPoint3 BackupPosition;        // 0x3C
    uint32_t fileId0;               // 0x48: BSResource::ID File
    uint32_t fileId1;               // 0x4C
    uint32_t fileId2;               // 0x50
    uint32_t fileId3;               // 0x54
    void* pQueuedMessagesHead;      // 0x58: SoundMessageList QueuedMessages
    void* pQueuedMessagesTail;      // 0x60
    void* spSource;                 // 0x68: BSTSmartPointer<BSAudioDataSrcBase>
    const BSISoundCategory* pCategory;       // 0x70
    const BSISoundOutputModel* pOutputModel; // 0x78
    const BSIAudioEffectChain* pEffectChain; // 0x80
    uint64_t uiLastPositionSetTime; // 0x88
    uint32_t uiSoundID;             // 0x90
    uint32_t uiSoundTypeFlags;      // 0x94
    uint32_t uiStateFlags;          // 0x98
    uint32_t uiSourceID;            // 0x9C
    uint32_t uiAlternateID;         // 0xA0
    float fCurrentVolume;           // 0xA4
    float fDistanceToListener;      // 0xA8
    float fInitialFrequencyMult;    // 0xAC
    float fCurrentFreqModifier;     // 0xB0
    uint16_t usStaticAttenuation;   // 0xB4
    uint16_t usSystemAttenuation;   // 0xB6
    uint16_t usDistanceAttenuation; // 0xB8
    uint16_t usFaderAttenuation;    // 0xBA
    uint8_t ucFreqBase;             // 0xBC
    uint8_t ucFreqVariance;         // 0xBD
    uint8_t ucPriority;             // 0xBE
    uint8_t ucMaxDistCoeff;         // 0xBF
    uint8_t ucReverbIndex;          // 0xC0

    bool GetStateFlag(unsigned int auiBit) const {
        return ((uiStateFlags >> auiBit) & 1) != 0;
    }

    void SetStateFlag(unsigned int auiBit, bool abValue) {
        if (abValue) {
            uiStateFlags |= (1u << auiBit);
        } else {
            uiStateFlags &= ~(1u << auiBit);
        }
    }
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union {
        T* pHeap;
        T aLocal[N];
    };
    BSTArrayBase base;

    T* QBuffer() {
        return bLocal ? aLocal : pHeap;
    }

    T& operator[](unsigned int auiIndex) {
        return QBuffer()[auiIndex];
    }

    unsigned int QSize() const {
        return base.size;
    }
};

namespace BSTArrayInternal {

// 4-byte specialization of BSTArrayInternal::SwapItems<T, sizeof(T)>::Swap
template <class T>
void SwapFourByteItems(T* apFirst, T* apSecond)
{
    // Q14: typed pointer locals reproduce the r8/ecx register assignment in the swap
    uint32_t* pFirst = (uint32_t*)apFirst;
    uint32_t* pSecond = (uint32_t*)apSecond;
    uint32_t uiTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = uiTemp;
}

}

namespace BSAudioManager {

class SyncedPlaybackManager {
public:
    BSTArrayHeapAllocator syncFamiliesAlloc;
    BSTArrayBase syncFamiliesBase;

private:
    BSGameSound* GetSoundForID(unsigned int auiSoundID);
    bool PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss);
};

// src: PC_PDB_2019 0x141ac8c30
bool SyncedPlaybackManager::PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss)
{
    bool bPromoted = false;
    unsigned int uiCount = arFamily.QSize();
    unsigned int uiOldBossID = arOldBoss.uiSoundID;
    unsigned int uiNewBossID = 0xFFFFFFFFu;
    unsigned int uiNewBossIndex = 0xFFFFFFFFu;

    for (unsigned int i = 0; i < uiCount && uiNewBossIndex == 0xFFFFFFFFu; ++i) {
        unsigned int uiSoundID = arFamily[i];
        if (uiSoundID != uiOldBossID) {
            BSGameSound* pSound = GetSoundForID(uiSoundID);
            if (pSound->GetStateFlag(7)) {
                uiNewBossID = pSound->uiSoundID;
                uiNewBossIndex = i;
            }
        }
    }

    if (uiNewBossIndex != 0xFFFFFFFFu) {
        bPromoted = true;
        BSTArrayInternal::SwapFourByteItems(&arFamily[uiNewBossIndex], &arFamily[0]);
        if (arOldBoss.GetStateFlag(18)) {
            BSGameSound* pNewBoss = GetSoundForID(uiNewBossID);
            arOldBoss.SetStateFlag(18, false);
            pNewBoss->SetStateFlag(18, true);
        }
    }

    return bPromoted;
}

}
}   // namespace f4m_141ac8c30

// @f4 0x141ac8d60
namespace f4m_141ac8d60 {
// Tears down an array: every element is visited by FUN_141ad7040 with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct ArrayOwner
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase m_base;                // 10

	void Clear()
	{
		if (m_allocator.data)
		{
			m_allocator.Deallocate();
			BSTArrayBase& base = m_base;
			base.size = 0;
		}
	}

	void FUN_141ac8d60();
};

void FUN_141ad7040(ArrayOwner* a_array, const ElementDestroyer& a_functor);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

void ArrayOwner::FUN_141ac8d60()
{
	FUN_141ad7040(this, ElementDestroyer());
	Clear();
	Clear();
	FUN_141b10fc0(&m_base);
	FUN_141b11250(&m_allocator);
}
}   // namespace f4m_141ac8d60

// @f4 0x141ac8dc0
namespace f4m_141ac8dc0 {
// src: PC_PDB_2019 0x141ac8dc0

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_142c4b9d0[];
extern uint8_t DAT_142c4a948[];

struct SmallArray_141ac8dc0
{
    uint32_t capacityAndFlags;
    uint8_t unk04[4];
    void* data;
    BSTArrayBase base;
};

struct Lookup_141ac8dc0
{
    SmallArray_141ac8dc0** result;
    uint32_t value;
};

struct OuterArray_141ac8dc0
{
    void* data;
    uint32_t capacity;
    uint8_t unk0c[4];
    BSTArrayBase base;
};

struct Functor_141ac8dc0
{
    void* vtable;
    void* allocator;
};

union StackSlot_141ac8dc0
{
    Lookup_141ac8dc0 lookup;
    Functor_141ac8dc0 functor;
};

extern "C" void FUN_141b0f450(uint64_t* heap, int* state);
extern "C" void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" SmallArray_141ac8dc0* FUN_141adcb40(void* memory, uint32_t mode);
extern "C" void FUN_141ad7260(OuterArray_141ac8dc0* array, Lookup_141ac8dc0* lookup);

static inline uint32_t AddUninitialized_141ac8dc0(BSTArrayBase* base, Functor_141ac8dc0& functor, void* vtable, void* allocator, uint32_t capacity, uint32_t itemSize)
{
    functor.vtable = vtable;
    functor.allocator = allocator;
    return base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
}

static inline void StoreInt_141ac8dc0(SmallArray_141ac8dc0* small, uint32_t index, uint32_t value)
{
    uint32_t* data = (small->capacityAndFlags & 0x80000000)
        ? reinterpret_cast<uint32_t*>(&small->data)
        : static_cast<uint32_t*>(small->data);
    uint32_t* slot = data + index;
    if (slot)
        *slot = value;
}

static inline void StorePointer_141ac8dc0(OuterArray_141ac8dc0* array, uint32_t index, SmallArray_141ac8dc0* value)
{
    void** slot = reinterpret_cast<void**>(array->data) + index;
    if (slot)
        *slot = value;
}

void FUN_141ac8dc0(OuterArray_141ac8dc0* array, uint32_t value1, uint32_t value2)
{
    uint32_t firstValue = value1;
    SmallArray_141ac8dc0* found;
    SmallArray_141ac8dc0** result = &found;
    StackSlot_141ac8dc0 slot;
    slot.lookup.result = result;
    uint32_t secondValue = value2;
    OuterArray_141ac8dc0* target = array;
    slot.lookup.value = firstValue;
    found = 0;
    FUN_141ad7260(array, &slot.lookup);
    SmallArray_141ac8dc0* small = found;
    uint8_t* smallVtable = DAT_142c4b9d0;
    if (!small)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
        small = memory ? FUN_141adcb40(memory, 2) : 0;
        uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
        uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
        if (index != 0xffffffff)
            StoreInt_141ac8dc0(small, index, firstValue);
        uint32_t outerCapacity = target->capacity;
        uint32_t outerIndex = AddUninitialized_141ac8dc0(&target->base, slot.functor, DAT_142c4a948, target, outerCapacity, 8);
        if (outerIndex != 0xffffffff)
            StorePointer_141ac8dc0(target, outerIndex, small);
    }
    uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
    uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
    if (index != 0xffffffff)
        StoreInt_141ac8dc0(small, index, secondValue);
}
}   // namespace f4m_141ac8dc0

// @f4 0x141ac8f50
namespace f4m_141ac8f50 {
class BSGameSound {
public:
    unsigned char soundData[0x90];
    uint32_t soundID;
};

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, uint32_t* initState);
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t capacity;
};

template <unsigned InlineStorageSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapItems;
        unsigned char inlineItems[InlineStorageSize];
    } storage;

    void* GetData() const
    {
        return (capacity & 0x80000000u) ? const_cast<unsigned char*>(storage.inlineItems) : storage.heapItems;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(this->GetData(), index, source, moved, sizeof(T));
        size -= count;
    }
};

template <class T, unsigned InlineCapacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<InlineCapacity * sizeof(T)>> {
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton().Deallocate(block, false);
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(T));
        size -= count;
    }
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        void Remove(BSGameSound& sound);

    private:
        bool PromoteNextBoss(BSTSmallArray<uint32_t, 2>& family, BSGameSound& removedBoss);

        BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator> families;
    };
};

struct FindSyncFamily {
    BSTSmallArray<uint32_t, 2>*& result;
    uint32_t soundID;

    FindSyncFamily(BSTSmallArray<uint32_t, 2>*& result, uint32_t soundID) : result(result), soundID(soundID)
    {
        result = nullptr;
    }
};

extern "C" int FUN_141ad7260(BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator>& families, FindSyncFamily& find);

// src: PC_PDB_2019 0x141ac8f50
void BSAudioManager::SyncedPlaybackManager::Remove(BSGameSound& sound)
{
    const uint32_t soundID = sound.soundID;
    BSTSmallArray<uint32_t, 2>* family;
    {
        BSTSmallArray<uint32_t, 2>* found;
        FindSyncFamily find(found, soundID);
        FUN_141ad7260(families, find);
        family = found;
    }
    if (family) {
        uint32_t memberIndex = uint32_t(-1);
        int32_t i = 0;
        if (family->size) {
            do {
                if (memberIndex != uint32_t(-1)) {
                    break;
                }
                const auto* items = (family->capacity & 0x80000000u)
                                        ? family->storage.inlineItems
                                        : static_cast<const unsigned char*>(family->storage.heapItems);
                if (reinterpret_cast<const uint32_t*>(items)[i] == soundID) {
                    memberIndex = static_cast<uint32_t>(i);
                }
                ++i;
            } while (static_cast<uint32_t>(i) < family->size);
        }

        family->RemoveFast(memberIndex, 1);
        if (static_cast<const BSTArrayBase&>(*family).size == 0) {
            uint32_t familyIndex = uint32_t(-1);
            for (uint32_t i = 0; i < families.size && familyIndex == uint32_t(-1); ++i) {
                if (families[i] == family) {
                    familyIndex = i;
                }
            }

            families.RemoveFast(familyIndex, 1);
            delete family;
        } else if (memberIndex == 0) {
            PromoteNextBoss(*family, sound);
        }
    }
}
}   // namespace f4m_141ac8f50
