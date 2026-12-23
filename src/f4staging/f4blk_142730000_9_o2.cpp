// src/f4staging/f4blk_142730000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142739d70
namespace f4m_142739d70 {
// Papyrus virtual machine save: writes the save version, refreshes the object
// tables when needed, then saves each part of the machine state under its own
// spin lock. Returns false as soon as one part fails.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" const char DAT_14307df98[];
extern "C" const char DAT_14307dfd0[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0() throw();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120() throw();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140() throw();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

struct SaveBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cur;                           // +0x10
};

class SaveStream;
int FUN_140466520(SaveStream* stream, uint32_t size) throw();
int FUN_1404447e0(SaveStream* stream, uint32_t value) throw();

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual int WriteBytes(uint32_t size, const void* data) throw();

    template <class T>
    int Write(const T* value)
    {
        int result;
        if (buffered && buffer) {
            result = FUN_140466520(this, sizeof(T));
            if (result == 0) {
                SaveBuffer* out = buffer;
                *(T*)out->cur = *value;
                out->cur += sizeof(T);
            }
        } else {
            result = WriteBytes(sizeof(T), value);
        }
        return result;
    }

    uint64_t unk08;
    SaveBuffer* buffer;                     // +0x10
    bool buffered;                          // +0x18
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();

static inline void UnlockSpin(BSSpinLock& lock)
{
    lock.Unlock();
}

static inline void LockSpin(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    if (lock.owningThread == thread) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}

struct SpinLockGuard {
    SpinLockGuard(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

struct SpinLockHolder {
    SpinLockHolder(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

class ErrorLogger {
public:
    void FUN_14270a8f0(const ErrorMessage_FUN_14270a140& error, int severity) throw();
    void FUN_142753e40(const char* error, int severity) throw();
};

struct ObjectTableData {
    uint64_t unk00[7];
    uint32_t count;                         // +0x38
};

class IVMSaveLoadInterface;

struct ObjectTable {
    bool FUN_14270e8d0(SaveStream* stream) throw();
    ObjectTableData* data;
};

struct TypeReloader {
    bool FUN_142768290() throw();
    bool FUN_14270fe00(SaveStream* stream, IVMSaveLoadInterface* saver) throw();
    uint64_t unk00;
};

struct SavedFrame {
    uint64_t unk00[16];
    uint32_t id;                            // +0x80
};

class VMBase {
public:
    virtual void V00();
    uint64_t unk08;
    uint64_t unk10;
};

class IVMSaveLoadInterface {
public:
    virtual void V00();
    virtual bool FUN_142739d70(SaveStream* stream, void* context, bool force);
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual uint64_t GetHandle(void* object) throw();
};

class VirtualMachine : public VMBase, public IVMSaveLoadInterface {
public:
    bool FUN_142739d70(SaveStream* stream, void* context, bool force);

    void FUN_142743ea0() throw();
    bool FUN_142744590(SaveStream* stream, void* context) throw();
    bool FUN_142746380(SaveStream* stream) throw();
    bool FUN_142746990(SaveStream* stream) throw();
    bool FUN_142747290(SaveStream* stream) throw();
    bool FUN_142747e20(SaveStream* stream) throw();
    bool FUN_142748420(SaveStream* stream) throw();
    bool FUN_142748860(SaveStream* stream) throw();
    bool FUN_142748d00(SaveStream* stream) throw();
    bool FUN_142749700(SaveStream* stream) throw();
    bool FUN_14274a6c0(SaveStream* stream) throw();
    bool FUN_142749f90(SaveStream* stream) throw();
    bool FUN_142749ac0(SaveStream* stream) throw();
    bool FUN_14274a340(SaveStream* stream, void* context) throw();

    uint64_t unk020[12];
    ErrorLogger* logger;                    // +0x80
    uint64_t unk088[55];
    BSSpinLock lock240;                     // +0x240
    uint64_t unk248[5981];
    BSSpinLock lockBD30;                    // +0xbd30
    uint64_t unkBD38[4];
    BSSpinLock lockBD58;                    // +0xbd58
    uint32_t unkBD60[25];
    BSSpinLock lockBDC4;                    // +0xbdc4
    uint32_t unkBDCC[7];
    SavedFrame* frame;                      // +0xbde8
    uint32_t frameCount;                    // +0xbdf0
    uint32_t unkBDF4;
    BSSpinLock lockBDF8;                    // +0xbdf8
    uint64_t unkBE00[11];
    BSSpinLock lockBE58;                    // +0xbe58
    uint64_t unkBE60[4];
    BSSpinLock lockBE80;                    // +0xbe80
    uint64_t unkBE88[4];
    BSSpinLock lockBEA8;                    // +0xbea8
    void** handles;                         // +0xbeb0
    uint64_t handleCapacity;                // +0xbeb8
    uint32_t handleCount;                   // +0xbec0
    uint32_t unkBEC4;
    uint64_t unkBEC8[25];
    BSSpinLock lockBF90;                    // +0xbf90
    uint64_t unkBF98[3];
    BSSpinLock lockBFB0;                    // +0xbfb0
    uint32_t unkBFB8[13];
    uint32_t unkBFEC;                       // +0xbfec
    uint32_t unkBFF0;                       // +0xbff0
    uint32_t unkBFF4;                       // +0xbff4
    ObjectTable objects;                    // +0xbff8
    uint64_t unkC000[5];
    TypeReloader reloader;                  // +0xc028
};

bool VirtualMachine::FUN_142739d70(SaveStream* stream, void* context, bool force)
{
    uint16_t version = 3;
    bool ok = stream->Write(&version) == 0;
    if (ok) {
    if (force || !unkBFEC || !unkBFF0 || !unkBFF4 || !objects.data || !objects.data->count || reloader.FUN_142768290())
        FUN_142743ea0();

    ok = objects.FUN_14270e8d0(stream);
    if (!ok) {
        ErrorLogger* log = logger;
        log->FUN_14270a8f0(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_14307df98), 2);
    } else if (!reloader.FUN_14270fe00(stream, this)) {
        ok = false;
        logger->FUN_142753e40(DAT_14307dfd0, 2);
    }

    {
        SpinLockGuard a(&lockBDF8);
        SpinLockGuard b(&lockBD58);
        SpinLockGuard c(&lockBE80);
        SpinLockGuard d(&lockBE58);
        ok = ok && FUN_142744590(stream, context) && FUN_142746380(stream) && FUN_142746990(stream)
            && FUN_142747290(stream) && FUN_142747e20(stream) && FUN_142748420(stream)
            && FUN_142748860(stream) && FUN_142748d00(stream);
    }
    {
        SpinLockGuard a(&lock240);
        ok = ok && FUN_142749700(stream);
    }
    {
        SpinLockGuard a(&lockBD30);
        ok = ok && FUN_14274a6c0(stream);
    }
    {
        SpinLockGuard a(&lockBDC4);
        ok = ok && FUN_1404447e0(stream, frameCount) == 0
            && (frameCount <= 0 || FUN_1404447e0(stream, frame->id) == 0)
            && FUN_142749f90(stream);
    }
    {
        uint32_t i;
        SpinLockHolder a(&lockBEA8);
        ok = ok && FUN_1404447e0(stream, handleCount) == 0;
        for (i = 0; i < handleCount && ok; ++i) {
            void* object = handles[i];
            uint64_t handle = GetHandle(object);
            ok = ok && stream->Write(&handle) == 0;
        }
        a.Release();
    }

    LockSpin(lockBF90);
    ok = ok && FUN_142749ac0(stream);
    UnlockSpin(lockBF90);

    LockSpin(lockBFB0);
    ok = ok && FUN_14274a340(stream, context);
    UnlockSpin(lockBFB0);
    }
    return ok;
}
}   // namespace f4m_142739d70
