// src/f4staging/f4blk_141370000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include "BSSpinLock.h"

// @f4 0x141371e70
namespace f4m_141371e70 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        void Write(const unsigned char& value)
        {
            *current++ = value;
        }

    private:
        size_t capacity;
        void* buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);

    template <class T> bool WriteValue(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            const BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                upStreamBuffer->Write(value);
            }
            return result == BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value)) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual bool CanSave() const;
        bool FUN_141377f20(BSStorage& aStorage) const;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T text) : message(text) {}
            virtual const BSFixedString& GetMessage() const;

        private:
            T message;
            BSFixedString cachedMessage;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity { kInfo, kWarning, kError };
    };

    class IVirtualMachine
    {
    public:
        void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
        {
            vtable->PostCachedErrorToLogger(this, message, severity);
        }

    private:
        struct VTable
        {
            const void* precedingMethods[0x1e8 / sizeof(void*)];
            void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
        };

        const VTable* vtable;
    };
}

class GameVM
{
public:
    virtual ~GameVM();
    virtual bool SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const;

private:
    char precedingSaveInterfaceData[0xa0];
    BSScript::IVirtualMachine* virtualMachine;
};

// src: PC_PDB_2019 0x141371e70
bool GameVM::SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const
{
    const bool hasCallback = aCallback;
    if (hasCallback && aCallback->CanSave()) {
        return aCallback->FUN_141377f20(aStorage);
    }
    if (hasCallback) {
        const BSScript::IVirtualMachine* vm = virtualMachine;
        const BSScript::Internal::CachedErrorMessageImpl<const char*> message(
            "Attempting to save callback that cannot be saved");
        vm->PostCachedErrorToLogger(message, BSScript::ErrorLogger::kError);
    }
    return aStorage.WriteValue(static_cast<unsigned char>(0));
}
}   // namespace f4m_141371e70

// @f4 0x141371fd0
namespace f4m_141371fd0 {
class Calendar {
public:
    float GetDaysPassedExact() const;
};

struct GameState_141371fd0 {
    uint8_t unk000[0x1d0];
    bool menuMode;      // +0x1d0
};

extern float DAT_145b5b6d0;
extern GameState_141371fd0* DAT_145aa4278;
extern Calendar* DAT_1458d0ac0;

class GameVM {
public:
    void UpdateTime();

    uint8_t unk000[0x5f8];
    BSSpinLock pauseLock;      // +0x5f8
    bool paused;               // +0x600
    uint8_t unk601[3];
    BSSpinLock timeLock;       // +0x604
    uint32_t gameTime;         // +0x60c
    uint32_t realTime;         // +0x610
    uint32_t calendarTime;     // +0x614
};

// src: PC_PDB_2019 0x141371fd0
// Adds the frame time (in milliseconds) to the script clocks unless paused, and stores the calendar time.
void GameVM::UpdateTime()
{
    bool isPaused;
    {
        BSAutoLock<BSSpinLock> guard(pauseLock);
        isPaused = paused;
    }
    BSAutoLock<BSSpinLock> guard(timeLock);
    if (!isPaused) {
        const float seconds = DAT_145b5b6d0 > 0.0f ? DAT_145b5b6d0 : 0.0f;
        const uint32_t milliseconds = static_cast<uint32_t>(seconds * 1000.0f);
        realTime += milliseconds;
        if (!DAT_145aa4278->menuMode) {
            gameTime += milliseconds;
        }
    }
    calendarTime = static_cast<uint32_t>(DAT_1458d0ac0->GetDaysPassedExact() * 1000.0f);
}
}   // namespace f4m_141371fd0
