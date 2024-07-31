

#ifndef __BUTTON_H_
#define __BUTTON_H_
#include <stdint.h>
#include <stdbool.h>

#include "queque.h"


typedef bool (*buttonActiveFnc)(uint8_t id);

typedef void (*buttonClickListener)(uint8_t id);
typedef void (*buttonLongClickListener)(uint8_t id);

typedef enum{
    NONE=0,
    CLICK,
    LONG_CLICK,
} ButtonEvent;


struct Button{
    uint8_t id;
    uint8_t ticks;
    uint8_t event :3;
    bool preActive :1;
    buttonActiveFnc active;

    buttonClickListener clickListener;
    buttonLongClickListener longClickListener;

    SLIST_ENTRY(Button) btnList;
};



void button_init(struct Button *btn,uint8_t id,const buttonActiveFnc fn);

void button_setClickListener(struct Button *btn,
                             const buttonClickListener l);

void button_setLongClickListener(struct Button *btn,
                                 const buttonLongClickListener l);

ButtonEvent button_getEvent(const struct Button *btn);


int8_t button_add(struct Button *btn);

void button_remove(struct Button *btn);

void button_ticks(void);

#endif
