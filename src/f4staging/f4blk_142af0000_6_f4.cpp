// src/f4staging/f4blk_142af0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af6070
namespace f4m_142af6070 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bfef60();
extern Setting DAT_14384f6e8; // src: fBias:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af6070();
};

// src: dynamic initializer of the INI preference setting fBias:NVHBAO
void SettingInitializer::FUN_142af6070()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f6e8);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f6e8).SettingInit::SettingInit();
    atexit(FUN_142bfef60);
}
}   // namespace f4m_142af6070

// @f4 0x142af60f0
namespace f4m_142af60f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bfefb0();
extern Setting DAT_14384f748; // src: fBlurSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af60f0();
};

// src: dynamic initializer of the INI preference setting fBlurSharpness:NVHBAO
void SettingInitializer::FUN_142af60f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f748);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f748).SettingInit::SettingInit();
    atexit(FUN_142bfefb0);
}
}   // namespace f4m_142af60f0

// @f4 0x142af6170
namespace f4m_142af6170 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff000();
extern Setting DAT_14384f7a8; // src: fBlurSharpnessProfileBackgroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af6170();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileBackgroundViewDepth:NVHBAO
void SettingInitializer::FUN_142af6170()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f7a8);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f7a8).SettingInit::SettingInit();
    atexit(FUN_142bff000);
}
}   // namespace f4m_142af6170

// @f4 0x142af61f0
namespace f4m_142af61f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff050();
extern Setting DAT_14384f778; // src: fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af61f0();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO
void SettingInitializer::FUN_142af61f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f778);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f778).SettingInit::SettingInit();
    atexit(FUN_142bff050);
}
}   // namespace f4m_142af61f0

// @f4 0x142af6270
namespace f4m_142af6270 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff0a0();
extern Setting DAT_14384f790; // src: fBlurSharpnessProfileForegroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af6270();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundViewDepth:NVHBAO
void SettingInitializer::FUN_142af6270()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f790);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f790).SettingInit::SettingInit();
    atexit(FUN_142bff0a0);
}
}   // namespace f4m_142af6270

// @f4 0x142af62f0
namespace f4m_142af62f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff0f0();
extern Setting DAT_14384f7d8; // src: fCoarseAO:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af62f0();
};

// src: dynamic initializer of the INI preference setting fCoarseAO:NVHBAO
void SettingInitializer::FUN_142af62f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f7d8);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f7d8).SettingInit::SettingInit();
    atexit(FUN_142bff0f0);
}
}   // namespace f4m_142af62f0

// @f4 0x142af6370
namespace f4m_142af6370 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff140();
extern Setting DAT_14384f820; // src: fDepthThresholdMaxViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af6370();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdMaxViewDepth:NVHBAO
void SettingInitializer::FUN_142af6370()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f820);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f820).SettingInit::SettingInit();
    atexit(FUN_142bff140);
}
}   // namespace f4m_142af6370

// @f4 0x142af63f0
namespace f4m_142af63f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void FUN_142bff190();
extern Setting DAT_14384f838; // src: fDepthThresholdSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void FUN_142af63f0();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdSharpness:NVHBAO
void SettingInitializer::FUN_142af63f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&DAT_14384f838);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f838).SettingInit::SettingInit();
    atexit(FUN_142bff190);
}
}   // namespace f4m_142af63f0

// @f4 0x142af6470
namespace f4m_142af6470 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting DAT_14384f7c0;
extern INIPrefSettingCollection* DAT_145b5be58;
__declspec(noalias) unsigned int FUN_14010a0a0() throw();
void FUN_142bff1e0();
int FUN_142936bcc(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    FUN_142936bcc(FUN_142bff1e0);
}

void FUN_142af6470()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            FUN_14010a0a0();
            DAT_145b5be58->Add(&DAT_14384f7c0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f7c0).SettingInit::SettingInit();
    {
        FUN_142936bcc(FUN_142bff1e0);
    }
}
}   // namespace f4m_142af6470

// @f4 0x142af64f0
namespace f4m_142af64f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting DAT_14384f700;
extern INIPrefSettingCollection* DAT_145b5be58;
__declspec(noalias) unsigned int FUN_14010a0a0() throw();
void FUN_142bff230();
int FUN_142936bcc(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    FUN_142936bcc(FUN_142bff230);
}

void FUN_142af64f0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            FUN_14010a0a0();
            DAT_145b5be58->Add(&DAT_14384f700);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f700).SettingInit::SettingInit();
    {
        FUN_142936bcc(FUN_142bff230);
    }
}
}   // namespace f4m_142af64f0

// @f4 0x142af6570
namespace f4m_142af6570 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting DAT_14384f6d0;
extern INIPrefSettingCollection* DAT_145b5be58;
__declspec(noalias) unsigned int FUN_14010a0a0() throw();
void FUN_142bff280();
int FUN_142936bcc(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    FUN_142936bcc(FUN_142bff280);
}

void FUN_142af6570()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            FUN_14010a0a0();
            DAT_145b5be58->Add(&DAT_14384f6d0);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f6d0).SettingInit::SettingInit();
    {
        FUN_142936bcc(FUN_142bff280);
    }
}
}   // namespace f4m_142af6570
