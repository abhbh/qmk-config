oled_rotation_t oled_init_user(oled_rotation_t rotation) { return OLED_ROTATION_270; }

void render_space(void) {
    oled_write_P(PSTR("     "), false);
}

void render_modifiers(uint8_t modifiers) {
    int mln_count = 4;
    
    if(modifiers & MOD_MASK_GUI) {
        oled_write_P(PSTR("SUPER"), false);
        mln_count--;
    } 

    if(modifiers & MOD_MASK_CTRL) {
        oled_write_P(PSTR(" CTRL"), false);
        mln_count--;
    }

    if(modifiers & MOD_MASK_ALT) {
        oled_write_P(PSTR(" ALT "), false);
        mln_count--;
    }

    if(modifiers & MOD_MASK_SHIFT) {
        oled_write_P(PSTR("SHIFT"), false);
        mln_count--;
    }

    while (mln_count--)
        render_space();

}


void render_layer_state(uint8_t toplayerstate) {
    switch (toplayerstate) {
        case 0:
            oled_write_P(PSTR("     "), false);
            break;
        case 1:
            oled_write_P(PSTR("EXTND"), false);
            break;
        case 2:
            oled_write_P(PSTR("SYMBL"), false);
            break;
        case 3:
            oled_write_P(PSTR("ADJFN"), false);
            break;
        case 4:
            oled_write_P(PSTR("WK&NM"), false);
            break;
        case 5:
            oled_write_P(PSTR("LGACY"), false);
            break;
        default:
            oled_write_P(PSTR("Undef"), false);
    }
}

void render_led_state(led_t led_state) {
    oled_write_P(led_state.num_lock ? PSTR("     ") : PSTR("NLOFF"), false);
    oled_write_P(led_state.scroll_lock ? PSTR("SLKON") : PSTR("     "), false);
    oled_write_P(led_state.caps_lock ? PSTR("CAPS!") : PSTR("     "), false);
}


bool oled_task_user(void) {

    static uint8_t prev_layer = 0;
    static led_t prev_leds = {0};
    static uint8_t prev_mods = 0;

    uint8_t curr_layer = get_highest_layer(layer_state);
    led_t curr_leds = host_keyboard_led_state();
    uint8_t curr_mods = get_mods() | get_oneshot_mods();

    if (curr_layer == prev_layer &&
        curr_leds.num_lock == prev_leds.num_lock &&
        curr_leds.caps_lock == prev_leds.caps_lock &&
        curr_leds.scroll_lock == prev_leds.scroll_lock &&
        curr_mods == prev_mods)
        return false;

    prev_layer = curr_layer;
    prev_leds = curr_leds;
    prev_mods = curr_mods;
    
    oled_set_cursor(0, 1);
    render_layer_state(curr_layer);
    oled_set_cursor(0, 4);
    render_led_state(curr_leds);
    oled_set_cursor(0, 8);
    render_modifiers(curr_mods);
   
    return false;
}
