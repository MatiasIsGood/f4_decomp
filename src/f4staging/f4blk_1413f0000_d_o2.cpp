// src/f4staging/f4blk_1413f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413fd3b0
namespace f4m_1413fd3b0 {
// src: PC_PDB_2019 0x1413fd3b0 (declaration types; members are read and written at byte offsets)

uint32_t FUN_1403ffea0(uint8_t*, uint8_t*, int32_t, bool, uint8_t*);
uint32_t FUN_14041a1f0(uint8_t*, uint8_t*);
uint32_t FUN_14141ba60(uint8_t*, uint8_t*);
void FUN_1404002c0(uint8_t*, uint8_t*, uint8_t*);

uint32_t FUN_1413fd3b0(uint8_t* a0, uint64_t a1)
{
    uint8_t* a1_in = (uint8_t*)a1;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint8_t* v5;
    uint8_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint32_t r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint32_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint8_t* t14;
    uint64_t t15;
    a1 = (uint64_t)a1_in;
    if (((uint64_t)a1_in != (uint64_t)0)) {
        t0 = *(uint8_t*)(a1_in + 0x1a);
        if (((uint8_t)t0 == (uint8_t)0x4)) {
            t1 = *(uint64_t*)(a0);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
            if ((t2 != (uint64_t)0)) {
                t3 = *(uint64_t*)(a0 + 0x8);
                r4 = FUN_1403ffea0((uint8_t*)t2, a1_in, 0, false, (uint8_t*)t3);
                v0 = (uint64_t)r4;
            } else {
                v0 = t1;
            }
            t5 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t5) = (uint8_t)0x1;
            v4 = t5;
        } else {
            if (((uint8_t)t0 == (uint8_t)0x8)) {
                t6 = *(uint64_t*)(a0);
                t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t6);
                if ((t7 != (uint64_t)0)) {
                    t8 = *(uint64_t*)(a0 + 0x8);
                    FUN_1404002c0((uint8_t*)t7, a1_in, (uint8_t*)t8);
                    t9 = *(uint64_t*)(a0 + 0x18);
                    r10 = FUN_14141ba60((uint8_t*)t9, a1_in);
                    v1 = (uint64_t)r10;
                } else {
                    v1 = t6;
                }
                t11 = *(uint64_t*)(a0 + 0x10);
                *(uint8_t*)((uint8_t*)(uint8_t*)t11) = (uint8_t)0x1;
                v3 = t11;
            } else {
                t12 = *(uint64_t*)(a1_in);
                r13 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x170))(a1_in);
                t14 = *(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x170);
                if (((uint8_t)r13 != (uint8_t)0x0)) {
                    FUN_14041a1f0((uint8_t*)*(uint64_t*)(a0 + 0x8), (uint8_t*)&a1);
                    t15 = *(uint64_t*)(a0 + 0x10);
                    *(uint8_t*)((uint8_t*)(uint8_t*)t15) = (uint8_t)0x1;
                    v2 = t15;
                } else {
                    v2 = (uint64_t)0;
                }
                v3 = v2;
            }
            v4 = v3;
        }
        v5 = a1_in;
    } else {
        v5 = 0;
    }
    return 1;
}
}   // namespace f4m_1413fd3b0

// @f4 0x1413fd730
namespace f4m_1413fd730 {
// The memory block a save stream writes into directly.
struct SaveBuffer {
    char* begin;    // 00
    char* end;      // 08
    char* cursor;   // 10
};

struct SaveStream;

int FUN_140466520(SaveStream* stream, size_t size);

// A save-game output stream: writes go straight into the buffer when it is attached, else through Write.
struct SaveStream {
    virtual ~SaveStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(size_t size, const void* data);

    void* unk08;            // 08
    SaveBuffer* buffer;     // 10
    bool direct;            // 18

    template <class T>
    int WriteValue(const T& value)
    {
        if (direct && buffer) {
            int error = FUN_140466520(this, sizeof(T));
            if (error != 0)
                return error;
            SaveBuffer* block = buffer;
            *reinterpret_cast<T*>(block->cursor) = value;
            block->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }
};

bool FUN_14135b960(SaveStream* stream, const void* id);
bool FUN_141359470(SaveStream* stream, uint32_t value);

struct SavedRecord {
    void* unk00;        // 00
    void* unk08;        // 08
    void* unk10;        // 10
    uint32_t unk18;     // 18
    uint32_t unk1c;     // 1c
    uint32_t unk20;     // 20
    uint32_t unk24;     // 24
    uint16_t unk28;     // 28
    uint8_t unk2a;      // 2a

    bool FUN_1413fd730(SaveStream* stream);
};

bool SavedRecord::FUN_1413fd730(SaveStream* stream)
{
    if (!FUN_14135b960(stream, &unk18) || !FUN_14135b960(stream, &unk1c) || !FUN_141359470(stream, unk20))
        return false;
    {
        uint16_t value = unk28;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    {
        uint32_t value = unk24;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    {
        bool value = unk2a != 0;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    return true;
}
}   // namespace f4m_1413fd730

// @f4 0x1413fd8b0
namespace f4m_1413fd8b0 {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown1413fd8b0Object {
public:
    virtual ~Unknown1413fd8b0Object();

    uint32_t refCount;
};

// Holds a counted reference to an Unknown1413fd8b0Object.
class Unknown1413fd8b0Ptr {
public:
    Unknown1413fd8b0Ptr& operator=(Unknown1413fd8b0Object* other)
    {
        Unknown1413fd8b0Object* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->refCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount))) {
                delete old;
            }
        }
        return *this;
    }

    Unknown1413fd8b0Object* object;
};

// The save-game buffer the record is read from.
class Unknown1413fd8b0Buffer {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int32_t Read(uint32_t size, void* out);

    template <class T>
    bool ReadValue(T* out)
    {
        T value;
        if (Read(sizeof(T), &value) != 0) {
            return false;
        }
        *out = value;
        return true;
    }
};

// The global whose object at 0xB0 the record keeps.
struct Unknown1413fd8b0Global {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    Unknown1413fd8b0Object* unkB0;
};

class Unknown1413fd8b0Arg;

extern Unknown1413fd8b0Global* DAT_1458d3308;
bool FUN_14135ba10(Unknown1413fd8b0Buffer* buffer, uint32_t* value, Unknown1413fd8b0Arg* arg);
bool FUN_1413594c0(Unknown1413fd8b0Buffer* buffer, uint32_t* value);

// A record loaded from a save; the class is not identified yet.
class Unknown1413fd8b0 {
public:
    bool FUN_1413fd8b0(Unknown1413fd8b0Buffer* buffer, uint32_t version, Unknown1413fd8b0Arg* arg);

    uint64_t unk00;
    uint64_t unk08;
    Unknown1413fd8b0Ptr unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint16_t unk28;
    bool unk2A;
};

// Reads the record's fields; files before version 7 have no 16-bit value.
bool Unknown1413fd8b0::FUN_1413fd8b0(Unknown1413fd8b0Buffer* buffer, uint32_t version, Unknown1413fd8b0Arg* arg)
{
    bool result = FUN_14135ba10(buffer, &unk18, arg) && FUN_14135ba10(buffer, &unk1C, arg) && FUN_1413594c0(buffer, &unk20);
    if (version >= 7) {
        result = result && buffer->ReadValue(&unk28);
    } else {
        unk28 = 0;
    }
    result = result && buffer->ReadValue(&unk24);
    uint8_t flag = 0;
    result = result && buffer->ReadValue(&flag);
    unk2A = flag != 0;
    unk10 = DAT_1458d3308->unkB0;
    return result;
}
}   // namespace f4m_1413fd8b0

// @f4 0x1413fdd10
namespace f4m_1413fdd10 {
struct ValueSource1413fdd10_1413fdd10
{
    uint8_t unk00[0x18];                          
    uint32_t unk18;                               
    uint32_t unk1c;                               
    uint32_t intValue;                            
    uint8_t boolValue;                            
};

union ValueUnion1413fdd10_1413fdd10
{
    uint32_t intValue;                            
    uint8_t boolValue;                            
};

struct WriteBuffer1413fdd10_1413fdd10
{
    uint64_t unk00;                               
    uint64_t unk08;                               
    void* cursor;                                 
};

struct WriteStream1413fdd10_1413fdd10
{
    virtual void unk00();                         
    virtual void unk08();                         
    virtual void unk10();                         
    virtual void unk18();                         
    virtual void unk20();                         
    virtual int unk28(int size, void* value);     
    uint64_t field08;                             
    WriteBuffer1413fdd10_1413fdd10* buffer;                 
    uint8_t directWrite;                          
};

bool FUN_14135b960(void* stream, void* value);
bool FUN_141359470(void* stream, uint32_t value);
int FUN_140466520(void* stream, int count);

bool FUN_1413fdd10(ValueSource1413fdd10_1413fdd10* source, WriteStream1413fdd10_1413fdd10* stream)
{
    if (FUN_14135b960(stream, &source->unk18)
        && FUN_141359470(stream, source->unk1c))
    {
        ValueUnion1413fdd10_1413fdd10 value;
        value.intValue = source->intValue;

        if (stream->directWrite && stream->buffer != 0)
        {
            if (FUN_140466520(stream, 4) != 0)
                return false;

            WriteBuffer1413fdd10_1413fdd10* buffer = stream->buffer;
            *(uint32_t*)buffer->cursor = value.intValue;
            buffer->cursor = (uint8_t*)buffer->cursor + 4;
        }
        else
        {
            if (stream->unk28(4, &value.intValue) != 0)
                return false;
        }

        value.boolValue = (source->boolValue != 0);

        if (stream->directWrite && stream->buffer != 0)
        {
            if (FUN_140466520(stream, 1) != 0)
                return false;

            WriteBuffer1413fdd10_1413fdd10* buffer = stream->buffer;
            *(uint8_t*)buffer->cursor = value.boolValue;
            buffer->cursor = (uint8_t*)buffer->cursor + 1;
        }
        else
        {
            if (stream->unk28(1, &value.boolValue) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1413fdd10

// @f4 0x1413fde20
namespace f4m_1413fde20 {
struct Global_1413fee80;
struct Reader_1413fee80;

struct Object_1413fde20
{
    virtual void unk00(uint32_t freeMemory);
    long refCount;                               
};

struct Source_1413fde20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20(uint32_t selector, void* out);
};

struct Target_1413fde20
{
    uint64_t unk00;                              
    uint64_t unk08;                              
    Object_1413fde20* assigned;        
    uint32_t unk18;                              
    uint32_t unk1c;                              
    uint32_t value;                              
    uint8_t flag;                                
};

struct Global_1413fde20
{
    uint64_t unk00;                              
    uint64_t unk08;                              
    uint64_t unk10;                              
    uint64_t unk18;                              
    uint64_t unk20;                              
    uint64_t unk28;                              
    uint64_t unk30;                              
    uint64_t unk38;                              
    uint64_t unk40;                              
    uint64_t unk48;                              
    uint64_t unk50;                              
    uint64_t unk58;                              
    uint64_t unk60;                              
    uint64_t unk68;                              
    uint64_t unk70;                              
    uint64_t unk78;                              
    uint64_t unk80;                              
    uint64_t unk88;                              
    uint64_t unk90;                              
    uint64_t unk98;                              
    uint64_t unka0;                              
    uint64_t unka8;                              
    Object_1413fde20* assigned;        
};

extern Global_1413fee80* DAT_1458d3308;

bool FUN_14135ba10(Source_1413fde20* source, uint32_t* out, void* arg);
bool FUN_1413594c0(Reader_1413fee80*,void*);

bool FUN_1413fde20(Target_1413fde20* target, Source_1413fde20* source, void* unused, void* fourth)
{
    bool success;
    if (FUN_14135ba10(source, &target->unk18, fourth))
    {
        if (FUN_1413594c0((Reader_1413fee80*)source, (void*)&target->unk1c))
        {
            uint32_t value;
            if (source->unk20(4, &value) == 0)
            {
                target->value = value;
                success = true;
            }
            else
                success = false;
        }
        else
            success = false;
    }
    else
        success = false;

    uint8_t byteValue = 0;
    bool flag;
    if (success)
    {
        uint8_t local;
        if (source->unk20(1, &local) == 0)
        {
            byteValue = local;
            flag = true;
        }
        else
            flag = false;
    }
    else
        flag = false;
    (&target->flag)[0] = (byteValue != 0);

    Global_1413fde20* global = (*reinterpret_cast<Global_1413fde20**>(&DAT_1458d3308));
    Object_1413fde20* oldPtr = target->assigned;
    Object_1413fde20* newPtr = global->assigned;
    if (newPtr != oldPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        target->assigned = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->unk00(1);
        }
    }

    return flag;
}
}   // namespace f4m_1413fde20
