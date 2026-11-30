#include "display_controller.h"

#include "global.h"
#include "lcd.h"
#include "dht20.h"
#include "traffic_light.h"

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

#include <stdio.h>
#include <stdint.h>

static char color_char(LightColor_t color)
{
    switch (color)
    {
    case RED:   return 'R';
    case AMBER: return 'Y';
    case GREEN: return 'G';
    default:    return '-';
    }
}

void display_controller_run(void)
{
    char line1[LCD_COLS + 1];
    char line2[LCD_COLS + 1];

    switch (current_mode)
    {
    case MODE_AUTO:
    {
        LightColor_t c1 = fsm_automatic_get_color(1);
        LightColor_t c2 = fsm_automatic_get_color(2);
        uint16_t t1     = fsm_automatic_get_remaining(1);
        uint16_t t2     = fsm_automatic_get_remaining(2);

        snprintf(line1, sizeof(line1), "AUTO R1:%c R2:%c", color_char(c1), color_char(c2));
        snprintf(line2, sizeof(line2), "T1:%02us T2:%02us", (unsigned)t1, (unsigned)t2);
        break;
    }

    case MODE_MANUAL:
    {
        LightColor_t c1 = fsm_manual_get_color(1);
        LightColor_t c2 = fsm_manual_get_color(2);

        snprintf(line1, sizeof(line1), "MANUAL R1:%c R2:%c", color_char(c1), color_char(c2));
        snprintf(line2, sizeof(line2), "BTN2: NEXT PHASE");
        break;
    }

    case MODE_TUNING:
    {
        uint8_t selected = fsm_tuning_get_selected();
        int value = fsm_tuning_get_value();

        const char *color_name;

        switch (selected)
        {
            case 0:
                color_name = "GREEN";
                break;

            case 1:
                color_name = "AMBER";
                break;

            case 2:
                color_name = "RED";
                break;

            default:
                color_name = "UNKNOWN";
                break;
        }

        snprintf(line1, sizeof(line1),
                 "TUNING: %s", color_name);

        snprintf(line2, sizeof(line2),
                 "R:%02d G:%02d Y:%02d",
                 time_red, time_green, time_amber);

        break;
    }

    case MODE_DHT20:
    {
        if (dht20_is_valid())
        {
            int t_x10 = (int)(dht20_get_temp() * 10.0f);
            int h_x10 = (int)(dht20_get_humi() * 10.0f);

            int t_int = t_x10 / 10;
            int t_dec = (t_x10 < 0 ? -t_x10 : t_x10) % 10;
            int h_int = h_x10 / 10;
            int h_dec = (h_x10 < 0 ? -h_x10 : h_x10) % 10;

            snprintf(line1, sizeof(line1), "TEMP: %2d.%d C", t_int, t_dec);
            snprintf(line2, sizeof(line2), "HUMI: %2d.%d %%", h_int, h_dec);
        }
        else
        {
            snprintf(line1, sizeof(line1), "DHT20 SENSOR");
            snprintf(line2, sizeof(line2), "READING / ERR...");
        }
        break;
    }

    default:
        snprintf(line1, sizeof(line1), "UNKNOWN MODE");
        line2[0] = '\0';
        break;
    }

    lcd_print_line(0, line1);
    lcd_print_line(1, line2);
}
