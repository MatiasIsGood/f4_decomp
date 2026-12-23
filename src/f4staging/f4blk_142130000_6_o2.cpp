// src/f4staging/f4blk_142130000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <intrin.h>

// @f4 0x142136000
namespace f4m_142136000 {
// The loader state classes are not in the shared headers yet: only the
// pieces this accessor reaches are declared here.

namespace Scaleform
{
namespace GFx
{

class FontCompactorParams;
class FontPackParams;
class ImageCreator;
class ImageFileHandlerRegistry;
class ImagePackParamsBase;
class ImportVisitor;
class MovieDefBindStates;
class URLBuilder;
class FileOpener;

template <class T, int Stat>
class RefCountBase
{
public:
    virtual ~RefCountBase()
    {
    }

private:
    int RefCount;
};

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0)
    {
    }
    T* GetPtr() const
    {
        return pObject;
    }
    T* operator->() const
    {
        return pObject;
    }
    operator T*() const
    {
        return pObject;
    }

private:
    T* pObject;
};

// The states a movie binding depends on; the states themselves are found in
// the loader and snapshotted here.
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBuilder;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    FontCompactorParams* GetFontCompactorParams() const;

private:
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x142136000
FontCompactorParams* LoadStates::GetFontCompactorParams() const
{
    return pBindStates->pFontCompactorParams;
}

}
}
}   // namespace f4m_142136000

// @f4 0x142136010
namespace f4m_142136010 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void FUN_1421f9e70(void*, void*);

void FUN_142136010(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg2->m0;
    FUN_1421f9e70(value, &tmp);
}
}   // namespace f4m_142136010

// @f4 0x1421360e0
namespace f4m_1421360e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* FUN_1421360e0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m40;
    apArg2->m4 = apArg1->m44;
    apArg2->m8 = apArg1->m48;
    apArg2->mc = apArg1->m4c;
    return apArg2;
}
}   // namespace f4m_1421360e0

// @f4 0x142136100
namespace f4m_142136100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_142136100(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_142136100

// @f4 0x142136110
namespace f4m_142136110 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void FUN_1421fb4e0(void*, void*, void*);

void FUN_142136110(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    FUN_1421fb4e0(value, apArg2, &tmp);
}
}   // namespace f4m_142136110

// @f4 0x142136150
namespace f4m_142136150 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142136150();
};

int BGSActionData::FUN_142136150() {
    return 0;
}
}   // namespace f4m_142136150

// @f4 0x142136160
namespace f4m_142136160 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class Stream
{
};

class LoadProcess
{
public:
    uint8_t unknown000[0x50];
    Stream inlineStream;
    uint8_t unknown051[0x3C7];
    Stream* stream;
};

}}

Scaleform::GFx::Stream* FUN_142136160(Scaleform::GFx::LoadProcess* object)
{
    if (object->stream)
        return object->stream;
    return &object->inlineStream;
}
}   // namespace f4m_142136160

// @f4 0x142136180
namespace f4m_142136180 {
struct Obj_142136180
{
    char pad[44];
    int f;
};

int FUN_142136180(Obj_142136180* p)
{
    return p->f;
}
}   // namespace f4m_142136180

// @f4 0x142136190
namespace f4m_142136190 {
struct Object_142136190 {
    char pad00[0x50];
    char inlineStorage[0x418 - 0x50];
    void* pData;                 
};

void FUN_1422fa170(void* data);

void FUN_142136190(Object_142136190* object)
{
    void* data = object->pData;
    if (data == 0)
        data = &object->inlineStorage;
    FUN_1422fa170(data);
}
}   // namespace f4m_142136190

// @f4 0x1421361b0
namespace f4m_1421361b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x74];
    int m74; // +0x74
};


int FUN_1421361b0(Object* apArg1)
{
    return apArg1->m38->m74;
}
}   // namespace f4m_1421361b0

// @f4 0x1421361c0
namespace f4m_1421361c0 {
// src: PC_PDB_2019 0x1421361c0
namespace Scaleform {
namespace GFx {
namespace MovieDataDef {
class LoadTaskData {
public:
    unsigned int GetTotalFrames() const;
};
}
}
}

unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetTotalFrames() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x74);
}
}   // namespace f4m_1421361c0

// @f4 0x1421361d0
namespace f4m_1421361d0 {
extern void FUN_1422fc1e0(uint64_t);

uint64_t FUN_1421361d0(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  FUN_1422fc1e0((uint64_t)(value1));
  *(uint8_t *)(value1 + 0x58) = 1;
  return *(uint64_t *)(value1 + 0x20);
}
}   // namespace f4m_1421361d0

// @f4 0x142136200
namespace f4m_142136200 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x30];
    unsigned char m58; // +0x58
};

void FUN_1422fc1e0(void*);

void* FUN_142136200(Object* apArg1)
{
    FUN_1422fc1e0(apArg1);
    void* value = apArg1->m20;
    apArg1->m58 = 1;
    return value;
}
}   // namespace f4m_142136200

// @f4 0x142136270
namespace f4m_142136270 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142136270()
{
    return false;
}
}   // namespace f4m_142136270

// @f4 0x142136280
namespace f4m_142136280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_142136280(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_142136280

// @f4 0x142136290
namespace f4m_142136290 {
namespace Scaleform {
namespace GFx {

class Resource;

class ResourceHandle
{
public:
    enum HandleType
    {
        HT_Invalid = 0,
        HT_Index   = 1,
        HT_Pointer = 2
    };

    HandleType HType;
    union
    {
        unsigned int  BindIndex;
        Resource*     pResource;
    };

    bool IsIndex() const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142136290
bool Scaleform::GFx::ResourceHandle::IsIndex() const
{
    return HType == HT_Index;
}
}   // namespace f4m_142136290

// @f4 0x1421362a0
namespace f4m_1421362a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421362a0()
{
    return false;
}
}   // namespace f4m_1421362a0

// @f4 0x1421362b0
namespace f4m_1421362b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421362b0()
{
    return true;
}
}   // namespace f4m_1421362b0

// @f4 0x1421362c0
namespace f4m_1421362c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421362c0()
{
    return true;
}
}   // namespace f4m_1421362c0

// @f4 0x1421362d0
namespace f4m_1421362d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421362d0()
{
    return false;
}
}   // namespace f4m_1421362d0

// @f4 0x1421362e0
namespace f4m_1421362e0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421362e0()
{
    return true;
}
}   // namespace f4m_1421362e0

// @f4 0x1421362f0
namespace f4m_1421362f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421362f0()
{
    return true;
}
}   // namespace f4m_1421362f0

// @f4 0x142136300
namespace f4m_142136300 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142136300()
{
    return true;
}
}   // namespace f4m_142136300

// @f4 0x142136310
namespace f4m_142136310 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142136310()
{
    return true;
}
}   // namespace f4m_142136310

// @f4 0x142136320
namespace f4m_142136320 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142136320()
{
    return false;
}
}   // namespace f4m_142136320

// @f4 0x142136330
namespace f4m_142136330 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142136330()
{
    return true;
}
}   // namespace f4m_142136330

// @f4 0x142136340
namespace f4m_142136340 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142136340()
{
    return false;
}
}   // namespace f4m_142136340

// @f4 0x142136350
namespace f4m_142136350 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142136350()
{
    return true;
}
}   // namespace f4m_142136350

// @f4 0x142136360
namespace f4m_142136360 {
// src: PC_PDB_2019 0x142136360

namespace Scaleform {
namespace GFx {

// Minimal stand-in for Scaleform::GFx::LoadProcess (size 1056).
// Only the fields touched here are modelled, at their original offsets.
class LoadProcess {
public:
    unsigned int unk00;      // 0x00  LoaderTask base region
    unsigned int unk04;      // 0x04
    unsigned int unk08;      // 0x08
    unsigned int unk0C;      // 0x0C
    unsigned int unk10;      // 0x10
    unsigned int unk14;      // 0x14
    unsigned int unk18;      // 0x18
    unsigned int unk1C;      // 0x1C
    unsigned int unk20;      // 0x20  LogBase<LoadProcess> base region
    unsigned int unk24;      // 0x24
    unsigned int ParseFlags; // 0x28

    bool IsVerboseParse() const;
};

bool LoadProcess::IsVerboseParse() const {
    return (ParseFlags & 1u) != 0u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142136360

// @f4 0x142136370
namespace f4m_142136370 {
namespace Scaleform {
namespace GFx {

class Stream;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();

    static void LoadData(Stream* pin, unsigned char* pdata, unsigned __int64 datalen, unsigned __int64 offsetInBytes);
};

}
}

// Reads datalen bytes from the stream into the given buffer.
void FUN_1422fba80(Scaleform::GFx::Stream* pin, unsigned char* pdata, unsigned __int64 datalen);

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x142136370
// Loads a tag's data from the stream into pdata, starting offsetInBytes into the buffer.
void ExecuteTag::LoadData(Stream* pin, unsigned char* pdata, unsigned __int64 datalen, unsigned __int64 offsetInBytes)
{
    FUN_1422fba80(pin, pdata + offsetInBytes, datalen);
}

}
}
}   // namespace f4m_142136370

// @f4 0x142136380
namespace f4m_142136380 {
namespace Scaleform {

enum LogMessageType { LogMessage_Error = 0x30000 };
enum LogChannel { LogChannel_General = 0x1000 };
enum LogConstants { Log_Error = LogChannel_General | LogMessage_Error };

class LogMessageId {
public:
    int Id;
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(LogMessageId const& other) : Id(other.Id) {}
};

class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, char const* fmt, char* args);
    static Log* GetGlobalLog();
};

}

extern "C" Scaleform::Log* FUN_1421afab0();

namespace Scaleform {
inline Log* Log::GetGlobalLog() { return FUN_1421afab0(); }

namespace GFx {

template <class C>
class Ptr {
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* p) : pObject(p) {}
    inline C* GetPtr() const { return pObject; }
    inline operator C*() const { return pObject; }
    inline C* operator->() const { return pObject; }
    inline bool operator!() const { return pObject == 0; }
};

class State {
public:
    virtual ~State();
    int refCount;
    int stateType;
    int pad0C;
};

class LogState;

template <class Derived>
class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool IsLogNotNull() const { return 0; }
    void LogError(char const* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState> {
public:
    Ptr<Log> pLog;
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
    bool IsLogNotNull() const { return 1; }
};

class MovieDefBindStates;

class LoadStates {
public:
    virtual ~LoadStates();
    int refCount;
    int pad0C;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    int unk08, unk0C, unk10, unk14;
    LoadStates* pLoadStates;
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    Log* GetLog() const { return pLoadStates->pLog ? pLoadStates->pLog->GetLog() : 0; }
};

template <class Derived>
void LogBase<Derived>::LogError(char const* pfmt, ...) const {
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    Log* plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Error, pfmt, argList);
    va_end(argList);
}

// src: PC_PDB_2019 0x142136380
template void LogBase<LoadProcess>::LogError(char const*, ...) const;

}}
}   // namespace f4m_142136380

// @f4 0x1421363f0
namespace f4m_1421363f0 {
// src: PC_PDB_2019 0x1421363f0

namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess
        {
        };

        // A log sink; the parse log takes printf-style arguments.
        template <class T>
        class LogBase
        {
        public:
            void LogParse(char const* pfmt, ...) const;
        };

        template <class T>
        void LogBase<T>::LogParse(char const* pfmt, ...) const
        {
            va_list args;
            va_start(args, pfmt);
            va_end(args);
        }

        template class LogBase<LoadProcess>;
    }
}
}   // namespace f4m_1421363f0

// @f4 0x142136430
namespace f4m_142136430 {
// src: PC_PDB_2019 0x142136430
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogWarning

namespace Scaleform {

class Log;
extern "C" Log* FUN_1421afab0();

class LogMessageId {
public:
    int Id;
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};

class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, char* argList);
};

namespace GFx {

enum LogConstants {
    Log_Warning = 0x21000
};

template <class T>
class Ptr {
public:
    T* pObject;
    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class Derived>
class LogBase {
public:
    virtual ~LogBase() {}
    virtual bool IsVerboseActionErrors() const { return true; }
    bool IsLogNotNull() const { return 0; }

    void LogWarning(const char* pfmt, ...) const;
};

class State {
public:
    virtual ~State();
    void* pad08;
    void* pad10;
};

class LogState : public State, public LogBase<LogState> {
public:
    Ptr<Log> pLog; // offset 0x20

    Log* GetLog() const {
        return pLog ? pLog.GetPtr() : FUN_1421afab0();
    }
    bool IsLogNotNull() const { return 1; }
};

class LoadStates {
public:
    char pad00[0x18];
    Ptr<LogState> pLog; // offset 0x18

    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    char pad08[0x10];
    Ptr<LoadStates> pLoadStates; // offset 0x18
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    LogState* GetLogState() const { return pLoadStates->pLog; }
    Log* GetLog() const { return pLoadStates->pLog ? pLoadStates->pLog->GetLog() : 0; }
};

template <class Derived>
void LogBase<Derived>::LogWarning(const char* pfmt, ...) const {
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    Log* plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Warning, pfmt, argList);
    va_end(argList);
}

template void LogBase<LoadProcess>::LogWarning(const char* pfmt, ...) const;

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142136430

// @f4 0x1421364c0
namespace f4m_1421364c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421364c0() {
}
}   // namespace f4m_1421364c0

// @f4 0x1421364d0
namespace f4m_1421364d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421364d0() {
}
}   // namespace f4m_1421364d0

// @f4 0x1421364e0
namespace f4m_1421364e0 {
void FUN_142136600();

void FUN_1421364e0(void)
{
    FUN_142136600();
    return;
}
}   // namespace f4m_1421364e0

// @f4 0x1421364f0
namespace f4m_1421364f0 {
extern void FUN_142122aa0(uint64_t, uint64_t);
extern void FUN_142136ed0(uint64_t, uint64_t, uint64_t);

void FUN_1421364f0(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  FUN_142136ed0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    FUN_142122aa0((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_1421364f0

// @f4 0x142136550
namespace f4m_142136550 {
extern void FUN_142134260(uint64_t, uint64_t);
extern void FUN_142136fa0(uint64_t, uint64_t, uint64_t);

void FUN_142136550(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_142136fa0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x40 + argument1[1] * 0x40;
  if (value1 != 0) {
    FUN_142134260((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142136550

// @f4 0x1421365a0
namespace f4m_1421365a0 {
extern void FUN_1421247a0(uint64_t, uint64_t, uint64_t);
extern void FUN_142136e10(uint64_t, uint64_t, uint64_t);

void FUN_1421365a0(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  FUN_142136e10((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    FUN_1421247a0((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_1421365a0

// @f4 0x142136600
namespace f4m_142136600 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142136600
template <>
void ArrayData<Scaleform::GFx::ExecuteTag*, AllocatorGH<Scaleform::GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false>>::PushBack(Scaleform::GFx::ExecuteTag* const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142136600

// @f4 0x142136680
namespace f4m_142136680 {
extern void FUN_142122aa0(uint64_t, uint64_t);
extern void FUN_142136ed0(uint64_t, uint64_t, uint64_t);

void FUN_142136680(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  FUN_142136ed0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    FUN_142122aa0((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_142136680

// @f4 0x1421366e0
namespace f4m_1421366e0 {
extern void FUN_142134260(uint64_t, uint64_t);
extern void FUN_142136fa0(uint64_t, uint64_t, uint64_t);

void FUN_1421366e0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_142136fa0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x40 + argument1[1] * 0x40;
  if (value1 != 0) {
    FUN_142134260((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421366e0

// @f4 0x142136730
namespace f4m_142136730 {
extern void FUN_1421247a0(uint64_t, uint64_t, uint64_t);
extern void FUN_142136e10(uint64_t, uint64_t, uint64_t);

void FUN_142136730(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  FUN_142136e10((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    FUN_1421247a0((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142136730

// @f4 0x142136790
namespace f4m_142136790 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            float ReadFloat();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 32-bit float at the byte-aligned position.
// src: PC_PDB_2019 0x142136790
float Scaleform::GFx::Stream::ReadFloat()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    union
    {
        float F;
        UInt32 U;
    } u;
    u.U = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return u.F;
}
}   // namespace f4m_142136790

// @f4 0x142136810
namespace f4m_142136810 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess;

        class Stream
        {
        public:
            char pad00[0x29];
            uint8_t UnusedBits;             // 0x29
            char pad2a[0x4c - 0x2a];
            unsigned Pos;                       // 0x4c
            int DataSize;                  // 0x50
            char pad54[0x60 - 0x54];
            uint8_t* pBuffer;               // 0x60
            char pad68[0x3c8 - 0x68];

            int16_t ReadS16_142136810()
            {
                UnusedBits = 0;
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                uint16_t value = (uint16_t)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return (int16_t)value;
            }

        private:
            bool PopulateBuffer(int needBytes);
        };

        class LoadProcess
        {
        public:
            char pad00[0x50];
            Stream ProcessInfo;             // 0x50
            Stream* pAltStream;             // 0x418

            short ReadS16_142136810();
        };

        // src: PC_PDB_2019 0x142136810
        short LoadProcess::ReadS16_142136810()
        {
            Stream* s = pAltStream ? pAltStream : &ProcessInfo;
            return s->ReadS16_142136810();
        }
    }
}
}   // namespace f4m_142136810

// @f4 0x142136870
namespace f4m_142136870 {
namespace Scaleform { namespace GFx {
class Stream {
public:
    void Align() { UnusedBits = 0; }
    __forceinline uint32_t ReadU32() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 4)
            PopulateBuffer(4);
        uint32_t val = uint32_t(pBuffer[Pos]) | (uint32_t(pBuffer[Pos + 1]) << 8) | (uint32_t(pBuffer[Pos + 2]) << 16) | (uint32_t(pBuffer[Pos + 3]) << 24);
        Pos += 4;
        return val;
    }
private:
    bool PopulateBuffer(int size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t UnusedBits;   // 29
    uint16_t unk2a;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    unsigned Pos;         // 4c
    unsigned DataSize;    // 50
    uint32_t unk54;
    uint64_t unk58;
    const uint8_t* pBuffer;   // 60
};
struct SWFProcessInfo { Stream ProcessStream; };
class LoadProcess {
public:
    uint32_t ReadU32();
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.ProcessStream; }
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
    SWFProcessInfo ProcessInfo;   // 50
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    Stream* pAltStream;           // 418
};
}}

// src: PC_PDB_2019 0x142136870
uint32_t Scaleform::GFx::LoadProcess::ReadU32() {
    return GetStream()->ReadU32();
}
}   // namespace f4m_142136870

// @f4 0x1421368f0
namespace f4m_1421368f0 {
extern void FUN_1422fa580(uint64_t);

uint8_t FUN_1421368f0(int64_t argument1)
{
  uint8_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x418);
  if (value2 == 0) {
    value2 = argument1 + 0x50;
  }
  *(uint8_t *)(value2 + 0x29) = 0;
  if (*(int *)(value2 + 0x50) - *(int *)(value2 + 0x4c) < 1) {
    FUN_1422fa580((uint64_t)(value2));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(value2 + 0x4c) + *(int64_t *)(value2 + 0x60));
  *(uint32_t *)(value2 + 0x4c) = *(uint32_t *)(value2 + 0x4c) + 1;
  return value1;
}
}   // namespace f4m_1421368f0

// @f4 0x142136940
namespace f4m_142136940 {
struct Reader_142136940
{
    uint8_t unk00[0x29];
    uint8_t flag29;          
    uint8_t unk2a[0x4c - 0x2a];
    uint32_t pos;            
    uint32_t end;            
    uint8_t unk54[0x60 - 0x54];
    uint8_t* buffer;         
};

void FUN_1422fa580(Reader_142136940* reader);

uint8_t FUN_142136940(Reader_142136940* reader)
{
    reader->flag29 = 0;
    if ((int)(reader->end - reader->pos) < 1)
        FUN_1422fa580(reader);

    uint32_t index = reader->pos;
    uint8_t value = reader->buffer[index];
    reader->pos = index + 1;
    return value;
}
}   // namespace f4m_142136940

// @f4 0x1421369a0
namespace f4m_1421369a0 {
namespace Scaleform {
namespace GFx {

class LoadProcess;
struct TagInfo;

typedef void (*TagLoaderFunction)(LoadProcess*, const TagInfo&);

} // namespace GFx
} // namespace Scaleform

extern "C" Scaleform::GFx::TagLoaderFunction DAT_143867cf0[0x5c];

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421369a0
bool RegisterTagLoader(unsigned int tagType, TagLoaderFunction tagLoaderFunc) {
    if (tagType >= 0x5c) {
        return false;
    }
    DAT_143867cf0[tagType] = tagLoaderFunc;
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421369a0

// @f4 0x1421369c0
namespace f4m_1421369c0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace GFx { class ExecuteTag; }

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1421369c0
	template <>
	void ArrayDataBase<GFx::ExecuteTag*, AllocatorGH<GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, 0>>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<GFx::ExecuteTag*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Realloc(Data, sizeof(GFx::ExecuteTag*) * newCapacity);
			else
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Alloc(pheapAddr, sizeof(GFx::ExecuteTag*) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1421369c0

// @f4 0x142136a70
namespace f4m_142136a70 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct FrameLabelInfo { char pad[24]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x142136a70
template void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136a70

// @f4 0x142136b20
namespace f4m_142136b20 {
// Scaleform array storage (SF_Array.h): growing or releasing the buffer of an array of import symbols.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
        void* pName;
        void* pExtra;
    };
};
}

// src: PC_PDB_2019 0x142136b20
template void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136b20

// @f4 0x142136bc0
namespace f4m_142136bc0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { struct TextureGlyph { char pad[64]; }; }}
namespace Scaleform {

// src: PC_PDB_2019 0x142136bc0
template void ArrayDataBase<Render::TextureGlyph, AllocatorGH<Render::TextureGlyph, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136bc0

// @f4 0x142136c60
namespace f4m_142136c60 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { struct TextureGlyph { char pad[64]; }; }}
namespace Scaleform {

// src: PC_PDB_2019 0x142136c60
template void ArrayDataBase<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136c60

// @f4 0x142136db0
namespace f4m_142136db0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1421369c0(ArrData* self, void* heap, uint64_t newCap);

void target_142136db0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1421369c0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1421369c0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142136db0

// @f4 0x142136e10
namespace f4m_142136e10 {
// src: PC_PDB_2019 0x142136e10 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class StringDH, a string with its heap)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorDH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (struct, members Name, Number)
            struct FrameLabelInfo
            {
                StringDH Name;
                unsigned long Number;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136e10

// @f4 0x142136ed0
namespace f4m_142136ed0 {
// src: PC_PDB_2019 0x142136ed0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorLH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class ImportData
        {
        public:
            // src: PDB 1.10.155 (struct, members SymbolName, CharacterId, BindIndex)
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorLH<GFx::ImportData::Symbol, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136ed0

// @f4 0x142136fa0
namespace f4m_142136fa0 {
struct Item_142136fa0
{
    virtual void unk00(int flags) = 0;  
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

struct Container_142136fa0
{
    Item_142136fa0* data;               
    uint64_t count;                     
    uint64_t capacity;                  
};

void FUN_142136bc0(Container_142136fa0* container, void* allocator, uint64_t capacity);

void FUN_142136fa0(Container_142136fa0* container, void* allocator, uint64_t newCount)
{
    uint64_t count = container->count;
    if (newCount < count) {
        count -= newCount;
        Item_142136fa0* item = container->data + count + newCount - 1;
        while (count != 0) {
            item->unk00(0);
            --item;
            --count;
        }
        if (newCount < container->capacity / 2)
            FUN_142136bc0(container, allocator, newCount);
        container->count = newCount;
    } else if (newCount > container->capacity) {
        FUN_142136bc0(container, allocator, newCount + newCount / 4);
        container->count = newCount;
    } else {
        container->count = newCount;
    }
}
}   // namespace f4m_142136fa0
