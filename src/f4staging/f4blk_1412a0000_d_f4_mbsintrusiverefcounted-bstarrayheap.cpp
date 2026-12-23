// src/f4staging/f4blk_1412a0000_d_f4_mbsintrusiverefcounted-bstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include <new>

// @f4 0x1412ad4e0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1412ad4e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
extern const char DAT_142c4bb83[];
template <class T, int MaxLen, template <class, int> class Policy> class BSStringT;
template <class T, int MaxLen> class DynamicMemoryManagementPol;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool FUN_140044040(BSString *, const char *, size_t);
template <class T, int MaxLen> class DynamicMemoryManagementPol {};

template <class T, int MaxLen, template <class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
  public:
    T *pString;
    unsigned short sLen, sMaxLen;

    ~BSStringT() {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }
    unsigned short StoredLength() const { return sLen; }
    const T *QData() const { return pString; }
    unsigned Length() const { return StoredLength() == 65535 ? unsigned(strlen(QData())) : StoredLength(); }
    BSStringT(const char *str) : pString(0), sLen(0), sMaxLen(0) { FUN_140044040(this, str, 0); }
    void truncate(size_t n) {
        if (pString && n < Length()) {
            pString[n] = 0;
            sLen = static_cast<unsigned short>(n <= 65535 ? n : 65535);
        }
    }
    void replace(size_t n, T ch) {
        if (pString && n < Length())
            pString[n] = ch;
    }
    static const T *EmptyString() { return DAT_142c4bb83; }
    const T *c_str() const { return QData() ? QData() : EmptyString(); }
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 FUN_140043110(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize,
                               char *&arpArray) {
    const size_t limit = static_cast<size_t>(-1);
    const size_t size = limit < uiSize ? limit : uiSize;
    arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
    return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool FUN_140044040(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
    size_t length = apString ? strlen(apString) : 0;
    if (!auiMaxLen)
        auiMaxLen = length + 1;
    else
        ++auiMaxLen;
    char *old = self->pString;
    if (auiMaxLen > self->sMaxLen) {
        size_t capacity = FUN_140043110(self, auiMaxLen, self->pString);
        self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
        if (self->sMaxLen < auiMaxLen)
            auiMaxLen = self->sMaxLen;
    }
    if (auiMaxLen <= length)
        length = auiMaxLen - 1;
    if (self->pString) {
        if (apString) {
            if (self->sMaxLen >= 1) {
                size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
                if (apString + length > self->pString && self->pString + copied > apString)
                    memmove_s(self->pString, copied, apString, length);
                else
                    memcpy_s(self->pString, copied, apString, length);
                self->pString[length] = 0;
                self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
            } else {
                self->sLen = 0;
            }
        } else if (auiMaxLen) {
            *self->pString = 0;
            self->sLen = 0;
        } else {
            self->pString = 0;
            self->sLen = self->sMaxLen = 0;
        }
        if (old != self->pString && old)
            MemoryManager::Instance().Deallocate(old, false);
    }
    return length != 0;
}

typedef BSTArray<BSString, BSScrapArrayAllocator> ButtonNames;
class UIMessage;
class MessageBoxData;
class MessageMenuManager;
enum WARNING_TYPES { kPriorityWarning = 26, kNoWarning = 34 };
namespace BSStringUtilities {
bool IsWhitespace(char);
}
namespace nsMessageBoxMenu {
int MessageDataCompare(const MessageBoxData *, const MessageBoxData *);
}
// The button copy takes the destination array first and the scrap array by address.
extern void FUN_1412aed80(BSTArray<BSString, BSTArrayHeapAllocator> *, const ButtonNames *);
extern __declspec(thread) unsigned DAT_146a8c9c0;
class UI;
extern UI *DAT_1458d0ac8;
struct MenuState {
    char state[0xc5];
    bool closing, closed;
    bool IsClosing() const { return closing || closed; }
    static MenuState *GetInstance();
};
extern MenuState *DAT_145aa4288;
inline MenuState *MenuState::GetInstance() { return DAT_145aa4288; }

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned setting) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = setting; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class IMessageBoxCallback : public BSIntrusiveRefCounted {
  public:
    virtual ~IMessageBoxCallback();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
};
class UIMessage {
  public:
    virtual ~UIMessage();
    char state[16];

  protected:
    UIMessage();
};
class MessageBoxData : public UIMessage {
  public:
    virtual ~MessageBoxData();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    BSString header, body;
    BSTArray<BSString, BSTArrayHeapAllocator> buttonNames;
    WARNING_TYPES context;
    IMessageBoxCallback *callback;
    int priority;
    bool modal, ensureUnique;

    __forceinline MessageBoxData(const BSString &title, const BSString &text, IMessageBoxCallback *handler,
                                 WARNING_TYPES warning, const ButtonNames &names, bool isModal, bool unique)
        : header(title.c_str()), body(text.c_str()) {
        FUN_1412aed80(&buttonNames, &names);
        context = warning;
        callback = handler;
        if (handler)
            handler->IncRef();
        priority = warning == kPriorityWarning ? 10 : 17;
        modal = isModal;
        ensureUnique = unique;
    }
};
struct CallbackReference {
    IMessageBoxCallback *ptr;
    CallbackReference(IMessageBoxCallback *p) : ptr(p) {
        if (p)
            p->IncRef();
    }
    ~CallbackReference() {
        if (ptr) {
            unsigned count = ptr->DecRef();
            if (!count)
                delete ptr;
        }
    }
};
struct MessagesArray : BSTArray<MessageBoxData *, BSTArrayHeapAllocator> {
    MessageBoxData *operator[](unsigned index) const {
        return static_cast<MessageBoxData *const *>(QBuffer())[index];
    }
    __forceinline void insert(MessageBoxData *item) {
        int first = 0;
        unsigned position = ~0u;
        if (size == 0)
            position = 0;
        else {
            int last = static_cast<int>(size) - 1;
            while (first <= last && position == ~0u) {
                int mid = first + ((last - first) >> 1);
                int order = nsMessageBoxMenu::MessageDataCompare(item, (*this)[mid]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    position = mid;
            }
        }
        if (position == ~0u)
            position = first;
        if (position != ~0u) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, QBuffer(), QAllocSize(), position, sizeof(item))) {
                new (static_cast<MessageBoxData **>(QBuffer()) + position) MessageBoxData *(item);
            }
        }
    }
};
template <bool Write> struct ScopedMessageLock {
    BSReadWriteLock *lock;
    ScopedMessageLock(BSReadWriteLock *p) : lock(p) {
        if (Write)
            lock->LockForWrite();
        else
            lock->LockForRead();
    }
    ~ScopedMessageLock() {
        if (lock) {
            if (Write)
                lock->UnlockWrite();
            else
                lock->UnlockRead();
        }
    }
};
class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer> {
  public:
    void ShowMessages();
    BSReadWriteLock MessageRWLock;
    MessagesArray MessagesA;
    WARNING_TYPES CurrentWarningContext;
    bool DisabledWarningsA[34];
    void Create_VariableButtons(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES,
                                const ButtonNames &, bool, bool);
};
// src: PC_PDB_2019 0x1412ad4e0
void MessageMenuManager::Create_VariableButtons(const char *apHeaderText, const char *apBodyText,
                                                IMessageBoxCallback *apCallback,
                                                WARNING_TYPES aWarningContext,
                                                const ButtonNames &arButtonNamesA, bool abModal,
                                                bool aEnsureUnique) {
    MemoryContext memoryContext(66);
    CallbackReference callbackRef(apCallback);
    if (MenuState::GetInstance() && MenuState::GetInstance()->IsClosing())
        return;
    bool allowed;
    {
        ScopedMessageLock<false> lock(&MessageRWLock);
        allowed = (MenuState::GetInstance() && !MenuState::GetInstance()->IsClosing()) ||
                  (DAT_1458d0ac8 && (MessagesA.size < 20 || aWarningContext == kPriorityWarning) &&
                   aWarningContext != kNoWarning && !DisabledWarningsA[aWarningContext]);
    }
    if (!allowed)
        return;

    BSString strHeaderText(apHeaderText);
    BSString strBodyText(apBodyText);
    size_t length = strBodyText.Length();
    if (length) {
        bool trimming = BSStringUtilities::IsWhitespace(strBodyText.c_str()[length - 1]);
        do {
            --length;
            if (trimming && !BSStringUtilities::IsWhitespace(strBodyText.c_str()[length])) {
                strBodyText.truncate(length + 1);
                trimming = false;
            }
            if (strBodyText.c_str()[length] == '\r')
                strBodyText.replace(length, ' ');
        } while (length);
    }
    {
        ScopedMessageLock<true> lock(&MessageRWLock);
        MessageBoxData *item = new MessageBoxData(strHeaderText, strBodyText, apCallback, aWarningContext,
                                                  arButtonNamesA, abModal, aEnsureUnique);
        MessagesA.insert(item);
    }
    ShowMessages();
}
}   // namespace f4m_1412ad4e0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
