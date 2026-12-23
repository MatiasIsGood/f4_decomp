// src/f4staging/f4blk_141430000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14143c000
namespace f4m_14143c000 {
namespace GameScript {
namespace {
class SetPositionFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetPositionFunctor*)
{
    return 6;
}
}
}   // namespace f4m_14143c000

// @f4 0x14143c010
namespace f4m_14143c010 {
namespace GameScript {
namespace {
class SetScaleFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetScaleFunctor*)
{
    return 11;
}
}
}   // namespace f4m_14143c010

// @f4 0x14143c020
namespace f4m_14143c020 {
namespace GameScript {
namespace {
class WaitFor3DFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const WaitFor3DFunctor*)
{
    return 24;
}
}
}   // namespace f4m_14143c020

// @f4 0x14143c030
namespace f4m_14143c030 {
namespace GameScript {
namespace {
class WaitForResourceRecalcFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const WaitForResourceRecalcFunctor*)
{
    return 28;
}
}
}   // namespace f4m_14143c030

// @f4 0x14143c040
namespace f4m_14143c040 {
class TESFile {
public:
    bool FUN_14143c040();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c040()
{
    return handle != 0;
}
}   // namespace f4m_14143c040

// @f4 0x14143c050
namespace f4m_14143c050 {
class TESFile {
public:
    bool FUN_14143c050();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c050()
{
    return handle != 0;
}
}   // namespace f4m_14143c050

// @f4 0x14143c060
namespace f4m_14143c060 {
class TESFile {
public:
    bool FUN_14143c060();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c060()
{
    return handle != 0;
}
}   // namespace f4m_14143c060

// @f4 0x14143c070
namespace f4m_14143c070 {
class TESFile {
public:
    bool FUN_14143c070();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c070()
{
    return handle != 0;
}
}   // namespace f4m_14143c070

// @f4 0x14143c080
namespace f4m_14143c080 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c080(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c080

// @f4 0x14143c090
namespace f4m_14143c090 {
class TESFile {
public:
    bool FUN_14143c090();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c090()
{
    return handle != 0;
}
}   // namespace f4m_14143c090

// @f4 0x14143c0a0
namespace f4m_14143c0a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c0a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c0a0

// @f4 0x14143c0b0
namespace f4m_14143c0b0 {
class TESFile {
public:
    bool FUN_14143c0b0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c0b0()
{
    return handle != 0;
}
}   // namespace f4m_14143c0b0

// @f4 0x14143c0c0
namespace f4m_14143c0c0 {
class TESFile {
public:
    bool FUN_14143c0c0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c0c0()
{
    return handle != 0;
}
}   // namespace f4m_14143c0c0

// @f4 0x14143c0d0
namespace f4m_14143c0d0 {
class TESFile {
public:
    bool FUN_14143c0d0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c0d0()
{
    return handle != 0;
}
}   // namespace f4m_14143c0d0

// @f4 0x14143c0e0
namespace f4m_14143c0e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c0e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c0e0

// @f4 0x14143c0f0
namespace f4m_14143c0f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c0f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c0f0

// @f4 0x14143c100
namespace f4m_14143c100 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c100(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c100

// @f4 0x14143c110
namespace f4m_14143c110 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c110(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c110

// @f4 0x14143c120
namespace f4m_14143c120 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c120(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c120

// @f4 0x14143c130
namespace f4m_14143c130 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c130(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c130

// @f4 0x14143c140
namespace f4m_14143c140 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c140(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c140

// @f4 0x14143c150
namespace f4m_14143c150 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c150(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c150

// @f4 0x14143c160
namespace f4m_14143c160 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c160(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c160

// @f4 0x14143c170
namespace f4m_14143c170 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c170(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c170

// @f4 0x14143c180
namespace f4m_14143c180 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c180(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c180

// @f4 0x14143c190
namespace f4m_14143c190 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c190(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c190

// @f4 0x14143c1a0
namespace f4m_14143c1a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1a0

// @f4 0x14143c1b0
namespace f4m_14143c1b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1b0

// @f4 0x14143c1c0
namespace f4m_14143c1c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1c0

// @f4 0x14143c1d0
namespace f4m_14143c1d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1d0

// @f4 0x14143c1e0
namespace f4m_14143c1e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1e0

// @f4 0x14143c1f0
namespace f4m_14143c1f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c1f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c1f0

// @f4 0x14143c200
namespace f4m_14143c200 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c200(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c200

// @f4 0x14143c210
namespace f4m_14143c210 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c210(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c210

// @f4 0x14143c220
namespace f4m_14143c220 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c220(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c220

// @f4 0x14143c230
namespace f4m_14143c230 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c230(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c230

// @f4 0x14143c240
namespace f4m_14143c240 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c240(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c240

// @f4 0x14143c250
namespace f4m_14143c250 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c250(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c250

// @f4 0x14143c260
namespace f4m_14143c260 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c260(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c260

// @f4 0x14143c270
namespace f4m_14143c270 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c270(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c270

// @f4 0x14143c280
namespace f4m_14143c280 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c280(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c280

// @f4 0x14143c290
namespace f4m_14143c290 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c290(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c290

// @f4 0x14143c2a0
namespace f4m_14143c2a0 {
bool FUN_14143c2a0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace f4m_14143c2a0

// @f4 0x14143c2b0
namespace f4m_14143c2b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c2b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c2b0

// @f4 0x14143c2c0
namespace f4m_14143c2c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c2c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c2c0

// @f4 0x14143c2d0
namespace f4m_14143c2d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c2d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c2d0

// @f4 0x14143c2e0
namespace f4m_14143c2e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c2e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c2e0

// @f4 0x14143c2f0
namespace f4m_14143c2f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c2f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c2f0

// @f4 0x14143c300
namespace f4m_14143c300 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c300(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c300

// @f4 0x14143c310
namespace f4m_14143c310 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c310(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c310

// @f4 0x14143c320
namespace f4m_14143c320 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c320(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c320

// @f4 0x14143c330
namespace f4m_14143c330 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c330(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c330

// @f4 0x14143c340
namespace f4m_14143c340 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c340(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c340

// @f4 0x14143c350
namespace f4m_14143c350 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c350(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c350

// @f4 0x14143c360
namespace f4m_14143c360 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c360(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c360

// @f4 0x14143c370
namespace f4m_14143c370 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c370(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c370

// @f4 0x14143c380
namespace f4m_14143c380 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c380(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c380

// @f4 0x14143c390
namespace f4m_14143c390 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c390(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c390

// @f4 0x14143c3a0
namespace f4m_14143c3a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c3a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c3a0

// @f4 0x14143c3b0
namespace f4m_14143c3b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c3b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c3b0

// @f4 0x14143c3c0
namespace f4m_14143c3c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c3c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c3c0

// @f4 0x14143c3d0
namespace f4m_14143c3d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c3d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c3d0

// @f4 0x14143c3e0
namespace f4m_14143c3e0 {
class TESFile {
public:
    bool FUN_14143c3e0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c3e0()
{
    return handle != 0;
}
}   // namespace f4m_14143c3e0

// @f4 0x14143c3f0
namespace f4m_14143c3f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c3f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c3f0

// @f4 0x14143c400
namespace f4m_14143c400 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c400(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c400

// @f4 0x14143c410
namespace f4m_14143c410 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c410(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c410

// @f4 0x14143c420
namespace f4m_14143c420 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c420(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c420

// @f4 0x14143c430
namespace f4m_14143c430 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c430(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c430

// @f4 0x14143c440
namespace f4m_14143c440 {
class TESFile {
public:
    bool FUN_14143c440();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c440()
{
    return handle != 0;
}
}   // namespace f4m_14143c440

// @f4 0x14143c450
namespace f4m_14143c450 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c450(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c450

// @f4 0x14143c460
namespace f4m_14143c460 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c460(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c460

// @f4 0x14143c470
namespace f4m_14143c470 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c470(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c470

// @f4 0x14143c480
namespace f4m_14143c480 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c480(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c480

// @f4 0x14143c490
namespace f4m_14143c490 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c490(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c490

// @f4 0x14143c4a0
namespace f4m_14143c4a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4a0

// @f4 0x14143c4b0
namespace f4m_14143c4b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4b0

// @f4 0x14143c4c0
namespace f4m_14143c4c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4c0

// @f4 0x14143c4d0
namespace f4m_14143c4d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4d0

// @f4 0x14143c4e0
namespace f4m_14143c4e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4e0

// @f4 0x14143c4f0
namespace f4m_14143c4f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c4f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c4f0

// @f4 0x14143c500
namespace f4m_14143c500 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c500(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c500

// @f4 0x14143c510
namespace f4m_14143c510 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c510(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c510

// @f4 0x14143c520
namespace f4m_14143c520 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c520(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c520

// @f4 0x14143c530
namespace f4m_14143c530 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c530(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c530

// @f4 0x14143c540
namespace f4m_14143c540 {
class TESFile {
public:
    bool FUN_14143c540();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c540()
{
    return handle != 0;
}
}   // namespace f4m_14143c540

// @f4 0x14143c550
namespace f4m_14143c550 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c550(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c550

// @f4 0x14143c560
namespace f4m_14143c560 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c560(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c560

// @f4 0x14143c570
namespace f4m_14143c570 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c570(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c570

// @f4 0x14143c580
namespace f4m_14143c580 {
class TESFile {
public:
    bool FUN_14143c580();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c580()
{
    return handle != 0;
}
}   // namespace f4m_14143c580

// @f4 0x14143c590
namespace f4m_14143c590 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c590(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c590

// @f4 0x14143c5a0
namespace f4m_14143c5a0 {
class TESFile {
public:
    bool FUN_14143c5a0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c5a0()
{
    return handle != 0;
}
}   // namespace f4m_14143c5a0

// @f4 0x14143c5b0
namespace f4m_14143c5b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c5b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c5b0

// @f4 0x14143c5c0
namespace f4m_14143c5c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c5c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c5c0

// @f4 0x14143c5d0
namespace f4m_14143c5d0 {
class TESFile {
public:
    bool FUN_14143c5d0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c5d0()
{
    return handle != 0;
}
}   // namespace f4m_14143c5d0

// @f4 0x14143c5e0
namespace f4m_14143c5e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c5e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c5e0

// @f4 0x14143c5f0
namespace f4m_14143c5f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c5f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c5f0

// @f4 0x14143c600
namespace f4m_14143c600 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c600(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c600

// @f4 0x14143c610
namespace f4m_14143c610 {
class TESFile {
public:
    bool FUN_14143c610();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c610()
{
    return handle != 0;
}
}   // namespace f4m_14143c610

// @f4 0x14143c620
namespace f4m_14143c620 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c620(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c620

// @f4 0x14143c630
namespace f4m_14143c630 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c630(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c630

// @f4 0x14143c640
namespace f4m_14143c640 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c640(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c640

// @f4 0x14143c650
namespace f4m_14143c650 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c650(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c650

// @f4 0x14143c660
namespace f4m_14143c660 {
class TESFile {
public:
    bool IsValid();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::IsValid()
{
    return handle != 0;
}
}   // namespace f4m_14143c660

// @f4 0x14143c670
namespace f4m_14143c670 {
class TESFile {
public:
    bool FUN_14143c670();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_14143c670()
{
    return handle != 0;
}
}   // namespace f4m_14143c670

// @f4 0x14143c680
namespace f4m_14143c680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c680(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c680

// @f4 0x14143c690
namespace f4m_14143c690 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c690(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c690

// @f4 0x14143c6a0
namespace f4m_14143c6a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6a0

// @f4 0x14143c6b0
namespace f4m_14143c6b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6b0

// @f4 0x14143c6c0
namespace f4m_14143c6c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6c0

// @f4 0x14143c6d0
namespace f4m_14143c6d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6d0

// @f4 0x14143c6e0
namespace f4m_14143c6e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6e0

// @f4 0x14143c6f0
namespace f4m_14143c6f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c6f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c6f0

// @f4 0x14143c700
namespace f4m_14143c700 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c700(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c700

// @f4 0x14143c710
namespace f4m_14143c710 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c710(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c710

// @f4 0x14143c720
namespace f4m_14143c720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c720(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c720

// @f4 0x14143c730
namespace f4m_14143c730 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c730(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c730

// @f4 0x14143c740
namespace f4m_14143c740 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c740(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c740

// @f4 0x14143c750
namespace f4m_14143c750 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14143c750(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14143c750

// @f4 0x14143c760
namespace f4m_14143c760 {
namespace GameScript
{
class AnimCallbackMgr;
namespace Internal { class AnimationCallbacks; }
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> AnimationCallbacksPtr;
typedef BSTScatterTableEntry<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage> AnimCallbackEntry;
extern const AnimCallbackEntry DAT_14381d210;

class AnimCallbackMapKernel
    : BSTScatterTableTraits<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    AnimCallbackMapKernel() : capacity(0), freeCount(0), endEntry(&DAT_14381d210) { lastFree = 0; }

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const AnimCallbackEntry* endEntry;
};

class AnimCallbackTable : AnimCallbackMapKernel
{
public:
    AnimCallbackTable() : entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<AnimCallbackEntry> allocator;
    AnimCallbackEntry* entries;
};

struct AnimCallbackMap : BSTScatterTableDefaultKVStorage, AnimCallbackTable {};

extern GameScript::AnimCallbackMgr* DAT_145adc8f8;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef T Object; typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};

template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
public:
    static void InitSDM();

protected:
    explicit BSTSingletonSDM(T* instance) { DAT_145adc8f8 = instance; }
};

struct AnimCallbackLock : BSSpinLock
{
    AnimCallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class GameScript::AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimCallbackMgr() : BSTSingletonSDM(this), lock(AnimCallbackLock()), callbacks() {}

private:
    AnimCallbackLock lock;
    AnimCallbackMap callbacks;
};

extern __declspec(align(8)) unsigned char DAT_145adee20[sizeof(GameScript::AnimCallbackMgr)];

// src: PDB 1.10.155
template <>
void BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::InitSDM()
{
    if (!DAT_145adc8f8) {
        DAT_145adc8f8 = new (DAT_145adee20) GameScript::AnimCallbackMgr;
    }
}
}   // namespace f4m_14143c760

// @f4 0x14143c7c0
namespace f4m_14143c7c0 {
namespace GameScript
{
class AnimCallbackMgr;
namespace Internal { class AnimationCallbacks; }
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> AnimationCallbacksPtr;
typedef BSTScatterTableEntry<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage> AnimCallbackEntry;
extern const AnimCallbackEntry DAT_14381d210;

class AnimCallbackMapKernel
    : BSTScatterTableTraits<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    AnimCallbackMapKernel() : capacity(0), freeCount(0), endEntry(&DAT_14381d210) { lastFree = 0; }

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const AnimCallbackEntry* endEntry;
};

class AnimCallbackTable : AnimCallbackMapKernel
{
public:
    AnimCallbackTable() : entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<AnimCallbackEntry> allocator;
    AnimCallbackEntry* entries;
};

struct AnimCallbackMap : BSTScatterTableDefaultKVStorage, AnimCallbackTable {};

extern GameScript::AnimCallbackMgr* DAT_145adc8f8;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef T Object; typedef Policy Storage; };
template <class Traits>
struct BSTSingletonSDMBase : Traits, Traits::Storage
{
    static void InitSDM();
};

template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
protected:
    explicit BSTSingletonSDM(T* instance) { DAT_145adc8f8 = instance; }
};

struct AnimCallbackLock : BSSpinLock
{
    AnimCallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class GameScript::AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimCallbackMgr() : BSTSingletonSDM(this), lock(AnimCallbackLock()), callbacks() {}

private:
    AnimCallbackLock lock;
    AnimCallbackMap callbacks;
};

extern __declspec(align(8)) unsigned char DAT_145adee20[sizeof(GameScript::AnimCallbackMgr)];

// src: PDB 1.10.155
template <>
void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr,
                                      BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::InitSDM()
{
    if (!DAT_145adc8f8) {
        DAT_145adc8f8 = new (DAT_145adee20) GameScript::AnimCallbackMgr;
    }
}
}   // namespace f4m_14143c7c0

// @f4 0x14143c820
namespace f4m_14143c820 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14143c820 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14143c820(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14143c820::FUN_14143c820(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14143c820

// @f4 0x14143c860
namespace f4m_14143c860 {
// Always true (a trivial override).
bool FUN_14143c860()
{
    return true;
}
}   // namespace f4m_14143c860

// @f4 0x14143c870
namespace f4m_14143c870 {
// Always true (a trivial override).
bool FUN_14143c870()
{
    return true;
}
}   // namespace f4m_14143c870

// @f4 0x14143c880
namespace f4m_14143c880 {
// Always true (a trivial override).
bool FUN_14143c880()
{
    return true;
}
}   // namespace f4m_14143c880

// @f4 0x14143c890
namespace f4m_14143c890 {
// Always true (a trivial override).
bool FUN_14143c890()
{
    return true;
}
}   // namespace f4m_14143c890

// @f4 0x14143c8a0
namespace f4m_14143c8a0 {
// Always true (a trivial override).
bool FUN_14143c8a0()
{
    return true;
}
}   // namespace f4m_14143c8a0

// @f4 0x14143c8b0
namespace f4m_14143c8b0 {
struct Object_14143c8b0
{
    uint32_t FUN_14143c8b0() const;

    uint8_t unk00[0x1C];
    uint8_t unkBits : 1; // 0x1C
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_14143c8b0::FUN_14143c8b0() const
{
    return flag;
}
}   // namespace f4m_14143c8b0

// @f4 0x14143c8c0
namespace f4m_14143c8c0 {
// Always true (a trivial override).
bool FUN_14143c8c0()
{
    return true;
}
}   // namespace f4m_14143c8c0

// @f4 0x14143c8d0
namespace f4m_14143c8d0 {
// Always true (a trivial override).
bool FUN_14143c8d0()
{
    return true;
}
}   // namespace f4m_14143c8d0

// @f4 0x14143c8e0
namespace f4m_14143c8e0 {
struct Object_14143c8e0
{
    uint32_t FUN_14143c8e0() const;

    uint8_t unk00[0x24];
    uint8_t unkBits : 1; // 0x24
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_14143c8e0::FUN_14143c8e0() const
{
    return flag;
}
}   // namespace f4m_14143c8e0

// @f4 0x14143c8f0
namespace f4m_14143c8f0 {
// Always true (a trivial override).
bool FUN_14143c8f0()
{
    return true;
}
}   // namespace f4m_14143c8f0

// @f4 0x14143c900
namespace f4m_14143c900 {
// Always true (a trivial override).
bool FUN_14143c900()
{
    return true;
}
}   // namespace f4m_14143c900

// @f4 0x14143c910
namespace f4m_14143c910 {
// Always false (a trivial override).
bool FUN_14143c910()
{
    return false;
}
}   // namespace f4m_14143c910

// @f4 0x14143c920
namespace f4m_14143c920 {
// Always true (a trivial override).
bool FUN_14143c920()
{
    return true;
}
}   // namespace f4m_14143c920

// @f4 0x14143c930
namespace f4m_14143c930 {
// Always true (a trivial override).
bool FUN_14143c930()
{
    return true;
}
}   // namespace f4m_14143c930

// @f4 0x14143c940
namespace f4m_14143c940 {
// Always true (a trivial override).
bool FUN_14143c940()
{
    return true;
}
}   // namespace f4m_14143c940

// @f4 0x14143c950
namespace f4m_14143c950 {
// Always true (a trivial override).
bool FUN_14143c950()
{
    return true;
}
}   // namespace f4m_14143c950

// @f4 0x14143c960
namespace f4m_14143c960 {
// Always true (a trivial override).
bool FUN_14143c960()
{
    return true;
}
}   // namespace f4m_14143c960

// @f4 0x14143c970
namespace f4m_14143c970 {
// Always true (a trivial override).
bool FUN_14143c970()
{
    return true;
}
}   // namespace f4m_14143c970

// @f4 0x14143c980
namespace f4m_14143c980 {
// Always true (a trivial override).
bool FUN_14143c980()
{
    return true;
}
}   // namespace f4m_14143c980

// @f4 0x14143c990
namespace f4m_14143c990 {
// src: reasoned layout: the object starts with a pointer that, when set, makes the test true at once.
struct PointerHolder_14143c990 {
    void* value;  // 00
};

bool FUN_1412c6d60(PointerHolder_14143c990* holder);

// src: reasoned; name unknown. True when the held pointer is set, otherwise asks FUN_1412c6d60.
bool FUN_14143c990(PointerHolder_14143c990* holder)
{
    return holder->value != 0 || FUN_1412c6d60(holder);
}
}   // namespace f4m_14143c990

// @f4 0x14143c9c0
namespace f4m_14143c9c0 {
extern "C" void* DAT_145adc8f8;
extern "C" void FUN_1412d2cd0(void);
extern "C" void FUN_1412ce4c0(void* self, void (*fn)(void), uint8_t flag);

extern "C" void FUN_14143c9c0(void)
{
    void* p = DAT_145adc8f8;
    if (p != nullptr) {
        FUN_1412ce4c0(reinterpret_cast<uint8_t*>(p) + 0x18, FUN_1412d2cd0, 1);
        DAT_145adc8f8 = nullptr;
    }
}
}   // namespace f4m_14143c9c0

// @f4 0x14143ca00
namespace f4m_14143ca00 {
struct Manager_14143ca00
{
    char pad00[0x18];
    char registry[1];           // 0x18
};

extern Manager_14143ca00* DAT_145adc8f8;

void FUN_1412d2cd0();
void FUN_1412ce4c0(void* registry, void (*callback)(), bool flag);

void FUN_14143ca00()
{
    if (DAT_145adc8f8)
    {
        FUN_1412ce4c0(DAT_145adc8f8->registry, FUN_1412d2cd0, true);
        DAT_145adc8f8 = 0;
    }
}
}   // namespace f4m_14143ca00

// @f4 0x14143ca40
namespace f4m_14143ca40 {
void FUN_1413fee80();

void FUN_14143ca40(void)
{
    FUN_1413fee80();
    return;
}
}   // namespace f4m_14143ca40

// @f4 0x14143ca50
namespace f4m_14143ca50 {
class Actor;
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433240(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433240(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ca50

// @f4 0x14143cab0
namespace f4m_14143cab0 {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433770(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433770(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cab0

// @f4 0x14143cb10
namespace f4m_14143cb10 {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1414338c0(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1414338c0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cb10

// @f4 0x14143cb70
namespace f4m_14143cb70 {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433ab0(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433ab0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cb70

// @f4 0x14143cbd0
namespace f4m_14143cbd0 {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433ca0(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESObjectREFR*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433ca0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cbd0

// @f4 0x14143cc30
namespace f4m_14143cc30 {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141434af0(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141434af0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cc30

// @f4 0x14143cc90
namespace f4m_14143cc90 {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141437d00(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141437d00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cc90

// @f4 0x14143ccf0
namespace f4m_14143ccf0 {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141432870(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141432870(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ccf0

// @f4 0x14143cd50
namespace f4m_14143cd50 {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141432ac0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141432ac0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cd50

// @f4 0x14143cdb0
namespace f4m_14143cdb0 {
struct ScriptFrame;
struct ScriptResult;
struct ScriptVM;
struct ScriptTarget;

struct ScriptStack
{
    ScriptFrame* frame;
};

typedef float (*ScriptCallback)(ScriptVM* vm, uint32_t stackId, ScriptTarget* target);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    ScriptCallback callback;
};

uint32_t FUN_142704000(ScriptFrame* frame, ScriptStack* stack);
bool FUN_141432f10(ScriptResult* output, ScriptCallback callback, ScriptVM* vm,
                   uint32_t stackId, ScriptResult* result);

bool FUN_14143cdb0(NativeScriptCall* call, ScriptResult* output, ScriptVM* vm,
                   uint32_t stackId, ScriptResult* result, ScriptStack* stack)
{
    FUN_142704000(stack->frame, stack);
    return FUN_141432f10(output, call->callback, vm, stackId, result);
}
}   // namespace f4m_14143cdb0

// @f4 0x14143ce10
namespace f4m_14143ce10 {
class BGSEncounterZone;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1414334f0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSEncounterZone*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1414334f0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, BGSEncounterZone*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ce10

// @f4 0x14143ce70
namespace f4m_14143ce70 {
class BGSLocation;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433590(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSLocation*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433590(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ce70

// @f4 0x14143ced0
namespace f4m_14143ced0 {
__int64 FUN_141433630(__int64 arSelf, __int64 pStub, __int64 arVM, int auiStackID, __int64 arRetVal);  // StubHandler::CallStub
void FUN_142704000(__int64 aParent, __int64 arStackFrame);  // BSScript::Stack::GetPageForFrame

// BSScript::StackFrame: the parent page pointer is the first field.
struct StackFrame
{
    __int64 rkParent;
};

// BSScript::NativeFunction0<...>: the stub pointer sits at offset 0x50.
struct NativeFunction
{
    char gap[0x50];
    __int64 pStub;
};

// BSScript::NativeFunction0<TESObjectREFR,BGSScene *>::MarshallAndDispatch  // src: PDB 1.10.155
__int64 FUN_14143ced0(NativeFunction* pThis, __int64 arSelf, __int64 arVM, int auiStackID, __int64 arRetVal, StackFrame* arStackFrame)
{
    FUN_142704000(arStackFrame->rkParent, (__int64)arStackFrame);
    return FUN_141433630(arSelf, pThis->pStub, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_14143ced0

// @f4 0x14143cf30
namespace f4m_14143cf30 {
class BGSVoiceType;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1414336d0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSVoiceType*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1414336d0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, BGSVoiceType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cf30

// @f4 0x14143cf90
namespace f4m_14143cf90 {
class TESKey;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433a10(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, TESKey*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433a10(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, TESKey*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cf90

// @f4 0x14143cff0
namespace f4m_14143cff0 {
class TESObjectCELL;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141433c00(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, TESObjectCELL*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141433c00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, TESObjectCELL*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143cff0
