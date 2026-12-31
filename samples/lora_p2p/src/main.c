// SPDX-License-Identifier: Apache-2.0

#include <errno.h>
#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/lora.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>

LOG_MODULE_REGISTER(lora_p2p, LOG_LEVEL_INF);

#define RADIO_NODE DT_ALIAS(lora0)
#define COUNTER_SIZE sizeof(uint32_t)

BUILD_ASSERT(DT_NODE_HAS_STATUS_OKAY(RADIO_NODE), "An enabled lora0 alias is required");

BUILD_ASSERT(CONFIG_LORA_P2P_FREQUENCY_HZ == 0 || CONFIG_LORA_P2P_FREQUENCY_HZ >= 137000000,
	     "Specify the SX1276 frequency in Hz or use 0 for a disabled build");

#ifdef CONFIG_LORA_P2P_TX
static int run_tx(const struct device *radio)
{
	uint8_t payload[COUNTER_SIZE];
	uint32_t counter = 0;
	int ret;

	while (true) {
		sys_put_le32(counter, payload);
		ret = lora_send(radio, payload, sizeof(payload));

		if (ret < 0) {
			LOG_ERR("TX failed for counter=%u: %d", counter, ret);
			return ret;
		}

		LOG_INF("TX counter=%u", counter);
		counter++;
		k_msleep(CONFIG_LORA_P2P_TX_INTERVAL_MS);
	}
}
#else
static int run_rx(const struct device *radio)
{
	/* The SX12xx backend truncates to capacity. Keep one byte to detect oversize. */
	uint8_t payload[COUNTER_SIZE + 1];
	int16_t rssi;
	int8_t snr;

	while (true) {
		int len = lora_recv(radio, payload, sizeof(payload), K_SECONDS(30), &rssi, &snr);

		if (len == -EAGAIN) {
			LOG_INF("RX timeout");
			continue;
		}
		if (len == -EIO) {
			LOG_WRN("RX error: %d", len);
			continue;
		}
		if (len < 0) {
			LOG_ERR("RX failed: %d", len);
			return len;
		}
		if (len != COUNTER_SIZE) {
			LOG_WRN("Discarding invalid counter length (copied %d bytes)", len);
			continue;
		}

		LOG_INF("RX counter=%u RSSI=%d dBm SNR=%d dB", sys_get_le32(payload), rssi, snr);
	}
}
#endif

int main(void)
{
	const struct device *const radio = DEVICE_DT_GET(RADIO_NODE);
	struct lora_modem_config config = {
		.frequency = CONFIG_LORA_P2P_FREQUENCY_HZ,
		.bandwidth = BW_125_KHZ,
		.datarate = SF_7,
		.coding_rate = CR_4_5,
		.preamble_len = 8,
		.iq_inverted = false,
		.public_network = false,
		.packet_crc_disable = false,
		.tx = IS_ENABLED(CONFIG_LORA_P2P_TX),
#ifdef CONFIG_LORA_P2P_TX
		.tx_power = CONFIG_LORA_P2P_TX_POWER_DBM,
#endif
	};
	int ret;

	LOG_INF("OWN_MESH_CONFIG role=%s frequency_hz=%u rf_enabled=%u",
		config.tx ? "TX" : "RX", config.frequency, IS_ENABLED(CONFIG_LORA_P2P_RF_ENABLED));

	if (!IS_ENABLED(CONFIG_LORA_P2P_RF_ENABLED)) {
		LOG_INF("Radio disabled: verify hardware and RF settings before enabling");
		return 0;
	}

	if (!device_is_ready(radio)) {
		LOG_ERR("%s is not ready", radio->name);
		return -ENODEV;
	}

	ret = lora_config(radio, &config);
	if (ret < 0) {
		LOG_ERR("LoRa configuration failed: %d", ret);
		return ret;
	}

	LOG_INF("%s configured", radio->name);
#ifdef CONFIG_LORA_P2P_TX
	return run_tx(radio);
#else
	return run_rx(radio);
#endif
}
