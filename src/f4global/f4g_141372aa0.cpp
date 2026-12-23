// src: PC_PDB_2019 0x141372aa0
#include "BSSpinLock.h"

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* m_data;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outCrc, uint64_t val, uint32_t seed);
}

class ObjectBindPolicy_141372aa0;

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverity_0 = 0
    };
private:
    friend class ::ObjectBindPolicy_141372aa0;
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T val) : m_val(val) {}

    T m_val;
    BSFixedString m_str;
};

}  // namespace Internal
}  // namespace BSScript

struct ScatterEntry_141372aa0 {
    uint64_t key;
    BSScript::ErrorLogger* value;
    ScatterEntry_141372aa0* next;
};

struct ScatterTable_141372aa0 {
    bool Find(const uint64_t& key, BSScript::ErrorLogger*& out) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        ScatterEntry_141372aa0* table = entries;
        ScatterEntry_141372aa0* found = nullptr;
        if (table) {
            uint32_t idx = crc & (capacity - 1);
            ScatterEntry_141372aa0* cur = &table[idx];
            if (cur && cur->next != nullptr) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            out = found->value;
        }
        return ok;
    }

    uint64_t m_unk00;
    uint32_t m_unk08;
    uint32_t capacity;
    uint64_t m_unk10;
    ScatterEntry_141372aa0* sentinel;
    uint64_t m_unk20;
    ScatterEntry_141372aa0* entries;
};

class ObjectBindPolicy_141372aa0 {
public:
    bool PostError_141372aa0(const uint64_t& key, const char* msg, BSScript::ErrorLogger::Severity severity);

    char m_unk00[0x8750];
    BSSpinLock m_lock;
    ScatterTable_141372aa0 m_loggers;
};

bool ObjectBindPolicy_141372aa0::PostError_141372aa0(const uint64_t& key, const char* msg, BSScript::ErrorLogger::Severity severity) {
    bool posted = false;
    BSAutoLock<BSSpinLock> guard(m_lock);
    BSScript::ErrorLogger* logger;
    if (m_loggers.Find(key, logger) && logger) {
        posted = true;
        BSScript::Internal::CachedErrorMessageImpl<const char*> cachedMsg(msg);
        logger->PostCachedError(cachedMsg, severity);
    }
    return posted;
}
