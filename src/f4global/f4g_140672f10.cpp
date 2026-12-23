#include "f4_common.h"
#include "Setting.h"
#include <string>
#include <stdio.h>

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline void operator delete(void* memory)
{
    MemoryManager::GetSingleton().Deallocate(memory, false);
}

namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager> class BSTSmartPointer;
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSResourceNiBinaryStream;

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual void close();
private:
    // Member names inferred from construction and close.
    std::string fileName;
    std::string fileID;
    FILE* file;
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
    explicit BSResourceFaceGenBinaryFile(const std::string&);
    virtual ~BSResourceFaceGenBinaryFile() { close(); }
    virtual void close();
    bool openForRead(const std::string&, const StreamPtr&);
private:
    BSResourceNiBinaryStream* stream; // name inferred
};

namespace BSFaceGenDB {
namespace TRI {
    struct DBTraits { struct ArgsType; };
    class TriData
    {
    public:
        TriData(BSResourceFaceGenBinaryFile&, const char*, const DBTraits::ArgsType&);
    };
}

namespace {
// src: PC_PDB_2019 0x140672f10
TRI::TriData* CreateTRIData(StreamPtr& arspStream, const char* apNameText,
                            const std::string& arID, const TRI::DBTraits::ArgsType& arArgs)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    TRI::TriData* result = 0;
    BSResourceFaceGenBinaryFile facegenFile(arID);
    if (facegenFile.openForRead(apNameText, arspStream)) {
        void* memory = MemoryManager::GetSingleton().Allocate(96, 0, false);
        result = new (memory) TRI::TriData(facegenFile, apNameText, arArgs);
    }
    return result;
}
}
}
