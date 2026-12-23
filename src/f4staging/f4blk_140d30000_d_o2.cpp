// src/f4staging/f4blk_140d30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140d3d1b0
namespace f4m_140d3d1b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};

struct Service {
    virtual ~Service();
};
struct SubobjectService : Service {
    uintptr_t header;
    Service interfacePart;
};
struct EmbeddedService : Service {
    uint8_t member[8];
};
struct Manager {
    virtual void Unknown();
    virtual ~Manager();
};

extern Service* DAT_145a65b00;
extern EmptyService* DAT_1458e0ae0;
extern CompositeService* DAT_1458d0ae0;
extern Service* DAT_1458d0ae8;
extern Service* DAT_1459da208;
extern Service* DAT_145aa4708;
extern Service* DAT_1459d9dd0;
extern Service* DAT_1458d0af0;
extern Service* DAT_145a67e60;
extern Service* DAT_145a5fc90;
extern Service* DAT_1459da218;
extern Service* DAT_145a675a0;
extern Service* DAT_145a62f40;
extern Service* DAT_145a67210;
extern Service* DAT_145a600f0;
extern Service* DAT_145a60168;
extern Service* DAT_145a5f890;
extern Service* DAT_145a73648;
extern Service* DAT_145aa4730;
extern Service* DAT_145a59238;
extern Service* DAT_1458d0ad8;
extern Service* DAT_145a5f668;
extern Manager* DAT_1458d0898;
extern Service* DAT_1458d0ac8;
extern Service* DAT_1459da118;
extern Service* DAT_1458de410;
extern Service* DAT_145aa46f8;

void FUN_140d480d0(EmptyService*);
void FUN_140d478b0(void*);
void FUN_140d463d0(void*);
void FUN_1412ad0b0(Service*);
void FUN_14289a8b0(Service*);
void FUN_140c06150(Service*);
void FUN_140d46cc0(void*);
void FUN_1409e5a10(Service*);
void FUN_1412b6090(Service*);
void FUN_1412a7b90(Service*);
void FUN_141b2bdb0(Service*);
void FUN_14204cb60(Service*);
void FUN_142041d60(Manager*);
void FUN_14019bfd0();
void FUN_1401ef2d0();
void FUN_14125bf00();
void FUN_140ae5890();
void FUN_142114ba0();

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    void Restore() const { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

// src: tears down the statically allocated services and clears their singleton pointers.
void ShutdownStaticServices() {
    SavedThreadContext context(0x42);
    FUN_142041d60(DAT_1458d0898);
    FUN_14019bfd0();
    FUN_1401ef2d0();
    if (DAT_145a65b00) {
        DAT_145a65b00->~Service();
        DAT_145a65b00 = 0;
    }
    if (DAT_1458e0ae0) {
        FUN_140d480d0(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
    if (DAT_1458d0ae0) {
        CompositeService* service = DAT_1458d0ae0;
        FUN_140d478b0(service->last);
        FUN_140d463d0(service->first);
        DAT_1458d0ae0 = 0;
    }
    if (DAT_1458d0ae8) {
        FUN_1412ad0b0(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
    if (DAT_1459da208) {
        DAT_1459da208->~Service();
        DAT_1459da208 = 0;
    }
    if (DAT_145aa4708) {
        FUN_14289a8b0(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
    if (DAT_1459d9dd0) {
        DAT_1459d9dd0->~Service();
        DAT_1459d9dd0 = 0;
    }
    if (DAT_1458d0af0) {
        FUN_140c06150(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
    if (DAT_145a67e60) {
        DAT_145a67e60->~Service();
        DAT_145a67e60 = 0;
    }
    if (DAT_145a5fc90) {
        static_cast<SubobjectService*>(DAT_145a5fc90)->interfacePart.~Service();
        DAT_145a5fc90 = 0;
    }
    if (DAT_1459da218) {
        static_cast<SubobjectService*>(DAT_1459da218)->interfacePart.~Service();
        DAT_1459da218 = 0;
    }
    if (DAT_145a675a0) {
        FUN_140d46cc0(static_cast<EmbeddedService*>(DAT_145a675a0)->member);
        DAT_145a675a0 = 0;
    }
    if (DAT_145a62f40) {
        DAT_145a62f40->~Service();
        DAT_145a62f40 = 0;
    }
    FUN_14125bf00();
    if (DAT_145a67210) {
        static_cast<SubobjectService*>(DAT_145a67210)->interfacePart.~Service();
        DAT_145a67210 = 0;
    }
    if (DAT_145a600f0) {
        DAT_145a600f0->~Service();
        DAT_145a600f0 = 0;
    }
    if (DAT_145a60168) {
        DAT_145a60168->~Service();
        DAT_145a60168 = 0;
    }
    if (DAT_145a5f890) {
        FUN_1409e5a10(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
    if (DAT_145a73648) {
        DAT_145a73648->~Service();
        DAT_145a73648 = 0;
    }
    if (DAT_145aa4730) {
        FUN_1412b6090(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
    if (DAT_145a59238) {
        static_cast<SubobjectService*>(DAT_145a59238)->interfacePart.~Service();
        DAT_145a59238 = 0;
    }
    if (DAT_1458d0ad8) {
        FUN_1412a7b90(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
    if (DAT_145a5f668) {
        FUN_141b2bdb0(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
    if (DAT_1458d0898) {
        DAT_1458d0898->~Manager();
        DAT_1458d0898 = 0;
    }
    if (DAT_1458d0ac8) {
        FUN_14204cb60(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
    if (DAT_1459da118) {
        static_cast<SubobjectService*>(DAT_1459da118)->interfacePart.~Service();
        DAT_1459da118 = 0;
    }
    DAT_145aa46f8 = 0;
    if (DAT_1458de410) {
        DAT_1458de410->~Service();
        DAT_1458de410 = 0;
    }
    FUN_140ae5890();
    FUN_142114ba0();
    context.Restore();
}
}   // namespace f4m_140d3d1b0

// @f4 0x140d3d4f0
namespace f4m_140d3d4f0 {
char* FUN_14292d0e0();
extern uint8_t DAT_14378e4c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d3d4f0()
{
    uint8_t value1 = DAT_14378e4c8;
    char* result2 = FUN_14292d0e0();
    char* value3 = *reinterpret_cast<char**>(result2);
    (*reinterpret_cast<void (***)(char*, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t)>(result2))[2](result2, value1, 0, 0, 0, 0, 0x0, 0x0);
}
}   // namespace f4m_140d3d4f0

// @f4 0x140d3d540
namespace f4m_140d3d540 {
uint64_t FUN_1428201f0(uint64_t, float, uint32_t, uint32_t, uint8_t);
uint64_t FUN_1427d70e0(float);

extern uint64_t DAT_1458e2a30;
extern uint64_t DAT_145aa4358;

uint64_t FUN_140d3d540(uint64_t arg1, float arg2)
{
    const uint64_t value1 = DAT_1458e2a30;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    if (value2 == 1) {
        return value1;
    }
    const uint64_t value3 = DAT_145aa4358;
    FUN_1428201f0(value3, arg2, 0, 0, 1);
    const uint64_t callResult2 = FUN_1427d70e0(arg2);
    return callResult2;
}
}   // namespace f4m_140d3d540
