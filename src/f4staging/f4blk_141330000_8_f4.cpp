// src/f4staging/f4blk_141330000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413389f0
namespace f4m_1413389f0 {
// Writes the handle of each visited object to a storage stream while every earlier write succeeded.

class Unknown1413389f0Object;

void FUN_1426ed160(Unknown1413389f0Object* object);
int FUN_1426ed210(Unknown1413389f0Object* object);
void FUN_1426ebfa0(Unknown1413389f0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413389f0Object.
class Unknown1413389f0Ref {
public:
    Unknown1413389f0Ref(const Unknown1413389f0Ref& other) : object(other.object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413389f0Ref()
    {
        Unknown1413389f0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413389f0Object* object;
};

// The memory buffer behind a storage stream.
struct Unknown1413389f0Buffer
{
    uint64_t unk00;
    uint64_t unk08;
    char* cursor;
};

// A storage stream that writes either straight into its buffer or through a virtual call.
class Unknown1413389f0Storage
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual int Write(uint32_t size, const void* data) = 0;

    int FUN_140466520(uint32_t size);

    template <class T>
    int WriteValue(const T& value)
    {
        if (direct && buffer) {
            int result = FUN_140466520(sizeof(T));
            if (result) {
                return result;
            }
            Unknown1413389f0Buffer* target = buffer;
            *reinterpret_cast<T*>(target->cursor) = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    uint64_t unk08;
    Unknown1413389f0Buffer* buffer;
    bool direct;
};

// Turns objects into the handles that are saved.
class Unknown1413389f0HandleSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual uint64_t GetHandle(Unknown1413389f0Object* object) = 0;
};

// The visitor: saves one object's handle and records whether the write succeeded.
struct Unknown1413389f0Visitor
{
    int FUN_1413389f0(Unknown1413389f0Ref object);

    bool* success;
    Unknown1413389f0Storage* storage;
    Unknown1413389f0HandleSource* handles;
};

int Unknown1413389f0Visitor::FUN_1413389f0(Unknown1413389f0Ref object)
{
    *success = *success && storage->WriteValue(handles->GetHandle(object.object)) == 0;
    return *success ? 1 : 0;
}
}   // namespace f4m_1413389f0
