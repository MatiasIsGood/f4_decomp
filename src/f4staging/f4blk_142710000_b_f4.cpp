// src/f4staging/f4blk_142710000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <BSSpinLock.h>
#include <string.h>

// @f4 0x14271b860
namespace f4m_14271b860 {
extern "C" {
    extern size_t DAT_14671e910;
    extern size_t DAT_1438be010;
    extern size_t DAT_1438be018;
    extern size_t DAT_1438be020;
}

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        void* pMemory;
        AutoScrapBuffer(size_t aSize, size_t aAlign = 8);
        ~AutoScrapBuffer();
    };
};

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;
    const char* QString() const;
};

namespace BSScript {

class Variable {
public:
    uint64_t m_type;
    uint64_t m_value;
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;
};

class StructTypeInfo {
public:
    uint64_t m_header[6];
    unsigned int m_uiNumVars;
    bool GetNameForVariable(BSFixedString& arName, unsigned int auiIndex) const;
};

// src: PC_PDB_2019 0x14271b860
class Struct {
public:
    int32_t m_refCount;
    mutable BSSpinLock StructLock;
    StructTypeInfo* pType;
    bool bConstructed;
    bool bValid;
    Variable m_vars[1];

    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
};

// src: PC_PDB_2019 0x14271b860
void Struct::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const {
    size_t uiSpaceLeft = static_cast<size_t>(auiBufferSize - 1) - DAT_14671e910;
    if (auiBufferSize > uiSpaceLeft) {
        BSAutoLock<BSSpinLock> lock(StructLock);

        *asBuffer = '[';
        ++asBuffer;
        *asBuffer = '\0';

        MemoryManager::AutoScrapBuffer valueBufferMemory(auiBufferSize, 8);
        char* pValueBuf = static_cast<char*>(valueBufferMemory.pMemory);

        unsigned int uiNumVars = pType->m_uiNumVars;
        bool bTruncated = false;

        for (unsigned int i = 0; i < uiNumVars && !bTruncated; ++i) {
            m_vars[i].CastToString(pValueBuf, auiBufferSize, true, abObjectHandleOnly);
            size_t uiValLen = strlen(pValueBuf);

            BSFixedString svarName;
            pType->GetNameForVariable(svarName, i);
            unsigned int uiNameLen = svarName.QLength();

            size_t uiNeeded = ((i != 0) ? DAT_1438be010 : 0) + uiNameLen + DAT_1438be018 + uiValLen;

            size_t uiAvail = (i == uiNumVars - 1) ? (uiSpaceLeft - 2) : (uiSpaceLeft - DAT_1438be010 - DAT_14671e910);

            bTruncated = (uiNeeded >= uiAvail);

            if (i != 0) {
                strcpy_s(asBuffer, uiSpaceLeft, ", ");
                uiSpaceLeft -= DAT_1438be010;
                asBuffer += DAT_1438be010;
            }

            if (!bTruncated) {
                strcpy_s(asBuffer, uiSpaceLeft, svarName.QString());
                uiSpaceLeft -= uiNameLen;
                asBuffer += uiNameLen;

                strcpy_s(asBuffer, uiSpaceLeft, " = ");
                uiSpaceLeft -= DAT_1438be018;
                asBuffer += DAT_1438be018;

                strcpy_s(asBuffer, uiSpaceLeft, pValueBuf);
                uiSpaceLeft -= uiValLen;
                asBuffer += uiValLen;
            } else {
                strcpy_s(asBuffer, uiSpaceLeft, "...");
                uiSpaceLeft -= DAT_1438be020;
                asBuffer += DAT_1438be020;
            }
        }

        asBuffer[0] = ']';
        asBuffer[1] = '\0';
    } else if (auiBufferSize == uiSpaceLeft) {
        strcpy_s(asBuffer, auiBufferSize, "[...]");
    }
}

} // namespace BSScript
}   // namespace f4m_14271b860

// @f4 0x14271bb70
namespace f4m_14271bb70 {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* QString() const;

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        char* buffer;
        uint64_t size;
        char* current;
    };

    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t numBytes, char* bytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t numBytes, const char* bytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value) {
        BSStorageDefs::ErrorCode result;
        if (useStreamBuffer && streamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                StreamBuffer* buffer = streamBuffer;
                *reinterpret_cast<T*>(buffer->current) = value;
                buffer->current += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    uint64_t unknown08;
    StreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint32_t>(uint32_t value);

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSScript {

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) : errorMessage(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class IVMSaveLoadInterface;

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const;
};

class Variable {
public:
    bool WriteVariable(BSStorage& storage, const IVMSaveLoadInterface& saveLoad) const;

    uint64_t varType;
    uint64_t value;
};

class StructTypeInfo {
public:
    bool GetNameForVariable(BSFixedString& name, uint32_t index) const;

    uint64_t unknown00;
    uint32_t refCount;
    BSFixedString name;          // 10
    uint64_t containingObject;   // 18
    Variable* variablesData;     // 20
    uint64_t variablesCapacity;  // 28
    uint32_t variablesSize;      // 30
};

class Struct {
public:
    bool SaveStruct(BSStorage& storage, const IVMSaveLoadInterface& saveLoad, const IVirtualMachine& vm) const;

    uint32_t refCount;                    // 00
    uint32_t lockThread;                  // 04
    uint32_t lockCount;                   // 08
    BSTSmartPointer<StructTypeInfo> type; // 10
    bool constructed;                     // 18
    bool valid;                           // 19
    Variable variables[1];                // 20
};

// src: PC_PDB_2019 0x14271bb70
bool Struct::SaveStruct(BSStorage& storage, const IVMSaveLoadInterface& saveLoad, const IVirtualMachine& vm) const
{
    uint8_t flags = 0;
    if (constructed) {
        flags |= 1;
    }
    if (valid) {
        flags |= 2;
    }
    bool success = storage.Write(flags) == BSStorageDefs::kSuccess;
    if (constructed) {
        uint32_t count = type->variablesSize;
        success = success && storage.Write(count) == BSStorageDefs::kSuccess;
        for (uint32_t i = 0; success && i < count; ++i) {
            success = success && variables[i].WriteVariable(storage, saveLoad);
            if (!success) {
                BSFixedString name("<unknown variable>");
                type->GetNameForVariable(name, i);
                char message[1024];
                FormatTextBuffer(message, sizeof(message), "Failed to write variable %s on struct %s to save game",
                                 name.QString(), type->name.QString());
                vm.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(message), ErrorLogger::kError);
            }
        }
    } else {
        success = success && storage.Write(0) == BSStorageDefs::kSuccess;
    }
    return success;
}

}  // namespace BSScript
}   // namespace f4m_14271bb70
