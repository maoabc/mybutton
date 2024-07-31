
#include "button.h"
#include <stdio.h>
#include <string.h>

#define CLICK_TICKS 3
#define LONG_CLICK_TICKS 100

SLIST_HEAD(ButtonHead, Button);

static struct ButtonHead btnHead = SLIST_HEAD_INITIALIZER(ButtonHead);

void button_init(struct Button *btn, uint8_t id, const buttonActiveFnc fn) {
  memset(btn, 0, sizeof(struct Button));
  btn->event = NONE;
  btn->id = id;
  btn->active = fn;
}

void button_setClickListener(struct Button *btn, const buttonClickListener l) {
  btn->clickListener = l;
}
void button_setLongClickListener(struct Button *btn,
                                 const buttonLongClickListener l) {
  btn->longClickListener = l;
}

ButtonEvent button_getEvent(const struct Button *btn) { return btn->event; }

int8_t button_add(struct Button *btn) {
  struct Button *np;
  SLIST_FOREACH(np, &btnHead, btnList) {
    if (np == btn) {
      return -1;
    }
  }
  SLIST_INSERT_HEAD(&btnHead, btn, btnList);
  return 0;
}

void button_remove(struct Button *btn) {
  SLIST_REMOVE(&btnHead, btn, Button, btnList);
}

static void button_scan(struct Button *btn) {
  bool isActive = btn->active(btn->id);

  if (isActive) {
    btn->event = NONE;
    btn->ticks++;
    btn->preActive = isActive;
  } else if (btn->preActive && !isActive) { // 由按下变为释放
    if (btn->ticks >= LONG_CLICK_TICKS) {   // 判断
      btn->event = LONG_CLICK;
      if (btn->longClickListener != NULL)
        btn->longClickListener(btn->id);
    } else if (btn->ticks >= CLICK_TICKS) {
      btn->event = CLICK;
      if (btn->clickListener != NULL)
        btn->clickListener(btn->id);
    } else {
      btn->event = NONE;
    }
    btn->ticks = 0;
    btn->preActive = false;

  } else {
    btn->event = NONE;
    btn->ticks = 0;
    btn->preActive = false;
  }
}

void button_ticks(void) {
  struct Button *bp;
  SLIST_FOREACH(bp, &btnHead, btnList) { button_scan(bp); }
}
