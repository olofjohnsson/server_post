#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "lte/lte.h"
#include <dk_buttons_and_leds.h>
#include "lte/socket.h"

#define SLEEP_INTERVAL_MS 1000

LOG_MODULE_REGISTER(main,LOG_LEVEL_DBG);

K_SEM_DEFINE(lte_connected, 0, 1);

int main(void)
{
	int err;
	if (dk_leds_init() != 0) {
		LOG_ERR("Failed to initialize the LEDs Library");
	}
	err = modem_configure();
	if (err) {
		LOG_ERR("Failed to configure the modem");
		return 0;
	}
	err = lte_connect();
	if (err) {
		LOG_ERR("Failed to connect to the LTE network");
		return 0;
	}
	k_sem_take(&lte_connected, K_FOREVER);
	LOG_INF("Connected to LTE network");

	err = server_connect();
	if (err) {
		LOG_ERR("Failed to connect to the server");
		return 0;
	}
	return 0;
}
