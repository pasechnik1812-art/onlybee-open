/*
 * Скопируй этот файл в config.h (рядом) и заполни своими значениями.
 * config.h в .gitignore — секреты и калибровка конкретного устройства в git не попадают.
 */
#pragma once

// ─── Wi-Fi. Только 2.4 ГГц — ESP32 не видит 5 ГГц! ───
const char* WIFI_SSID = "my-network";
const char* WIFI_PASS = "my-password";

// ─── Токен устройства (PAT). Выдаётся в портале onlybee.ai при подключении весов,
//     привязан к улью — поэтому HIVE_ID в прошивке не нужен. ───
const char* PAT = "onbee_XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX";

// ─── Куда слать ───
const char* API_URL = "https://onlybee.ai/api/sensor/readings";

// ─── Калибровка ЭТОГО экземпляра весов.
//     Снимается в финальной сборке, на месте, с пустой платформой:
//     OFFSET     = среднее raw при пустой платформе;
//     CAL_FACTOR = (raw_с_гирей − OFFSET) / вес_гири_кг. ───
const long  OFFSET     = 0;
const float CAL_FACTOR = 1.0;
