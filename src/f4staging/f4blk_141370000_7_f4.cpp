// src/f4staging/f4blk_141370000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1413771f0
namespace f4m_1413771f0 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    virtual int read(size_t, unsigned char*) const = 0;
    virtual int write(size_t, const unsigned char*) = 0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void* data;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    void* data;
};

extern void** AssignStringHandle(void**, const char*);

extern BSFixedStringCS DAT_1458d0680;
extern unsigned DAT_1458d0688;
extern const char DAT_142c4bb83[];
extern void DAT_142b543f0();

class GameVM {
public:
    bool LoadUserLogs(const BSStorage& arStream, bool* apbSuccess);
    bool OpenUserLog(const BSFixedString& asLogName);

    char state[0x8750];
    BSSpinLock slUserLogLock;
};

template <class T>
__forceinline int ReadValue(const BSStorage& s, T& out) {
    T raw;
    int err = s.read(sizeof(T), reinterpret_cast<unsigned char*>(&raw));
    if (!err)
        out = raw;
    return err;
}

// src: PC_PDB_2019 0x1413771f0
bool GameVM::LoadUserLogs(const BSStorage& arStream, bool* apbSuccess)
{
    BSAutoLock<BSSpinLock> lock(slUserLogLock);
    unsigned uiCount = 0;
    int err = ReadValue(arStream, uiCount);
    bool bOk = err == 0;
    BSFixedString logName;
    for (unsigned i = 0; i < uiCount && bOk; ++i) {
        {
            BSFixedStringCS cs;
            unsigned length = 0;
            err = ReadValue(arStream, length);
            if (!err) {
                if (length) {
                    MemoryManager::AutoScrapBuffer buffer(length + 1u, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    err = arStream.read(length, reinterpret_cast<unsigned char*>(chars));
                    chars[length] = 0;
                    AssignStringHandle(&cs.data, chars);
                } else {
                    if (!(DAT_1458d0688 & 1)) {
                        DAT_1458d0688 |= 1;
                        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
                        atexit(DAT_142b543f0);
                    }
                    cs = DAT_1458d0680;
                }
            }
            logName = BSFixedString(cs);
        }
        bOk = err == 0;
        if (bOk)
            *apbSuccess = OpenUserLog(logName) && *apbSuccess;
    }
    return bOk;
}
}   // namespace f4m_1413771f0

// @f4 0x141377560
namespace f4m_141377560 {
// src: PC_PDB_2019 0x141377560
// GameVM::HandleIDRemap: a form ID was remapped; tells the VM the old handle became the new one (allocations made
// meanwhile are tagged with memory context 0x12).

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSAutoMemContext() { DAT_146a8c9c0 = uiOldContext; }

    uint32_t uiOldContext;
};

namespace GameScript
{
class HandlePolicy
{
public:
    static uint64_t GetHandleForFormID(unsigned int aFormID);
};
}

class GameVM
{
private:
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);
};

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID)
{
    BSAutoMemContext kContext(0x12);
    const uint64_t oldHandle = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    const uint64_t newHandle = GameScript::HandlePolicy::GetHandleForFormID(aNewID);
    HandleChanged(oldHandle, newHandle);
}
}   // namespace f4m_141377560
