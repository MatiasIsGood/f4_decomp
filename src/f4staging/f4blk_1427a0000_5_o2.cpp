// src/f4staging/f4blk_1427a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427a5160
namespace f4m_1427a5160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427a5160(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427a5160

// @f4 0x1427a51a0
namespace f4m_1427a51a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427a51a0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427a51a0

// @f4 0x1427a51e0
namespace f4m_1427a51e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427a51e0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427a51e0

// @f4 0x1427a5220
namespace f4m_1427a5220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427a5220(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427a5220

// @f4 0x1427a5260
namespace f4m_1427a5260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427a5260(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427a5260

// @f4 0x1427a52a0
namespace f4m_1427a52a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a52a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a52a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a52a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31a8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a52a0* FUN_1427a52a0(InitObject_1427a52a0* self)
{
    self->vtable = &DAT_1438c31a8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a52a0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a52a0

// @f4 0x1427a5300
namespace f4m_1427a5300 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5300
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5300
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5300 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5300* FUN_1427a5300(InitObject_1427a5300* self)
{
    self->vtable = &DAT_1438be1b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5300 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5300

// @f4 0x1427a5360
namespace f4m_1427a5360 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5360
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5360
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5360 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1ac;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5360* FUN_1427a5360(InitObject_1427a5360* self)
{
    self->vtable = &DAT_1438be1ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5360 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5360

// @f4 0x1427a53c0
namespace f4m_1427a53c0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a53c0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a53c0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a53c0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a53c0* FUN_1427a53c0(InitObject_1427a53c0* self)
{
    self->vtable = &DAT_1438be1b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a53c0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a53c0

// @f4 0x1427a5420
namespace f4m_1427a5420 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5420
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5420
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5420 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31b8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5420* FUN_1427a5420(InitObject_1427a5420* self)
{
    self->vtable = &DAT_1438c31b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5420 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5420

// @f4 0x1427a5480
namespace f4m_1427a5480 {
void FUN_1427a4c10(void*);

void* FUN_1427a5480(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1427a4c10(ptr);
    return apArg1;
}
}   // namespace f4m_1427a5480

// @f4 0x1427a54a0
namespace f4m_1427a54a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a54a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a54a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a54a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31b4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a54a0* FUN_1427a54a0(InitObject_1427a54a0* self)
{
    self->vtable = &DAT_1438c31b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a54a0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a54a0

// @f4 0x1427a5500
namespace f4m_1427a5500 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5500
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5500
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5500 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5500* FUN_1427a5500(InitObject_1427a5500* self)
{
    self->vtable = &DAT_1438c31b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5500 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5500

// @f4 0x1427a5560
namespace f4m_1427a5560 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5560
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5560
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5560 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c31ac;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5560* FUN_1427a5560(InitObject_1427a5560* self)
{
    self->vtable = &DAT_1438c31ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5560 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5560

// @f4 0x1427a5630
namespace f4m_1427a5630 {
extern void* DAT_1430834c0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5630(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834c0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5630

// @f4 0x1427a5670
namespace f4m_1427a5670 {
extern void* DAT_143083328[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5670(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083328;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5670

// @f4 0x1427a56b0
namespace f4m_1427a56b0 {
extern void* DAT_143083358[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a56b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083358;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a56b0

// @f4 0x1427a56f0
namespace f4m_1427a56f0 {
extern void* DAT_1430832f8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a56f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832f8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a56f0

// @f4 0x1427a5730
namespace f4m_1427a5730 {
extern void* DAT_143083280[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5730(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083280;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5730

// @f4 0x1427a5770
namespace f4m_1427a5770 {
extern void* DAT_1430832c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5770(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5770

// @f4 0x1427a57b0
namespace f4m_1427a57b0 {
extern void* DAT_143083418[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a57b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083418;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a57b0

// @f4 0x1427a57f0
namespace f4m_1427a57f0 {
extern void* DAT_143083388[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a57f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083388;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a57f0

// @f4 0x1427a5830
namespace f4m_1427a5830 {
extern void* DAT_143083268[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5830(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083268;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5830

// @f4 0x1427a5870
namespace f4m_1427a5870 {
extern void* DAT_143083298[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5870(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083298;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5870

// @f4 0x1427a58b0
namespace f4m_1427a58b0 {
extern void* DAT_143083340[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a58b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083340;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a58b0

// @f4 0x1427a58f0
namespace f4m_1427a58f0 {
extern void* DAT_143083460[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a58f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083460;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a58f0

// @f4 0x1427a5930
namespace f4m_1427a5930 {
extern void* DAT_143083370[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5930(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083370;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5930

// @f4 0x1427a5970
namespace f4m_1427a5970 {
extern void* DAT_1430833d0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5970(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833d0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5970

// @f4 0x1427a59b0
namespace f4m_1427a59b0 {
extern void* DAT_143083400[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a59b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083400;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a59b0

// @f4 0x1427a59f0
namespace f4m_1427a59f0 {
extern void* DAT_1430833b8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a59f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833b8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a59f0

// @f4 0x1427a5a30
namespace f4m_1427a5a30 {
extern void* DAT_1430832e0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5a30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832e0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5a30

// @f4 0x1427a5a70
namespace f4m_1427a5a70 {
extern void* DAT_1430834a8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5a70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834a8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5a70

// @f4 0x1427a5ab0
namespace f4m_1427a5ab0 {
extern void* DAT_1430832b0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5ab0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832b0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5ab0

// @f4 0x1427a5af0
namespace f4m_1427a5af0 {
extern void* DAT_1430833e8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5af0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833e8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5af0

// @f4 0x1427a5b30
namespace f4m_1427a5b30 {
extern void* DAT_143083448[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5b30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083448;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5b30

// @f4 0x1427a5b70
namespace f4m_1427a5b70 {
extern void* DAT_143083310[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5b70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083310;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5b70

// @f4 0x1427a5bb0
namespace f4m_1427a5bb0 {
extern void* DAT_143083478[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5bb0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083478;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5bb0

// @f4 0x1427a5bf0
namespace f4m_1427a5bf0 {
extern void* DAT_143083430[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5bf0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083430;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5bf0

// @f4 0x1427a5c30
namespace f4m_1427a5c30 {
extern void* DAT_1430834d8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5c30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834d8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5c30

// @f4 0x1427a5c70
namespace f4m_1427a5c70 {
extern void* DAT_143083490[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5c70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083490;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5c70

// @f4 0x1427a5cb0
namespace f4m_1427a5cb0 {
extern void* DAT_1430833a0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427a5cb0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833a0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5cb0

// @f4 0x1427a5df0
namespace f4m_1427a5df0 {
// Initialises one array base object.  src: reasoned name (BSTArrayBase
// constructor at 0x141b10d00)
extern "C" void FUN_141b10d00(void* arrayBase);

// The first array holder of the object.  src: reasoned name
struct FirstHolder
{
    uint64_t field00;   // 0x00
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
};

// The other array holders: a base object and three fields after it.
// src: reasoned name
struct ArrayHolder
{
    uint32_t size;      // 0x00
    uint32_t pad04;     // 0x04
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
    uint32_t pad1c;     // 0x1c
};

// The object holding the four arrays.  src: reasoned name
struct ArrayOwner
{
    FirstHolder first;    // 0x00
    ArrayHolder second;   // 0x20
    ArrayHolder third;    // 0x40
    ArrayHolder fourth;   // 0x60
};

// Builds the empty arrays.  src: reasoned name
ArrayOwner* FUN_1427a5df0(ArrayOwner* self)
{
    self->first.field00 = 0;
    self->first.data = 0;
    self->first.field10 = 0;
    self->first.capacity = 0;

    FUN_141b10d00(&self->second);
    self->second.data = 0;
    self->second.field10 = 0;
    self->second.capacity = 0;

    FUN_141b10d00(&self->third);
    self->third.data = 0;
    self->third.field10 = 0;
    self->third.capacity = 0;

    FUN_141b10d00(&self->fourth);

    return self;
}
}   // namespace f4m_1427a5df0

// @f4 0x1427a5e60
namespace f4m_1427a5e60 {
extern void FUN_141b10d00(BSTArrayBase *);

struct ScrapHeap;
struct MemoryManager {
  void FUN_141b0f450(int *);
  ScrapHeap *FUN_141b0e470();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
static ScrapHeap *currentHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  return DAT_1438cc980.FUN_141b0e470();
}
struct FixedString {
  const char *text;
  void FUN_141b41ca0();
  FixedString() { FUN_141b41ca0(); }
};
struct Storage {
  ScrapHeap *heap;
  void *entries;
  Storage() {}
  explicit Storage(ScrapHeap *h) : heap(h), entries(0) {}
};
struct ScrapTable {
  void *policyState;
  unsigned policy, capacity, available, lastFree;
  const unsigned *sentinel;
  Storage storage;
  ScrapTable(const unsigned &end)
      : capacity(0), available(0), lastFree(0), sentinel(&end) {
    storage = Storage(currentHeap());
  }
};
extern unsigned DAT_1438c31a8, DAT_1438c31ac, DAT_1438bd5b8, DAT_14382b664;
extern unsigned DAT_1438c31b0, DAT_1438c31b4, DAT_1438c31b8, DAT_14380e1f4;
struct ArrayCount : BSTArrayBase {
  ArrayCount() { FUN_141b10d00(this); }
};
struct ScriptLinkState {
  FixedString name;
  void *owner;
  ScrapTable nameTable;
  FixedString scope;
  ScrapTable scopeTable;
  ScrapTable types;
  ScrapTable variables;
  ScrapTable resolvedTypes;
  ScrapTable functions;
  ScrapTable expressions;
  ScrapTable statements;
  ScrapTable symbols;
  void *context;
  void *buffer;
  unsigned capacity;
  unsigned allocatorPadding;
  ArrayCount array;
  FixedString source;
  ScrapTable sourceTable;
  unsigned line;
  unsigned short flags;
  ScriptLinkState();
};
// src: reasoned from the script linker call chain and its scrap tables
ScriptLinkState::ScriptLinkState()
    : owner(0), nameTable(DAT_1438c31a8), scopeTable(DAT_1438c31ac),
      types(DAT_1438bd5b8), variables(DAT_14382b664),
      resolvedTypes(DAT_1438bd5b8), functions(DAT_1438c31b0),
      expressions(DAT_1438c31b4), statements(DAT_1438c31b4),
      symbols(DAT_1438c31b8), context(0), buffer(0), capacity(0),
      sourceTable(DAT_14380e1f4), line(0), flags(0) {}
}   // namespace f4m_1427a5e60
