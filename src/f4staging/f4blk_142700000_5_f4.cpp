// src/f4staging/f4blk_142700000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142705790
namespace f4m_142705790 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307b3b8[];
extern const char DAT_142c4bb83[];

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

void FUN_141b41ca0(BSFixedString* string) throw();
void FUN_141b41e60(BSFixedString* string) throw();

inline BSFixedString::BSFixedString() throw()
{
    FUN_141b41ca0(this);
}

inline BSFixedString::~BSFixedString() throw()
{
    FUN_141b41e60(this);
}

namespace BSScript {

class StackFrame {
public:
    char pad[8];
    StackFrame* pNext;
};

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual const char* GetMessage() const = 0;
};

void FUN_14270a120(ICachedErrorMessage* message) throw();
void FUN_14270a140(ICachedErrorMessage* message) throw();

inline ICachedErrorMessage::ICachedErrorMessage() throw()
{
    FUN_14270a120(this);
}

inline ICachedErrorMessage::~ICachedErrorMessage() throw()
{
    FUN_14270a140(this);
}

namespace Internal {

template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) throw() : text(message) {}
    virtual const char* GetMessage() const;

private:
    Message text;
    BSFixedString cachedMessage;
};

}

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };

private:
    friend class Stack;
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

class Stack {

public:
    void DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const;

private:
    void DumpFrameDebugInfo(const StackFrame& akFrame, const char* asPrefix, ErrorLogger& arkErrorLogger, bool abVerbose) const;

    char pad[0x60];
    StackFrame* pTop;
    char pad2[0x18];
    unsigned int uiStackID;
};

// src: PC_PDB_2019 0x142705790
void Stack::DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const
{
    unsigned int index = 0;
    for (const StackFrame* frame = pTop; frame; frame = frame->pNext) {
        if (index == auiFrameOffset) {
            DumpFrameDebugInfo(*frame, DAT_142c4bb83, arkErrorLogger, abVerbose);
            return;
        }
        ++index;
    }
    char sbuffer[1024];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), "\tFrame %u does not exist on stack %u", auiFrameOffset, uiStackID);
    Internal::CachedErrorMessageImpl<char*> message(sbuffer);
    arkErrorLogger.PostCachedError(message, ErrorLogger::kInfo);
}

}
}   // namespace f4m_142705790
