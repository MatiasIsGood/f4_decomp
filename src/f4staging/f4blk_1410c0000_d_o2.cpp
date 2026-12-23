// src/f4staging/f4blk_1410c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1410cd040
namespace f4m_1410cd040 {
uint64_t FUN_1410d8bc0();
uint64_t FUN_1410cc760(uint64_t, uint64_t);
uint64_t FUN_14108b190(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410cd040_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1410cd040(uint64_t arg1, uint64_t arg2)
{
    FUN_1410d8bc0();
    FUN_1410cc760(arg1, arg2);
    FUN_1410cc760(arg1 + 0x30, arg2);
    const uint64_t callResult471 = FUN_14108b190(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value521 == callResult471) {
        return callResult471;
    } else {
        if (!(callResult471 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult471)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = callResult471;
        if (value521 == 0) {
            return callResult471;
        } else {
            const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
            if (atomicValue791 != 0) {
                return callResult471;
            } else {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value521);
                const uint64_t callResult881 = reinterpret_cast<DispatchInterface1410cd040_58*>(value521)->Invoke();
                return callResult881;
            }
        }
    }
}
}   // namespace f4m_1410cd040

// @f4 0x1410cda70
namespace f4m_1410cda70 {
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAcquireObject;
class CombatBehaviorFindObject;
class BGSSaveGameBuffer {
    friend class CombatBehaviorFindObject;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class CombatAcquireObject {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatBehaviorFindObject {
public:
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
};

void FUN_14108bbf0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1410cda70
void CombatBehaviorFindObject::SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    uint32_t v2;
    uint8_t *this_00;
    uint64_t v3;
    int64_t v4;

    v4 = 0;
    if (self != (uint8_t *)0x0) {
        v2 = *(uint32_t *)(self + 0x10);
    }
    else {
        v2 = 0;
    }
    ((BGSSaveGameBuffer *)((uint8_t *)a1))->SaveVariableSizedValue(v2);
    if (v2 != 0) {
        v3 = (uint64_t)v2;
        do {
            this_00 = (uint8_t *)(*(int64_t *)self + v4);
            ((CombatAcquireObject *)(this_00))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            ((CombatAcquireObject *)(this_00 + 0x30))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            v1 = *(float *)(this_00 + 0x60);
            v2 = *(int *)(a1 + 0x14) + 4;
            if (v2 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)((uint8_t *)a1))->ExpandBuffer(v2);
            }
            v4 = v4 + 0x68;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v2;
            v3 = v3 - 1;
        } while (v3 != 0);
    }
    FUN_14108bbf0((uint8_t *)a1,*(uint8_t **)(self + 0x18));
    return;
}
}   // namespace f4m_1410cda70

// @f4 0x1410cdb40
namespace f4m_1410cdb40 {
struct Path{virtual void Delete(unsigned);virtual void Release();long refs;};Path* FUN_14108b190(struct Buffer*);
struct Buffer{unsigned FUN_140d06dc0();void FUN_140009f10(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void FUN_1402f7cf0(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void FUN_1410d92a0(unsigned);};struct Range{float min,max;void FUN_1408aaae0(Buffer*);};
struct Object{Array entries;Path* path;void FUN_1410cdb40(Buffer*);};
// src: PC_PDB_2019 0x1410cdb40
void Object::FUN_1410cdb40(Buffer* buffer){unsigned count=buffer->FUN_140d06dc0();entries.FUN_1410d92a0(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->FUN_140009f10(&data.first.handle);unsigned h=data.first.handle;data.first.instance.FUN_1402f7cf0(buffer,&h);buffer->FUN_140d06e20(&data.first.field18,4,4);buffer->FUN_140d06e20(&data.first.position,12,4);buffer->FUN_140d06e20(&data.first.radius,4,4);buffer->FUN_140009f10(&data.second.handle);unsigned h2=data.second.handle;data.second.instance.FUN_1402f7cf0(buffer,&h2);buffer->FUN_140d06e20(&data.second.field18,4,4);buffer->FUN_140d06e20(&data.second.position,12,4);buffer->FUN_140d06e20(&data.second.radius,4,4);buffer->FUN_140d06e20(&data.field60,4,4);++i;}while(--remaining);}Path* loaded=FUN_14108b190(buffer);Path* old=path;if(old!=loaded){if(loaded)_InterlockedIncrement(&loaded->refs);path=loaded;if(old&&!_InterlockedDecrement(&old->refs))old->Release();}}
}   // namespace f4m_1410cdb40
