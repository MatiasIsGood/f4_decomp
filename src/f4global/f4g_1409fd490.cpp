#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string>

inline void operator delete(void* memory) {
    MemoryManager::Instance().Deallocate(memory, false);
}

namespace Json {
enum ValueType { nullValue };
class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    unsigned __int64 value_;
    unsigned type_;
    void* comments_;
    size_t start_, limit_;
};
class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value&) = 0;
};
class FastWriter : public Writer {
public:
    FastWriter();
    ~FastWriter() {}
    virtual std::string write(const Value&);
    std::string document_;
    bool yamlCompatiblityEnabled_, dropNullPlaceholders_, omitEndingLineFeed_;
};
}

class PipboyCommandResult {
public:
    virtual ~PipboyCommandResult();
    virtual void Serialize(Json::Value&) const;
    unsigned uiCommandId;
    bool bSuccess, bRefresh;
};
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    const PipboyCommandResult* Validate();
    const PipboyCommandResult* Execute();
};
class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : unsigned char { commandResult = 6 };
    bool IsReceptionQueueEmpty();
    Json::Value UnqueueReceivedMessage();
    void QueueMessage(const unsigned char*, size_t, MESSAGE_TYPE);
    void ClearReceptionQueue();
};
class PipboyDataManager;
extern bool FUN_140c06470(const PipboyDataManager*);
extern PipboyDataManager* DAT_1458d0af0;

class PipboyCompanionService {
public:
    char connectionState[12];
    BSSpinLock ConnectionLock;
    BSCompanionConnection* pConnection;
    char threadState[0x170];
    volatile bool bShouldCleanConnection;
    void ReceiveCompanionCommands();
private:
    static PipboyCommand* CreateCommand(Json::Value&);
};

// src: PC_PDB_2019 0x1409fd490
void PipboyCompanionService::ReceiveCompanionCommands() {
    BSAutoLock<BSSpinLock> lock(ConnectionLock);
    if (pConnection && !bShouldCleanConnection) {
        if (FUN_140c06470(DAT_1458d0af0)) {
            while (!pConnection->IsReceptionQueueEmpty()) {
                Json::Value commandData = pConnection->UnqueueReceivedMessage();
                PipboyCommand* command = CreateCommand(commandData);
                if (command) {
                    const PipboyCommandResult* result = command->Validate();
                    if (result->bSuccess) result = command->Execute();
                    if (result->bRefresh) {
                        Json::Value json;
                        result->Serialize(json);
                        std::string resultMessage = Json::FastWriter().write(json);
                        pConnection->QueueMessage(reinterpret_cast<const unsigned char*>(resultMessage.c_str()),
                                                  resultMessage.size(), BSCompanionConnection::commandResult);
                    }
                    delete command;
                }
            }
        } else {
            pConnection->ClearReceptionQueue();
        }
    }
}
