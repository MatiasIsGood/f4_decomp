// src/f4staging/f4blk_141b00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b09b80
namespace f4m_141b09b80 {
// The destructor of BSCompanionIListener: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener();
};

BSCompanionIListener::~BSCompanionIListener()
{
}
}   // namespace f4m_141b09b80

// @f4 0x141b09ba0
namespace f4m_141b09ba0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0cb00(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_141b09ba0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141b0cb00(result);
    }
}
}   // namespace f4m_141b09ba0

// @f4 0x141b09bf0
namespace f4m_141b09bf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSCompanionIListener@@)
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener() {}
};

// src: RTTI (slot 0 of BSCompanionIListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionIListener* object, unsigned int flags)
{
    object->BSCompanionIListener::~BSCompanionIListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b09bf0

// @f4 0x141b09c40
namespace f4m_141b09c40 {
extern const void* const DAT_142e0a520[];
extern uint8_t* FUN_141b15980(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSCompanionThread(uint8_t* fields) {
    FUN_141b15980(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142e0a520;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x58) = 0;
    return fields;
}
}   // namespace f4m_141b09c40

// @f4 0x141b09c80
namespace f4m_141b09c80 {
// src: reasoned layout: a worker thread with its function and context at +0x50
struct Thread_141b09c80 {
    char unk00[0x50];
    void* function;  // 50
    void* context;   // 58
};

void* FUN_141b15a30(void* thread, unsigned int stackSize, const char* name);

// src: reasoned; stores the thread function and context, then starts it with a 16 KB stack. Name unknown.
void* FUN_141b09c80(void* thread, void* function, void* context, const char* name)
{
    Thread_141b09c80* t = static_cast<Thread_141b09c80*>(thread);
    t->function = function;
    t->context = context;
    return FUN_141b15a30(thread, 0x4000, name);
}
}   // namespace f4m_141b09c80

// @f4 0x141b09ca0
namespace f4m_141b09ca0 {
struct P8 { int a; int b; };
struct S {
    void* u0;
    void* u8;
    void* u10;
    void* u18;
    void* u20;
    void* u28;
    void* u30;
    void* u38;
    P8 f40;
};
void FUN_141b15b20(void* p);
void FUN_141b09ca0(S* self) {
    FUN_141b15b20(self);
    memset(&self->f40, 0, 8);
}
}   // namespace f4m_141b09ca0

// @f4 0x141b09cd0
namespace f4m_141b09cd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSCompanionThread;

void FUN_141b159c0(BSCompanionThread* object);  // BSCompanionThread's destructor

// src: RTTI (slot 0 of BSCompanionThread's vtable, .?AVBSCompanionThread@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionThread* object, unsigned int flags)
{
    FUN_141b159c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b09cd0

// @f4 0x141b09d30
namespace f4m_141b09d30 {
struct Object_141b09d30
{
    void FUN_141b09d30();

    uint8_t unk00[0x50];
    void (*callback)(void* context); // 0x50
    void* context; // 0x58
};

// Calls the callback with the context.
void Object_141b09d30::FUN_141b09d30()
{
    callback(context);
}
}   // namespace f4m_141b09d30

// @f4 0x141b09d40
namespace f4m_141b09d40 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void FUN_141b67400(void* self);
extern "C" void FUN_141b09c40(void* self);

struct BSCompanionAutodiscover_141b09d40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[12];
    uint8_t unk78;
};

extern "C" BSCompanionAutodiscover_141b09d40* FUN_141b09d40(BSCompanionAutodiscover_141b09d40* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145aa46f0 = p - 8;
    } else {
        DAT_145aa46f0 = nullptr;
    }
    self->vtable = &DAT_142e0a538;
    FUN_141b67400(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b09c40(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk78 = 0;
    return self;
}
}   // namespace f4m_141b09d40

// @f4 0x141b09da0
namespace f4m_141b09da0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern unsigned __int64 DAT_145aa46f0;
extern void* DAT_142e0a538[];
unsigned __int64 FUN_141b159c0(void*);

void FUN_141b09da0(Object* apThis)
{
	apThis->pVtable = DAT_142e0a538;
	unsigned __int64 r0 = FUN_141b159c0(&apThis->k18);
	unsigned __int64 v0 = r0;
	DAT_145aa46f0 = 0;
}
}   // namespace f4m_141b09da0

// @f4 0x141b09dd0
namespace f4m_141b09dd0 {
struct Object_141b09dd0
{
    void* unk00;                 
    void* unk08;                 
    void* unk10;                 
    void* unk18;                 
    void* unk20;                 
    void* unk28;                 
    void* unk30;                 
    void* unk38;                 
    void* unk40;                 
    void* unk48;                 
    void* unk50;                 
    void* unk58;                 
    void* unk60;                 
    void* unk68;                 
    void* unk70;                 
    uint8_t unk78;               
};

extern Object_141b09dd0* DAT_145aa46f0;
extern Object_141b09dd0 DAT_145b59770;
extern void* DAT_145b59780;
extern void* DAT_145b59788;
extern uint8_t DAT_145b597e8;
extern void* DAT_142e0a538;
extern const char DAT_142e0a550;

void FUN_141b67400(void* arg);
void* FUN_141b09c40(uint8_t* arg);
void FUN_141b0a220();
void FUN_141b09c80(void* a, void* b, void* c, const char* name);

void FUN_141b09dd0()
{
    Object_141b09dd0* obj = DAT_145aa46f0;
    if (obj == 0)
    {
        void* vtable = &DAT_142e0a538;
        obj = &DAT_145b59770;
        void* p80 = &DAT_145b59780;
        DAT_145aa46f0 = obj;
        DAT_145b59770.unk00 = vtable;
        FUN_141b67400(p80);
        FUN_141b09c40((uint8_t*)&DAT_145b59788);
        DAT_145b597e8 = 0;
        DAT_145aa46f0 = obj;
    }
    obj->unk78 = 1;
    FUN_141b09c80((char*)obj + 0x18, (void*)&FUN_141b0a220, obj, &DAT_142e0a550);
}
}   // namespace f4m_141b09dd0

// @f4 0x141b09e50
namespace f4m_141b09e50 {
uint64_t FUN_141b09ca0(uint64_t);
class DispatchInterface141b09e50_29 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145aa46f0;

uint64_t FUN_141b09e50()
{
    const uint64_t value1 = DAT_145aa46f0;
    *reinterpret_cast<uint8_t*>((value1 + 0x18) + 0x60) = 0;
    const uint64_t callResult1 = FUN_141b09ca0((value1 + 0x18));
    const uint64_t value4 = DAT_145aa46f0;
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b09e50_29*>(value4)->Invoke(0);
    DAT_145aa46f0 = 0;
    return callResult2;
}
}   // namespace f4m_141b09e50

// @f4 0x141b09ea0
namespace f4m_141b09ea0 {
// src: reasoned; the global at 0x145aa46f0 keeps a flag byte at +0x79
struct Manager_145aa46f0 {
    char unk00[0x79];
    char flag;  // 79
};

extern Manager_145aa46f0* DAT_145aa46f0;

// src: reasoned; sets the global manager flag byte when the manager exists. Name unknown.
void FUN_141b09ea0(char value)
{
    Manager_145aa46f0* manager = DAT_145aa46f0;
    if (manager) {
        manager->flag = value;
    }
}
}   // namespace f4m_141b09ea0

// @f4 0x141b09ec0
namespace f4m_141b09ec0 {
void* FUN_141b09c80(void* thread, void* function, void* context, const char* name);
void FUN_141b0a220();

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery_141b09ec0 {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: a string in the executable ("Auto-discover"); starts the discovery thread. Name unknown.
void* FUN_141b09ec0(Discovery_141b09ec0* discovery)
{
    discovery->running = true;
    return FUN_141b09c80(discovery->thread, (void*)FUN_141b0a220, discovery, "Auto-discover");
}
}   // namespace f4m_141b09ec0

// @f4 0x141b09ef0
namespace f4m_141b09ef0 {
void FUN_141b09ca0(void* thread);

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery_141b09ef0 {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: reasoned; clears the running flag and stops the discovery thread. Name unknown.
void FUN_141b09ef0(Discovery_141b09ef0* discovery)
{
    discovery->running = false;
    FUN_141b09ca0(discovery->thread);
}
}   // namespace f4m_141b09ef0

// @f4 0x141b09f10
namespace f4m_141b09f10 {
struct Message141b09f10 {
    uint64_t data[2];
};

extern uint32_t DAT_145c05e64;  // the message that is always handled
extern uint32_t DAT_143846ff4;  // ignored messages
extern uint32_t DAT_143847000;
extern uint32_t DAT_143846ffc;

// Wait for the next message on a queue; returns the message id.
uint32_t* FUN_141b67440(void* queue, uint32_t* key, void* buffer, uint32_t bufferSize, uint64_t* timeout, Message141b09f10* message);

struct MessageThread141b09f10 {
    void* vftable;     // 00
    char pad08[8];
    char queue[0x68];  // 10
    bool running;      // 78

    void FUN_141b09f10();
};
// Handle one message.
void FUN_141b09fc0(MessageThread141b09f10* thread, Message141b09f10* message);

// Wait for the next message, skipping the ignored ones, and handle it while the thread runs.
void MessageThread141b09f10::FUN_141b09f10()
{
    uint32_t key;
    uint64_t timeout = 0;
    for (;;)
    {
        char buffer[0x80];
        Message141b09f10 message;
        uint32_t id = *FUN_141b67440(queue, &key, buffer, sizeof(buffer), &timeout, &message);
        if (!running)
        {
            return;
        }
        if (DAT_145c05e64 != id && (DAT_143846ff4 == id || DAT_143847000 == id || DAT_143846ffc == id))
        {
            continue;
        }
        if (running)
        {
            FUN_141b09fc0(this, &message);
        }
        return;
    }
}
}   // namespace f4m_141b09f10

// @f4 0x141b09fc0
namespace f4m_141b09fc0 {
// src: PDB 1.10.155 - the reply is built as a JSON object and written to a string
struct JsonValue
{
    unsigned __int64 data[5];
};

struct JsonWriter;

// src: PDB 1.10.155
struct JsonStyledWriter
{
    void* vtable;
    unsigned __int64 data[13];
};

// src: PDB 1.10.155
struct sockaddr_in
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

// src: PDB 1.10.155
struct BSSocketError
{
    int PlatformCode;
};

extern BSFixedString DAT_145b59760;   // IS_BUSY_KEY  // src: PDB 1.10.155
extern BSFixedString DAT_145b59768;   // MACHINE_TYPE_KEY  // src: PDB 1.10.155
extern const char DAT_142e0a560[];    // "PC"
extern unsigned char DAT_1438cc980[]; // MemoryManager buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager init fence  // src: PDB 1.10.155

extern "C" void* FUN_141489d80(void* value, int type);
extern "C" void* FUN_141489ea0(void* value, bool valueBool);
extern "C" void* FUN_141489d30(void* value, const char* text);
extern "C" void* FUN_14148b6d0(void* value, const char* key);
extern "C" void* FUN_14148aae0(void* destination, void* source);
extern "C" void FUN_14148a8b0(void* value);
extern "C" void* FUN_1414899c0(void* writer);
extern "C" void FUN_14148a830(void* writer);
extern "C" const char* FUN_141b41fe0(const void* key);
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool clear);
extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);
extern "C" void FUN_141b674c0(const void* socket, void* error, const char* data, int length, sockaddr_in address);

// Short replies live inline; long ones come from the game heap.
struct ReplyString
{
    union
    {
        char buffer[16];
        char* ptr;
    };
    unsigned __int64 length;
    unsigned __int64 capacity;
};

// src: PDB 1.10.155
struct BSUDPSocket
{
    void* vtable;
};

// src: PDB 1.10.155
class BSCompanionAutodiscover
{
public:
    void RespondToRequest(const sockaddr_in& clientAddr) const; // src: PC_PDB_2019 0x141b09fc0

private:
    char reserved0[0x10];
    BSUDPSocket Socket;
    char reserved1[0x60];
    bool bShouldRun;
    bool bIsBusy;
};

void BSCompanionAutodiscover::RespondToRequest(const sockaddr_in& clientAddr) const
{
    JsonValue jsonReply;
    ReplyString reply;
    JsonValue busyValue;
    JsonValue machineValue;
    sockaddr_in remoteAddr;
    JsonStyledWriter writer;
    BSSocketError error;

    FUN_141489d80(&jsonReply, 0);
    bool isBusy = bIsBusy;
    const char* busyKey = FUN_141b41fe0(&DAT_145b59760);
    void* busy = FUN_141489ea0(&busyValue, isBusy);
    FUN_14148aae0(FUN_14148b6d0(&jsonReply, busyKey), busy);

    const char* machineKey = FUN_141b41fe0(&DAT_145b59768);
    void* machine = FUN_141489d30(&machineValue, DAT_142e0a560);
    FUN_14148aae0(FUN_14148b6d0(&jsonReply, machineKey), machine);

    void* writerThis = FUN_1414899c0(&writer);
    void* vtable = *reinterpret_cast<void**>(writerThis);
    typedef void (__fastcall *WriteFn)(void*, char*, const void*);
    WriteFn writeFn = (reinterpret_cast<WriteFn*>(vtable))[1];
    writeFn(writerThis, reply.buffer, &jsonReply);
    FUN_14148a830(&writer);

    remoteAddr = clientAddr;
    char* data = reply.capacity >= 16 ? reply.ptr : reply.buffer;
    FUN_141b674c0(&Socket, &error, data, static_cast<int>(reply.length), remoteAddr);

    if (reply.capacity >= 16)
    {
        char* block = reply.ptr;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, false);
    }
    reply.capacity = 15;
    reply.length = 0;
    reply.buffer[0] = 0;

    FUN_14148a8b0(&jsonReply);
}
}   // namespace f4m_141b09fc0
