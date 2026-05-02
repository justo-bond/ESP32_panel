#include "card.h"
#include "theme.h"
#include "ui.h"
#include <stdio.h>

lv_obj_t* card_create(lv_obj_t *parent, device_t *dev)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_size(card, CARD_WIDTH, CARD_HEIGHT);
    theme_apply_card_bg(card);
    lv_obj_set_user_data(card, dev);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(card, 12, 0);

    lv_obj_t *name = lv_label_create(card);
    lv_label_set_text(name, dev->name);
    theme_apply_text_primary(name);

    if (dev->type != DEV_TYPE_READONLY) {
        lv_obj_t *sw = lv_switch_create(card);
        lv_obj_set_size(sw, 44, 24);
        if (dev->state.power) lv_obj_add_state(sw, LV_STATE_CHECKED);
    }

    if (dev->type != DEV_TYPE_READONLY) {
        lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
    }

    return card;
}

void card_update(lv_obj_t *card) {}
