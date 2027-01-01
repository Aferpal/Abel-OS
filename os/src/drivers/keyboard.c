#include <kernel/devices/device.h>
#include <kernel/devices/driver.h>
#include <platform/platform.h>
#include "kernel/interrupt/irq.h"
#include "arch/io_hal.h"
#include <kernel/input/input.h>
#include <kernel/kalloc/kalloc.h>

#define BLOQ_MAY 0x3a
#define R_SHFT 0x2a
#define CTRL 0x1d
#define ALT 0x38
#define EXTENDED_START 0xe0
#define L_SHFT 0x36

struct ps2_kbd_dev {
    uint16_t data_port;
    uint16_t cmd_port;
	uint32_t irq_number;
};

static const keyboard_input_key_e scancode_to_key_value_s1[128] = {
	KEY_UNKNOWN, KEY_ESC, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0, KEY_LAYOUT_01, KEY_LAYOUT_02, KEY_DEL,
	KEY_TAB, KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U, KEY_I, KEY_O, KEY_P, KEY_LAYOUT_03, KEY_LAYOUT_04, KEY_ENTER,
	KEY_L_CTRL, KEY_A, KEY_S, KEY_D, KEY_F, KEY_G, KEY_H, KEY_J, KEY_K, KEY_L, KEY_LAYOUT_05, KEY_LAYOUT_06, KEY_LAYOUT_07,
	KEY_L_SHFT, KEY_BACKSLASH, KEY_Z, KEY_X, KEY_C, KEY_V, KEY_B, KEY_N, KEY_M, KEY_COMMA, KEY_DOT, KEY_LAYOUT_08, KEY_R_SHFT, 
	KEY_KP_STAR, KEY_L_ALT, KEY_SPACE, KEY_CAPS, KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10,
	KEY_NUMLOCK, KEY_SCROLL_LOCK, KEY_KP_7, KEY_KP_8, KEY_KP_9, KEY_KP_4, KEY_KP_5, KEY_KP_6, KEY_KP_1, KEY_KP_2, KEY_KP_3, KEY_KP_0, KEY_KP_DOT,
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_F11, KEY_F12, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN
};

static const keyboard_input_key_e extended_scancode_to_ascii_s1[128] = {
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, 
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_PREV_TRACK, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, 
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_NEXT_TRACK, KEY_UNKNOWN, KEY_UNKNOWN, KEY_KP_ENTER, KEY_R_CTRL, 
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_MUTE, KEY_CALCULATOR, KEY_PLAY, KEY_UNKNOWN, KEY_STOP, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, 
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_VOL_DOWN, KEY_UNKNOWN, KEY_VOL_UP, KEY_UNKNOWN, 
	KEY_WWW_HOME, KEY_UNKNOWN, KEY_UNKNOWN, KEY_KP_SLASH, KEY_UNKNOWN, KEY_UNKNOWN, KEY_ALT_GR, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, 
	KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, 
	KEY_UNKNOWN, KEY_HOME, KEY_ARROW_UP, KEY_PAGE_UP, KEY_UNKNOWN, KEY_ARROW_LEFT, KEY_UNKNOWN, KEY_ARROW_RIGHT, KEY_UNKNOWN, KEY_END, 
	KEY_ARROW_DOWN, KEY_PAGE_DOWN, KEY_INSERT, KEY_SUPR, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN,
	KEY_UNKNOWN, KEY_LEFT_GUI, KEY_RIGHT_GUI, KEY_APPS, KEY_POWER, KEY_SLEEP, KEY_UNKNOWN, KEY_UNKNOWN, KEY_UNKNOWN, KEY_WAKE, 
	KEY_UNKNOWN, KEY_WWW_SEARCH, KEY_WWW_FAVS, KEY_WWW_REFRESH, KEY_WWW_STOP, KET_WWW_FORWARD, KEY_WWW_BACK, KEY_MY_COMP, KEY_EMAIL, KEY_MEDIA_SELECT
};

static uint16_t extended = 0;

int  
ps2_keyboard_parse(uint8_t scancode, keyboard_input_key_e * key, keyboard_input_type_e * type)
{
	if (scancode == EXTENDED_START) {
		extended = 1;
		return 0;
	}

	if (extended == 0) {

		if (scancode >= 0x80) {
			*key = scancode_to_key_value_s1[scancode - 0x80];
			*type = KEY_RELEASE;
		} else {
			*key = scancode_to_key_value_s1[scancode];
			*type = KEY_PRESS;
		}
	
	}

	if (extended == 1) {

		extended = 0;

		if (scancode >= 0x80) {
			*key = extended_scancode_to_ascii_s1[scancode - 0x80];
			*type = KEY_RELEASE;
		} else {
			*key = extended_scancode_to_ascii_s1[scancode];
			*type = KEY_PRESS;
		}

	}

	return 1;

}

static void
ps2_keyboard_irq_handler(struct interrupt_frame* frame, void* ctx)
{
	(void)frame;
	struct device* dev = (struct device*)ctx;
	struct ps2_kbd_dev* priv = (struct ps2_kbd_dev*)dev->priv_data;

	uint8_t scancode = arch_port_read8(priv->data_port);

	keyboard_input_key_e key;
	keyboard_input_type_e type;

	// ready to send
	int rts = ps2_keyboard_parse(scancode, &key, &type);

	if (rts == 1) {
		input_event_key_publish(key, type);
	}

}

uint32_t
ps2_keyboard_init(struct device* dev)
{
	struct dev_resource* data_resource = device_get_resource(dev, RES_PORT, 0);
	struct dev_resource* cmd_resource = device_get_resource(dev, RES_PORT, 1);
	struct dev_resource* irq = device_get_resource(dev, RES_IRQ, 0);

	if (!data_resource || !cmd_resource || !irq) {
		return 1;
	}

	struct ps2_kbd_dev* priv = kalloc(sizeof(struct ps2_kbd_dev));

	if (!priv) {
		return 1;
	}

	priv->data_port = data_resource->start;
	priv->cmd_port = cmd_resource->start;
	priv->irq_number = irq->start;

	dev->priv_data = (void*)priv;

	register_irq_handler(priv->irq_number, ps2_keyboard_irq_handler, dev);

	return 0;
}

static struct compatible_device ps2_kb_compatible[] = {
	{
		.bus_type = &platform_bus,
		.data = "PNP0303"
	},
	{
		.bus_type = 0,
		.data = 0
	}
};

static struct driver ps2_keyboard_drv = {
	.name = "PS2_KBD_DRV",
	.match_table = ps2_kb_compatible,
	.init = ps2_keyboard_init,
	.remove = 0
};


MODULE_GENERIC_DRIVER(ps2_keyboard_drv);