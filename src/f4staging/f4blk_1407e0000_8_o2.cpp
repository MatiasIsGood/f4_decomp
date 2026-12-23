// src/f4staging/f4blk_1407e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407e8070
namespace f4m_1407e8070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e8070(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e8070

// @f4 0x1407e80f0
namespace f4m_1407e80f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407e80f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e80f0

// @f4 0x1407e8180
namespace f4m_1407e8180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e8180(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e8180

// @f4 0x1407e81d0
namespace f4m_1407e81d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407e81d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407e81d0

// @f4 0x1407e8250
namespace f4m_1407e8250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407e8250(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e8250

// @f4 0x1407e8270
namespace f4m_1407e8270 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407e8270(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e8270

// @f4 0x1407e82a0
namespace f4m_1407e82a0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab80;
extern char DAT_145a57c40;

void FUN_1407e9880();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e82a0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9880();
    DAT_14374ab80 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c40, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e82a0

// @f4 0x1407e8340
namespace f4m_1407e8340 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab44;
extern char DAT_145a57e38;

void FUN_1407e9af0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8340(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9af0();
    DAT_14374ab44 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e38, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8340

// @f4 0x1407e83e0
namespace f4m_1407e83e0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab5c;
extern char DAT_145a57eb0;

void FUN_1407e9ca0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e83e0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9ca0();
    DAT_14374ab5c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57eb0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e83e0

// @f4 0x1407e8480
namespace f4m_1407e8480 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab20;
extern char DAT_145a57d58;

void FUN_1407e9e50();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8480(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9e50();
    DAT_14374ab20 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57d58, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8480

// @f4 0x1407e8520
namespace f4m_1407e8520 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern uint32_t DAT_14374ab48;
extern char DAT_145a57e50;

void FUN_1407e9f50();
void* FUN_14038ad70();
uint32_t FUN_1407ed0b0(void* manager, void* first, void* second, void* table, bool flag);

struct Registrar_1407e8520
{
    Registrar_1407e8520* FUN_1407e8520(void* first, void* second, bool flag);
};

// With the thread memory context set to 0x6C, prepares via FUN_1407e9f50 and stores the id FUN_1407ed0b0
// assigns for the arguments in DAT_14374ab48.
Registrar_1407e8520* Registrar_1407e8520::FUN_1407e8520(void* first, void* second, bool flag)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407e9f50();
    DAT_14374ab48 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e50, flag);
    DAT_146a8c9c0 = saved;
    return this;
}
}   // namespace f4m_1407e8520

// @f4 0x1407e85c0
namespace f4m_1407e85c0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab4c;
extern char DAT_145a57ba8;

void FUN_1407ea100();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e85c0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea100();
    DAT_14374ab4c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57ba8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e85c0

// @f4 0x1407e8660
namespace f4m_1407e8660 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab6c;
extern char DAT_145a57bc8;

void FUN_1407ea260();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8660(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea260();
    DAT_14374ab6c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57bc8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8660

// @f4 0x1407e8700
namespace f4m_1407e8700 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab88;
extern char DAT_145a57c70;

void FUN_1407ea2e0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8700(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea2e0();
    DAT_14374ab88 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c70, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8700

// @f4 0x1407e87a0
namespace f4m_1407e87a0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab40;
extern char DAT_145a57e20;

void FUN_1407ea440();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e87a0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea440();
    DAT_14374ab40 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57e20, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e87a0

// @f4 0x1407e8840
namespace f4m_1407e8840 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab94;
extern char DAT_145a57cc0;

void FUN_1407ea650();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8840(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea650();
    DAT_14374ab94 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57cc0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8840

// @f4 0x1407e88e0
namespace f4m_1407e88e0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab74;
extern char DAT_145a57bf8;

void FUN_1407ea6d0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e88e0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea6d0();
    DAT_14374ab74 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57bf8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e88e0

// @f4 0x1407e8980
namespace f4m_1407e8980 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab9c;
extern char DAT_145a57cf0;

void FUN_1407ea820();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8980(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea820();
    DAT_14374ab9c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57cf0, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8980

// @f4 0x1407e8a20
namespace f4m_1407e8a20 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab38;
extern char DAT_145a57de8;

void FUN_1407ea970();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8a20(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407ea970();
    DAT_14374ab38 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57de8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8a20

// @f4 0x1407e8ac0
namespace f4m_1407e8ac0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab7c;
extern char DAT_145a57c28;

void FUN_1407eaa70();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8ac0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eaa70();
    DAT_14374ab7c = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c28, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8ac0

// @f4 0x1407e8b60
namespace f4m_1407e8b60 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab24;
extern char DAT_145a57d70;

void FUN_1407eab70();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8b60(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eab70();
    DAT_14374ab24 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57d70, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8b60

// @f4 0x1407e8c00
namespace f4m_1407e8c00 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab64;
extern char DAT_145a57ee8;

void FUN_1407eabf0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8c00(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eabf0();
    DAT_14374ab64 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57ee8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8c00

// @f4 0x1407e8ca0
namespace f4m_1407e8ca0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab78;
extern char DAT_145a57c10;

void FUN_1407eacf0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8ca0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eacf0();
    DAT_14374ab78 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57c10, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8ca0

// @f4 0x1407e8d40
namespace f4m_1407e8d40 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab14;
extern char DAT_145a57d08;

void FUN_1407eae40();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8d40(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eae40();
    DAT_14374ab14 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57d08, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8d40

// @f4 0x1407e8de0
namespace f4m_1407e8de0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab90;
extern char DAT_145a57ca8;

void FUN_1407eaec0();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8de0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eaec0();
    DAT_14374ab90 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57ca8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8de0

// @f4 0x1407e8e80
namespace f4m_1407e8e80 {
struct Manager;
struct EntryArray;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern EntryArray DAT_145a57d38;
extern int32_t DAT_14374ab1c;

void FUN_1407eafc0();
Manager* FUN_14038ad70();
int32_t FUN_1407ed0b0(Manager* manager, const void* name, const char* signature, EntryArray* table,
                      bool flag);

// Under memory context 0x6c: adds an entry to the array, then registers the name and four-character
// signature with the manager and keeps the returned id.
void** FUN_1407e8e80(void** result, const void* name, const char* signature, bool flag)
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eafc0();
    DAT_14374ab1c = FUN_1407ed0b0(FUN_14038ad70(), name, signature, &DAT_145a57d38, flag);
    DAT_146a8c9c0 = savedContext;
    return result;
}
}   // namespace f4m_1407e8e80

// @f4 0x1407e8f20
namespace f4m_1407e8f20 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab60;
extern char DAT_145a57ec8;

void FUN_1407eb040();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8f20(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb040();
    DAT_14374ab60 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57ec8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8f20

// @f4 0x1407e8fc0
namespace f4m_1407e8fc0 {

extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_14374ab30;
extern char DAT_145a57db8;

void FUN_1407eb140();
void* FUN_14038ad70();
int FUN_1407ed0b0(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* FUN_1407e8fc0(void* result, void* first, void* second, bool flag)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x6c;
    FUN_1407eb140();
    DAT_14374ab30 = FUN_1407ed0b0(FUN_14038ad70(), first, second, &DAT_145a57db8, flag);
    DAT_146a8c9c0 = previous;
    return result;
}
}   // namespace f4m_1407e8fc0
