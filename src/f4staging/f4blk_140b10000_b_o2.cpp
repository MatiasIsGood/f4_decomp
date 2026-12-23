// src/f4staging/f4blk_140b10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b1b240
namespace f4m_140b1b240 {
struct LazyOwner;

struct LazyOwnerVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    void* slot120;
    void* slot128;
    void* slot130;
    void* slot138;
    void* slot140;
    void* slot148;
    void (*unk150)(LazyOwner* self);
};

struct LazyOwner {
    LazyOwnerVtable* vtable;
    char pad08[0x540 - 0x08];
    void* unk540;
    void* unk548;
};

void* FUN_140b1b240(LazyOwner* owner)
{
    LazyOwner* self = owner;
    if (self->unk548 == 0) {
        self->vtable->unk150(self);
    }
    void* value = self->unk548;
    if (value == 0 || &self->unk548 == 0) {
        return 0;
    }
    return value;
}
}   // namespace f4m_140b1b240

// @f4 0x140b1bd00
namespace f4m_140b1bd00 {
struct SortArray_FUN_140b1bd00 {
	void* data;
	uint32_t capacity;
	uint32_t unk0c;
	uint32_t size;
};

struct Owner_FUN_140b1bd00 {
	uint8_t unk00[0x2d0];
	SortArray_FUN_140b1bd00 items;

	void FUN_140b1bd00();
};

struct Tag_FUN_140b1bd00 { uint8_t v; };

uint32_t FUN_140b29cf0(SortArray_FUN_140b1bd00* arr, Tag_FUN_140b1bd00* scratch, uint32_t lo, uint32_t hi);
void FUN_140b29de0(SortArray_FUN_140b1bd00* arr, Tag_FUN_140b1bd00* scratch, uint32_t lo, uint32_t hi);

void Owner_FUN_140b1bd00::FUN_140b1bd00()
{
	if (items.size > 1) {
		SortArray_FUN_140b1bd00* arr = &items;
		Tag_FUN_140b1bd00 scratch = Tag_FUN_140b1bd00();
		uint32_t last = arr->size;
		if (last > 1) {
			if (last - 1 != 0) {
				uint32_t mid = FUN_140b29cf0(arr, &scratch, 0, last - 1);
				if (mid != 0)
					FUN_140b29de0(arr, &scratch, 0, mid - 1);
				if (mid < arr->size - 1)
					FUN_140b29de0(arr, &scratch, mid + 1, last - 1);
			}
		}
	}
}
}   // namespace f4m_140b1bd00
